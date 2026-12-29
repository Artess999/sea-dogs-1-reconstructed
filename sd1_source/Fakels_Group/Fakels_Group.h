#ifndef _FAKELS_GROUP_H_
#define _FAKELS_GROUP_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

struct FGROUP_FRAME
{
    dword m_isAnimated;
    int m_unk_04;
    int m_frameBase;
    int m_keyOffset;
    float m_radius;
    float x;
    float y;
    float z;
    dword m_flags;
    char name[4];
    char pad_28[0x2C];
    float matrix[16];
};

class FAKELS_GROUP : public GAME_ENTITY
{
public:
    virtual ~FAKELS_GROUP();
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(LPBYTE pData);

    VAPI *m_api;
    SERVICE *m_renderer;
    CVECTOR m_points[64];
    long m_handles[64];
    long m_model;
    dword m_animated;
    word m_pointFrames[64];
    dword m_alive;
    long m_pointCount;
    long m_texture;
    long m_frame;
    long m_clock;
    float m_verticalOffset;
};

#endif
