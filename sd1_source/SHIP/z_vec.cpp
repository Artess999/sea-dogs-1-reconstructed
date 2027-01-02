#include <math.h>
#include "SHIP.h"

CVECTOR &CVECTOR::Set(float xValue, float yValue, float zValue)
{
    x = xValue;
    y = yValue;
    z = zValue;
    return *this;
}

float CVECTOR::LengthSq() const
{
    return x * x + y * y + z * z;
}

CVECTOR *__fastcall VecDivide(CVECTOR *out, const CVECTOR *in, float scale)
{
    CVECTOR dividedVector;
    dividedVector.x = in->x / scale;
    dividedVector.y = in->y / scale;
    dividedVector.z = in->z / scale;
    *out = dividedVector;
    return out;
}

IDF::IDF()
{
    m_recordCount = 0;
    m_hFile = 0;
    m_header2 = 0;
    m_offsets = 0;
    m_keys = 0;
    m_currentRecord = IDF_INVALID_RECORD;
    m_cacheCount = 0;
    m_cacheNext = 0;
    m_cacheEnabled = 1;
}

IDF::~IDF()
{
    if (m_hFile && m_hFile != INVALID_HANDLE_VALUE)
    {
        CloseHandle(m_hFile);
    }
    if (m_offsets)
        free(m_offsets);
    if (m_keys)
        free(m_keys);
    m_offsets = 0;
    m_keys = 0;
    m_hFile = 0;
    m_cacheCount = 0;
    m_cacheNext = 0;
}
