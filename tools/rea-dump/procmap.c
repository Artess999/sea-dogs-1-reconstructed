#include <windows.h>
#include <tlhelp32.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Resolve runtime API pointers to dll!name and report pointer-dense regions.
   Read-only against a running process. Output: C:\dumps\iatmap.txt + summary. */

typedef struct { DWORD addr; char name[96]; } EXPO;
static EXPO *g_exp = 0; static size_t g_n = 0, g_cap = 0;

static void add_export(DWORD addr, const char *mod, const char *nm, WORD ord, int has_name) {
    if (g_n == g_cap) { g_cap = g_cap ? g_cap * 2 : 4096; g_exp = (EXPO *)realloc(g_exp, g_cap * sizeof(EXPO)); }
    g_exp[g_n].addr = addr;
    if (has_name) _snprintf(g_exp[g_n].name, sizeof(g_exp[g_n].name), "%s!%s", mod, nm);
    else _snprintf(g_exp[g_n].name, sizeof(g_exp[g_n].name), "%s!#%u", mod, (unsigned)ord);
    g_n++;
}

static int cmp_exp(const void *a, const void *b) {
    const EXPO *x = (const EXPO *)a, *y = (const EXPO *)b;
    return (x->addr < y->addr) ? -1 : (x->addr > y->addr) ? 1 : 0;
}

static const char *find_export(DWORD v) {
    size_t lo = 0, hi = g_n;
    while (lo < hi) { size_t mid = (lo + hi) / 2; if (g_exp[mid].addr < v) lo = mid + 1; else hi = mid; }
    if (lo < g_n && g_exp[lo].addr == v) return g_exp[lo].name;
    return 0;
}

static DWORD rva2off(BYTE *mod, DWORD rva) { return rva; } /* module is mapped flat in memory */

static void load_exports(HANDLE hp, DWORD base, const char *mod) {
    BYTE hdr[0x1000]; DWORD got = 0;
    if (!ReadProcessMemory(hp, (LPCVOID)base, hdr, sizeof(hdr), &got) || got < 0x100) return;
    IMAGE_DOS_HEADER *dos = (IMAGE_DOS_HEADER *)hdr;
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) return;
    IMAGE_NT_HEADERS32 *nt = (IMAGE_NT_HEADERS32 *)(hdr + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE) return;
    DWORD exp_rva = nt->OptionalHeader.DataDirectory[0].VirtualAddress;
    DWORD exp_size = nt->OptionalHeader.DataDirectory[0].Size;
    if (!exp_rva || !exp_size) return;
    BYTE *ed = (BYTE *)malloc(exp_size);
    if (!ed) return;
    if (!ReadProcessMemory(hp, (LPCVOID)(base + exp_rva), ed, exp_size, &got)) { free(ed); return; }
    IMAGE_EXPORT_DIRECTORY *dir = (IMAGE_EXPORT_DIRECTORY *)ed;
    if (dir->AddressOfNames < exp_rva || dir->AddressOfNameOrdinals < exp_rva ||
        dir->AddressOfFunctions < exp_rva) { free(ed); return; }
    if (dir->AddressOfNames - exp_rva + dir->NumberOfNames * 4 > exp_size ||
        dir->AddressOfNameOrdinals - exp_rva + dir->NumberOfNames * 2 > exp_size ||
        dir->AddressOfFunctions - exp_rva + dir->NumberOfFunctions * 4 > exp_size) { free(ed); return; }
    DWORD *names = (DWORD *)(ed + (dir->AddressOfNames - exp_rva));
    WORD *ords = (WORD *)(ed + (dir->AddressOfNameOrdinals - exp_rva));
    DWORD *funcs = (DWORD *)(ed + (dir->AddressOfFunctions - exp_rva));
    DWORD i;
    for (i = 0; i < dir->NumberOfNames; i++) {
        char nm[128]; DWORD rva; DWORD a;
        if (!ReadProcessMemory(hp, (LPCVOID)(base + names[i]), nm, sizeof(nm) - 1, &got) || !got) continue;
        nm[got] = 0;
        if (ords[i] >= dir->NumberOfFunctions) continue;
        rva = funcs[ords[i]];
        if (!rva || (rva >= exp_rva && rva < exp_rva + exp_size)) continue; /* skip forwarders */
        a = base + rva;
        add_export(a, mod, nm, 0, 1);
    }
    free(ed);
}

