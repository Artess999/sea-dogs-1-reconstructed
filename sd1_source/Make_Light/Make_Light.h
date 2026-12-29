#ifndef _MAKE_LIGHT_H_
#define _MAKE_LIGHT_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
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
    int m_count;         // +0x00
    int m_unk_04;        // +0x04
    int m_frameBase;     // +0x08
    int m_keyOffset;     // +0x0C
    float m_radius;      // +0x10
    CVECTOR pos;         // +0x14 .. +0x1F
    byte flags;          // +0x20
    char pad_021[3];     // +0x21 .. +0x23
    char name[0x30];  // +0x24 .. +0x53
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

class MAKE_LIGHT : public GAME_ENTITY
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

    virtual BOOL Init(void *api);
    virtual long ProcessMessage(LPBYTE pData);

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
