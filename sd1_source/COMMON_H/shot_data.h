#ifndef _SHOT_DATA_H_
#define _SHOT_DATA_H_

#include "cvector.h"

#define FORT_CANNON_SHOT_HEIGHT_COUNT 16

struct FORT_CANNON_SHOT
{
    CVECTOR pos;
    float m_pitch;
    float m_yaw;
    float m_roll;
    float m_yawSin;
    float m_yawCos;
    int m_timer;
    float m_health;
    float m_heights[FORT_CANNON_SHOT_HEIGHT_COUNT];
};

#endif
