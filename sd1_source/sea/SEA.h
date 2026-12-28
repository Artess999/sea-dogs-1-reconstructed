#ifndef _SEA_H_
#define _SEA_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "service.h"
#include "vapi.h"
#include "camera.h"
#include "engine_views.h"
#include "sea_entity.h"

// One dword of the sequential message payload cursor.
union SEA_MESSAGE_VALUE
{
    dword dwordValue;
    float floatValue;
};

// The transform builder at 0x100032F0: a thiscall that fills a 4x4 matrix at
// ECX from three integer translation values and three float angles.
struct SEA_MATRIX
{
    float m[16];

    void Build(float tx, float ty, float tz, float ax, float ay, float az, float);
};

#endif
