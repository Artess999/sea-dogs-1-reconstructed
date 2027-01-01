#ifndef _BINOKULAR_H_
#define _BINOKULAR_H_

#include "d_types.h"
#include "camera.h"
#include "face.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

class BINOKULAR : public Entity
{
public:
    virtual BOOL Init(void *api);
    virtual long Realize(dword deltaTime, long viewportCode);

    void SetQuad(TEXTURED_SPRITE_FACE *quad, float x, float y, float texU, float texV, float texWidth, float texHeight,
                 dword color, dword back);

    dword m_id;
    dword m_serviceId;
    dword m_flags;
    char m_pad[0x74];
    VAPI *m_api;
    SERVICE *m_service;
    dword m_ready;
    TEXTURED_SPRITE_FACE m_face[4];
    TEXTURED_SPRITE_FACE m_copy;
    long m_texture;
};

#endif
