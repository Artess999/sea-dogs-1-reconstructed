#ifndef _SHADOW_H_
#define _SHADOW_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// SHADOW.dll: the ground shadow under the player. One class, 0x9C bytes,
// deriving straight from Entity (there is no base-with-setters layer here).
// The texture index is cached in a module global, the coordinator node in
// +0x90 and the current target id in +0x84 (init -1 in the constructor).

// One quad corner (0x20 bytes): position, the u the shadow uses fixed at 0.5,
// the shade colour and 0xFF000000, then the two texture coordinates.
struct SHADOW_FACE
{
    float x, y, z;    // +0x00 .. +0x0B
    float u;          // +0x0C
    dword color;      // +0x10
    dword backColor;  // +0x14
    float texU;       // +0x18
    float texV;       // +0x1C
};

// The descriptor SERVICE::GetLayerData returns: the 0..255 shade ramp is at +0x04.
struct SHADOW_PALETTE
{
    dword unk_00;
    unsigned char *m_table;
};

// The node the target id resolves to: only the two position fields the shadow
// reads off the matrix are typed.
struct SHADOW_NODE
{
    char pad_000[0x140];
    float x, y, z;  // +0x140 .. +0x14B
};

// The view VAPI slot 0x75 returns: the camera translation at +0x18.
struct SHADOW_VIEW
{
    char pad_000[0x18];
    float x, y, z;  // +0x18 .. +0x23
};

class SHADOW : public Entity
{
public:
    SHADOW()
    {
        m_target = -1;
    }

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword viewContext);
    virtual dword ProcessMessage(LPBYTE pData);

    dword unk_04;              // +0x004
    dword unk_08;              // +0x008
    dword m_flags;             // +0x00C
    char pad_010[0x74];        // +0x010 .. +0x083
    dword m_target;            // +0x084 target id, -1 when unset
    VAPI *m_api;               // +0x088
    SERVICE *m_service;        // +0x08C
    SHADOW_NODE *m_node;       // +0x090 the coordinator node
    float m_offset;            // +0x094 vertical offset, 0.001 .. 0.007
    unsigned char *m_palette;  // +0x098 the shade ramp
};

#endif
