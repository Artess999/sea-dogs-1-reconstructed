#ifndef _BLOOD_ITEM_H_
#define _BLOOD_ITEM_H_

#include "d_types.h"
#include "face.h"
#include "service.h"

struct BLOOD_FRAME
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
    char name[0x30];
    float matrix[15];
};

struct BLOOD_NODE
{
    char pad_00[0x10];
    long m_texture;
    char pad_14[0x70];
    float matrix[15];
};

class BLOOD_ITEM
{
public:
    BLOOD_ITEM();
    virtual ~BLOOD_ITEM();

    void Spawn(float *matrix, float *scale, BLOOD_FRAME *frame);
    void Update(SERVICE *service, dword delta);

    byte m_free;
    SPRITE_TRAIL_VERTEX m_vertex[32];
    float m_vel[32][3];
};

#endif
