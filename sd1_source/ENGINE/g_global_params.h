#ifndef _G_GLOBAL_PARAMS_H_
#define _G_GLOBAL_PARAMS_H_

#include "ENGINE_SERVER_TYPES.h"

enum ENGINE_GLOBAL_PARAM_INDEX
{
    GLOBAL_PARAM_LOW_DETAIL = 0x48,
    GLOBAL_PARAM_FRAME_COUNTER,
    GLOBAL_PARAM_AVAILABLE_VID_MEM,
    GLOBAL_PARAM_UNK_90160
};

inline int &LowDetail(ENGINE &engine)
{
    return engine.m_globalParams[GLOBAL_PARAM_LOW_DETAIL];
}

inline int &FrameCounter(ENGINE &engine)
{
    return engine.m_globalParams[GLOBAL_PARAM_FRAME_COUNTER];
}

inline int &AvailableVidMem(ENGINE &engine)
{
    return engine.m_globalParams[GLOBAL_PARAM_AVAILABLE_VID_MEM];
}

inline int &ReservedGlobalParameter(ENGINE &engine)
{
    return engine.m_globalParams[GLOBAL_PARAM_UNK_90160];
}

#endif
