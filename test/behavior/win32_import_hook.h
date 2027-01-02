#ifndef SD1_WIN32_IMPORT_HOOK_H
#define SD1_WIN32_IMPORT_HOOK_H

#include <windows.h>
#include <string.h>

struct Sd1ImportPatch
{
    void **slot;
    void *original;
    int installed;
};

static int Sd1HookImport(HMODULE module, const char *procName, void *replacement, Sd1ImportPatch *patch)
{
    patch->slot = 0;
    patch->original = 0;
    patch->installed = 0;
    if (!module || !procName || !replacement)
        return 0;
    byte *base = (byte *)module;
    IMAGE_DOS_HEADER *dosHeader = (IMAGE_DOS_HEADER *)base;
    if (dosHeader->e_magic != IMAGE_DOS_SIGNATURE)
        return 0;
    IMAGE_NT_HEADERS *ntHeaders = (IMAGE_NT_HEADERS *)(base + dosHeader->e_lfanew);
    if (ntHeaders->Signature != IMAGE_NT_SIGNATURE)
        return 0;
    IMAGE_DATA_DIRECTORY *importDirectory = &ntHeaders->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    if (!importDirectory->VirtualAddress || !importDirectory->Size)
        return 0;
    IMAGE_IMPORT_DESCRIPTOR *descriptor = (IMAGE_IMPORT_DESCRIPTOR *)(base + importDirectory->VirtualAddress);
    for (; descriptor->Name; ++descriptor)
    {
        DWORD originalThunk = descriptor->OriginalFirstThunk ? descriptor->OriginalFirstThunk : descriptor->FirstThunk;
        IMAGE_THUNK_DATA *thunk = (IMAGE_THUNK_DATA *)(base + originalThunk);
        IMAGE_THUNK_DATA *iatThunk = (IMAGE_THUNK_DATA *)(base + descriptor->FirstThunk);
        for (; thunk->u1.AddressOfData; ++thunk, ++iatThunk)
        {
            if (IMAGE_SNAP_BY_ORDINAL(thunk->u1.Ordinal))
                continue;
            IMAGE_IMPORT_BY_NAME *importByName = (IMAGE_IMPORT_BY_NAME *)(base + (DWORD)thunk->u1.AddressOfData);
            if (strcmp((const char *)importByName->Name, procName) == 0)
            {
                DWORD oldProtect;
                void **slot = (void **)&iatThunk->u1.Function;
                if (!VirtualProtect(slot, sizeof(void *), PAGE_EXECUTE_READWRITE, &oldProtect))
                    return 0;
                patch->slot = slot;
                patch->original = *slot;
                *slot = replacement;
                patch->installed = 1;
                DWORD ignoredProtect;
                VirtualProtect(slot, sizeof(void *), oldProtect, &ignoredProtect);
                return 1;
            }
        }
    }
    return 0;
}

static void Sd1RestoreImport(Sd1ImportPatch *patch)
{
    if (!patch || !patch->installed || !patch->slot)
        return;
    DWORD oldProtect;
    if (VirtualProtect(patch->slot, sizeof(void *), PAGE_EXECUTE_READWRITE, &oldProtect))
    {
        *patch->slot = patch->original;
        DWORD ignoredProtect;
        VirtualProtect(patch->slot, sizeof(void *), oldProtect, &ignoredProtect);
    }
    patch->installed = 0;
}

#endif
