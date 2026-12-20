#ifndef _FIRE_CANDLE2_H_
#define _FIRE_CANDLE2_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Typed cursor over the type 0x0E payload starting at message->reserved:
// three floats (x, y, z) followed by the node id.
union FIRE_CANDLE2_MESSAGE_CURSOR
{
    dword *words;
    float *floats;
};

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

class FIRE_CANDLE2_BASE : public Entity
{
public:
    FIRE_CANDLE2_BASE();
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(dword posX, dword posY, dword posZ, dword dirX, dword dirY, dword dirZ);

    dword m_id;              // +0x004
    dword unk_08;            // +0x008
    dword m_flags;           // +0x00C
    long m_handle;           // +0x010
    dword unk_14;            // +0x014
    dword unk_18;            // +0x018
    char pad_01C[0x04];      // +0x01C .. +0x01F
    dword unk_20;            // +0x020
    char pad_024[0x10];      // +0x024 .. +0x033
    long unk_34;             // +0x034
    char pad_038[0x4C];      // +0x038 .. +0x083
    char unk_84[0x30];       // +0x084 .. +0x0B3
    float unk_B4[3];         // +0x0B4 .. +0x0BF
    char unk_C0[4];          // +0x0C0 .. +0x0C3
    char pad_0C4[0x40];      // +0x0C4 .. +0x103
    dword unk_104[3];        // +0x104 .. +0x10F
    float unk_110[3];        // +0x110 .. +0x11B
    float unk_11C[3];        // +0x11C .. +0x127
    float unk_128[3];        // +0x128 .. +0x133
    float unk_134;           // +0x134
    dword unk_138;           // +0x138
    dword unk_13C;           // +0x13C
    FIRE_CANDLE2_POS m_pos;  // +0x140 .. +0x14B
    FIRE_CANDLE2_POS m_dir;  // +0x14C .. +0x157
};

class FIRE_CANDLE2 : public FIRE_CANDLE2_BASE
{
public:
    virtual ~FIRE_CANDLE2();
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword delta, dword);
    virtual dword ProcessMessage(LPBYTE pData);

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
