#ifndef _RAIN_H_
#define _RAIN_H_

#include "d_types.h"
#include "camera.h"
#include "engine_views.h"
#include "sea_entity.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

enum
{
    RAIN_MAX_DROPS = 700,
    RAIN_MAX_SPLASHES = 1000,
    RAIN_VERTICES_PER_DROP = 8,
    RAIN_TRIANGLES_PER_DROP = 4
};

struct RAIN_SPLASH
{
    CVECTOR pos;
    dword timer;
};

struct RAIN_VERTEX
{
    CVECTOR pos;
    float pad0;
    float pad1;
    float pad2;
    float u;
    float v;
    dword color;
    dword color2;
};

struct RAIN_TRI
{
    dword vertex0;
    dword vertex1;
    dword vertex2;
    long texture;
};

struct RAIN_MESH
{
    dword m_flags;
    RAIN_VERTEX *m_vertices;
    RAIN_TRI *m_triangles;
    int m_vertexCount;
    int m_triangleCount;
    dword unk_14;
    dword unk_18;
};

class RAIN : public GAME_ENTITY
{
public:
    RAIN()
    {
        m_dropCount = 0;
        m_splashCount = 0;
        unk_60C0 = 1.0f;
        m_handle = -1;
    }

    virtual ~RAIN()
    {
        if (m_handle != -1)
            m_sound->ControlSound((dword)m_handle, 0);
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);

    void DrawDrops();

    long m_dropTexture;
    long m_splashTexture;
    CVECTOR m_drops[RAIN_MAX_DROPS];
    int m_dropCount;
    RAIN_SPLASH m_splashes[RAIN_MAX_SPLASHES];
    int m_splashCount;
    ENGINE_CAMERA_RECORD *m_view;
    long m_handle;
    float unk_60C0;
    SEA *m_sea;
    VAPI *m_api;
    SERVICE *m_service;
    SOUND_API *m_sound;
};

#endif
