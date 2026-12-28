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
    float unk_08;       // +0x08
    float unk_0C;       // +0x0C
    CVECTOR unk_10;     // +0x10
    dword unk_1C;       // +0x1C
};

#endif
