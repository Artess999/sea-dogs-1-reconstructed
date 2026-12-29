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

struct MAKE_LIGHT_FRAME
{
    int m_count;
    int m_unk_04;
    int m_frameBase;
    int m_keyOffset;
    float m_radius;
    CVECTOR pos;
    byte flags;
    char pad_021[3];
    char name[0x30];
};

struct MAKE_LIGHT_ENTRY
{
    long effect;
    long light;
};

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
                VAPI_SEND_MESSAGE_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_entries[i].effect,
                                            (char *)&g_eventData);
        }
    }

    virtual BOOL Init(void *api);
    virtual long ProcessMessage(LPBYTE pData);

    char pad_158[0x08];
    long m_active;
    long m_entryIndex;
    char pad_168[0x0C];
    MAKE_LIGHT_ENTRY m_entries[64];
    VAPI *m_api;
    SERVICE *m_renderService;
    SOUND_API *m_secondaryService;
};

#endif
