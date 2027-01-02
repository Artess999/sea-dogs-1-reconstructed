#ifndef _GAME_ENTITY_H_
#define _GAME_ENTITY_H_

#include <windows.h>
#include "d_types.h"
#include "game_vector.h"
#include "cvector.h"
#include "entity.h"

#define GAME_ENTITY_VALUE_COUNT 6
class PLAYER;

class GAME_ENTITY : public Entity
{
public:
    GAME_ENTITY();

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword delta, long viewIndex);
    virtual long ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword componentIndex, float componentValue);
    virtual dword SetAllValues(float posX, float posY, float posZ, float dirX, float dirY, float dirZ);

    dword m_id;
    dword m_serviceId;
    dword m_flags;
    long m_handle;
    dword m_configId;
    dword m_active;
    dword unk_1C;
    dword m_refId;
    dword unk_24;
    dword m_level;
    byte pad_02C[0x08];
    long m_linkId;
    byte pad_038[0x08];
    dword m_categoryFlags;
    byte pad_044[0x0C];
    PLAYER *m_owner;
    byte pad_054[0x28];
    dword unk_7C;
    byte pad_080[0x04];
    GAME_MATRIX m_matrix;
    byte pad_0C4[0x20];
    float unk_E4;
    byte pad_0E8[0x1C];
    GAME_VECTOR m_angles;
    CVECTOR m_boundsA;
    CVECTOR m_boundsB;
    CVECTOR unk_128;

    union
    {
        float m_radius;
        dword m_syncState;
    };

    dword m_secondHandle;
    dword unk_13C;

    union
    {
        float m_value[GAME_ENTITY_VALUE_COUNT];
        dword m_bits[GAME_ENTITY_VALUE_COUNT];

        struct
        {
            GAME_VECTOR m_pos;
            GAME_VECTOR m_dir;
        };
    };
};

#endif
