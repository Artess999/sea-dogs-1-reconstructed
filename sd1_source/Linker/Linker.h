#ifndef _LINKER_H_
#define _LINKER_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

struct LINKER_MATRIX
{
    int m_count;
    int m_unk_04;
    int m_frameBase;
    int m_keyOffset;
    float m_radius;
    float m_centerX;
    float m_centerY;
    float m_centerZ;
    dword m_flags;
    byte m_pad24[0x30];
    float m00, m01, m02;
    char m03[4];
    float m10, m11, m12;
    char m13[4];
    float m20, m21, m22;
    char m23[4];
    float x, y, z;
};

class LINKER : public GAME_ENTITY
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long ProcessMessage(LPBYTE pData);

    void Update();

    long m_nodeId;
    long m_texture;
    long m_frameIndex;
    CVECTOR m_offset;
    VAPI *m_api;
    SERVICE *m_service;
};

#endif
