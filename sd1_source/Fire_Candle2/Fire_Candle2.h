#ifndef _FIRE_CANDLE2_H_
#define _FIRE_CANDLE2_H_

#include "d_types.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

struct FIRE_CANDLE2_POS
{
    union
    {
        struct
        {
            float x;
            float y;
            float z;
        };

        float f[3];
        dword bits[3];
    };
};

struct FIRE_CANDLE2_STATE
{
    byte frame;
    byte generation;
    byte accumulator;
    byte textureIndex;
};

struct FIRE_CANDLE2_FRAME
{
    char pad0[0x14];
    FIRE_CANDLE2_POS pos;
    char pad1[0x04];
    char name[4];
};

struct FIRE_CANDLE2_OBJ
{
    char pad0[0x0C];
    FIRE_CANDLE2_POS pos;
    char pad1[0x0C];
    FIRE_CANDLE2_POS scale;
    float m_scale;
    float m_exponent;
};

class FIRE_CANDLE2 : public GAME_ENTITY
{
public:
    virtual ~FIRE_CANDLE2();
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword delta, long);
    virtual long ProcessMessage(LPBYTE pData);

    VAPI *m_api;
    SERVICE *m_renderer;
    FIRE_CANDLE2_POS m_points[64];
    FIRE_CANDLE2_STATE m_state[64];
    long m_nodeHandles[64];
    long m_ready;
    long m_spawnedCount;
    long m_textureHandles[2];
};

#endif
