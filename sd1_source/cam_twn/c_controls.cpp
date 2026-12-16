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
    for (int i = 0; i < 0x60; ++i)
    {
        CAM_TWN_CONTROL_ENTRY * entry = &m_entries[i];
        if (entry->unk_00 == (dword)type &&
            (entry->unk_0C == (dword)code || entry->unk_10 == (dword)code))
            return i;
    }
    return -1;
}
