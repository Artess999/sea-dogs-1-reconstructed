#ifndef _L_FLARE_H_
#define _L_FLARE_H_

#include "d_types.h"
#include "camera.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

#define LFLARE_TEXTURE_COUNT 4
#define LFLARE_TEXTURE_NAME_CAPACITY 256
#define LFLARE_RECORD_COUNT 17
#define LFLARE_FADE_RATE 3.0f

struct LFLARE_RECORD
{
    long texture;
    float pos;
    float size;
    float red;
    float green;
    float blue;
    float pad;
};

class L_FLARE : public GAME_ENTITY
{
public:
    L_FLARE()
    {
        m_sunValid = 0;
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(LPBYTE pData);
    void DrawQuad(long x, long y, long size, dword color, dword texture);

    long m_tex[LFLARE_TEXTURE_COUNT];
    CVECTOR m_sun;
    dword m_sunValid;
    float m_baseAlpha;
    float m_fade;
    float m_deltaSeconds;
    CVECTOR m_lastCenter;
    float m_alpha;
    CVECTOR m_screenCenter;
    CVECTOR m_sunOffset;
    float unk_1AC;
    dword m_visible;
    ENGINE_CAMERA_RECORD *m_view;
    LFLARE_RECORD m_records[LFLARE_RECORD_COUNT];
    VAPI *m_api;
    SERVICE *m_renderer;
};

#endif
