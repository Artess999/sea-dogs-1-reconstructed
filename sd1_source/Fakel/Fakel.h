#ifndef _FAKEL_H_
#define _FAKEL_H_

#include "d_types.h"
#include "vec3.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Typed cursor over the type 0x0E payload starting at message->reserved:
// three floats (x, y, z).
union FAKEL_MESSAGE_CURSOR
{
    dword *words;
    float *floats;
};

// FAKEL.dll: a flame billboard. Like FIRE, two classes: the default base (the
// nine Entity slots plus the two value setters, object prefix 0x158) and the
// instance the factory returns (overrides Init, Realize, f4 and ProcessMessage,
// object 0x178). The flame is a single textured quad at the base position, the
// frame index stepping through a 4x4 texture grid.
class FAKEL_BASE : public Entity
{
public:
    FAKEL_BASE();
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
    char pad_01C[0x18];   // +0x01C .. +0x033
    long unk_34;          // +0x034
    char pad_038[0x4C];   // +0x038 .. +0x083
    char m_matrix[0x40];  // +0x084 .. +0x0C3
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

class FAKEL : public FAKEL_BASE
{
public:
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);

    char unk_158;            // +0x158 (byte)
    long m_texture;          // +0x15C texture index, -1 when the load failed
    long m_active;           // +0x160 active flag, set by the 0x0E message
    long m_frame;            // +0x164 texture frame 0..15
    long m_clock;            // +0x168 frame clock, 0..0x64
    float m_verticalOffset;  // +0x16C vertical offset, 0.07
    void *m_api;             // +0x170 the api
    SERVICE *m_service;      // +0x174 the drawing service
};

#endif