int main(void) {
    HANDLE snap, ms, hp; PROCESSENTRY32 pe; MODULEENTRY32 me;
    DWORD pid = 0, i; FILE *out, *map;
    DWORD mods[64][2]; char modnames[64][64]; int nmods = 0;
    DWORD total_regions = 0, total_hits = 0;

    snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return 2;
    pe.dwSize = sizeof(pe);
    if (Process32First(snap, &pe)) do {
        if (_stricmp(pe.szExeFile, "ENGINE.exe") == 0) { pid = pe.th32ProcessID; break; }
    } while (Process32Next(snap, &pe));
    CloseHandle(snap);
    if (!pid) { printf("ENGINE.exe not found\n"); return 2; }
    hp = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pid);
    if (!hp) hp = OpenProcess(PROCESS_VM_READ, FALSE, pid);
    if (!hp) { printf("OpenProcess failed\n"); return 3; }

    ms = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid);
    if (ms != INVALID_HANDLE_VALUE) {
        me.dwSize = sizeof(me);
        if (Module32First(ms, &me)) do {
            if (nmods < 64) {
                mods[nmods][0] = (DWORD)(DWORD_PTR)me.modBaseAddr;
                mods[nmods][1] = me.modBaseSize;
                _snprintf(modnames[nmods], 64, "%s", me.szModule);
                load_exports(hp, mods[nmods][0], modnames[nmods]);
                nmods++;
            }
        } while (Module32Next(ms, &me));
        CloseHandle(ms);
    }
    qsort(g_exp, g_n, sizeof(EXPO), cmp_exp);
    {
        size_t a, b = 0;
        for (a = 0; a < g_n; a++) if (a == 0 || g_exp[a].addr != g_exp[b - 1].addr) g_exp[b++] = g_exp[a];
        g_n = b;
    }

    out = fopen("C:\\dumps\\procmap.txt", "w");
    map = fopen("C:\\dumps\\iatmap.txt", "w");
    if (!out || !map) return 4;
    fprintf(out, "pid %lu modules %d exports %lu\n", (unsigned long)pid, nmods, (unsigned long)g_n);
    for (i = 0; i < (DWORD)nmods; i++) fprintf(out, "module %s base 0x%08lX size 0x%08lX\n", modnames[i], (unsigned long)mods[i][0], (unsigned long)mods[i][1]);

    {
        DWORD addr = 0;
        BYTE *buf = (BYTE *)malloc(0x10000);
        while (addr < 0x7FFF0000) {
            MEMORY_BASIC_INFORMATION mbi;
            if (!VirtualQueryEx(hp, (LPCVOID)addr, &mbi, sizeof(mbi))) break;
            if (mbi.RegionSize == 0) break;
            if (mbi.State == MEM_COMMIT && !(mbi.Protect & PAGE_GUARD) &&
                (mbi.Protect & (PAGE_READONLY | PAGE_READWRITE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY | PAGE_WRITECOPY))) {
                DWORD rbase = (DWORD)(DWORD_PTR)mbi.BaseAddress, rsize = (DWORD)mbi.RegionSize, off;
                DWORD hits = 0; DWORD samples[24]; int nsamp = 0;
                for (off = 0; off + 4 <= rsize; off += 0x10000) {
                    DWORD chunk = rsize - off; SIZE_T got = 0; DWORD k;
                    if (chunk > 0x10000) chunk = 0x10000;
                    if (!ReadProcessMemory(hp, (LPCVOID)(rbase + off), buf, chunk, &got) || !got) continue;
                    for (k = 0; k + 4 <= (DWORD)got; k += 4) {
                        DWORD v = *(DWORD *)(buf + k);
                        const char *nm = find_export(v);
                        if (nm) {
                            hits++;
                            if (nsamp < 24) samples[nsamp++] = v;
                        }
                    }
                }
                if (hits >= 8) {
                    int s;
                    fprintf(out, "region 0x%08lX size 0x%08lX protect 0x%lX type 0x%lX hits %lu\n",
                            (unsigned long)rbase, (unsigned long)rsize, (unsigned long)mbi.Protect,
                            (unsigned long)mbi.Type, (unsigned long)hits);
                    for (s = 0; s < nsamp; s++) fprintf(out, "  sample 0x%08lX %s\n", (unsigned long)samples[s], find_export(samples[s]));
                    total_hits += hits;
                }
                total_regions++;
            }
            addr = (DWORD)(DWORD_PTR)mbi.BaseAddress + (DWORD)mbi.RegionSize;
            if (addr <= (DWORD)(DWORD_PTR)mbi.BaseAddress) break;
        }
        free(buf);
    }
    for (i = 0; i < (DWORD)g_n; i++) fprintf(map, "0x%08lX %s\n", (unsigned long)g_exp[i].addr, g_exp[i].name);
    fprintf(out, "regions %lu pointer-hits %lu unique-exports %lu\n", (unsigned long)total_regions, (unsigned long)total_hits, (unsigned long)g_n);
    fclose(out); fclose(map);
    printf("done modules=%d exports=%lu regions=%lu hits=%lu\n", nmods, (unsigned long)g_n, (unsigned long)total_regions, (unsigned long)total_hits);
    return 0;
}

