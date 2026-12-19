#include <windows.h>
#include <math.h>
#include <string.h>
#include "NSEA.h"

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

NSEA_COMPLEX * NSEA_COMPLEX::Copy(const NSEA_COMPLEX * src)
{
    NSEA_COMPLEX * result = this;
    result->m_re = src->m_re;
    result->m_im = src->m_im;
    return result;
}

void NSEA_LOD::GenerateSpectrum(float a2, float a3, float a4, float a5,
                                float a6)
{
    float v27 = a4 * a4 / m_scale;
    float len = (float)sqrt(a6 * a6 + a5 * a5);
    float v24 = a5 / len;
    float v25 = a6 / len;
    m_angleStep = (float)(6.28318530717959 / (double)a2);
    for (int j = 0; j < m_size; ++j)
    {
        for (int i = 0; i < m_size; ++i)
        {
            int jc = (j >= m_size / 2) ? j - m_size : j;
            int ic = (i >= m_size / 2) ? i - m_size : i;
            float x = (float)ic * m_angleStep;
            float y = (float)jc * m_angleStep;
            float r2 = x * x + y * y;
            float dot = v24 * x + y * v25;
            float v15 = dot * dot / r2;
            float e = (float)exp(-1.0f / ((v27 * v27) * r2));
            float v30 = (float)sqrt(v15 * v15 * v15 * e * a3 * 0.5 /
                                    (r2 * r2));
            float v32 = NormalRandom() * v30;
            float v19 = NormalRandom() * v30;
            int idx = j * m_size + i;
            m_spectrum[idx].m_re = v19;
            m_spectrum[idx].m_im = v32;
        }
    }
    m_spectrum[0].m_re = 0.0f;
    m_spectrum[0].m_im = 0.0f;
}

// 1D radix-2 FFT over a strided array of 16-byte cells.  Each cell holds two
// independent complex values (height/phase and slope normal).
void __fastcall FFT1D(int n, NSEA_GRID_CELL * data, int stride)
{
    int j = 0;
    int i = 0;
    NSEA_GRID_CELL * pData = data;
    int halfN = n >> 1;
    if (n > 0)
    {
        do
        {
            if (j > i)
            {
                NSEA_GRID_CELL * pj = &data[j * stride];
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
            pData += stride;
        }
        while (i < n);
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
            if (half > 0)
            {
                NSEA_GRID_CELL * pA = data;
                NSEA_GRID_CELL * pB = data + half * stride;
                float wRe = 1.0f;
                int cellStep = stride;
                do
                {
                    if (offset < n)
                    {
                        NSEA_GRID_CELL * a = pA;
                        NSEA_GRID_CELL * b = pB;
                        int step = full * stride;
                        int idx = offset;
                        do
                        {
                            idx += full;
                            float bRe = b->m_height.m_re;
                            float bIm = b->m_height.m_im;
                            float tRe = wRe * bRe - wIm * bIm;
                            float tIm = wRe * bIm + wIm * bRe;
                            float bnRe = b->m_normal.m_re;
                            float bnIm = b->m_normal.m_im;
                            float uRe = wRe * bnRe - wIm * bnIm;
                            float uIm = wRe * bnIm + wIm * bnRe;
                            b->m_height.m_re = a->m_height.m_re - tRe;
                            b->m_height.m_im = a->m_height.m_im - tIm;
                            b->m_normal.m_re = a->m_normal.m_re - uRe;
                            b->m_normal.m_im = a->m_normal.m_im - uIm;
                            b += step;
                            a->m_height.m_re = tRe + a->m_height.m_re;
                            a->m_height.m_im = tIm + a->m_height.m_im;
                            a->m_normal.m_re = uRe + a->m_normal.m_re;
                            a->m_normal.m_im = uIm + a->m_normal.m_im;
                            a += step;
                        }
                        while (idx < n);
                    }
                    float oldIm = wIm * sinA;
                    ++offset;
                    pB += cellStep;
                    float newIm = sinA * wRe + wIm * cosA;
                    pA += cellStep;
                    wIm = newIm;
                    wRe = wRe * cosA - oldIm;
                }
                while (offset < half);
            }
            angle *= 0.5f;
            half = full;
        }
        while (half < n);
    }
}

