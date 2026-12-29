#ifndef _COORDINATOR_H_
#define _COORDINATOR_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "../COMMON_H/coordinator.h"

struct COORDINATOR_STATE
{
    dword unk_00;
    void *m_palette;
    float m_depthAlphaScale;
    float m_lightScale;
    CVECTOR m_lightColor;
    dword m_fogColor;
};

#endif
