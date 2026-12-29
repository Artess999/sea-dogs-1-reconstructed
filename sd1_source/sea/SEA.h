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

union SEA_MESSAGE_VALUE
{
    dword dwordValue;
    float floatValue;
};

struct SEA_MATRIX
{
    float m[16];

    void Build(float tx, float ty, float tz, float ax, float ay, float az, float);
};

#endif
