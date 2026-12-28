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
    dword unk_00;       // +0x00
    void *m_palette;    // +0x04 palette bytes
    float m_depthAlphaScale;  // +0x08
    float m_lightScale;       // +0x0C
    CVECTOR m_lightColor;     // +0x10
    dword m_fogColor;         // +0x1C
};

#endif
