#ifndef _SHOT_DATA_H_
#define _SHOT_DATA_H_

#include "cvector.h"

// One fort cannon shot record (0x68 bytes), shared between FORT_CANNON (which
// owns m_shots[128]) and CANNON (which reads the array through event 0xCA00).
// The first member is a CVECTOR pos at +0x00; callers also cast the record
// address to CVECTOR * for the aim/can-fire checks.
struct FORT_CANNON_SHOT
{
    CVECTOR pos;          // +0x00 .. +0x0B
    float m_pitch;        // +0x0C
    float m_yaw;          // +0x10 (aim yaw)
    float m_roll;         // +0x14
    float m_yawSin;       // +0x18 sin(m_yaw)
    float m_yawCos;       // +0x1C cos(m_yaw)
    int m_timer;          // +0x20
    float m_health;       // +0x24
    float m_heights[16];  // +0x28 .. +0x67
};

#endif
