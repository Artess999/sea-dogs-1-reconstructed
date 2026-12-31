#ifndef _MENU_WORLD_H_
#define _MENU_WORLD_H_

#include "MENU_idf.h"
#include "game_data.h"

#include "world_data.h"

inline const char *WORLD_DATA::GetField(int index, const char *name)
{
    strcpy(m_scratch, g_str0);
    const char *fieldValue = m_idf.FindField(index, name);
    if (!fieldValue)
        return m_scratch;
    return fieldValue;
}

#endif
