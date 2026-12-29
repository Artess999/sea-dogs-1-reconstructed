#ifndef _GAME_VIEWS_H_
#define _GAME_VIEWS_H_

#include <windows.h>
#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"

class PLAYER;

struct GAME_ENTITY_DESC
{
    void **m_vptr;
    dword m_id;
    byte pad_008[0x38];
    byte m_flags;
};

#endif
