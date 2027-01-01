#include <windows.h>
#include <math.h>
#include <string.h>
#include "NSEA.h"

__inline NSEA_COMPLEX FFTMul(const NSEA_COMPLEX &complexValue, float wr, float wi)
{
    NSEA_COMPLEX product;
    product.m_re = wr * complexValue.m_re - wi * complexValue.m_im;
    product.m_im = wr * complexValue.m_im + wi * complexValue.m_re;
    return product;
}

__inline NSEA_COMPLEX FFTSub(const NSEA_COMPLEX &left, const NSEA_COMPLEX &right)
{
    NSEA_COMPLEX difference;
    difference.m_re = left.m_re - right.m_re;
    difference.m_im = left.m_im - right.m_im;
    return difference;
}

__inline NSEA_COMPLEX FFTAdd(const NSEA_COMPLEX &left, const NSEA_COMPLEX &right)
{
    NSEA_COMPLEX sum;
    sum.m_re = left.m_re + right.m_re;
    sum.m_im = left.m_im + right.m_im;
    return sum;
}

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
    NSEA_COMPLEX *self = this;
    self->m_re = src->m_re;
    self->m_im = src->m_im;
    return self;
}

void NSEA_LOD::GenerateSpectrum(float angleCount, float amplitudeScale, float windSpeed, float windDirX, float windDirZ)
{
    float windScale = windSpeed * windSpeed / m_scale;
    float length = (float)sqrt(windDirZ * windDirZ + windDirX * windDirX);

    struct NSEA_DIR2
    {
        float x;
        float z;
    } dir;

    dir.x = windDirX / length;
    dir.z = windDirZ / length;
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
            float radiusSquared = x * x + y * y;
            float dot = y * dir.z;
            dot += dir.x * x;
            float cosSq = dot * dot / radiusSquared;
            float expFactor = (float)exp(-1.0f / ((windScale * windScale) * radiusSquared));
            float amplitude =
                (float)sqrt(amplitudeScale * 0.5 * cosSq * cosSq * cosSq * expFactor / (radiusSquared * radiusSquared));
            float specIm = NormalRandom() * amplitude;
            float specRe = NormalRandom() * amplitude;
            NSEA_COMPLEX *spectrum = &m_spectrum[j * m_size + i];
            spectrum->m_re = specRe;
            spectrum->m_im = specIm;
        }
    }
    NSEA_COMPLEX *z = m_spectrum;
    z->m_re = 0.0f;
    z->m_im = 0.0f;
}

void __fastcall FFT1D(int sampleCount, NSEA_GRID_CELL *grid, int stride)
{
    int j = 0;
    int i = 0;
    NSEA_COMPLEX heightProduct;
    NSEA_COMPLEX normalProduct;
    if (sampleCount > 0)
    {
        int halfN = sampleCount >> 1;
        do
        {
            NSEA_GRID_CELL *pData = &grid[i * stride];
            if (j > i)
            {
                NSEA_GRID_CELL *pj = &grid[j * stride];
                heightProduct.Copy(&pj->m_height);
                normalProduct.Copy(&pj->m_normal);
                pj->m_height.Copy(&pData->m_height);
                pj->m_normal.Copy(&pData->m_normal);
                pData->m_height.Copy(&heightProduct);
                pData->m_normal.Copy(&normalProduct);
            }
            int k = halfN;
            while (k >= 1 && j >= k)
            {
                j -= k;
                k >>= 1;
            }
            j += k;
            ++i;
        } while (i < sampleCount);
    }

    float angle = -3.1415927f;
    int half = 1;
    if (sampleCount > 1)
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
                NSEA_GRID_CELL *pA = grid;
                NSEA_GRID_CELL *pB = grid + half * stride;
                do
                {
                    if (offset < sampleCount)
                    {
                        NSEA_GRID_CELL *firstCell = pA;
                        NSEA_GRID_CELL *secondCell = pB;
                        int step = full * stride;
                        int cellIndex = offset;
                        do
                        {
                            cellIndex += full;
                            heightProduct = FFTMul(secondCell->m_height, wRe, wIm);
                            normalProduct = FFTMul(secondCell->m_normal, wRe, wIm);
                            NSEA_COMPLEX difference = FFTSub(firstCell->m_height, heightProduct);
                            secondCell->m_height.m_re = difference.m_re;
                            secondCell->m_height.m_im = difference.m_im;
                            difference = FFTSub(firstCell->m_normal, normalProduct);
                            secondCell->m_normal.m_re = difference.m_re;
                            secondCell->m_normal.m_im = difference.m_im;
                            secondCell += step;
                            difference = FFTAdd(firstCell->m_height, heightProduct);
                            firstCell->m_height.m_re = difference.m_re;
                            firstCell->m_height.m_im = difference.m_im;
                            difference = FFTAdd(firstCell->m_normal, normalProduct);
                            firstCell->m_normal.m_re = difference.m_re;
                            firstCell->m_normal.m_im = difference.m_im;
                            firstCell += step;
                        } while (cellIndex < sampleCount);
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
            angle *= 0.5;
            half = full;
        } while (half < sampleCount);
    }
}

