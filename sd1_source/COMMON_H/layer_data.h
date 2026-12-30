#ifndef _COMMON_LAYER_DATA_H_
#define _COMMON_LAYER_DATA_H_

#include "d_types.h"
#include "cvector.h"

struct LAYER_DATA
{
    dword m_unk_00;
    byte *m_alphaRamp;
    float m_depthAlphaScale;
    float m_lightScale;
    CVECTOR m_lightColor;
    dword m_fogColor;
};

#endif
