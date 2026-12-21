#ifndef _G03_UTIL_H_
#define _G03_UTIL_H_

#include "g03_sound.h"

// Frame timer (canonical G01 class CSOUND_TIMER, 0x426350 ctor / 0x426370 Update).

// Matrix helpers (0x426680, 0x4266F0).  G09 includes this header directly.
struct G03_Matrix4
{
    float m[16];  // row-major 4x4

    void SetFromAngles(float posX, float posY, float posZ, float angleX, float angleY, float angleZ,
                       float);  // 4266F0
};

void __fastcall G03_MatrixMultiply(float *lhs, float *rhs, float *out);  // 426680

// Trace log (0x426410, canonical G01 name/signature).
void __cdecl WriteTraceLog(const char *format, ...);

extern int g_traceLogFirstWrite;
extern const float g_f_zero;  // 0x4312A0

#endif
