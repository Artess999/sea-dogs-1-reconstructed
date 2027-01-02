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
        for (int textureIndex = 0; textureIndex < LFLARE_TEXTURE_COUNT; ++textureIndex)
        {
            m_tex[textureIndex] = INVALID_TEXTURE;
        }
        m_sun.x = 0.0f;
        m_sun.y = 0.0f;
        m_sun.z = 0.0f;
        m_sunValid = 0;
        m_baseAlpha = 0.5f;
        m_fade = 0.0f;
        m_deltaSeconds = 0.0f;
        m_lastCenter.x = 0.0f;
        m_lastCenter.y = 0.0f;
        m_lastCenter.z = 0.0f;
        m_alpha = 0.0f;
        m_screenCenter.x = 0.0f;
        m_screenCenter.y = 0.0f;
        m_screenCenter.z = 0.0f;
        m_sunOffset.x = 0.0f;
        m_sunOffset.y = 0.0f;
        m_sunOffset.z = 0.0f;
        unk_1AC = 0.0f;
        m_visible = 0;
        m_view = 0;
        m_api = 0;
        m_renderer = 0;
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
