#ifndef _G03_UTIL_H_
#define _G03_UTIL_H_

#include "g03_sound.h"

struct G03_Matrix4
{
    float m[16];

    void SetFromAngles(float posX, float posY, float posZ, float angleX, float angleY, float angleZ, float);
};

void __fastcall G03_MatrixMultiply(float *lhs, float *rhs, float *out);

void __cdecl WriteTraceLog(const char *format, ...);

extern int g_traceLogFirstWrite;
extern const float g_f_zero;

#endif
