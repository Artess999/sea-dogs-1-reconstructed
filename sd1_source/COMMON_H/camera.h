#ifndef _CAMERA_H_
#define _CAMERA_H_

#include <windows.h>
#include "d_types.h"
#include "game_vector.h"

#pragma pack(push, 1)

struct ENGINE_CAMERA_RECORD
{
    dword m_flags;
    int m_slot;
    int m_entityA;
    int m_entityB;
    float m_fov;
    dword m_unk_14;
    GAME_VECTOR m_vecA;
    GAME_VECTOR m_vecB;
    RECT m_rect;
    dword m_unk_40;
    float m_tan;
    float m_aspect;
    int m_centerX;
    int m_centerY;
    int m_width;
    int m_height;
    byte m_enabled;
    float m_renderValue;
};

#pragma pack(pop)

#endif
