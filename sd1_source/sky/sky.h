#ifndef _SKY_H_
#define _SKY_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

struct SKY_FACE
{
    float x;
    float y;
    float z;
    float u;
    dword color;
    dword shade;
    float tw;
    float th;
};

class SKY : public Entity
{
public:
    SKY();
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(LPBYTE pData);

    dword m_id;
    dword m_serviceId;
    dword m_flags;
    long m_texture;
    char pad_014[0x70];
    float m_phase;
    float unk_88;
    float unk_8C;
    VAPI *m_api;
    SERVICE *m_service;
    float unk_98;
    float m_texelScale;
    float m_phaseSpeed;
    float m_exponent;
    long m_rangeHigh;
    long m_colorPacked;
    long m_rangeLow;
    dword m_color;
    long m_randomTimer;
    long m_randomEnabled;
    CVECTOR m_light;
    long m_redScale;
    long m_greenScale;
    long m_blueScale;
};

#endif
