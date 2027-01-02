#ifndef _FORT_H_
#define _FORT_H_

#include "d_types.h"
#include "g04_track.h"
#include "entity.h"
#include "game_entity.h"
#include "player_types.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"
#include "log.h"

#define FORT_TARGET_HIT_CAPACITY 128

#define FORT_RECORD_CAPACITY 16

struct CVECTOR;
struct FORT_RAW_VEC3;
struct FORT_POINT;

struct FORT_HIT
{
    int group;
    int point;
};

struct FORT_RECORD
{
    int id;
    dword key;
    int count;
    FORT_HIT hits[FORT_TARGET_HIT_CAPACITY];
};

struct FORT_POINT
{
    float x;
    float y;
    float z;
    byte unk_0C[0x08];
    dword unk_14;
    dword unk_18;
    byte unk_1C[0x0C];
};

class FORT : public GAME_ENTITY
{
public:
    FORT();

    virtual ~FORT()
    {
        if (!m_api)
        {
            return;
        }
        if (m_damageHandle != -1)
            m_api->DeleteEntity((dword)m_damageHandle);
        if (m_smokeHandle != -1)
            m_api->DeleteEntity((dword)m_smokeHandle);
    }

    virtual BOOL Init(void *_API);
    virtual long Execute(dword Time);
    virtual long Realize(dword delta, long viewIndex);
    virtual long ProcessMessage(LPBYTE pData);

    void FindTarget(float x, float y, float z, float dirYawSin, float dirYawCosine);
    dword SendFortEvent(CVECTOR hitPosition, FORT_RAW_VEC3 direction);
    char UpdateTarget(dword packedTarget, int index);
    void CollectTargets(int index, float x, float y, float z);
    void ReleaseTargets(int index);

    VAPI *m_api;
    SERVICE *m_meshService;
    SOUND_API *m_soundService;
    long m_damageHandle;
    long m_smokeHandle;
    FORT_RECORD m_records[FORT_RECORD_CAPACITY];
};

#endif
