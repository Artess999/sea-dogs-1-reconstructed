#ifndef _FALL_H_
#define _FALL_H_

#include <string.h>
#include "d_types.h"
#include "vec3.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"

// Typed cursor over the message payload starting at message->reserved.
union FALL_MESSAGE_CURSOR
{
    dword *words;
    float *floats;
};

// FALL.dll: sea-current / falling-water physics entity. The 0x18C-byte
// object owns a 4x4 transform matrix, a 3-axis extent, position and velocity
// pairs, and a few simulation vectors driven by message 0x0E.
// dword and the returned pointer is the id array.
struct FALL_SCAN_OUT
{
    dword count;   // +0x00
    dword unk_04;  // +0x04
    dword unk_08;  // +0x08
    dword unk_0C;  // +0x0C
};

// Context service interface (VAPI v59(v50(2))). Only called slots carry real
// signatures; the rest keep the vtable spacing.
class FALL_SERVICE
{
public:
    virtual ~FALL_SERVICE();  // +0x00
    virtual void unkSlot04();
    virtual void unkSlot08();
    virtual void unkSlot0C();
    virtual void unkSlot10();
    virtual void unkSlot14();
    virtual void unkSlot18();
    virtual void unkSlot1C();
    virtual void unkSlot20();
    virtual void unkSlot24();
    virtual void unkSlot28();
    virtual void unkSlot2C();
    virtual void unkSlot30();
    virtual void unkSlot34();
    virtual void unkSlot38();
    virtual void unkSlot3C();
    virtual void unkSlot40();
    virtual void unkSlot44();
    virtual void unkSlot48();
    virtual void unkSlot4C();
    virtual long GetGroupCount(dword handle);                                               // +0x50
    virtual void *GetGroup(void *points, void *otherInfo, dword handle, dword groupIndex);  // +0x54
    virtual void unkSlot58();
    virtual void unkSlot5C();
    virtual void unkSlot60();
    virtual void unkSlot64();
    virtual void unkSlot68();
    virtual void unkSlot6C();
    virtual void unkSlot70();
    virtual void unkSlot74();
    virtual void unkSlot78();
    virtual dword QueryCollision(VEC3_UNION *pos, VEC3_UNION *velocity, VEC3_UNION *extent, void *out, dword count,
                                 dword *targets);  // +0x7C
    virtual float TraceSegment(float *start, float *end, void *hitPoint, void *hitFlag, void *hitParam, float *normal,
                               dword flags, void *targets);  // +0x80
    virtual void unkSlot84();
    virtual void unkSlot88();
    virtual void unkSlot8C();
    virtual void unkSlot90();
    virtual void unkSlot94(dword id);  // +0x94
};

// The "sea" object reached through VAPI s40(s42("sea", 0)). Slot 0x2C
// returns the water height at (x, z).

// Target object returned by VAPI s40(id): flags at +0x0C, handle at +0x10,
// 4x4 transform matrix at +0x84.
struct FALL_OBJECT
{
    byte pad_000[0x0C];  // +0x00 .. +0x0B
    dword flags;         // +0x0C
    dword m_handle;      // +0x10
    byte pad_014[0x70];  // +0x14 .. +0x83
    float matrix[16];    // +0x84 .. +0xC3
};

// Group descriptor returned by FALL_SERVICE::GetGroup; point count is at +0x08.
struct FALL_GROUP
{
    dword unk_00;  // +0x00
    dword unk_04;  // +0x04
    int count;     // +0x08
};

// One group point (stride 0x28). Only x/y/z are read.
struct FALL_POINT
{
    float x;            // +0x00
    float y;            // +0x04
    float z;            // +0x08
    byte unk_0C[0x1C];  // +0x0C .. +0x27
};

// The 0x158 base prefix shared with the other effect entities.
class FALL_BASE : public Entity
{
public:
    FALL_BASE();

    virtual dword Init(void *api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword, dword);
    virtual dword ProcessMessage(MESSAGE *message);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(dword value0, dword value1, dword value2, dword value3, dword value4, dword value5);

    dword m_id;           // +0x004
    dword unk_08;         // +0x008
    dword m_flags;        // +0x00C
    long m_handle;        // +0x010 (ctor -1)
    dword unk_14;         // +0x014
    dword unk_18;         // +0x018 (ctor 1)
    char pad_01C[0x68];   // +0x01C .. +0x083
    float m_matrix[16];   // +0x084 .. +0x0C3
    char pad_0C4[0x40];   // +0x0C4 .. +0x103
    dword unk_104[3];     // +0x104 .. +0x10F
    char pad_110[0x0C];   // +0x110 .. +0x11B
    float m_halfExtentX;  // +0x11C
    float m_halfExtentY;  // +0x120
    float m_halfExtentZ;  // +0x124
    char pad_128[0x18];   // +0x128 .. +0x13F

    union
    {
        float f[6];
        dword u[6];

        struct
        {
            VEC3_UNION pos;  // +0x140 .. +0x14B
            VEC3_UNION vel;  // +0x14C .. +0x157
        };
    } m_values;  // +0x140 .. +0x157
};

class FALL : public FALL_BASE
{
public:
    virtual dword Init(void *api);
    virtual dword Realize(dword delta);
    virtual dword ProcessMessage(MESSAGE *message);

    dword m_state;                 // +0x158
    float m_mass;                  // +0x15C payload buoyancy divisor
    VEC3_UNION m_velocity;         // +0x160
    VEC3_UNION m_angularVelocity;  // +0x16C
    VEC3_UNION unk_vec3;           // +0x178
    VAPI *m_api;                   // +0x184
    FALL_SERVICE *m_service;       // +0x188
};

#endif
