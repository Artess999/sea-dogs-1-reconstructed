#ifndef _MODEL_H_
#define _MODEL_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// MODEL.dll: a renderable model instance. The module owns two classes: the
// default base (the same 9 Entity slots plus two value setters) and the
// instance the factory returns, which overrides Init, ProcessMessage and
// CreateState. Object size is 0x160.
struct MODEL_VEC3
{
    union
    {
        struct { float x; float y; float z; };
        float f[3];
        dword bits[3];
    };
};

// The payload the model messages carry: the reserved dword at +0x10, then
// three floats at +0x14, one gap dword, three more at +0x24. Type 0x1A hands
// the caller &values[1], type 0x1B copies values[0..2] and values[4..6].
struct MODEL_PAYLOAD
{
    dword reserved;      // +0x00 (= message +0x10)
    MODEL_VEC3 pos;      // +0x04 (= message +0x14)
    dword gap;           // +0x10
    MODEL_VEC3 dir;      // +0x14 (= message +0x24)
};

class MODEL_BASE : public Entity
{
public:
    MODEL_BASE();
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword SetValue(dword index, float value);
    virtual dword Set6(dword a, dword b, dword c, dword d, dword e, dword f);

    dword m_id;           // +0x004
    dword m_8;            // +0x008
    dword m_flags;        // +0x00C
    long  m_handle;       // +0x010
    dword m_14;           // +0x014
    dword m_18;           // +0x018
    char  pad0[0x18];     // +0x01C .. +0x033
    long  m_34;           // +0x034
    char  pad1[0x4C];     // +0x038 .. +0x083
    char  m_84[0x40];     // +0x084 .. +0x0C3
    char  pad2[0x40];     // +0x0C4 .. +0x103
    dword m_104[3];       // +0x104 .. +0x10F
    float m_110[3];       // +0x110 .. +0x11B
    float m_11C[3];       // +0x11C .. +0x127
    float m_128[3];       // +0x128 .. +0x133
    float m_134;          // +0x134
    dword m_138;          // +0x138
    dword m_13C;          // +0x13C
    MODEL_VEC3 m_pos;       // +0x140 .. +0x14B
    MODEL_VEC3 m_dir;       // +0x14C .. +0x157
    void * m_158;         // +0x158
    void * m_15C;         // +0x15C
};

class MODEL : public MODEL_BASE
{
public:
    virtual dword Init(void * api);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword CreateState(dword state, dword mode);
};

#endif
