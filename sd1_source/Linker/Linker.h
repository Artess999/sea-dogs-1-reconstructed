#ifndef _LINKER_H_
#define _LINKER_H_

#include "d_types.h"
#include "vec3.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// LINKER.dll: a pivot that keeps one node attached to another node's matrix.
// Two classes, as in MODEL: the default base (the 9 Entity slots plus the two
// value setters, object prefix 0x158) and the instance the factory returns
// (overrides Init, Realize and ProcessMessage, object 0x178).
// 0x10) and the translation at +0x84.
struct LINKER_MATRIX
{
    char pad_054[0x54];
    float m00, m01, m02;  // +0x54
    char pad_064[4];
    float m10, m11, m12;  // +0x64
    char pad_074[4];
    float m20, m21, m22;  // +0x74
    char pad_084[4];
    float x, y, z;  // +0x84
};

// The engine node vapi slot 0xA0 resolves: its texture/frame id at +0x10.
struct LINKER_NODE
{
    char pad_000[0x10];  // +0x00 .. +0x0F
    dword m_texture;     // +0x10 texture/frame handle
};

// Typed cursor over the 0x0E payload starting at message->reserved: two dwords
// followed by the three-float local offset.
union LINKER_MESSAGE_CURSOR
{
    dword *words;
    float *floats;
};

class LINKER_BASE : public Entity
{
public:
    LINKER_BASE();
    virtual dword Init(void *api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword, dword);
    virtual dword ProcessMessage(MESSAGE *message);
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
    char m_matrix[0x40];  // +0x084 .. +0x0C3 matrix storage (as in MODEL)
    char pad_0C4[0x40];   // +0x0C4 .. +0x103
    dword unk_104[3];     // +0x104 .. +0x10F
    float unk_110[3];     // +0x110 .. +0x11B
    float unk_11C[3];     // +0x11C .. +0x127
    float unk_128[3];     // +0x128 .. +0x133
    float unk_134;        // +0x134
    dword unk_138;        // +0x138
    dword unk_13C;        // +0x13C
    VEC3_UNION m_pos;     // +0x140 .. +0x14B
    VEC3_UNION m_dir;     // +0x14C .. +0x157
};

class LINKER : public LINKER_BASE
{
public:
    virtual dword Init(void *api);
    virtual dword Realize(dword delta);
    virtual dword ProcessMessage(MESSAGE *message);

    void Update();

    dword m_nodeId;       // +0x158 node id from the message
    long m_texture;       // +0x15C texture/frame handle from the node
    dword m_frameIndex;   // +0x160 frame index from the message
    VEC3_UNION m_offset;  // +0x164 .. +0x16F local offset
    void *m_api;          // +0x170 api pointer
    SERVICE *m_service;   // +0x174
};

#endif
