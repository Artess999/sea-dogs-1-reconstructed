#ifndef _EXP_PIECE_H_
#define _EXP_PIECE_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Typed cursor over the 0x0E payload starting at message->reserved.
union EXP_PIECE_MESSAGE_CURSOR
{
    dword *words;
    float *floats;
};

// The vapi event entries (0xB4/0xB8/0xBC) take the interface pointer as their
// first stack argument and a printf-style format.

// Engine "fire" entity returned by v40(sourceEffectId); only the owner id and
// the position/rotation block are touched.
struct EXP_NODE
{
    char pad_000[0x20];   // +0x00 .. +0x1F
    dword m_ownerId;      // +0x20 entity id the fire effect belongs to
    char pad_024[0x11C];  // +0x24 .. +0x13F
    float x;              // +0x140
    float y;              // +0x144
    float z;              // +0x148
    float rotX;           // +0x14C
    float rotY;           // +0x150
    float rotZ;           // +0x154
};

class EXP_PIECE_BASE : public Entity
{
public:
    EXP_PIECE_BASE();

    virtual dword Init(void *api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword, dword);
    virtual dword ProcessMessage(MESSAGE *message);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5);

    dword m_id;           // +0x004 entity id
    dword unk_08;         // +0x008 unused
    dword m_flags;        // +0x00C object flags
    long m_handle;        // +0x010 model handle
    dword unk_14;         // +0x014 unused
    dword unk_18;         // +0x018 set to 1 by the constructor
    char pad_01C[0x18];   // +0x01C .. +0x033
    dword m_traceFilter;  // +0x034 payload word 0, trace filter list head
    char pad_038[0x4C];   // +0x038 .. +0x083
    dword m_matrix[16];   // +0x084 .. +0x0C3
    char pad_0C4[0x40];   // +0x0C4 .. +0x103
    dword unk_104[3];     // +0x104 .. +0x10F zeroed by the constructor
    char pad_110[0x30];   // +0x110 .. +0x13F
    float m_value[6];     // +0x140 .. +0x157 position and angles
};

class EXP_PIECE : public EXP_PIECE_BASE
{
public:
    virtual dword Init(void *api);
    virtual dword ProcessMessage(MESSAGE *message);
    virtual dword Realize(dword delta);

    VAPI *m_api;         // +0x158
    SERVICE *m_service;  // +0x15C
    float m_vx;          // +0x160
    float m_vy;          // +0x164
    float m_vz;          // +0x168
    char pad_16C[0x28];  // +0x16C .. +0x193
    long m_fireHandle;   // +0x194 fire effect handle
    long m_lifetimeMs;   // +0x198 remaining life in milliseconds
};

#endif
