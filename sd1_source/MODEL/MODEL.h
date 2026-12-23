#ifndef _MODEL_H_
#define _MODEL_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// MODEL.dll: a renderable model instance. The module owns two classes: the
// default base (the same 9 Entity slots plus two value setters) and the
// instance the factory returns, which overrides Init, ProcessMessage and
// CreateState. Object size is 0x160.
// reserved word at +0x10, three floats at +0x14, one gap word and three more
// floats at +0x24. Type 0x1A hands the caller the second float (pos.y); type
// 0x1B copies the two three-float blocks.
union MODEL_MESSAGE_CURSOR
{
    dword *words;
    float *floats;
};

class MODEL_BASE : public Entity
{
public:
    MODEL_BASE();
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual long Realize(dword, long);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(float posX, float posY, float posZ, float dirX, float dirY, float dirZ);

    dword m_id;          // +0x004
    dword unk_08;        // +0x008
    dword m_flags;       // +0x00C
    long m_handle;       // +0x010
    dword unk_14;        // +0x014
    dword unk_18;        // +0x018
    char pad_01C[0x18];  // +0x01C .. +0x033
    long m_targetId;     // +0x034
    char pad_038[0x4C];  // +0x038 .. +0x083
    char unk_84[0x40];   // +0x084 .. +0x0C3
    char pad_0C4[0x40];  // +0x0C4 .. +0x103
    dword unk_104[3];    // +0x104 .. +0x10F
    float m_boundsA[3];  // +0x110 .. +0x11B
    float m_boundsB[3];  // +0x11C .. +0x127
    float unk_128[3];    // +0x128 .. +0x133
    float m_radius;      // +0x134
    dword unk_138;       // +0x138
    dword unk_13C;       // +0x13C
    CVECTOR m_pos;       // +0x140 .. +0x14B
    CVECTOR m_dir;       // +0x14C .. +0x157
    void *m_api;         // +0x158
    SERVICE *m_service;  // +0x15C
};

class MODEL : public MODEL_BASE
{
public:
    virtual dword Init(void *api);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword CreateState(dword state, dword mode);
};

#endif
