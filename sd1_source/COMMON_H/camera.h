#ifndef _CAMERA_H_
#define _CAMERA_H_

#include <windows.h>
#include "d_types.h"
#include "game_vector.h"

// The reference camera descriptor is 0x61 bytes: byte m_enabled at +0x5C is
// followed by the unaligned float m_renderValue at +0x5D, so packing is required.
#pragma pack(push, 1)

struct ENGINE_CAMERA_RECORD
{
    dword m_flags;        // +0x00
    int m_slot;           // +0x04
    int m_entityA;        // +0x08
    int m_entityB;        // +0x0C
    float m_fov;          // +0x10
    dword m_unk_14;       // +0x14
    GAME_VECTOR m_vecA;   // +0x18..+0x20 camera position
    GAME_VECTOR m_vecB;   // +0x24..+0x2C camera angles
    RECT m_rect;          // +0x30..+0x3C left/top/right/bottom
    dword m_unk_40;       // +0x40
    float m_tan;          // +0x44
    float m_aspect;       // +0x48
    int m_centerX;        // +0x4C
    int m_centerY;        // +0x50
    int m_width;          // +0x54
    int m_height;         // +0x58
    byte m_enabled;       // +0x5C
    float m_renderValue;  // +0x5D
};

#pragma pack(pop)

#endif
