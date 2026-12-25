#include <windows.h>
#include <math.h>
#include <string.h>
#include "NSEA.h"

// Complex arithmetic helpers used by the FFT butterfly.
__inline NSEA_COMPLEX FFTMul(const NSEA_COMPLEX &b, float wr, float wi)
{
    NSEA_COMPLEX r;
    r.m_re = wr * b.m_re - wi * b.m_im;
    r.m_im = wr * b.m_im + wi * b.m_re;
    return r;
}

__inline NSEA_COMPLEX FFTSub(const NSEA_COMPLEX &a, const NSEA_COMPLEX &b)
{
    NSEA_COMPLEX r;
    r.m_re = a.m_re - b.m_re;
    r.m_im = a.m_im - b.m_im;
    return r;
}

__inline NSEA_COMPLEX FFTAdd(const NSEA_COMPLEX &a, const NSEA_COMPLEX &b)
{
    NSEA_COMPLEX r;
    r.m_re = a.m_re + b.m_re;
    r.m_im = a.m_im + b.m_im;
    return r;
}

// ---------------------------------------------------------------------------
// Noise / spectrum generation and the 2D FFT wave update.
// ---------------------------------------------------------------------------

static float NormalRandom()
{
    float sum = 0.0f;
    float denom = (float)sqrt(8.333333333333332);
    for (int i = 0; i < 100; ++i)
        sum += (float)rand() * 0.000030518509f;
    return (sum - 50.0f) / denom;
}

NSEA_COMPLEX *NSEA_COMPLEX::Copy(const NSEA_COMPLEX *src)
{
    NSEA_COMPLEX *result = this;
    result->m_re = src->m_re;
    result->m_im = src->m_im;
    return result;
}

void NSEA_LOD::GenerateSpectrum(float angleCount, float amplitudeScale, float windSpeed, float windDirX, float windDirZ)
{
    float windScale = windSpeed * windSpeed / m_scale;
    float len = (float)sqrt(windDirZ * windDirZ + windDirX * windDirX);

    struct NSEA_DIR2
    {
        float x;
        float z;
    } dir;

    dir.x = windDirX / len;
    dir.z = windDirZ / len;
    m_angleStep = (float)(6.28318530717959 / (double)angleCount);
    for (int j = 0; j < m_size; ++j)
    {
        for (int i = 0; i < m_size; ++i)
        {
            int ic = i;
            if (ic >= m_size / 2)
                ic -= m_size;
            int jc = j;
            if (jc >= m_size / 2)
                jc -= m_size;
            double x = (float)ic * m_angleStep;
            double y = (float)jc * m_angleStep;
            float r2 = x * x + y * y;
            float dot = y * dir.z;
            dot += dir.x * x;
            float cosSq = dot * dot / r2;
            float expFactor = (float)exp(-1.0f / ((windScale * windScale) * r2));
            float amplitude = (float)sqrt(amplitudeScale * 0.5 * cosSq * cosSq * cosSq * expFactor / (r2 * r2));
            float specIm = NormalRandom() * amplitude;
            float specRe = NormalRandom() * amplitude;
            NSEA_COMPLEX *s = &m_spectrum[j * m_size + i];
            s->m_re = specRe;
            s->m_im = specIm;
        }
    }
    NSEA_COMPLEX *z = m_spectrum;
    z->m_re = 0.0f;
    z->m_im = 0.0f;
}

// 1D radix-2 FFT over a strided array of 16-byte cells.  Each cell holds two
// independent complex values (height/phase and slope normal).
void __fastcall FFT1D(int n, NSEA_GRID_CELL *data, int stride)
{
    int j = 0;
    int i = 0;
    if (n > 0)
    {
        int halfN = n >> 1;
        do
        {
            NSEA_GRID_CELL *pData = &data[i * stride];
            if (j > i)
            {
                NSEA_GRID_CELL *pj = &data[j * stride];
                NSEA_COMPLEX ta;
                NSEA_COMPLEX tb;
                ta.Copy(&pj->m_height);
                tb.Copy(&pj->m_normal);
                pj->m_height.Copy(&pData->m_height);
                pj->m_normal.Copy(&pData->m_normal);
                pData->m_height.Copy(&ta);
                pData->m_normal.Copy(&tb);
            }
            int k = halfN;
            while (k >= 1 && j >= k)
            {
                j -= k;
                k >>= 1;
            }
            j += k;
            ++i;
        } while (i < n);
    }

    float angle = -3.1415927f;
    int half = 1;
    if (n > 1)
    {
        do
        {
            float cosA = (float)cos((double)angle);
            int full = half * 2;
            float wIm = 0.0f;
            int offset = 0;
            float sinA = (float)sin((double)angle);
            float wRe = 1.0f;
            if (half > 0)
            {
                NSEA_GRID_CELL *pA = data;
                NSEA_GRID_CELL *pB = data + half * stride;
                do
                {
                    if (offset < n)
                    {
                        NSEA_GRID_CELL *a = pA;
                        NSEA_GRID_CELL *b = pB;
                        int step = full * stride;
                        int idx = offset;
                        do
                        {
                            idx += full;
                            NSEA_COMPLEX t = FFTMul(b->m_height, wRe, wIm);
                            NSEA_COMPLEX u = FFTMul(b->m_normal, wRe, wIm);
                            NSEA_COMPLEX d = FFTSub(a->m_height, t);
                            b->m_height.m_re = d.m_re;
                            b->m_height.m_im = d.m_im;
                            d = FFTSub(a->m_normal, u);
                            b->m_normal.m_re = d.m_re;
                            b->m_normal.m_im = d.m_im;
                            b += step;
                            d = FFTAdd(a->m_height, t);
                            a->m_height.m_re = d.m_re;
                            a->m_height.m_im = d.m_im;
                            d = FFTAdd(a->m_normal, u);
                            a->m_normal.m_re = d.m_re;
                            a->m_normal.m_im = d.m_im;
                            a += step;
                        } while (idx < n);
                    }
                    float newRe = wRe * cosA - wIm * sinA;
                    float newIm = wIm * cosA + wRe * sinA;
                    wRe = newRe;
                    wIm = newIm;
                    ++offset;
                    pB += stride;
                    pA += stride;
                } while (offset < half);
            }
            angle *= 0.5f;
            half = full;
        } while (half < n);
    }
}

