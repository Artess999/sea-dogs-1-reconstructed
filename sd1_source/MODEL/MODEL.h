#ifndef _MODEL_H_
#define _MODEL_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

class MODEL : public GAME_ENTITY
{
public:
    virtual BOOL Init(void *api);
    virtual long ProcessMessage(LPBYTE pData);
    virtual dword CreateState(dword state, dword mode);

    VAPI *m_api;
    SERVICE *m_service;
};

#endif
