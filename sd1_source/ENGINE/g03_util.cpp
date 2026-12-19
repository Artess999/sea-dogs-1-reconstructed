#include <stdarg.h>
#include "g03_util.h"

int dword_437960 = 1;
dword g_traceEnabled;   // 0x7C7798 (G06 canonical name)

// Empty varargs logging stub (reference 0x410B70 is a bare ret).
void __cdecl G03_LogNoop(void *logger, const char *format, ...)
{
    (void)logger;
    (void)format;
}

// ---------------------------------------------------------------------------
// 0x4267C0: LOG_OBJECT::v01 (G01/G09 virtual slot; forwards to SERVER trace).
// Kept as a local class definition so g03_util.h does not clash with the
// owner headers that also declare LOG_OBJECT.
// ---------------------------------------------------------------------------
// 0x426350
CSOUND_TIMER::CSOUND_TIMER()
{
    m_lastTick = 0;
    m_prevTick = 0;
    m_delta = 0;
    m_lastSecondFrames = 0;
    m_msThisSecond = 0;
    m_framesThisSecond = 0;
    m_totalMs = 0;
    m_rolledOver = 0;
    m_scaleEnabled = 0;
}

// 0x426370
dword CSOUND_TIMER::Update()
{
    dword previous = m_lastTick;
    m_rolledOver = 0;
    m_prevTick = previous;
    DWORD now = GetTickCount();
    dword prev = m_prevTick;
    m_lastTick = now;
    dword delta = now - prev;
    m_delta = delta;
    if (delta > 1000)
        m_delta = 100;

    dword step = m_delta;
    m_totalMs += step;
    dword frames = m_framesThisSecond + 1;
    dword accumulated = m_msThisSecond + step;
    m_framesThisSecond = frames;
    m_msThisSecond = accumulated;
    if (accumulated >= 1000)
    {
        accumulated -= 1000;
        m_rolledOver = 1;
        m_lastSecondFrames = frames;
        m_framesThisSecond = 0;
        m_msThisSecond = accumulated;
        if (accumulated >= 1000)
            m_msThisSecond = 0;
    }
    if (m_scaleEnabled)
    {
        int scaled = (int)((float)step * m_scale);
        m_delta = scaled;
        if (scaled == 0)
            m_delta = 1;
    }
    return m_delta;
}

// 0x426410
void __cdecl WriteTraceLog(const char *format, ...)
{
    if (!format)
        return;
    va_list args;
    va_start(args, format);
    if (dword_437960)
    {
        DeleteFileA(FileName);
        dword_437960 = 0;
    }
    HANDLE hFile = CreateFileA(aTraceLog_0, GENERIC_WRITE, FILE_SHARE_READ, NULL,
                               OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    SetFilePointer(hFile, 0, NULL, FILE_END);
    char buffer[256];
    vsprintf(buffer, format, args);
    lstrcatA(buffer, String2);
    OutputDebugStringA(buffer);
    DWORD length = lstrlenA(buffer);
    DWORD written = 0;
    WriteFile(hFile, buffer, length, &written, NULL);
    CloseHandle(hFile);
    _flushall();
}

// 0x426680
void __fastcall G03_MatrixMultiply(float *lhs, float *rhs, float *out)
{
    for (int row = 0; row < 4; ++row)
    {
        for (int col = 0; col < 4; ++col)
        {
            float sum = 0.0f;
            for (int k = 0; k < 4; ++k)
                sum += lhs[row * 4 + k] * rhs[k * 4 + col];
            out[row * 4 + col] = sum;
        }
    }
}

// 0x4266F0
void G03_Matrix4::SetFromAngles(float x, float y, float z, float a5, float a6,
                                float a7, float unused)
{
    (void)unused;
    float cosA6 = cos(a6);
    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    m[12] = x;
    m[13] = y;
    m[14] = z;
    m[15] = 1.0f;

    float sinA6 = sin(a6);
    float cosA5 = cos(a5);
    float sinA5 = sin(a5);
    float cosA7 = cos(a7);
    float sinA7 = sin(a7);

    float sinA7sinA5 = sinA7 * sinA5;
    m[0] = sinA7sinA5 * sinA6 + cosA7 * cosA6;
    m[1] = sinA7 * cosA5;
    m[2] = sinA7sinA5 * cosA6 - cosA7 * sinA6;
    float cosA7sinA5 = cosA7 * sinA5;
    m[4] = cosA7sinA5 * sinA6 - sinA7 * cosA6;
    m[5] = cosA7 * cosA5;
    m[6] = cosA7sinA5 * cosA6 + sinA7 * sinA6;
    m[8] = cosA5 * sinA6;
    m[9] = -sinA5;
    m[10] = cosA5 * cosA6;
}
