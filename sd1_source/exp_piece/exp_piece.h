#ifndef _EXP_PIECE_H_
#define _EXP_PIECE_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Type 0x0E payload (message +0x10): id, six floats, scale and spread.
struct EXP_PIECE_MESSAGE_0E
{
    dword m_34;             // +0x00 (= message +0x10)
    float value[6];         // +0x04 .. +0x1B
    float scale;            // +0x1C (= message +0x2C)
    float spread;           // +0x20 (= message +0x30)
};

// The vapi event entries (0xB4/0xB8/0xBC) take the interface pointer as their
// first stack argument and a printf-style format.

struct EXP_NODE
{
    char  pad00[0x20];   // +0x00 .. +0x1F
    dword m_20;          // +0x20
    char  pad24[0x11C];  // +0x24 .. +0x13F
    float m_140;         // +0x140
    float m_144;         // +0x144
    float m_148;         // +0x148
    float m_14C;         // +0x14C
    float m_150;         // +0x150
    float m_154;         // +0x154
};

class EXP_PIECE_BASE : public Entity
{
public:
    EXP_PIECE_BASE();

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword SetValue(dword index, float value);
    virtual dword Set6(float v0, float v1, float v2, float v3, float v4,
                       float v5);

    dword m_id;             // +0x004
    dword m_8;              // +0x008
    dword m_flags;          // +0x00C
    long  m_handle;         // +0x010
    dword m_14;             // +0x014
    dword m_18;             // +0x018
    char  pad0[0x18];       // +0x01C .. +0x033
    dword m_34;             // +0x034
    char  pad1[0x4C];       // +0x038 .. +0x083
    dword m_quad[16];       // +0x084 .. +0x0C3
    char  pad2[0x40];       // +0x0C4 .. +0x103
    dword m_104[3];         // +0x104 .. +0x10F
    char  pad3[0x30];       // +0x110 .. +0x13F
    float m_value[6];       // +0x140 .. +0x157
};

class EXP_PIECE : public EXP_PIECE_BASE
{
public:
    virtual dword Init(void * api);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword Realize(dword delta);

    VAPI    *m_api;         // +0x158
    SERVICE *m_service;     // +0x15C
    float    m_vx;          // +0x160
    float    m_vy;          // +0x164
    float    m_vz;          // +0x168
    char     pad0[0x28];    // +0x16C .. +0x193
    long     m_fire;        // +0x194
    long     m_timer;       // +0x198
};

#endif
