#ifndef _FIRE2_H_
#define _FIRE2_H_

#include "d_types.h"
#include "vec3.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Typed cursor over the type 0x0E payload starting at message->reserved:
// three floats (x, y, z).
union FIRE2_MESSAGE_CURSOR
{
    dword *words;
    float *floats;
};

// Fire2.dll: the candle flame. Object 0x184 - the same 0x158 base prefix FIRE
// uses (position at +0x140, direction at +0x14C), then the two flame textures,
// the frame counters and the api/service pair at +0x17C/+0x180. The factory
// takes no argument here too: the export is ?CreateEntity@@YAPAVEntity@@XZ.
// The frame record: the message pass looks for "up" at +0x24.
struct FIRE2_FRAME
{
    char pad_00[0x18];  // +0x00 .. +0x17
    float height;       // +0x18
    char pad_1C[0x08];  // +0x1C .. +0x23
    char name[4];       // +0x24
};

class FIRE2_BASE : public Entity
{
public:
    FIRE2_BASE();
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(dword value0, dword value1, dword value2, dword value3, dword value4, dword value5);

    dword m_id;           // +0x004
    dword unk_08;         // +0x008
    dword m_flags;        // +0x00C
    long m_handle;        // +0x010
    dword unk_14;         // +0x014
    dword unk_18;         // +0x018
    char pad_01C[0x04];   // +0x01C .. +0x01F
    dword unk_20;         // +0x020
    char pad_024[0x10];   // +0x024 .. +0x033
    long unk_34;          // +0x034
    char pad_038[0x4C];   // +0x038 .. +0x083
    char m_matrix[0x30];  // +0x084 .. +0x0B3
    float m_origin[3];    // +0x0B4 .. +0x0BF
    char unk_C0[4];       // +0x0C0 .. +0x0C3
    char pad_0C4[0x40];   // +0x0C4 .. +0x103
    dword unk_104[3];     // +0x104 .. +0x10F
    float m_boundsA[3];   // +0x110 .. +0x11B
    float m_boundsB[3];   // +0x11C .. +0x127
    float unk_128[3];     // +0x128 .. +0x133
    float m_radius;       // +0x134
    dword unk_138;        // +0x138
    dword unk_13C;        // +0x13C
    VEC3_UNION m_pos;     // +0x140 .. +0x14B
    VEC3_UNION m_dir;     // +0x14C .. +0x157
};

class FIRE2 : public FIRE2_BASE
{
public:
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);

    byte m_textureSelector;  // +0x158 (texture selector)
    char pad_159[3];         // +0x159 .. +0x15B
    long m_texture[2];       // +0x15C fire3.tf, +0x160 fire4.tf
    dword unk_164;           // +0x164
    long m_ready;            // +0x168 (set by the message pass, gates both passes)
    long m_frame;            // +0x16C (frame, 0..15, the draw's last argument)
    long m_generation;       // +0x170 (generation, 0..15)
    long m_clock;            // +0x174 (millisecond accumulator)
    float m_height;          // +0x178 (height above m_pos, 0.07f until "up" is read)
    VAPI *m_api;             // +0x17C
    SERVICE *m_service;      // +0x180
};

#endif
