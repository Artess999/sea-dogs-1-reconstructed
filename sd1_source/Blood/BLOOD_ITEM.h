#ifndef _BLOOD_ITEM_H_
#define _BLOOD_ITEM_H_

#include "d_types.h"
#include "g04_track.h"
#include "face.h"
#include "service.h"

#define BLOOD_TRAIL_VERTEX_COUNT 32
#define BLOOD_TRAIL_AXIS_COUNT 3

class BLOOD_ITEM
{
public:
    BLOOD_ITEM();
    virtual ~BLOOD_ITEM();

    void Spawn(float *matrix, float *scale, GeometryGroup *group);
    void Update(SERVICE *service, dword delta);

    byte m_free;
    SPRITE_TRAIL_VERTEX m_vertex[BLOOD_TRAIL_VERTEX_COUNT];
    float m_vel[BLOOD_TRAIL_VERTEX_COUNT][BLOOD_TRAIL_AXIS_COUNT];
};

#endif
