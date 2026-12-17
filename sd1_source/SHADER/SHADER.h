#ifndef _SHADER_H_
#define _SHADER_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// One vertex of the full-screen overlay the module draws: the WS_FACE shape,
// four texture coordinates then the colour pair and two spare floats.
struct SHADER_FACE
{
    float x;        // +0x00
    float y;        // +0x04
    float u;        // +0x08
    float v;        // +0x0C
    dword color;    // +0x10
    dword back;     // +0x14
    float a;        // +0x18
    float b;        // +0x1C
};

// Typed cursor over the message payload starting at message->reserved.
union SHADER_MESSAGE_CURSOR
{
    dword *words;
    MESSAGE_PAYLOAD *payload;
};

// SHADER_BASE: the value holder and the second half of the fade protocol. The
// class declares no destructor, so the shared Entity ??_G serves both tables
// and the derived class's destructor goes straight to the Entity vptr.
class SHADER_BASE : public Entity
{
public:
    SHADER_BASE();

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword SetValue(dword index, float value);   // slot 9
    virtual dword Set6(float v0, float v1, float v2, float v3, float v4,
                       float v5);                       // slot 10

    dword m_04;             // +0x004, this entity's id (the "shader" tag skips it)
    dword m_08;             // +0x008
    dword m_0C;             // +0x00C
    dword m_10;             // +0x010
    dword m_14;             // +0x014
    dword m_18;             // +0x018
    char  m_pad0[0x68];     // +0x01C .. +0x083
    dword m_quad[16];       // +0x084 .. +0x0C3
    char  m_pad1[0x40];     // +0x0C4 .. +0x103
    dword m_104[3];         // +0x104 .. +0x10F
    char  m_pad2[0x30];     // +0x110 .. +0x13F
    float m_value[6];       // +0x140 .. +0x157, the six SetValue slots
};

// SHADER.dll: the screen overlay/veil. Init takes the engine interface, grabs
// the renderer (context 2) and the material (context 3), builds the full-screen
// quad from the screen size, loads the white fill texture and copies the
// interface descriptor. ProcessMessage type 0x0D starts a fade (target, flag,
// frame count) and 0x4046 seeks it; f4 advances it, writes the grey level into
// the five faces and draws the quad twice; when the fade is exhausted it sends
// event 12 back to the engine. Object size 0x198.
class SHADER : public SHADER_BASE
{
public:
    virtual ~SHADER() { m_material->v09(1.0f); }
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);

    dword m_target;         // +0x158
    dword m_flag;           // +0x15C
    long  m_end;            // +0x160
    long  m_current;        // +0x164
    float m_ratio;          // +0x168
    float m_base;           // +0x16C
    float m_scale;          // +0x170
    float m_alpha;          // +0x174
    float m_base2;          // +0x178
    float m_scale2;         // +0x17C
    char  m_pad3[0x0C];     // +0x180 .. +0x18B
    VAPI  *m_api;           // +0x18C
    SERVICE *m_render;      // +0x190, context 2
    SERVICE *m_material;    // +0x194, context 3
};

#endif
