#ifndef _SHADOW_H_
#define _SHADOW_H_

#include "d_types.h"
#include "entity.h"
#include "entity_base.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

struct SHADOW_FACE
{
    float x, y, z;
    float u;
    dword color;
    dword backColor;
    float texU;
    float texV;
};

class SHADOW : public Entity, public ENTITY_BASE_FIELDS
{
public:
    SHADOW()
    {
        m_target = -1;
        m_api = 0;
        m_service = 0;
        m_node = 0;
        m_offset = 0.0f;
        m_palette = 0;
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long viewContext);
    virtual long ProcessMessage(LPBYTE pData);

    dword m_target;
    VAPI *m_api;
    SERVICE *m_service;
    GAME_ENTITY *m_node;
    float m_offset;
    unsigned char *m_palette;
};

#endif
