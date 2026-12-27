#ifndef _MENU_WORLD_H_
#define _MENU_WORLD_H_

#include "MENU_idf.h"
#include "game_data.h"

// World record layouts for RESOURCE\WORLDS\*.idf (MENU.dll).
// size 0x0E0

// size 0x0AC

// size 0x10C

// size 0x11C

// size 0x118

// size 0x0C4

// size 0x0CC

// World data: 0x33884 bytes (0x1000C570).
// The IDF reader occupies +0x000 .. +0x222BF.
#include "world_data.h"

inline const char *WORLD_DATA::GetField(int index, const char *name)
{
    strcpy(m_scratch, g_str0);
    const char *value = m_idf.FindField(index, name);
    if (!value)
        return m_scratch;
    return value;
}

#endif
