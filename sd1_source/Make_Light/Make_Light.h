#ifndef _MAKE_LIGHT_H_
#define _MAKE_LIGHT_H_

#include "d_types.h"
#include "g04_track.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

#define MAKE_LIGHT_ENTRY_CAPACITY 64

struct MAKE_LIGHT_ENTRY
{
    long effect;
    long light;
};

extern dword g_eventData;

class MAKE_LIGHT : public GAME_ENTITY
{
public:
    MAKE_LIGHT();
    virtual ~MAKE_LIGHT()
    {
        for (int i = 0; i < (int)(MAKE_LIGHT_ENTRY_CAPACITY); ++i)
        {
            if (m_entries[i].light >= 0 && m_renderService)
            {
                m_renderService->RemoveLight(m_entries[i].light);
            }
            if (m_entries[i].effect >= 0 && m_api)
            {
                VAPI_SEND_MESSAGE_OF(
                    m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_entries[i].effect, (char *)&g_eventData);
            }
        }
    }

    virtual BOOL Init(void *api);
    virtual long ProcessMessage(LPBYTE pData);

    char pad_158[0x08];
    long m_active;
    long m_entryIndex;
    char pad_168[0x0C];
    MAKE_LIGHT_ENTRY m_entries[MAKE_LIGHT_ENTRY_CAPACITY];
    VAPI *m_api;
    SERVICE *m_renderService;
    SOUND_API *m_secondaryService;
};

#endif
