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
    CVECTOR result;
    result.x = in->x / scale;
    result.y = in->y / scale;
    result.z = in->z / scale;
    *out = result;
    return out;
}

SHIP_IDF::SHIP_IDF()
{
    m_recordCount = 0;
    m_file = 0;
    unk_header0C = 0;
    m_recordOffsets = 0;
    m_recordKeys = 0;
    m_cachedRecord = -1;
    m_cacheCount = 0;
    m_cacheNext = 0;
    m_cacheEnabled = 1;
}

SHIP_IDF::~SHIP_IDF()
{
    if (m_file)
        CloseHandle(m_file);
    if (m_recordOffsets)
        free(m_recordOffsets);
    if (m_recordKeys)
        free(m_recordKeys);
    m_recordOffsets = 0;
    m_recordKeys = 0;
    m_file = 0;
    m_cacheCount = 0;
    m_cacheNext = 0;
}
