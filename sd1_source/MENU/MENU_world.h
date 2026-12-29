#ifndef _MENU_WORLD_H_
#define _MENU_WORLD_H_

#include "MENU_idf.h"
#include "game_data.h"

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
