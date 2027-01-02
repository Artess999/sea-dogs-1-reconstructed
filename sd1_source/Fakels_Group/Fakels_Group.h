#ifndef _FAKELS_GROUP_H_
#define _FAKELS_GROUP_H_

#include "d_types.h"
#include "g04_track.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

#define FAKELS_GROUP_POINT_CAPACITY 64

#define FAKELS_GROUP_HANDLE_CAPACITY 64

#define FAKELS_GROUP_NO_FRAME 0xFFFF

class FAKELS_GROUP : public GAME_ENTITY
{
public:
    FAKELS_GROUP();
    virtual ~FAKELS_GROUP();
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(LPBYTE pData);

    VAPI *m_api;
    SERVICE *m_renderer;
    CVECTOR m_points[FAKELS_GROUP_POINT_CAPACITY];
    long m_handles[FAKELS_GROUP_HANDLE_CAPACITY];
    long m_model;
    dword m_animated;
    word m_pointFrames[FAKELS_GROUP_POINT_CAPACITY];
    dword m_alive;
    long m_pointCount;
    long m_texture;
    long m_frame;
    long m_time;
    float m_verticalOffset;
};

#endif
