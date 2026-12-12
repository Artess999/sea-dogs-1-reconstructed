#include <windows.h>
#include <tlhelp32.h>
#include <string.h>

/* Early-snapshot dumper: wait for ENGINE.exe + the four modules, then dump the same four
   images at several delays to capture .data evolution after load. */

static DWORD slen(const char *s) { DWORD n = 0; while (s[n]) n++; return n; }
static int ieq(const char *a, const char *b) { while (*a && *b) { char ca=*a, cb=*b; if (ca>='A'&&ca<='Z') ca+=32; if (cb>='A'&&cb<='Z') cb+=32; if (ca!=cb) return 0; a++; b++; } return *a==0 && *b==0; }
static void scpy(char *d, const char *s) { while ((*d++ = *s++)) {} }

static HANDLE g_log = INVALID_HANDLE_VALUE;
static void log_str(const char *s) { DWORD w; if (g_log != INVALID_HANDLE_VALUE) WriteFile(g_log, s, slen(s), &w, 0); }
static void log_hex(DWORD v) { char b[11]; const char *h="0123456789ABCDEF"; int i; b[0]='0'; b[1]='x'; for (i=0;i<8;i++) b[2+i]=h[(v>>(28-i*4))&15]; b[10]=0; log_str(b); }
static void log_dec(DWORD v) { char b[12]; int i=11; b[11]=0; if(!v){log_str("0");return;} while(v&&i){b[--i]=(char)('0'+v%10);v/=10;} log_str(&b[i]); }

static void read_region(HANDLE hp, DWORD addr, void *dst, DWORD size) {
    BYTE *d = (BYTE *)dst; DWORD off;
    memset(d, 0, size);
    for (off = 0; off < size; off += 0x1000) {
        DWORD chunk = size - off; SIZE_T got = 0;
        if (chunk > 0x1000) chunk = 0x1000;
        ReadProcessMemory(hp, (LPCVOID)(addr + off), d + off, chunk, &got);
    }
}
static DWORD align_up(DWORD v, DWORD a) { if (!a) a = 0x200; return (v + a - 1) & ~(a - 1); }

static DWORD find_pid(const char *exe) {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    PROCESSENTRY32 pe; DWORD pid = 0;
    if (snap == INVALID_HANDLE_VALUE) return 0;
    pe.dwSize = sizeof(pe);
    if (Process32First(snap, &pe)) do { if (ieq(pe.szExeFile, exe)) { pid = pe.th32ProcessID; break; } } while (Process32Next(snap, &pe));
    CloseHandle(snap); return pid;
}

static BOOL dump_module(HANDLE hp, const char *name, DWORD base, const char *outdir) {
    BYTE *hdr, *out; IMAGE_DOS_HEADER *dos; IMAGE_NT_HEADERS32 *nt; IMAGE_SECTION_HEADER *sec;
    DWORD hdrSize, fileAlign, outSize, i, written = 0, vsize;
    char path[260]; HANDLE f;
    hdr = (BYTE *)VirtualAlloc(0, 0x10000, MEM_COMMIT|MEM_RESERVE, PAGE_READWRITE);
    if (!hdr) return FALSE;
    read_region(hp, base, hdr, 0x1000);
    dos = (IMAGE_DOS_HEADER *)hdr;
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) { VirtualFree(hdr,0,MEM_RELEASE); return FALSE; }
    if (dos->e_lfanew <= 0 || dos->e_lfanew > 0xF000) { VirtualFree(hdr,0,MEM_RELEASE); return FALSE; }
    nt = (IMAGE_NT_HEADERS32 *)(hdr + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE) { VirtualFree(hdr,0,MEM_RELEASE); return FALSE; }
    if (nt->OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR32_MAGIC) { VirtualFree(hdr,0,MEM_RELEASE); return FALSE; }
    hdrSize = nt->OptionalHeader.SizeOfHeaders;
    if (hdrSize > 0x10000) { VirtualFree(hdr,0,MEM_RELEASE); return FALSE; }
    read_region(hp, base, hdr, hdrSize);
    dos = (IMAGE_DOS_HEADER *)hdr; nt = (IMAGE_NT_HEADERS32 *)(hdr + dos->e_lfanew); sec = IMAGE_FIRST_SECTION(nt);
    fileAlign = nt->OptionalHeader.FileAlignment; if (!fileAlign || fileAlign > 0x10000) fileAlign = 0x200;
    outSize = hdrSize;
    for (i = 0; i < nt->FileHeader.NumberOfSections; i++) {
        vsize = sec[i].Misc.VirtualSize; if (!vsize) vsize = sec[i].SizeOfRawData;
        sec[i].PointerToRawData = outSize; sec[i].SizeOfRawData = align_up(vsize, fileAlign);
        outSize += sec[i].SizeOfRawData;
    }
    out = (BYTE *)VirtualAlloc(0, outSize, MEM_COMMIT|MEM_RESERVE, PAGE_READWRITE);
    if (!out) { VirtualFree(hdr,0,MEM_RELEASE); return FALSE; }
    memset(out, 0, outSize); memcpy(out, hdr, hdrSize);
    for (i = 0; i < nt->FileHeader.NumberOfSections; i++) {
        vsize = sec[i].Misc.VirtualSize; if (!vsize) vsize = sec[i].SizeOfRawData;
        if (vsize) read_region(hp, base + sec[i].VirtualAddress, out + sec[i].PointerToRawData, vsize);
    }
    scpy(path, outdir); scpy(path+slen(path), "\\"); scpy(path+slen(path), name); scpy(path+slen(path), ".dump");
    f = CreateFileA(path, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (f != INVALID_HANDLE_VALUE) { WriteFile(f, out, outSize, &written, 0); CloseHandle(f); }
    VirtualFree(out,0,MEM_RELEASE); VirtualFree(hdr,0,MEM_RELEASE);
    return f != INVALID_HANDLE_VALUE;
}

