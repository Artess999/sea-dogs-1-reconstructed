#ifndef _FALL_H_
#define _FALL_H_

#include <string.h>
#include "d_types.h"
#include "g04_track.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

enum
{
    FALL_CHAIN_ID_CAPACITY = 256,
    FALL_COLLISION_TARGET_COUNT = 4
};

struct FALL_SCAN_OUT
{
    dword count;
    dword unk_04;
    dword unk_08;
    dword unk_0C;
};

struct FALL_POINT
{
    float x;
    float y;
    float z;
    float m_unk[7];
};

class FALL : public GAME_ENTITY
{
public:
    FALL();
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long ProcessMessage(LPBYTE pData);

    CVECTOR GetPos() const
    {
        return CVECTOR(m_value[0], m_value[1], m_value[2]);
    }

    void SetPos(const CVECTOR &value)
    {
        m_value[0] = value.x;
        m_value[1] = value.y;
        m_value[2] = value.z;
    }

    CVECTOR GetVel() const
    {
        return CVECTOR(m_value[3], m_value[4], m_value[5]);
    }

    void SetVel(const CVECTOR &value)
    {
        m_value[3] = value.x;
        m_value[4] = value.y;
        m_value[5] = value.z;
    }

    dword m_state;
    float m_mass;
    CVECTOR m_velocity;
    CVECTOR m_angularVelocity;
    CVECTOR unk_vec3;
    VAPI *m_api;
    SERVICE *m_service;
};

#endif
