#include <windows.h>
#include <string.h>
#include "g03_texture.h"

int ENGINE::GetFreeVideoMemory()
{
    DDSCAPS2 caps;
    memset(&caps, 0, sizeof(caps));
    caps.dwCaps = DDSCAPS_TEXTURE;
    DWORD total;
    DWORD freeMem;
    m_ddraw->GetAvailableVidMem(&caps, &total, &freeMem);
    return (int)freeMem;
}
