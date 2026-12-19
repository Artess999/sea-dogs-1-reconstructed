#ifndef _G03_UTIL_H_
#define _G03_UTIL_H_

#include "g03_sound.h"

// Frame timer (canonical G01 class CSOUND_TIMER, 0x426350 ctor / 0x426370 Update).
class CSOUND_TIMER
{
public:
    CSOUND_TIMER();                 // 426350
    dword Update();                 // 426370

    dword m_lastTick;           // +0x00
    dword m_prevTick;           // +0x04
    dword m_delta;              // +0x08
    dword m_lastSecondFrames;   // +0x0C
    dword m_framesThisSecond;   // +0x10
    dword m_msThisSecond;       // +0x14
    dword m_totalMs;            // +0x18
    dword m_rolledOver;         // +0x1C
    int   m_scaleEnabled;       // +0x20
    float m_scale;              // +0x24
};

// Matrix helpers (0x426680, 0x4266F0).  G09 includes this header directly.
struct G03_Matrix4
{
    float m[16];                    // row-major 4x4

    void SetFromAngles(float x, float y, float z, float a5, float a6, float a7,
                       float unused);   // 4266F0
};

void __fastcall G03_MatrixMultiply(float *lhs, float *rhs, float *out); // 426680

// Trace log (0x426410, canonical G01 name/signature).
void __cdecl WriteTraceLog(const char *format, ...);

extern int dword_437960;

#endif
