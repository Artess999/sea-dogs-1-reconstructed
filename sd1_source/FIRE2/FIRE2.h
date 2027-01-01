#ifndef _FIRE2_H_
#define _FIRE2_H_

#include "d_types.h"
#include "g04_track.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

#define FIRE2_TEXTURE_COUNT 2
class FIRE2 : public GAME_ENTITY
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(LPBYTE pData);

    byte m_textureSelector;
    char pad_159[3];
    long m_texture[FIRE2_TEXTURE_COUNT];
    dword unk_164;
    long m_ready;
    long m_frame;
    long m_generation;
    long m_time;
    float m_height;
    VAPI *m_api;
    SERVICE *m_service;
};

#endif