void __fastcall FFT2D(int n, NSEA_GRID_CELL * data)
{
    if (n <= 0)
        return;
    NSEA_GRID_CELL * row = data;
    for (int y = 0; y < n; ++y)
    {
        FFT1D(n, row, 1);
        row += n;
    }
    NSEA_GRID_CELL * col = data;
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
        NSEA_COMPLEX *specRow = m_spectrum;
        NSEA_GRID_CELL *gridRow = m_grids[0];
        do
        {
            int col = 0;
            if (size > 0)
            {
                int half = size / 2;
                NSEA_COMPLEX *spec = specRow;
                NSEA_GRID_CELL *cell = gridRow;
                do
                {
                    int cw = col;
                    if (col >= half)
                        cw = col - size;
                    int rw = row;
                    if (row >= half)
                        rw = row - size;
                    int negC = -cw;
                    float kx = (float)cw * m_angleStep;
                    float ky = (float)rw * m_angleStep;
                    float phase = (float)sqrt((float)sqrt(kx * kx + ky * ky) *
                                              m_scale) * time;
                    float c = (float)cos(phase);
                    float s = (float)sin(phase);
                    float specRe = spec->m_re;
                    float specIm = spec->m_im;
                    cell->m_height.m_re = c * specRe - s * specIm;
                    cell->m_height.m_im = s * specRe + c * specIm;
                    if (negC < 0)
                        negC += size;
                    int negR = -rw;
                    if (negR < 0)
                        negR += size;
                    float c2 = (float)cos(-phase);
                    float s2 = (float)sin(-phase);
                    ++spec;
                    NSEA_COMPLEX *opp = &m_spectrum[size * negR + negC];
                    float oppRe = opp->m_re;
                    float oppIm = -opp->m_im;
                    cell->m_height.m_re =
                        oppRe * c2 - oppIm * s2 + cell->m_height.m_re;
                    cell->m_height.m_im =
                        oppIm * c2 + s2 * oppRe + cell->m_height.m_im;
                    cell->m_normal.m_re = -ky * cell->m_height.m_re -
                                          kx * cell->m_height.m_im;
                    cell->m_normal.m_im = kx * cell->m_height.m_re +
                                          -ky * cell->m_height.m_im;
                    ++cell;
                    ++col;
                }
                while (col < size);
            }
            specRow += size;
            gridRow += size;
            ++row;
        }
        while (row < size);
    }

    if (1 < m_levels)
    {
        NSEA_GRID_CELL ** dstGrid = &m_grids[1];
        int remaining = m_levels - 1;
        int destDim = size >> 1;
        do
        {
            int smallDim = destDim >> 1;
            if (0 < smallDim)
            {
                NSEA_GRID_CELL * dst = *dstGrid;
                NSEA_GRID_CELL * src = m_grids[0];
                NSEA_GRID_CELL * dstTop = dst;
                NSEA_GRID_CELL * dstTopEnd = dst + destDim;
                NSEA_GRID_CELL * dstBottom = dst + (destDim - 1) * destDim;
                NSEA_GRID_CELL * dstBottomEnd = dst + destDim * destDim;
                NSEA_GRID_CELL * srcTop = src;
                NSEA_GRID_CELL * srcTopEnd = src + size;
                NSEA_GRID_CELL * srcBottom = src + (size - 1) * size;
                NSEA_GRID_CELL * srcBottomEnd = src + size * size;
                int rows = smallDim;
                do
                {
                    NSEA_GRID_CELL * dstTL = dstTop;
                    NSEA_GRID_CELL * dstTR = dstTopEnd - 1;
                    NSEA_GRID_CELL * dstBL = dstBottom;
                    NSEA_GRID_CELL * dstBR = dstBottomEnd - 1;
                    NSEA_GRID_CELL * srcTL = srcTop;
                    NSEA_GRID_CELL * srcTR = srcTopEnd - 1;
                    NSEA_GRID_CELL * srcBL = srcBottom;
                    NSEA_GRID_CELL * srcBR = srcBottomEnd - 1;
                    int cols = smallDim;
                    do
                    {
                        *dstTL++ = *srcTL++;
                        *dstTR-- = *srcTR--;
                        *dstBL++ = *srcBL++;
                        *dstBR-- = *srcBR--;
                    }
                    while (--cols);
                    dstTop += destDim;
                    dstTopEnd += destDim;
                    dstBottom -= destDim;
                    dstBottomEnd -= destDim;
                    srcTop += size;
                    srcTopEnd += size;
                    srcBottom -= size;
                    srcBottomEnd -= size;
                }
                while (--rows);
            }
            ++dstGrid;
            --remaining;
            destDim = smallDim;
        }
        while (remaining);
    }

    for (int lvl = 0; lvl < m_levels; ++lvl)
        FFT2D(m_size >> lvl, m_grids[lvl]);
}

void NSEA_LOD::UpdateBounds()
{
    int count = m_size * m_size;
    NSEA_GRID_CELL * g = m_grids[0];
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
        }
        while (--n);
    }
}

float NSEA::GetHeight(dword a, dword b)
{
    (void)a;
    (void)b;
    return m_origin[1];
}
