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

struct SHADOW_PALETTE
{
    dword unk_00;
    unsigned char *m_table;
};

class SHADOW : public Entity, public ENTITY_BASE_FIELDS
{
public:
    SHADOW()
    {
        m_target = -1;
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
