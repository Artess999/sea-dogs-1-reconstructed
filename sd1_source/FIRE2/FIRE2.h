#ifndef _FIRE2_H_
#define _FIRE2_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

struct FIRE2_FRAME
{
    int m_count;
    int m_unk_04;
    int m_frameBase;
    int m_keyOffset;
    float m_radius;
    float m_centerX;
    float height;
    float m_centerZ;
    dword m_flags;
    char name[4];
};

class FIRE2 : public GAME_ENTITY
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(LPBYTE pData);

    byte m_textureSelector;
    char pad_159[3];
    long m_texture[2];
    dword unk_164;
    long m_ready;
    long m_frame;
    long m_generation;
    long m_clock;
    float m_height;
    VAPI *m_api;
    SERVICE *m_service;
};

#endif
