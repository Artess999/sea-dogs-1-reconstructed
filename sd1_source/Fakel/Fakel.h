#ifndef _FAKEL_H_
#define _FAKEL_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

class FAKEL : public GAME_ENTITY
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(LPBYTE pData);

    char unk_158;
    long m_texture;
    long m_active;
    long m_frame;
    long m_clock;
    float m_verticalOffset;
    VAPI *m_api;
    SERVICE *m_service;
};

#endif
