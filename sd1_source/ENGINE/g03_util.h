#ifndef _ENGINE_UTIL_H_
#define _ENGINE_UTIL_H_

#include "g03_sound.h"

struct ENGINE_MATRIX4
{
    float m[ENGINE_MATRIX4_ELEMENT_COUNT];

    void SetFromAngles(float posX, float posY, float posZ, float angleX, float angleY, float angleZ, float);
};

void __fastcall EngineMatrixMultiply(float *lhs, float *rhs, float *out);

void __cdecl WriteTraceLog(const char *format, ...);

extern int g_traceLogFirstWrite;
extern const float g_f_zero;

#endif
