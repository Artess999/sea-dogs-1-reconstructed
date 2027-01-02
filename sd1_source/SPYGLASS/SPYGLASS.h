#ifndef _SPYGLASS_H_
#define _SPYGLASS_H_

#include "d_types.h"
#include "camera.h"
#include "face.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

#define SPYGLASS_SCREEN_FACE_COUNT 6
#define SPYGLASS_OCEAN_FACE_COUNT 32

class SPYGLASS : public GAME_ENTITY
{
public:
    SPYGLASS();
    virtual ~SPYGLASS()
    {
        if (m_api && m_service)
        {
            m_api->SetWatcher(0, m_id, 0);
            if (m_viewId >= 0)
            {
                m_api->RemoveCamera((dword)m_viewId);
            }
        }
    }

    virtual BOOL Init(void *api);
    virtual long Realize(dword, long viewIndex);
    virtual long ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual long ProcessMessage(LPBYTE pData);

    void BuildOcean(float centerX, float centerY, float radius);

    VAPI *m_api;
    SERVICE *m_service;
    long m_viewId;
    long m_cameraId;
    long m_oceanTexture;
    dword m_active;
    dword m_skipFrame;
    float m_zoom;
    float m_minZoom;
    float m_maxZoom;
    TEXTURED_SPRITE_FACE m_screenFaces[SPYGLASS_SCREEN_FACE_COUNT];
    TEXTURED_SPRITE_FACE m_ocean[SPYGLASS_OCEAN_FACE_COUNT][3];
};

#endif
