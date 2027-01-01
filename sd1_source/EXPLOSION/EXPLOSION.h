#ifndef _EXPLOSION_H_
#define _EXPLOSION_H_

#include <math.h>
#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

#define EXPLOSION_PARTICLE_COUNT 20

#define EXPLOSION_SERVICE_ID_CAPACITY 4

inline float EXPLOSION_LENGTH(const CVECTOR &vector)
{
    float z = vector.z;
    float y = vector.y;
    float x = vector.x;
    return (float)sqrt(x * x + y * y + z * z);
}

struct EXPLOSION_PARTICLE
{
    dword limit;
    dword counter;
    float ratio;
    CVECTOR pos;
    CVECTOR vel;
};

struct EXPLOSION_MSG_BODY
{
    CVECTOR pos;
    dword unk_0C;
    CVECTOR dir;
};

struct EXPLOSION_MSG
{
    MESSAGE_HEAD head;
    dword reserved;
    EXPLOSION_MSG_BODY body;
};

class EXPLOSION : public Entity
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(LPBYTE pData);

    dword m_id;
    char m_serviceId[EXPLOSION_SERVICE_ID_CAPACITY];
    dword m_flags;
    long m_handle;
    char pad1[0x70];
    CVECTOR m_origin;
    float unk_90;
    float unk_94;
    float unk_98;
    char pad2[0x04];
    long m_budget;
    char pad3[0x04];
    EXPLOSION_PARTICLE m_particle[EXPLOSION_PARTICLE_COUNT];
    VAPI *m_api;
    SERVICE *m_service;
    SOUND_API *m_soundService;
};

#endif
