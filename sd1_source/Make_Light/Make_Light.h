#ifndef _MAKE_LIGHT_H_
#define _MAKE_LIGHT_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

// Make_Light.dll: a light spawner that walks the frames of a map target and
// creates "fakel" and "fly" effects (and optionally a renderer light node)
// for every frame named "lm". Two classes as in FAKEL: the default base
// (object prefix 0x158) and the instance the factory returns (0x380).
// the frame name/type bytes at +0x24.
struct MAKE_LIGHT_FRAME
{
    char pad_000[0x14];  // +0x00 .. +0x13
    CVECTOR pos;         // +0x14 .. +0x1F
    byte flags;          // +0x20
    char pad_021[3];     // +0x21 .. +0x23
    char name[0x30];  // +0x24 .. +0x53
};

// The light node SERVICE::GetLight resolves a AddLight handle to.
struct MAKE_LIGHT_NODE
{
    char pad_000[0x0C];  // +0x00 .. +0x0B
    CVECTOR pos;         // +0x0C .. +0x17
    char pad_018[0x0C];  // +0x18 .. +0x23
    CVECTOR colour;      // +0x24 .. +0x2F
    float m_scale;       // +0x30
    float m_exponent;    // +0x34
};

// One of the 64 slots: the spawned effect handle at +0 and, when the frame
// has the 'l' type, the renderer light handle at +4.
struct MAKE_LIGHT_ENTRY
{
    long effect;  // +0x00
    long light;   // +0x04
};

// Zero-initialized event payload the destructor passes to the 0x0C event.
extern dword g_eventData;

class MAKE_LIGHT_BASE : public Entity
{
public:
    MAKE_LIGHT_BASE();
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual long Realize(dword, long);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5);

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
    CVECTOR m_pos;        // +0x140 .. +0x14B
    CVECTOR m_dir;        // +0x14C .. +0x157
};

class MAKE_LIGHT : public MAKE_LIGHT_BASE
{
public:
    virtual ~MAKE_LIGHT()
    {
        for (int i = 0; i < 64; ++i)
        {
            if (m_entries[i].light >= 0)
                m_renderService->RemoveLight(m_entries[i].light);
            if (m_entries[i].effect >= 0)
                VAPI_SEND_MESSAGE_OF(m_api)(m_api, 0x0C, 0, m_entries[i].effect, (char *)&g_eventData);
        }
    }

    virtual dword Init(void *api);
    virtual dword ProcessMessage(LPBYTE pData);

    char pad_158[0x08];              // +0x158 .. +0x15F
    long m_active;                   // +0x160 active flag (set by the 0x0E message)
    long m_entryIndex;               // +0x164 next free slot / spawned count
    char pad_168[0x0C];              // +0x168 .. +0x173
    MAKE_LIGHT_ENTRY m_entries[64];  // +0x174 .. +0x373
    VAPI *m_api;                     // +0x374
    SERVICE *m_renderService;        // +0x378 context 2
    SOUND_API *m_secondaryService;   // +0x37C context 3
};

#endif
