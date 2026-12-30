#ifndef _LINKER_H_
#define _LINKER_H_

#include "d_types.h"
#include "g04_track.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

class LINKER : public GAME_ENTITY
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long ProcessMessage(LPBYTE pData);

    void Update();

    long m_nodeId;
    long m_texture;
    long m_frameIndex;
    CVECTOR m_offset;
    VAPI *m_api;
    SERVICE *m_service;
};

#endif
