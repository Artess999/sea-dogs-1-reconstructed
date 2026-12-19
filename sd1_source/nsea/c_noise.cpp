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
    for (int i = 0; i < n; ++i)
    {
        if (j > i)
        {
            NSEA_GRID_CELL * pj = &data[j * stride];
            NSEA_GRID_CELL * pi = &data[i * stride];
            NSEA_COMPLEX ta;
            NSEA_COMPLEX tb;
            ta.Copy(&pj->m_height);
            tb.Copy(&pj->m_normal);
            pj->m_height.Copy(&pi->m_height);
            pj->m_normal.Copy(&pi->m_normal);
            pi->m_height.Copy(&ta);
            pi->m_normal.Copy(&tb);
        }
        int k;
        for (k = n >> 1; k >= 1; k >>= 1)
        {
            if (j < k)
                break;
            j -= k;
        }
        j += k;
    }

    float angle = -3.1415927f;
    int half = 1;
    int full = half;
    while (n > full)
    {
        full = 2 * half;
        int off = 0;
        float wIm = 0.0f;
        int prevOff = 0;
        float stepRe = (float)cos((double)angle);
        float stepIm = (float)sin((double)angle);
        float wRe = 1.0f;
        int i = 0;
        if (half > 0)
        {
            NSEA_GRID_CELL * pA = data;
            int cellStep = stride;
            NSEA_GRID_CELL * pB = data + stride * half;
            do
            {
                if (i < n)
                {
                    NSEA_GRID_CELL * a = pA;
                    NSEA_GRID_CELL * b = pB;
                    int stepCells = stride * full;
                    do
                    {
                        i += full;
                        float bRe = b->m_height.m_re;
                        float bIm = b->m_height.m_im;
                        float tRe = wRe * bRe - wIm * bIm;
                        float tIm = wIm * bRe + wRe * bIm;
                        float bnRe = b->m_normal.m_re;
                        float bnIm = b->m_normal.m_im;
                        float uIm = wIm * bnRe + wRe * bnIm;
                        float uRe = wRe * bnRe - wIm * bnIm;
                        float aRe = a->m_height.m_re;
                        float aIm = a->m_height.m_im;
                        float v34 = aIm - tIm;
                        b->m_height.m_re = aRe - tRe;
                        float aNx = a->m_normal.m_re;
                        b->m_height.m_im = v34;
                        float v35 = a->m_normal.m_im - uIm;
                        b->m_normal.m_re = aNx - uRe;
                        b->m_normal.m_im = v35;
                        b += stepCells;
                        float v36 = tIm + aIm;
                        a->m_height.m_re = tRe + aRe;
                        a->m_height.m_im = v36;
                        float v37 = uIm + a->m_normal.m_im;
                        a->m_normal.m_re = uRe + aNx;
                        a->m_normal.m_im = v37;
                        a += stepCells;
                    }
                    while (i < n);
                    i = prevOff;
                }
                prevOff = ++i;
                float newRe = wRe * stepRe - wIm * stepIm;
                pB += cellStep;
                float newIm = wIm * stepRe + stepIm * wRe;
                wIm = newIm;
                wRe = newRe;
                pA += cellStep;
            }
            while (i < half);
        }
        angle *= 0.5f;
        half = full;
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
        do
        {
            int col = 0;
            if (size > 0)
            {
                int half = size / 2;
                NSEA_GRID_CELL * gridRow = &m_grids[0][row * size];
                NSEA_COMPLEX * spec = &m_spectrum[row * size];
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
                    float phase = (float)sqrt((float)sqrt(kx * kx + ky * ky) *
                                              m_scale) * time;
                    float c = (float)cos(phase);
                    float s = (float)sin(phase);
                    float re = c * spec->m_re - s * spec->m_im;
                    float im = c * spec->m_im + s * spec->m_re;
                    NSEA_GRID_CELL * cell = &gridRow[col];
                    cell->m_height.m_re = re;
                    cell->m_height.m_im = im;
                    if (negC < 0)
                        negC += size;
                    if (negR < 0)
                        negR += size;
                    float c2 = (float)cos(-phase);
                    float s2 = (float)sin(-phase);
                    NSEA_COMPLEX * opp = &m_spectrum[negC + negR * size];
                    float oi = -opp->m_im;
                    float tRe = opp->m_re * c2 - oi * s2;
                    float tIm = oi * c2 + s2 * opp->m_re +
                                cell->m_height.m_im;
                    cell->m_height.m_re = tRe + cell->m_height.m_re;
                    cell->m_height.m_im = tIm;
                    float nz = kx * cell->m_height.m_re -
                               ky * cell->m_height.m_im;
                    cell->m_normal.m_re = -ky * cell->m_height.m_re -
                                          kx * cell->m_height.m_im;
                    cell->m_normal.m_im = nz;
                    ++spec;
                    ++col;
                }
                while (col < size);
            }
            ++row;
        }
        while (row < size);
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
                    }
                    while (--x);
                    srcRowStart += size;
                    srcBottomStart -= size;
                    dstRowStart += destDim;
                    dstBottomStart -= destDim;
                }
            }
            destDim = smallDim;
            ++dstGrid;
            --remaining;
        }
        while (remaining);
    }

    int result = m_levels;
    int lvl = 0;
    if (result > 0)
    {
        NSEA_GRID_CELL ** grid = &m_grids[0];
        do
        {
            FFT2D(m_size >> lvl, *grid);
            result = m_levels;
            ++lvl;
            ++grid;
        }
        while (lvl < result);
    }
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
