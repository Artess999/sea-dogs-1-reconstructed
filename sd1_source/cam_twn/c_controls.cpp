#include <windows.h>
#include "CAM_TWN.h"

// Original control-loading constants; no live body in this module references
// them, but they remain in the module .data block before the CRT closure.
static char g_controlsIni[] = "RESOURCE\\INI\\controls.ini";
static char g_controlFormat[] = "control%d";
static char g_controlsSection[] = "Controls";
static char g_controlsValuesFormat[] = "%d,%d,%d,%d,%d";

int CAM_TWN_CONTROLS::Find(int type, int code)
{
    for (int entryIndex = 0; entryIndex < 0x60; ++entryIndex)
    {
        if (m_entries[entryIndex].type == (dword)type
            && (m_entries[entryIndex].code1 == (dword)code || m_entries[entryIndex].code2 == (dword)code))
            return entryIndex;
    }
    return -1;
}