void __fastcall FFT2D(int n, NSEA_GRID_CELL *data)
{
    if (n <= 0)
        return;
    NSEA_GRID_CELL *row = data;
    for (int y = 0; y < n; ++y)
    {
        FFT1D(n, row, 1);
        row += n;
    }
    NSEA_GRID_CELL *col = data;
    for (int x = 0; x < n; ++x)
    {
        FFT1D(n, col, n);
        col += 1;
    }
}

void NSEA_LOD::Update(float time)
{
    int size = m_size;
    int row = 0;
    if (size > 0)
    {
        do
        {
            int col = 0;
            if (size > 0)
            {
                int half = size / 2;
                NSEA_GRID_CELL *gridRow = &m_grids[0][row * size];
                NSEA_COMPLEX *spec = &m_spectrum[row * size];
                do
                {
                    int cw = col;
                    int rw = row;
                    if (col >= half)
                        cw = col - size;
                    if (row >= half)
                        rw = row - size;
                    int negC = -cw;
                    int negR = -rw;
                    float kx = (float)cw * m_angleStep;
                    float ky = (float)rw * m_angleStep;
                    float phase = (float)sqrt((float)sqrt(kx * kx + ky * ky) * m_scale) * time;
                    float c = (float)cos(phase);
                    float s = (float)sin(phase);
                    NSEA_GRID_CELL *cell = &gridRow[col];
                    cell->m_height.m_re = c * spec->m_re - s * spec->m_im;
                    cell->m_height.m_im = s * spec->m_re + c * spec->m_im;
                    if (negC < 0)
                        negC += size;
                    if (negR < 0)
                        negR += size;
                    float c2 = (float)cos(-phase);
                    float s2 = (float)sin(-phase);
                    NSEA_COMPLEX *opp = &m_spectrum[negC + negR * size];
                    float tRe = opp->m_re * c2 - (-opp->m_im) * s2;
                    float tIm = (-opp->m_im) * c2 + s2 * opp->m_re;
                    cell->m_height.m_re = tRe + cell->m_height.m_re;
                    cell->m_height.m_im = tIm + cell->m_height.m_im;
                    cell->m_normal.m_re = -ky * cell->m_height.m_re - kx * cell->m_height.m_im;
                    cell->m_normal.m_im = kx * cell->m_height.m_re + -ky * cell->m_height.m_im;
                    ++spec;
                    ++col;
                } while (col < size);
            }
            ++row;
        } while (row < size);
    }

    if (1 < m_levels)
    {
        NSEA_GRID_CELL **dstGrid = &m_grids[1];
        int remaining = m_levels - 1;
        int destDim = size >> 1;
        do
        {
            int smallDim = destDim >> 1;
            if (0 < smallDim)
            {
                NSEA_GRID_CELL *dst = *dstGrid;
                NSEA_GRID_CELL *src = m_grids[0];
                int srcRowStart = 0;
                int srcBottomStart = (size - 1) * size;
                int dstRowStart = 0;
                int dstBottomStart = (destDim - 1) * destDim;
                for (int y = 0; y < smallDim; ++y)
                {
                    NSEA_GRID_CELL *dstTL = dst + dstRowStart;
                    NSEA_GRID_CELL *dstTR = dst + dstRowStart + destDim - 1;
                    NSEA_GRID_CELL *dstBL = dst + dstBottomStart;
                    NSEA_GRID_CELL *dstBR = dst + dstBottomStart + destDim - 1;
                    NSEA_GRID_CELL *srcTL = src + srcRowStart;
                    NSEA_GRID_CELL *srcTR = src + srcRowStart + size - 1;
                    NSEA_GRID_CELL *srcBL = src + srcBottomStart;
                    NSEA_GRID_CELL *srcBR = src + srcBottomStart + size - 1;
                    int x = smallDim;
                    do
                    {
                        *dstTL++ = *srcTL++;
                        *dstTR-- = *srcTR--;
                        *dstBL++ = *srcBL++;
                        *dstBR-- = *srcBR--;
                    } while (--x);
                    srcRowStart += size;
                    srcBottomStart -= size;
                    dstRowStart += destDim;
                    dstBottomStart -= destDim;
                }
            }
            destDim = smallDim;
            ++dstGrid;
            --remaining;
        } while (remaining);
    }

    for (int lvl = 0; lvl < m_levels; ++lvl)
        FFT2D(m_size >> lvl, m_grids[lvl]);
}

void NSEA_LOD::UpdateBounds()
{
    int count = m_size * m_size;
    NSEA_GRID_CELL *g = m_grids[0];
    float first = g[0].m_height.m_re;
    m_maxHeight = first;
    m_minHeight = first;
    if (count > 1)
    {
        ++g;
        int n = count - 1;
        do
        {
            float v = g->m_height.m_re;
            if (v > m_maxHeight)
                m_maxHeight = v;
            else if (v < m_minHeight)
                m_minHeight = v;
            ++g;
        } while (--n);
    }
}

float NSEA::GetHeight(dword x, dword z)
{
    return m_origin.y;
}
