#ifndef _GAME_VIEWS_H_
#define _GAME_VIEWS_H_

#include <windows.h>
#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"

// Shared declaration-only views of game entities and helper objects.
// They mirror the reference vtable slots and field offsets but do not carry
// implementations; modules keep their local definitions until migrated.

class PLAYER;

// Engine entity descriptor returned by VAPI::GetEntityByIndex: +0x00 is the
// object/vtable slot, +0x04 the entity id, and +0x40 its flags.
struct GAME_ENTITY_DESC
{
    void **m_vptr;       // +0x00 object/vtable slot
    dword m_id;          // +0x04 entity id
    byte pad_008[0x38];  // +0x08 .. +0x3F
    byte m_flags;        // +0x40 flags
};

#endif