static const char *g_targets[] = { "ENGINE.exe", "Location.dll", "SoundService.dll", "XInterface.dll" };

static BOOL all_present(HANDLE hp, DWORD pid, DWORD *bases, int *nfound) {
    HANDLE ms = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE|TH32CS_SNAPMODULE32, pid);
    MODULEENTRY32 me; int i, found = 0;
    if (ms == INVALID_HANDLE_VALUE) return FALSE;
    for (i = 0; i < 4; i++) bases[i] = 0;
    me.dwSize = sizeof(me);
    if (Module32First(ms, &me)) do {
        for (i = 0; i < 4; i++) if (ieq(me.szModule, g_targets[i])) { bases[i] = (DWORD)(DWORD_PTR)me.modBaseAddr; found++; }
    } while (Module32Next(ms, &me));
    CloseHandle(ms);
    *nfound = found;
    return found == 4;
}

static void capture(HANDLE hp, const char *dir, DWORD *bases, const char *tag) {
    int i;
    CreateDirectoryA(dir, 0);
    log_str("capture "); log_str(tag); log_str(" tick="); log_dec(GetTickCount()); log_str("\r\n");
    for (i = 0; i < 4; i++) {
        log_str("  "); log_str(g_targets[i]); log_str(" base="); log_hex(bases[i]); log_str("\r\n");
        dump_module(hp, g_targets[i], bases[i], dir);
    }
}

int main(void) {
    DWORD pid = 0, bases[4]; int nfound = 0, i;
    HANDLE hp;
    CreateDirectoryA("C:\\dumps", 0);
    CreateDirectoryA("C:\\dumps\\early", 0);
    g_log = CreateFileA("C:\\dumps\\early\\watch.log", GENERIC_WRITE, FILE_SHARE_READ, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    log_str("watch start tick="); log_dec(GetTickCount()); log_str("\r\n");
    for (i = 0; i < 6000; i++) { pid = find_pid("ENGINE.exe"); if (pid) break; Sleep(100); }
    if (!pid) { log_str("ENGINE.exe not found\r\n"); ExitProcess(2); }
    log_str("pid="); log_dec(pid); log_str(" tick="); log_dec(GetTickCount()); log_str("\r\n");
    hp = OpenProcess(PROCESS_QUERY_INFORMATION|PROCESS_VM_READ, FALSE, pid);
    if (!hp) hp = OpenProcess(PROCESS_VM_READ, FALSE, pid);
    if (!hp) { log_str("OpenProcess failed\r\n"); ExitProcess(3); }
    /* wait until all four modules are loaded */
    for (i = 0; i < 6000; i++) {
        if (all_present(hp, pid, bases, &nfound)) break;
        Sleep(50);
    }
    if (nfound != 4) { log_str("not all modules\r\n"); ExitProcess(4); }
    log_str("all modules tick="); log_dec(GetTickCount()); log_str("\r\n");
    capture(hp, "C:\\dumps\\early\\t0", bases, "t0");
    Sleep(500); capture(hp, "C:\\dumps\\early\\t05", bases, "t05");
    Sleep(1500); capture(hp, "C:\\dumps\\early\\t2", bases, "t2");
    Sleep(3000); capture(hp, "C:\\dumps\\early\\t5", bases, "t5");
    Sleep(10000); capture(hp, "C:\\dumps\\early\\t15", bases, "t15");
    log_str("done tick="); log_dec(GetTickCount()); log_str("\r\n");
    CloseHandle(hp);
    return 0;
}



