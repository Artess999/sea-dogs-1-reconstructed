#ifndef _FIRE_CANDLE2_H_
#define _FIRE_CANDLE2_H_

#include "d_types.h"
#include "g04_track.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

#define FIRE_CANDLE_SPAWN_CAPACITY 64

#define FIRE_CANDLE_LIGHT_HANDLE_COUNT 64

#define FIRE_CANDLE_TEXTURE_HANDLE_COUNT 2
struct FIRE_CANDLE2_STATE
{
    byte frame;
    byte generation;
    byte accumulator;
    byte textureIndex;
};

struct FIRE_CANDLE2_OBJ
{
    char pad0[0x0C];
    CVECTOR pos;
    char pad1[0x0C];
    GAME_VECTOR scale;
    float m_scale;
    float m_exponent;
};

class FIRE_CANDLE2 : public GAME_ENTITY
{
public:
    FIRE_CANDLE2();
    virtual ~FIRE_CANDLE2();
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword delta, long);
    virtual long ProcessMessage(LPBYTE pData);

    VAPI *m_api;
    SERVICE *m_renderer;
    GAME_VECTOR m_points[FIRE_CANDLE_SPAWN_CAPACITY];
    FIRE_CANDLE2_STATE m_state[FIRE_CANDLE_SPAWN_CAPACITY];
    long m_nodeHandles[FIRE_CANDLE_LIGHT_HANDLE_COUNT];
    long m_ready;
    long m_spawnedCount;
    long m_textureHandles[FIRE_CANDLE_TEXTURE_HANDLE_COUNT];
};

#endif