void __fastcall FFT2D(int sampleCount, NSEA_GRID_CELL *grid)
{
    if (sampleCount <= 0)
        return;
    NSEA_GRID_CELL *row = grid;
    for (int y = 0; y < sampleCount; ++y)
    {
        FFT1D(sampleCount, row, 1);
        row += sampleCount;
    }
    NSEA_GRID_CELL *col = grid;
    for (int x = 0; x < sampleCount; ++x)
    {
        FFT1D(sampleCount, col, sampleCount);
        ++col;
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
                    int negC;
                    int negR;
                    float ky = (float)rw * m_angleStep;
                    float kx = (float)cw * m_angleStep;
                    float phase = (float)sqrt((float)sqrt(kx * kx + ky * ky) * m_scale) * time;
                    float cosine = (float)cos(phase);
                    float sine = (float)sin(phase);
                    NSEA_GRID_CELL *cell = &gridRow[col];
                    cell->m_height.m_re = cosine * spec->m_re - sine * spec->m_im;
                    cell->m_height.m_im = sine * spec->m_re + cosine * spec->m_im;
                    negC = -cw;
                    negR = -rw;
                    if (negC < 0)
                        negC += size;
                    if (negR < 0)
                        negR += size;
                    float oppositeCos = (float)cos(-phase);
                    float oppositeSin = (float)sin(-phase);
                    NSEA_COMPLEX *opp = &m_spectrum[negC + negR * size];
                    float tRe = opp->m_re * oppositeCos - (-opp->m_im) * oppositeSin;
                    float tIm = (-opp->m_im) * oppositeCos + oppositeSin * opp->m_re;
                    cell->m_height.m_re = tRe + cell->m_height.m_re;
                    cell->m_height.m_im = tIm + cell->m_height.m_im;
                    cell->m_normal.m_im = kx * cell->m_height.m_re + -ky * cell->m_height.m_im;
                    cell->m_normal.m_re = -ky * cell->m_height.m_re - kx * cell->m_height.m_im;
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
    int cellCount = m_size * m_size;
    NSEA_GRID_CELL *grid = m_grids[0];
    float first = grid[0].m_height.m_re;
    m_maxHeight = first;
    m_minHeight = first;
    if (cellCount > 1)
    {
        ++grid;
        int lastIndex = cellCount - 1;
        do
        {
            float heightValue = grid->m_height.m_re;
            if (heightValue > m_maxHeight)
                m_maxHeight = heightValue;
            else if (heightValue < m_minHeight)
                m_minHeight = heightValue;
            ++grid;
        } while (--lastIndex);
    }
}

float NSEA::GetHeight(dword x, dword z)
{
    return m_origin.y;
}
