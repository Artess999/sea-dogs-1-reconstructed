#ifndef _FIRE_CANDLE2_H_
#define _FIRE_CANDLE2_H_

#include "d_types.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Typed cursor over the type 0x0E payload starting at message->reserved:
// three floats (x, y, z) followed by the node id.
// Fire_Candle2.dll: 64 candle flames spawned from the engine frames named "LS".
// Object 0x670: the shared 0x158 base prefix, the api/service pair at
// +0x158/+0x15C, a 64-entry position array at +0x160 (stride 0x0C), the 4-byte
// per-particle state at +0x460, the 64 handles at +0x560 and the two texture
// handles at +0x668/+0x66C.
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

// One 4-byte frame record: the frame, the generation, the 100 ms accumulator
// and the texture selector the draw pass indexes with.
struct FIRE_CANDLE2_STATE
{
    byte frame;         // +0x00
    byte generation;    // +0x01
    byte accumulator;   // +0x02
    byte textureIndex;  // +0x03
};

// An engine frame record: the position at +0x14 and the name at +0x24.
struct FIRE_CANDLE2_FRAME
{
    char pad0[0x14];       // +0x00 .. +0x13
    FIRE_CANDLE2_POS pos;  // +0x14
    char pad1[0x04];       // +0x20 .. +0x23
    char name[4];          // +0x24
};

// The object SERVICE::GetLight returns: the position at +0x0C, the scale vector at
// +0x24 and two floats at +0x30/+0x34.
struct FIRE_CANDLE2_OBJ
{
    char pad0[0x0C];         // +0x00 .. +0x0B
    FIRE_CANDLE2_POS pos;    // +0x0C
    char pad1[0x0C];         // +0x18 .. +0x23
    FIRE_CANDLE2_POS scale;  // +0x24
    float m_scale;           // +0x30
    float m_exponent;        // +0x34
};

class FIRE_CANDLE2 : public GAME_ENTITY
{
public:
    virtual ~FIRE_CANDLE2();
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword delta, long);
    virtual long ProcessMessage(LPBYTE pData);

    VAPI *m_api;                     // +0x158
    SERVICE *m_renderer;             // +0x15C
    FIRE_CANDLE2_POS m_points[64];   // +0x160 .. +0x45F
    FIRE_CANDLE2_STATE m_state[64];  // +0x460 .. +0x55F
    long m_nodeHandles[64];          // +0x560 .. +0x65F
    long m_ready;                    // +0x660 (ready)
    long m_spawnedCount;             // +0x664 (spawned count)
    long m_textureHandles[2];        // +0x668 fire3.tf, +0x66C fire4.tf
};

#endif
