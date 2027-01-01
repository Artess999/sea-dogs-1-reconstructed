#ifndef _EXP_PIECE_H_
#define _EXP_PIECE_H_

#include "d_types.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

#define EXP_PIECE_TEXTURE_COUNT 5
#define EXP_PIECE_TEXTURE_NAME_CAPACITY 256
class EXP_PIECE : public GAME_ENTITY
{
public:
    virtual BOOL Init(void *api);
    virtual long ProcessMessage(LPBYTE pData);
    virtual long Execute(dword delta);

    VAPI *m_api;
    SERVICE *m_service;
    float m_vx;
    float m_vy;
    float m_vz;
    char pad_16C[0x28];
    long m_fireHandle;
    long m_lifetimeMs;
};

#endif
