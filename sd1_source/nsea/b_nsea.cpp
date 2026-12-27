#include <windows.h>
#include <math.h>
#include <string.h>
#include "NSEA.h"

// Linker placement (see a_base.cpp): 0x1000b7e0 holds the ambient colour the
// terrain shading uses.
extern CVECTOR g_deadVecA;

static char g_skyEnv[] = "\\sky\\sky_env.tf";

// ---------------------------------------------------------------------------
// Entity base / intermediate / NSEA methods.
// ---------------------------------------------------------------------------

float NSEA_MID::GetHeight(dword x, dword z)
{
    return 0.0f;
}

dword NSEA_MID::GetFlags()
{
    return 0;
}

void NSEA_MID::SetData(dword, dword, dword, dword, dword)
{
}

#pragma inline_depth(1)

inline void NSEA_InitLods(NSEA_LOD *lod)
{
    int count = 4;
    do
    {
        lod->m_scale = 10.0f;
        lod->m_size = 32;
        lod->m_levels = 5;
        lod->m_spectrum = new NSEA_COMPLEX[1024];
        int i = 0;
        NSEA_GRID_CELL **grid;
        int dim = lod->m_size;
        if (lod->m_levels > 0)
        {
            grid = &lod->m_grids[0];
            do
            {
                *grid = new NSEA_GRID_CELL[dim * dim];
                ++i;
                ++grid;
                dim >>= 1;
            } while (i < lod->m_levels);
        }
        ++lod;
    } while (--count);
}

#pragma inline_depth()

NSEA::NSEA()
{
    m_gridSize = 0x1000;
    m_minGrid = 8;
    m_lodLimit = 0x40;
    m_baseGrid = 0x20;
    m_cellScale = 0.01f;
    m_mesh.unk_00 = 0;
    unk_234 = 0;
    unk_238 = -1;
    m_mesh.m_vertexCount = 0x1185;
    m_mesh.m_triangleCount = 0x2200;
    m_mesh.m_vertices = new NSEA_VERTEX[0x1185];
    m_mesh.m_triangles = new NSEA_TRI[m_mesh.m_triangleCount];

    int total = 0;
    int levels = 0;
    if (m_gridSize >= m_minGrid)
    {
        do
        {
            total += (1 << levels) * (1 << levels);
            ++levels;
        } while ((m_gridSize >> levels) >= m_minGrid);
    }
    byte **mapPointers = new byte *[levels];
    m_heightMap = mapPointers;
    int offset = 0;
    byte *buffer = new byte[total];
    int gridSize = m_gridSize;
    int i = 0;
    offset = 0;
    if (gridSize >= m_minGrid)
    {
        byte **out = m_heightMap;
        do
        {
            *out++ = buffer + offset;
            offset += (1 << i) * (1 << i);
            ++i;
        } while ((gridSize >> i) >= m_minGrid);
    }
    m_heightTotalBytes = offset;
}

NSEA::~NSEA()
{
    delete[] m_heightMap[0];
    delete[] m_heightMap;
    NSEA_LOD *lod = &m_lods[3] + 1;
    int count = 4;
    do
    {
        --lod;
        for (int n = lod->m_levels - 1; n >= 0; --n)
            delete[] lod->m_grids[n];
        delete[] lod->m_spectrum;
    } while (--count);
}

dword NSEA::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!m_api)
        return 0;
    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;
    m_material = m_service->LoadTextureResource((dword)g_skyEnv);
    int n = 3;
    NSEA_LOD *lod = m_lods;
    do
    {
        int k = 1 << n;
        lod->GenerateSpectrum((1.0f / (float)k) * 1024.0f, (float)k * 2.0e-12f, 20.0f, 1.0f, 0.0f);
        --n;
        ++lod;
    } while (n > -1);
    m_flags = 1;
    return 1;
}

dword NSEA::Execute(dword delta)
{
    for (int i = 0; i < 4; ++i)
        m_lods[i].Update(g_nseaTime);
    m_lods[3].UpdateBounds();
    g_nseaTime += (float)delta * 0.001f;
    return 1;
}

dword NSEA::ProcessMessage(LPBYTE pData)
{
    return pData != 0;
}

__declspec(dllexport) Entity *CreateEntity()
{
    return new NSEA;
}

long NSEA::Realize(dword, long)
{
    NSEA_VIEW *view = (NSEA_VIEW *)m_api->GetCamera(0);
    float height = (float)view->m_height;
    float width = (float)view->m_width;
    UpdateTransform(view->m_x, view->m_y, view->m_z, view->m_ax, view->m_ay, view->m_az, 1.0f / view->m_tan,
                    height / (width * view->m_tan), width, height);

    float matrix[16];
    memset(matrix, 0, sizeof(matrix));
    matrix[10] = 1.0f;
    matrix[5] = 1.0f;
    matrix[0] = 1.0f;
    m_service->ApplyTransform((dword)matrix);
    m_service->SetRenderState(RENDER_STATE_FOGENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_FOGCOLOR, 0x77aa);
    m_service->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_NONE);
    m_service->SetRenderState(RENDER_STATE_ZENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);

    memset(m_heightMap[0], 0xff, m_heightTotalBytes);
    BuildQuadtree(0, 0, 0, 1);
    GeneratePatch(0, 0, 0);
    return 1;
}

// ---------------------------------------------------------------------------
// Camera / terrain transform.
// ---------------------------------------------------------------------------

void NSEA::UpdateTransform(float x, float y, float z, float ax, float ay, float az, float invTan, float aspect,
                           float viewWidth, float viewHeight)
{
    float cell256 = m_cellScale * 256.0f;
    m_cam = MakeVec(x, y, z);
    int baseOff = m_gridSize / 512;
    m_origin.x = (float)((int)(m_cam.x / cell256) - baseOff) * cell256;
    m_origin.y = 0.2f;
    m_origin.z = (float)((int)(m_cam.z / cell256) - baseOff) * cell256;

    CVECTOR vec;
    vec.x = 0.5f / invTan;
    vec.y = 0.5f / aspect;
    vec.z = 1.0f;
    NSEA_MAT3 tmp;
    NSEA_MAT3 work;
    NSEA_MAT3 mscale;
    mscale = *Mat3Scale(&tmp, &vec);

    vec.x = viewWidth;
    vec.y = viewHeight;
    vec.z = 1.0f;
    mscale = *Mat3MulMat(&work, Mat3Scale(&tmp, &vec), &mscale);

    float cosY = (float)cos(ay);
    float sinY = (float)sin(ay);
    float cosX = (float)cos(ax);
    float sinX = (float)sin(ax);
    float cosZ = (float)cos(az);
    float sinZ = (float)sin(az);

    m_matrix[0] = cosZ * cosY + sinZ * sinX * sinY;
    m_matrix[1] = sinZ * cosX;
    m_matrix[2] = sinZ * sinX * cosY - cosZ * sinY;
    m_matrix[3] = cosZ * sinX * sinY - sinZ * cosY;
    m_matrix[4] = cosZ * cosX;
    m_matrix[5] = sinZ * sinY + cosZ * sinX * cosY;
    m_matrix[6] = cosX * sinY;
    m_matrix[7] = -sinX;
    m_matrix[8] = cosX * cosY;

    NSEA_MAT3 rotCopy;
    rotCopy.m[0] = m_matrix[0];
    rotCopy.m[1] = m_matrix[3];
    rotCopy.m[2] = m_matrix[6];
    rotCopy.m[3] = m_matrix[1];
    rotCopy.m[4] = m_matrix[4];
    rotCopy.m[5] = m_matrix[7];
    rotCopy.m[6] = m_matrix[2];
    rotCopy.m[7] = m_matrix[5];
    rotCopy.m[8] = m_matrix[8];

    CVECTOR tmpVec;
    vec.x = -1.0f;
    vec.y = 0.0f;
    vec.z = -invTan;
    Mat3MulVec(&tmpVec, &rotCopy, &vec);
    m_planes[0] = tmpVec;
    vec.x = 1.0f;
    vec.y = 0.0f;
    vec.z = -invTan;
    Mat3MulVec(&tmpVec, &rotCopy, &vec);
    m_planes[1] = tmpVec;
    vec.x = 0.0f;
    vec.y = 1.0f;
    vec.z = -aspect;
    Mat3MulVec(&tmpVec, &rotCopy, &vec);
    m_planes[2] = tmpVec;
    vec.x = 0.0f;
    vec.y = -1.0f;
    vec.z = -aspect;
    Mat3MulVec(&tmpVec, &rotCopy, &vec);
    m_planes[3] = tmpVec;
    vec.x = 0.0f;
    vec.y = 0.0f;
    vec.z = -1.0f;
    Mat3MulVec(&tmpVec, &rotCopy, &vec);
    m_planes[4] = tmpVec;

    memcpy(m_matrix, Mat3MulMat(&work, &mscale, (const NSEA_MAT3 *)m_matrix), sizeof(work));

    CVECTOR cellAxisX;
    CVECTOR cellAxisZ;
    CVECTOR originDelta;
    vec.x = m_cellScale;
    vec.y = 0.0f;
    vec.z = 0.0f;
    cellAxisX = *Mat3MulVec(&tmpVec, (const NSEA_MAT3 *)m_matrix, &vec);
    vec.x = 0.0f;
    vec.y = 0.0f;
    vec.z = m_cellScale;
    cellAxisZ = *Mat3MulVec(&tmpVec, (const NSEA_MAT3 *)m_matrix, &vec);
    vec.x = m_origin.x - m_cam.x;
    vec.y = m_origin.y - m_cam.y;
    vec.z = m_origin.z - m_cam.z;
    originDelta = *Mat3MulVec(&tmpVec, (const NSEA_MAT3 *)m_matrix, &vec);

    m_inv[6] = cellAxisX.y * cellAxisZ.z - cellAxisX.z * cellAxisZ.y;
    m_inv[7] = cellAxisX.z * cellAxisZ.x - cellAxisZ.z * cellAxisX.x;
    m_inv[8] = cellAxisZ.y * cellAxisX.x - cellAxisX.y * cellAxisZ.x;
    m_inv[0] = originDelta.z * cellAxisZ.y - cellAxisZ.z * originDelta.y;
    m_inv[1] = cellAxisZ.z * originDelta.x - originDelta.z * cellAxisZ.x;
    m_inv[2] = originDelta.y * cellAxisZ.x - cellAxisZ.y * originDelta.x;
    m_inv[3] = cellAxisX.z * originDelta.y - cellAxisX.y * originDelta.z;
    m_inv[4] = originDelta.z * cellAxisX.x - cellAxisX.z * originDelta.x;
    m_inv[5] = cellAxisX.y * originDelta.x - originDelta.y * cellAxisX.x;

    float invDet = 1.0f / (originDelta.x * m_inv[6] + originDelta.y * m_inv[7] + originDelta.z * m_inv[8]);
    m_inv[0] *= invDet;
    m_inv[1] *= invDet;
    m_inv[2] *= invDet;
    m_inv[3] *= invDet;
    m_inv[4] *= invDet;
    m_inv[5] *= invDet;
    m_inv[6] *= invDet;
    m_inv[7] *= invDet;
    m_inv[8] *= invDet;
}

float NSEA::CalcDistanceFactor(CVECTOR point)
{
    CVECTOR local(point.x - m_cam.x, point.y - m_cam.y, point.z - m_cam.z);
    CVECTOR in = local;
    CVECTOR p = *Mat3MulVec(&local, (const NSEA_MAT3 *)m_matrix, &in);
    float invW = 1.0f / p.z;
    local.x = p.x * invW;
    local.y = p.y * invW;
    invW = invW * p.z;
    float denom = local.x * m_inv[6] + local.y * m_inv[7] + invW * m_inv[8];
    double invDenomSq = 1.0f / (denom * denom);
    float jacobian00 =
        (denom * m_inv[0] - (local.x * m_inv[0] + local.y * m_inv[1] + invW * m_inv[2]) * m_inv[6]) * invDenomSq;
    float jacobian01 =
        (denom * m_inv[1] - (local.x * m_inv[0] + local.y * m_inv[1] + invW * m_inv[2]) * m_inv[7]) * invDenomSq;
    float jacobian10 =
        (denom * m_inv[3] - (local.x * m_inv[3] + local.y * m_inv[4] + invW * m_inv[5]) * m_inv[6]) * invDenomSq;
    float jacobian11 =
        (denom * m_inv[4] - (local.x * m_inv[3] + local.y * m_inv[4] + invW * m_inv[5]) * m_inv[7]) * invDenomSq;
    return jacobian00 * jacobian00 + jacobian01 * jacobian01 + jacobian10 * jacobian10 + jacobian11 * jacobian11;
}

void NSEA::UpdateLodLevels(CVECTOR min, CVECTOR max)
{
    float minFactor = CalcDistanceFactor(MakeVec(min.x, m_origin.y, min.z));
    float maxFactor;
    float factor;
    maxFactor = minFactor;
    factor = CalcDistanceFactor(MakeVec(max.x, m_origin.y, min.z));
    if (factor > maxFactor)
    {
        maxFactor = factor;
    }
    else if (factor < minFactor)
    {
        minFactor = factor;
    }
    factor = CalcDistanceFactor(MakeVec(min.x, m_origin.y, max.z));
    if (factor > maxFactor)
    {
        maxFactor = factor;
    }
    else if (factor < minFactor)
    {
        minFactor = factor;
    }
    factor = CalcDistanceFactor(MakeVec(max.x, m_origin.y, max.z));
    if (factor > maxFactor)
    {
        maxFactor = factor;
    }
    else if (factor < minFactor)
    {
        minFactor = factor;
    }
    double ln2 = log(2.0);
    int maxLevel = (int)(log(maxFactor * 100.0f) * 0.5 / ln2);
    m_lodMax = maxLevel;
    if (maxLevel < 0)
        m_lodMax = 0;
    int minLevel = (int)(log(minFactor * 100.0f) * 0.5 / ln2);
    m_lodMin = minLevel;
    if (minLevel < 0)
        m_lodMin = 0;
}

int NSEA::TestPoint(CVECTOR p)
{
    int flags = 0;
    if (((p - m_cam) | m_planes[4]) > 0.0f)
        flags = 0x10;
    if (((p - m_cam) | m_planes[0]) > 0.0f)
        flags |= 1;
    if (((p - m_cam) | m_planes[1]) > 0.0f)
        flags |= 2;
    if (((p - m_cam) | m_planes[2]) > 0.0f)
        flags |= 4;
    if (((p - m_cam) | m_planes[3]) > 0.0f)
        flags |= 8;
    return flags;
}

int NSEA::TestBox(CVECTOR min, CVECTOR max)
{
    int result = TestPoint(MakeVec(min.x, min.y, min.z));
    int all = (unsigned char)result;
    int corner;
    corner = TestPoint(MakeVec(min.x, max.y, min.z));
    all &= corner;
    result |= corner;
    corner = TestPoint(MakeVec(max.x, min.y, min.z));
    all &= corner;
    result |= corner;
    corner = TestPoint(MakeVec(max.x, max.y, min.z));
    all &= corner;
    result |= corner;
    corner = TestPoint(MakeVec(min.x, min.y, max.z));
    all &= corner;
    result |= corner;
    corner = TestPoint(MakeVec(min.x, max.y, max.z));
    all &= corner;
    result |= corner;
    corner = TestPoint(MakeVec(max.x, min.y, max.z));
    all &= corner;
    result |= corner;
    corner = TestPoint(MakeVec(max.x, max.y, max.z));
    all &= corner;
    result |= corner;
    if (all != 0)
        return -1;
    return result;
}

// ---------------------------------------------------------------------------
// Quadtree visibility / LOD map.
// ---------------------------------------------------------------------------

void NSEA::BuildQuadtree(int x, int y, int level, int visible)
{
    int cells = m_gridSize >> level;
    float step = (float)cells * m_cellScale;
    CVECTOR min = MakeVec((float)x * step, m_lods[3].m_minHeight, (float)y * step) + m_origin;
    CVECTOR max = min + CVECTOR(step, m_lods[3].m_maxHeight - m_lods[3].m_minHeight, step);
    if (visible)
    {
        visible = TestBox(min, max);
        if (visible == -1)
        {
            m_heightMap[level][x + (y << level)] = 0xfd;
            return;
        }
    }
    UpdateLodLevels(min, max);
    if ((visible & 0x10) != 0)
        m_lodMin = 0;
    if ((cells >> m_lodMin) <= m_lodLimit
        && (cells == m_minGrid || (cells >> m_lodMax) < 2 || m_lodMax - m_lodMin <= 1))
    {
        while ((1 << (m_lodMin + 1)) > cells)
            m_lodMin = m_lodMin - 1;
        m_heightMap[level][x + (y << level)] = (byte)m_lodMin;
        return;
    }
    m_heightMap[level][x + (y << level)] = 0xfe;
    x <<= 1;
    y <<= 1;
    ++level;
    BuildQuadtree(x, y, level, visible);
    BuildQuadtree(x + 1, y, level, visible);
    BuildQuadtree(x, y + 1, level, visible);
    BuildQuadtree(x + 1, y + 1, level, visible);
}

char NSEA::NeighborBottom(int x, int y, int level)
{
    char result = (char)m_heightMap[level][(y << level) + x];
    if (result == -2)
    {
        x <<= 1;
        y <<= 1;
        ++level;
        byte firstChild = NeighborBottom(x, y, level);
        byte secondChild = NeighborBottom(x + 1, y, level);
        return (firstChild == secondChild) ? firstChild : 0xff;
    }
    while (result == -1)
    {
        x >>= 1;
        y >>= 1;
        --level;
        result = (char)m_heightMap[level][(y << level) + x];
    }
    return result;
}

char NSEA::NeighborTop(int x, int y, int level)
{
    char result = (char)m_heightMap[level][(y << level) + x];
    if (result == -2)
    {
        x <<= 1;
        y <<= 1;
        ++level;
        byte firstChild = NeighborTop(x, y + 1, level);
        byte secondChild = NeighborTop(x + 1, y + 1, level);
        return (firstChild == secondChild) ? firstChild : 0xff;
    }
    while (result == -1)
    {
        x >>= 1;
        y >>= 1;
        --level;
        result = (char)m_heightMap[level][(y << level) + x];
    }
    return result;
}

char NSEA::NeighborLeft(int x, int y, int level)
{
    char result = (char)m_heightMap[level][(y << level) + x];
    if (result == -2)
    {
        x <<= 1;
        y <<= 1;
        ++level;
        byte firstChild = NeighborLeft(x + 1, y, level);
        byte secondChild = NeighborLeft(x + 1, y + 1, level);
        return (firstChild == secondChild) ? firstChild : 0xff;
    }
    while (result == -1)
    {
        x >>= 1;
        y >>= 1;
        --level;
        result = (char)m_heightMap[level][(y << level) + x];
    }
    return result;
}

char NSEA::NeighborRight(int x, int y, int level)
{
    char result = (char)m_heightMap[level][(y << level) + x];
    if (result == -2)
    {
        x <<= 1;
        y <<= 1;
        ++level;
        byte firstChild = NeighborRight(x, y, level);
        byte secondChild = NeighborRight(x, y + 1, level);
        return (firstChild == secondChild) ? firstChild : 0xff;
    }
    while (result == -1)
    {
        x >>= 1;
        y >>= 1;
        --level;
        result = (char)m_heightMap[level][(y << level) + x];
    }
    return result;
}

char NSEA::NeighborBottomLeft(int x, int y, int level)
{
    char result = (char)m_heightMap[level][(y << level) + x];
    while (result == -2)
    {
        y <<= 1;
        x = (x << 1) + 1;
        ++level;
        result = (char)m_heightMap[level][(y << level) + x];
    }
    if (result == -1)
    {
        do
        {
            y >>= 1;
            x >>= 1;
            --level;
            result = (char)m_heightMap[level][(y << level) + x];
        } while (result == -1);
    }
    return result;
}

char NSEA::NeighborBottomRight(int x, int y, int level)
{
    char result = (char)m_heightMap[level][(y << level) + x];
    while (result == -2)
    {
        y <<= 1;
        x <<= 1;
        ++level;
        result = (char)m_heightMap[level][(y << level) + x];
    }
    if (result == -1)
    {
        do
        {
            x >>= 1;
            y >>= 1;
            --level;
            result = (char)m_heightMap[level][(y << level) + x];
        } while (result == -1);
    }
    return result;
}

char NSEA::NeighborTopLeft(int x, int y, int level)
{
    char result = (char)m_heightMap[level][(y << level) + x];
    while (result == -2)
    {
        y = (y << 1) + 1;
        x = (x << 1) + 1;
        ++level;
        result = (char)m_heightMap[level][(y << level) + x];
    }
    if (result == -1)
    {
        do
        {
            x >>= 1;
            y >>= 1;
            --level;
            result = (char)m_heightMap[level][(y << level) + x];
        } while (result == -1);
    }
    return result;
}

char NSEA::NeighborTopRight(int x, int y, int level)
{
    char result = (char)m_heightMap[level][(y << level) + x];
    while (result == -2)
    {
        y = (y << 1) + 1;
        x <<= 1;
        ++level;
        result = (char)m_heightMap[level][(y << level) + x];
    }
    if (result == -1)
    {
        do
        {
            y >>= 1;
            x >>= 1;
            --level;
            result = (char)m_heightMap[level][(y << level) + x];
        } while (result == -1);
    }
    return result;
}

// Walk the quadtree and emit one mesh patch for every leaf.
void NSEA::GeneratePatch(int x, int y, int level)
{
    unsigned char cell = m_heightMap[level][((unsigned int)y << level) + x];
    if (cell == 0xfd)
        return;
    int rowOffset = (unsigned int)y << level;

    if (cell != 0xfe)
    {
        int size = m_gridSize >> level;
        int dim = 1 << level;
        int px = x * size;
        int py = y * size;
        int flags = 0;
        if (y > 0)
        {
            int neighbor = (unsigned char)NeighborTop(x, y - 1, level);
            if (neighbor == 0xff)
                goto subdivide;
            if (neighbor != 0xfd && neighbor > cell)
                flags = 0x200;
        }
        else
        {
            flags = 0x2000;
        }
        if (y < dim - 1)
        {
            int neighbor = (unsigned char)NeighborBottom(x, y + 1, level);
            if (neighbor == 0xff)
                goto subdivide;
            if (neighbor != 0xfd && neighbor > cell)
                flags |= 0x100;
        }
        else
        {
            flags |= 0x1000;
        }
        if (x > 0)
        {
            int neighbor = (unsigned char)NeighborLeft(x - 1, y, level);
            if (neighbor == 0xff)
                goto subdivide;
            if (neighbor != 0xfd && neighbor > cell)
                flags |= 0x400;
        }
        else
        {
            flags |= 0x4000;
        }
        if (x < dim - 1)
        {
            int neighbor = (unsigned char)NeighborRight(x + 1, y, level);
            if (neighbor == 0xff)
                goto subdivide;
            if (neighbor != 0xfd && neighbor > cell)
                flags |= 0x800;
        }
        else
        {
            flags |= 0x8000;
        }
        if (x > 0 && y > 0)
        {
            int neighbor = (unsigned char)NeighborTopLeft(x - 1, y - 1, level);
            if (neighbor != 0xfd)
            {
                int diff = neighbor - cell;
                if (diff > 1)
                    flags |= 2;
                if (diff > 0)
                    flags |= 0x20;
            }
        }
        if (x < dim - 1 && y > 0)
        {
            int neighbor = (unsigned char)NeighborTopRight(x + 1, y - 1, level);
            if (neighbor != 0xfd)
            {
                int diff = neighbor - cell;
                if (diff > 1)
                    flags |= 8;
                if (diff > 0)
                    flags |= 0x80;
            }
        }
        if (x > 0 && y < dim - 1)
        {
            int neighbor = (unsigned char)NeighborBottomLeft(x - 1, y + 1, level);
            if (neighbor != 0xfd)
            {
                int diff = neighbor - cell;
                if (diff > 1)
                    flags |= 1;
                if (diff > 0)
                    flags |= 0x10;
            }
        }
        if (x < dim - 1 && y < dim - 1)
        {
            int neighbor = (unsigned char)NeighborBottomRight(x + 1, y + 1, level);
            if (neighbor != 0xfd)
            {
                int diff = neighbor - cell;
                if (diff > 1)
                    flags |= 4;
                if (diff > 0)
                    flags |= 0x40;
            }
        }
        BuildPatch(px, py, size, cell, flags);
        return;

subdivide:
        y <<= 1;
        m_heightMap[level][rowOffset + x] = 0xfe;
        x <<= 1;
        ++level;
        byte *next = m_heightMap[level];
        next[(y << level) + x] = cell;
        next[(y << level) + x + 1] = cell;
        next[((y + 1) << level) + x] = cell;
        next[((y + 1) << level) + x + 1] = cell;
        GeneratePatch(x, y, level);
        GeneratePatch(x + 1, y, level);
        GeneratePatch(x, y + 1, level);
        GeneratePatch(x + 1, y + 1, level);
        return;
    }
    else
    {
        x <<= 1;
        y <<= 1;
        ++level;
        GeneratePatch(x, y, level);
        GeneratePatch(x + 1, y, level);
        GeneratePatch(x, y + 1, level);
        GeneratePatch(x + 1, y + 1, level);
        return;
    }
}

// ---------------------------------------------------------------------------
// Vertex colour / environment mapping.
// ---------------------------------------------------------------------------

void NSEA::ColorizeVertices()
{
    NSEA_VERTEX *v = m_mesh.m_vertices;
    while (v < m_mesh.m_vertices + m_mesh.m_vertexCount)
    {
        CVECTOR vdir = MakeVec(v->pos.x - m_cam.x, v->pos.y - m_cam.y, v->pos.z - m_cam.z);
        float dist = (float)sqrt(~vdir);
        vdir = vdir / dist;
        CVECTOR n(v->normal.x, v->normal.y, v->normal.z);
        float nlen = (float)sqrt(n.x * n.x + n.y * n.y + n.z * n.z);
        CVECTOR divTmp;
        CVECTOR nn = *Vec3Div(&divTmp, &n, nlen);
        float nd = -(nn | vdir);
        CVECTOR refl = nn * (nd + nd) + vdir;
        float refractedCos = (float)sqrt((nd * nd - 1.0f) * 0.5625f + 1.0f);
        float fresnelP = (nd - refractedCos * 0.75f) / (refractedCos * 0.75f + nd);
        float fresnelS = (nd * 0.75f - refractedCos) / (nd * 0.75f + refractedCos);
        float reflectance = (fresnelS * fresnelS + fresnelP * fresnelP) * 0.25f;
        int gray = (int)(reflectance * 255.0f);
        v->diffuse = (dword)(gray | ((gray | (gray << 8)) << 8));
        CVECTOR setTmp;
        CVECTOR tmp = *Vec3Set(&setTmp, (1.0f - reflectance) * g_deadVecA.x, (1.0f - reflectance) * g_deadVecA.y,
                               (1.0f - reflectance) * g_deadVecA.z);
        CVECTOR color;
        color.Copy(&tmp);
        int fog = (int)(exp(-0.01f * dist) * 255.0);
        int red = (int)(color.x * 255.0f);
        int green = (int)(color.y * 255.0f);
        int blue = (int)(color.z * 255.0f);
        v->specular = ((dword)fog << 24) | ((dword)red << 16) | ((dword)green << 8) | (dword)blue;
        float reflectDenom = refl.y + 1.0f;
        v->u = (refl.x / reflectDenom + 1.0f) * 0.5f;
        v->v = (refl.z / reflectDenom + 1.0f) * 0.5f;
        ++v;
    }
}

// ---------------------------------------------------------------------------
// Patch vertex assembly (0x10003320, 0x38B0, 0x3B10, 0x3DA0).
// ---------------------------------------------------------------------------

void NSEA::FillPatchVertices(NSEA_VERTEX *verts, int x0, int z0, int cells, int lod)
{
    float step = (float)(1 << lod) * m_cellScale;
    float z = (float)z0 * step + m_origin.z;
    if (cells >= 0)
    {
        NSEA_VERTEX *p = verts;
        int rows = cells + 1;
        float startX = (float)x0 * step + m_origin.x;
        int r = rows;
        do
        {
            float x = startX;
            int c = rows;
            do
            {
                p->normal.z = 0.0f;
                p->pos.x = x;
                p->pos.y = m_origin.y;
                p->normal.x = 0.0f;
                p->pos.z = z;
                p->normal.y = m_cellScale;
                x += step;
                ++p;
            } while (--c);
            z += step;
        } while (--r);
    }

    int layer = 0;
    int level = lod;
    NSEA_GRID_CELL **gridBase = &m_lods[0].m_grids[0];
    NSEA_GRID_CELL **gridLevel = &m_lods[0].m_grids[lod];
    do
    {
        if (lod < layer + 5)
        {
            NSEA_VERTEX *p = verts;
            if (lod >= layer)
            {
                int dim = m_baseGrid >> level;
                NSEA_GRID_CELL *grid = *gridLevel;
                int endZ = z0 + cells;
                if (z0 <= endZ)
                {
                    int endX = x0 + cells;
                    int row = z0;
                    do
                    {
                        int col = x0;
                        do
                        {
                            NSEA_GRID_CELL *cell = &grid[(row & (dim - 1)) * dim + (col & (dim - 1))];
                            p->pos.y += cell->m_height.m_re;
                            p->normal.x += cell->m_normal.m_re;
                            p->normal.z += cell->m_normal.m_im;
                            ++p;
                            ++col;
                        } while (col <= endX);
                        ++row;
                    } while (row <= endZ);
                }
            }
            else
            {
                int shift = layer - lod;
                int factor = 1 << shift;
                int count = cells >> shift;
                int dim = m_baseGrid;
                NSEA_GRID_CELL *grid = *gridBase;
                int startX = x0 >> shift;
                int startZ = z0 >> shift;
                int endZ = startZ + count;
                int endX = startX + count;
                float inv = 1.0f / (float)factor;
                float heightStep;
                float normalXStep;
                float normalZStep;
                int row = startZ;
                if (startZ < endZ)
                {
                    do
                    {
                        int rowBase = (row & (dim - 1)) * dim;
                        int nextBase = ((row + 1) & (dim - 1)) * dim;
                        int col = startX;
                        if (col < endX)
                        {
                            do
                            {
                                int c0 = col & (dim - 1);
                                NSEA_GRID_CELL *n00 = &grid[rowBase + c0];
                                float h0 = n00->m_height.m_re;
                                float dh0 = (grid[nextBase + c0].m_height.m_re - h0) * inv;
                                float nx0 = n00->m_normal.m_re;
                                float dnx0 = (grid[nextBase + c0].m_normal.m_re - nx0) * inv;
                                float nz0 = n00->m_normal.m_im;
                                ++col;
                                int c1 = col & (dim - 1);
                                NSEA_GRID_CELL *n01 = &grid[rowBase + c1];
                                float h1 = n01->m_height.m_re;
                                heightStep = (grid[nextBase + c1].m_height.m_re - h1) * inv;
                                float nx1 = n01->m_normal.m_re;
                                normalXStep = (grid[nextBase + c1].m_normal.m_re - nx1) * inv;
                                float nz1 = n01->m_normal.m_im;
                                normalZStep = (grid[nextBase + c1].m_normal.m_im - nz1) * inv;
                                if (factor > 0)
                                {
                                    for (int rr = 0; rr < factor; ++rr)
                                    {
                                        float hc = h0;
                                        float nxc = nx0;
                                        float nzc = nz0;
                                        for (int cc = 0; cc < factor; ++cc)
                                        {
                                            p->pos.y += hc;
                                            p->normal.x += nxc;
                                            p->normal.z += nzc;
                                            ++p;
                                            hc = (h1 - h0) * inv + hc;
                                            nxc = (nx1 - nx0) * inv + nxc;
                                            nzc = nzc + (nz1 - nz0) * inv;
                                        }
                                        h0 += dh0;
                                        h1 += heightStep;
                                        nx0 += dnx0;
                                        nx1 += normalXStep;
                                        nz0 += dnx0;
                                        nz1 += normalZStep;
                                        p += (cells + 1) - factor;
                                    }
                                }
                                p += factor - ((cells + 1) << shift);
                            } while (col < endX);
                        }
                        {
                            NSEA_GRID_CELL *node = &grid[(row & (dim - 1)) * dim + (col & (dim - 1))];
                            float h = node->m_height.m_re;
                            float nx = node->m_normal.m_re;
                            float nz = node->m_normal.m_im;
                            if (factor > 0)
                            {
                                for (int rr = 0; rr < factor; ++rr)
                                {
                                    p->pos.y += h;
                                    p->normal.x += nx;
                                    p->normal.z += nz;
                                    h += heightStep;
                                    nx += normalXStep;
                                    nz += normalZStep;
                                    p += cells + 1;
                                }
                            }
                        }
                        ++row;
                        p += 1 - (cells + 1);
                    } while (row < endZ);
                }
                int col = startX;
                if (col < endX)
                {
                    int rowBase = (row & (dim - 1)) * dim;
                    do
                    {
                        NSEA_GRID_CELL *n0 = &grid[rowBase + (col & (dim - 1))];
                        ++col;
                        NSEA_GRID_CELL *n1 = &grid[rowBase + (col & (dim - 1))];
                        float h0 = n0->m_height.m_re;
                        float dh = (n1->m_height.m_re - h0) * inv;
                        float nx0 = n0->m_normal.m_re;
                        float dnx = (n1->m_normal.m_re - nx0) * inv;
                        float nz0 = n0->m_normal.m_im;
                        float dnz = (n1->m_normal.m_im - nz0) * inv;
                        if (factor > 0)
                        {
                            for (int rr = 0; rr < factor; ++rr)
                            {
                                p->pos.y += h0;
                                p->normal.x += nx0;
                                p->normal.z += nz0;
                                ++p;
                                h0 += dh;
                                nx0 += dnx;
                                nz0 += dnz;
                            }
                        }
                    } while (col < endX);
                }
                NSEA_GRID_CELL *node = &grid[(row & (dim - 1)) * dim + (col & (dim - 1))];
                p->pos.y += node->m_height.m_re;
                p->normal.x += node->m_normal.m_re;
                p->normal.z += node->m_normal.m_im;
            }
        }
        ++layer;
        --level;
        gridBase += sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *);
        gridLevel += sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *) - 1;
    } while (layer < 4);
}

void NSEA::AddRowCorrection(NSEA_VERTEX *verts, int x, int z, int cells, int lod)
{
    NSEA_VERTEX *p = verts;
    if (cells >= 0)
    {
        for (int i = 0; i <= cells; ++i)
        {
            p->pos.y = m_origin.y;
            p->normal.z = 0.0f;
            p->normal.x = 0.0f;
            p += 2;
        }
    }
    int level = lod;
    int layer = 0;
    NSEA_GRID_CELL **gridBase = &m_lods[0].m_grids[0];
    NSEA_GRID_CELL **gridLevel = &m_lods[0].m_grids[lod];
    NSEA_GRID_CELL *grid;
    int col;
    do
    {
        p = verts;
        if (lod < layer + 5)
        {
            if (lod >= layer)
            {
                grid = *gridLevel;
                int dim = m_baseGrid >> level;
                int mask = dim - 1;
                if (x <= x + cells)
                {
                    col = x;
                    while (col <= x + cells)
                    {
                        p->pos.y += grid[(col & mask) + (z & mask) * dim].m_height.m_re;
                        p->normal.x += grid[(col & mask) + (z & mask) * dim].m_normal.m_re;
                        p->normal.z += grid[(col & mask) + (z & mask) * dim].m_normal.m_im;
                        p += 2;
                        ++col;
                    }
                }
            }
            else
            {
                grid = *gridBase;
                int shift = layer - lod;
                int factor = 1 << shift;
                int startZ = z >> shift;
                int startX = x >> shift;
                float inv = 1.0f / (float)factor;
                col = startX;
                if (startX < startX + (cells >> shift))
                {
                    do
                    {
                        float h =
                            grid[(startZ & (m_baseGrid - 1)) * m_baseGrid + (col & (m_baseGrid - 1))].m_height.m_re;
                        float dh = (grid[(startZ & (m_baseGrid - 1)) * m_baseGrid + ((col + 1) & (m_baseGrid - 1))]
                                        .m_height.m_re
                                    - h)
                                   * inv;
                        float nx =
                            grid[(startZ & (m_baseGrid - 1)) * m_baseGrid + (col & (m_baseGrid - 1))].m_normal.m_re;
                        float dnx = (grid[(startZ & (m_baseGrid - 1)) * m_baseGrid + ((col + 1) & (m_baseGrid - 1))]
                                         .m_normal.m_re
                                     - nx)
                                    * inv;
                        float nz =
                            grid[(startZ & (m_baseGrid - 1)) * m_baseGrid + (col & (m_baseGrid - 1))].m_normal.m_im;
                        float dnz = (grid[(startZ & (m_baseGrid - 1)) * m_baseGrid + ((col + 1) & (m_baseGrid - 1))]
                                         .m_normal.m_im
                                     - nz)
                                    * inv;
                        if (factor > 0)
                        {
                            int k = factor;
                            do
                            {
                                p->pos.y += h;
                                p->normal.x += nx;
                                p->normal.z += nz;
                                p += 2;
                                h += dh;
                                nx += dnx;
                                nz += dnz;
                            } while (--k);
                        }
                        ++col;
                    } while (col < startX + (cells >> shift));
                }
                p->pos.y += grid[(startZ & (m_baseGrid - 1)) * m_baseGrid + (col & (m_baseGrid - 1))].m_height.m_re;
                p->normal.x += grid[(startZ & (m_baseGrid - 1)) * m_baseGrid + (col & (m_baseGrid - 1))].m_normal.m_re;
                p->normal.z += grid[(startZ & (m_baseGrid - 1)) * m_baseGrid + (col & (m_baseGrid - 1))].m_normal.m_im;
            }
        }
        ++layer;
        gridLevel += sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *) - 1;
        --level;
        gridBase += sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *);
    } while (layer < 4);
}
void NSEA::AddColumnCorrection(NSEA_VERTEX *verts, int x, int z, int cells, int lod)
{
    NSEA_VERTEX *p = verts;
    int stride = cells * 4 + 2;
    if (cells >= 0)
    {
        int n = cells + 1;
        do
        {
            p->pos.y = m_origin.y;
            p->normal.z = 0.0f;
            p->normal.x = 0.0f;
            p += stride;
        } while (--n);
    }
    int level = lod;
    int layer = 0;
    NSEA_GRID_CELL **gridBase = &m_lods[0].m_grids[0];
    NSEA_GRID_CELL **gridLevel = &m_lods[0].m_grids[lod];
    NSEA_GRID_CELL *grid;
    do
    {
        p = verts;
        if (lod < layer + 5)
        {
            if (lod >= layer)
            {
                grid = *gridLevel;
                int dim = m_baseGrid >> level;
                int endZ = z + cells;
                for (int row = z; row <= endZ; ++row)
                {
                    p->pos.y += grid[(row & (dim - 1)) * dim + (x & (dim - 1))].m_height.m_re;
                    p->normal.x += grid[(row & (dim - 1)) * dim + (x & (dim - 1))].m_normal.m_re;
                    p->normal.z += grid[(row & (dim - 1)) * dim + (x & (dim - 1))].m_normal.m_im;
                    p += stride;
                }
            }
            else
            {
                grid = *gridBase;
                int shift = layer - lod;
                int startZ = z >> shift;
                int row = startZ;
                int endZ = startZ + (cells >> shift);
                int dim = m_baseGrid;
                int mask = dim - 1;
                int factor = 1 << shift;
                int startX = x >> shift;
                float inv = 1.0f / (float)factor;
                while (row < endZ)
                {
                        NSEA_GRID_CELL *n0 = &grid[(row & mask) * dim + (startX & mask)];
                        NSEA_GRID_CELL *n1 = &grid[((row + 1) & mask) * dim + (startX & mask)];
                        float h = n0->m_height.m_re;
                        float dh = (n1->m_height.m_re - h) * inv;
                        float nx = n0->m_normal.m_re;
                        float dnx = (n1->m_normal.m_re - nx) * inv;
                        float nz = n0->m_normal.m_im;
                        float dnz = (n1->m_normal.m_im - nz) * inv;
                        if (factor > 0)
                        {
                            int k = factor;
                            do
                            {
                                p->pos.y += h;
                                p->normal.x += nx;
                                p->normal.z += nz;
                                p += stride;
                                h += dh;
                                nx += dnx;
                                nz += dnz;
                            } while (--k);
                        }
                        ++row;
                }
                NSEA_GRID_CELL *end = &grid[(row & mask) * dim + (startX & mask)];
                p->pos.y += end->m_height.m_re;
                p->normal.x += end->m_normal.m_re;
                p->normal.z += end->m_normal.m_im;
            }
        }
        ++layer;
        gridLevel += sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *) - 1;
        --level;
        gridBase += sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *);
    } while (layer < 4);
}

void NSEA::AddCornerVertex(NSEA_VERTEX *vert, int x, int z, int lod)
{
    vert->pos.y = m_origin.y;
    vert->normal.z = 0.0f;
    vert->normal.x = 0.0f;
    int layer = 0;
    int level = lod;
    NSEA_GRID_CELL **gridBase = &m_lods[0].m_grids[0];
    NSEA_GRID_CELL **gridLevel = &m_lods[0].m_grids[lod];
    NSEA_GRID_CELL *grid;
    do
    {
        if (lod < layer + 5)
        {
            if (lod >= layer)
            {
                grid = *gridLevel;
                int dim = m_baseGrid >> level;
                int mask = dim - 1;
                float height = grid[(mask & x) + (mask & z) * dim].m_height.m_re;
                vert->pos.y += height;
                vert->normal.x += grid[(mask & x) + (mask & z) * dim].m_normal.m_re;
                vert->normal.z += grid[(mask & x) + (mask & z) * dim].m_normal.m_im;
            }
            else
            {
                grid = *gridBase;
                int dim = m_baseGrid;
                int shift = layer - lod;
                int xs = x >> shift;
                int zs = z >> shift;
                int mask = dim - 1;
                float height = grid[(mask & xs) + (mask & zs) * dim].m_height.m_re;
                vert->pos.y += height;
                vert->normal.x += grid[(mask & xs) + (mask & zs) * dim].m_normal.m_re;
                vert->normal.z += grid[(mask & xs) + (mask & zs) * dim].m_normal.m_im;
            }
        }
        ++layer;
        gridLevel += sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *) - 1;
        --level;
        gridBase += sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *);
    } while (layer < 4);
}

// ---------------------------------------------------------------------------
// One render patch: vertices, boundary corrections, triangle list, colours
// and submission to SERVICE::DrawMesh.
// ---------------------------------------------------------------------------

void NSEA::BuildPatch(int x, int y, int size, int lod, int flags)
{
    int cells = size >> lod;
    int x0 = x >> lod;
    int z0 = y >> lod;
    int rowLen = cells + 1;

    FillPatchVertices(m_mesh.m_vertices, x0, z0, cells, lod);
    if (flags & 0x200)
        AddRowCorrection(m_mesh.m_vertices, x0 >> 1, z0 >> 1, cells >> 1, lod + 1);
    if (flags & 0x400)
        AddColumnCorrection(m_mesh.m_vertices, x0 >> 1, z0 >> 1, cells >> 1, lod + 1);
    if (flags & 0x100)
        AddRowCorrection(m_mesh.m_vertices + cells * rowLen, x0 >> 1, (z0 + cells) >> 1, cells >> 1, lod + 1);
    if (flags & 0x800)
        AddColumnCorrection(m_mesh.m_vertices + rowLen - 1, (x0 + cells) >> 1, z0 >> 1, cells >> 1, lod + 1);

    if (flags & 2)
        AddCornerVertex(m_mesh.m_vertices, x0 >> 2, z0 >> 2, lod + 2);
    else if (flags & 0x20)
        AddCornerVertex(m_mesh.m_vertices, x0 >> 1, z0 >> 1, lod + 1);
    if (flags & 8)
        AddCornerVertex(m_mesh.m_vertices + rowLen - 1, (x0 + cells) >> 2, z0 >> 2, lod + 2);
    else if (flags & 0x80)
        AddCornerVertex(m_mesh.m_vertices + rowLen - 1, (x0 + cells) >> 1, z0 >> 1, lod + 1);
    if (flags & 1)
        AddCornerVertex(m_mesh.m_vertices + cells * rowLen, x0 >> 2, (z0 + cells) >> 2, lod + 2);
    else if (flags & 0x10)
        AddCornerVertex(m_mesh.m_vertices + cells * rowLen, x0 >> 1, (z0 + cells) >> 1, lod + 1);
    if (flags & 4)
        AddCornerVertex(m_mesh.m_vertices + rowLen * rowLen - 1, (x0 + cells) >> 2, (z0 + cells) >> 2, lod + 2);
    else if (flags & 0x40)
        AddCornerVertex(m_mesh.m_vertices + rowLen * rowLen - 1, (x0 + cells) >> 1, (z0 + cells) >> 1, lod + 1);

    NSEA_TRI *t = m_mesh.m_triangles;

    // Interior grid quads.
    if (1 < cells - 1)
    {
        int r = 1;
        int base = rowLen;
        do
        {
            int c = 1;
            do
            {
                if ((((c + x0) ^ (r + z0)) & 1) == 0)
                {
                    int nextRowBase = base + rowLen;
                    t->a = c + base;
                    t->b = c + 1 + base;
                    t->c = nextRowBase + 1 + c;
                    t->texture = m_material;
                    ++t;
                    t->a = nextRowBase + 1 + c;
                    t->b = nextRowBase + c;
                    t->c = c + base;
                    t->texture = m_material;
                    ++t;
                }
                else
                {
                    int topRight = c + 1 + base;
                    t->b = c + base;
                    int bottomLeft = base + rowLen + c;
                    t->a = topRight;
                    t->c = bottomLeft;
                    t->texture = m_material;
                    ++t;
                    t->a = bottomLeft;
                    t->b = base + rowLen + 1 + c;
                    t->c = topRight;
                    t->texture = m_material;
                    ++t;
                }
                ++c;
            } while (c < cells - 1);
            ++r;
            base += rowLen;
        } while (r < cells - 1);
    }

    int half = cells >> 1;

    // Top edge band.
    if ((flags & 0x200) == 0)
    {
        if (half > 0)
        {
            int topOdd = 1;
            int innerOdd = cells;
            int cnt = half;
            do
            {
                innerOdd += 2;
                int topEven = (1 - rowLen) + innerOdd;
                t->a = innerOdd;
                t->c = topOdd;
                t->b = topEven - 2;
                t->texture = m_material;
                ++t;
                t->b = topEven;
                t->a = topOdd;
                t->c = innerOdd;
                t->texture = m_material;
                ++t;
                topOdd += 2;
                --cnt;
            } while (cnt);
        }
    }
    else if (half > 0)
    {
        int topEven = 2;
        int cnt = half;
        do
        {
            t->c = topEven;
            t->a = cells + topEven;
            t->b = topEven - 2;
            t->texture = m_material;
            ++t;
            topEven += 2;
            --cnt;
        } while (cnt);
    }

    int hm1 = half - 1;

    // Top inner band.
    if (hm1 > 0)
    {
        int topEven = 2;
        int innerEven = cells + 3;
        int cnt = hm1;
        do
        {
            t->a = innerEven;
            t->b = innerEven - 1;
            t->c = topEven;
            t->texture = m_material;
            ++t;
            t->b = innerEven + 1;
            t->texture = m_material;
            t->a = topEven;
            t->c = innerEven;
            ++t;
            topEven += 2;
            innerEven += 2;
            --cnt;
        } while (cnt);
    }

    // Right / left edge bands.
    int stepRows = rowLen * 2;
    int sideEdgeVertex = stepRows - 1;
    int cnt = half;
    if ((flags & 0x800) == 0)
    {
        if (half > 0)
        {
            int neighborVertex = stepRows - 2;
            do
            {
                t->a = neighborVertex;
                t->c = sideEdgeVertex;
                t->b = sideEdgeVertex - rowLen;
                t->texture = m_material;
                ++t;
                t->b = sideEdgeVertex + rowLen;
                t->texture = m_material;
                t->a = sideEdgeVertex;
                t->c = neighborVertex;
                ++t;
                sideEdgeVertex += stepRows;
                neighborVertex += stepRows;
                --cnt;
            } while (cnt);
        }
    }
    else if (half > 0)
    {
        int neighborVertex = sideEdgeVertex + rowLen;
        do
        {
            t->c = neighborVertex;
            int offsetVertex = (-1 - rowLen) + neighborVertex;
            neighborVertex += stepRows;
            t->a = offsetVertex;
            t->b = sideEdgeVertex - rowLen;
            t->texture = m_material;
            sideEdgeVertex += stepRows;
            ++t;
            --cnt;
        } while (cnt);
    }

    // Bottom inner band.
    {
        int innerVertex = cells + rowLen * 2;
        if (hm1 > 0)
        {
            int adjacentVertex = innerVertex - 1;
            int n = hm1;
            do
            {
                t->a = adjacentVertex;
                t->c = innerVertex;
                t->b = (innerVertex - rowLen) - 1;
                t->texture = m_material;
                ++t;
                int offsetVertex = cells + innerVertex;
                innerVertex += stepRows;
                t->a = (innerVertex - stepRows);
                t->b = offsetVertex;
                t->c = adjacentVertex;
                t->texture = m_material;
                ++t;
                adjacentVertex += stepRows;
                --n;
            } while (n);
        }
    }

    // Bottom edge band.
    if ((flags & 0x100) == 0)
    {
        if (half > 0)
        {
            int edgeVertex = rowLen * rowLen;
            int n = half;
            do
            {
                int nextEdgeVertex = edgeVertex - 2;
                t->b = edgeVertex - 1;
                t->c = nextEdgeVertex;
                t->a = nextEdgeVertex - rowLen;
                t->texture = m_material;
                ++t;
                t->c = nextEdgeVertex - rowLen;
                t->texture = m_material;
                t->a = nextEdgeVertex;
                t->b = edgeVertex - 3;
                ++t;
                --n;
                edgeVertex = nextEdgeVertex;
            } while (n);
        }
    }
    else if (half > 0)
    {
        int edgeVertex = rowLen * rowLen;
        int n = half;
        do
        {
            t->a = (edgeVertex - 2) - rowLen;
            t->b = edgeVertex - 1;
            t->c = edgeVertex - 3;
            t->texture = m_material;
            ++t;
            --n;
            edgeVertex -= 2;
        } while (n);
    }

    // Bottom inner band.
    {
        int edgeVertex = rowLen * rowLen - 3;
        if (hm1 > 0)
        {
            int n = hm1;
            do
            {
                t->c = edgeVertex;
                int innerVertex = edgeVertex - rowLen;
                t->a = innerVertex;
                t->b = innerVertex + 1;
                t->texture = m_material;
                ++t;
                t->c = innerVertex;
                t->texture = m_material;
                t->a = edgeVertex;
                t->b = innerVertex - 1;
                ++t;
                edgeVertex -= 2;
                --n;
            } while (n);
        }
    }

    // Left / right inner bands (lower half).
    if ((flags & 0x400) == 0)
    {
        int edgeVertex = (cells - 1) * rowLen;
        if (half > 0)
        {
            int innerVertex = edgeVertex + 1;
            int n = half;
            do
            {
                t->a = innerVertex;
                t->b = innerVertex - 1 + rowLen;
                t->texture = m_material;
                t->c = edgeVertex;
                ++t;
                t->b = edgeVertex - rowLen;
                t->texture = m_material;
                t->a = edgeVertex;
                t->c = innerVertex;
                ++t;
                edgeVertex -= 2 * rowLen;
                innerVertex -= 2 * rowLen;
                --n;
            } while (n);
        }
    }
    else
    {
        int edgeVertex = (cells - 1) * rowLen;
        if (half > 0)
        {
            int innerVertex = edgeVertex + rowLen;
            int n = half;
            do
            {
                t->b = innerVertex;
                int adjacentVertex = (1 - rowLen) + innerVertex;
                innerVertex -= 2 * rowLen;
                t->a = adjacentVertex;
                adjacentVertex = edgeVertex - rowLen;
                edgeVertex -= 2 * rowLen;
                t->c = adjacentVertex;
                t->texture = m_material;
                ++t;
                --n;
            } while (n);
        }
    }

    // Left inner band (lower half).
    {
        int edgeVertex = (cells - 2) * rowLen;
        if (hm1 > 0)
        {
            int innerVertex = edgeVertex + 1;
            int n = hm1;
            do
            {
                t->a = innerVertex;
                t->b = innerVertex + rowLen;
                t->texture = m_material;
                t->c = edgeVertex;
                ++t;
                t->b = (edgeVertex - rowLen) + 1;
                t->texture = m_material;
                t->a = edgeVertex;
                t->c = innerVertex;
                ++t;
                edgeVertex -= 2 * rowLen;
                innerVertex -= 2 * rowLen;
                --n;
            } while (n);
        }
    }

    int total = rowLen * rowLen;
    int vertexCount = total;
    CVECTOR cam;
    cam.x = m_cam.x;
    cam.z = m_cam.z;

    // Top skirt.
    if (flags & 0x2000)
    {
        if (rowLen > 0)
        {
            NSEA_VERTEX *src = m_mesh.m_vertices;
            NSEA_VERTEX *dst = &m_mesh.m_vertices[vertexCount];
            int n = rowLen;
            vertexCount += rowLen;
            CVECTOR dir;
            dir.y = 0.0f;
            do
            {
                CVECTOR pos = src->pos;
                dir.x = pos.x - cam.x;
                dir.z = pos.z - cam.z;
                float len = (float)sqrt(dir.x * dir.x + dir.z * dir.z + dir.y * dir.y);
                CVECTOR scaled = dir / len * 10000.0f;
                dst->pos = MakeVec(scaled.x + cam.x, scaled.y + pos.y, scaled.z + cam.z);
                dst->normal = MakeVec(0.0f, 1.0f, 0.0f);
                ++src;
                ++dst;
            } while (--n);
        }
        if (cells > 0)
        {
            int j = vertexCount - rowLen;
            for (int c = 1; c <= cells; ++c)
            {
                int base = j + c - 1;
                t->a = base;
                t->b = j + c;
                t->c = c;
                t->texture = m_material;
                ++t;
                t->a = c;
                t->b = c - 1;
                t->c = base;
                t->texture = m_material;
                ++t;
            }
        }
    }

    // Bottom skirt.
    if (flags & 0x1000)
    {
        int last = total - 1;
        if (rowLen > 0)
        {
            NSEA_VERTEX *src = &m_mesh.m_vertices[last];
            NSEA_VERTEX *dst = &m_mesh.m_vertices[vertexCount];
            int n = rowLen;
            vertexCount += rowLen;
            CVECTOR dir;
            dir.y = 0.0f;
            do
            {
                CVECTOR pos = src->pos;
                dir.x = pos.x - cam.x;
                dir.z = pos.z - cam.z;
                float len = (float)sqrt(dir.x * dir.x + dir.z * dir.z + dir.y * dir.y);
                CVECTOR scaled = dir / len * 10000.0f;
                dst->pos = MakeVec(scaled.x + cam.x, scaled.y + pos.y, scaled.z + cam.z);
                dst->normal = MakeVec(0.0f, 1.0f, 0.0f);
                ++dst;
                --src;
            } while (--n);
        }
        int edgeVertex = last;
        if (cells > 0)
        {
            int run = vertexCount - rowLen;
            int previousEdgeVertex = last - 1;
            for (;;)
            {
                t->a = run;
                t->b = run + 1;
                t->c = previousEdgeVertex;
                t->texture = m_material;
                ++t;
                t->a = previousEdgeVertex;
                t->b = edgeVertex;
                t->c = run;
                t->texture = m_material;
                ++run;
                --edgeVertex;
                --previousEdgeVertex;
                ++t;
                if (run + rowLen - vertexCount >= cells)
                    break;
            }
        }
    }

    // Right skirt.
    if (flags & 0x8000)
    {
        if (rowLen > 0)
        {
            NSEA_VERTEX *src = &m_mesh.m_vertices[cells];
            NSEA_VERTEX *dst = &m_mesh.m_vertices[vertexCount];
            int n = rowLen;
            vertexCount += rowLen;
            CVECTOR dir;
            dir.y = 0.0f;
            do
            {
                CVECTOR pos = src->pos;
                dir.x = pos.x - cam.x;
                dir.z = pos.z - cam.z;
                float len = (float)sqrt(dir.x * dir.x + dir.z * dir.z + dir.y * dir.y);
                CVECTOR scaled = dir / len * 10000.0f;
                dst->pos = MakeVec(scaled.x + cam.x, scaled.y + pos.y, scaled.z + cam.z);
                dst->normal = MakeVec(0.0f, 1.0f, 0.0f);
                ++dst;
                src += rowLen;
            } while (--n);
        }
        int edgeVertex = cells;
        if (cells > 0)
        {
            int run = vertexCount - rowLen;
            int nextEdgeVertex = cells + cells + 1;
            for (;;)
            {
                t->a = run;
                t->b = run + 1;
                t->c = nextEdgeVertex;
                t->texture = m_material;
                ++t;
                t->a = nextEdgeVertex;
                t->b = edgeVertex;
                t->c = run;
                t->texture = m_material;
                ++run;
                edgeVertex += rowLen;
                nextEdgeVertex += rowLen;
                ++t;
                if (run + rowLen - vertexCount >= cells)
                    break;
            }
        }
    }

    // Left skirt.
    if (flags & 0x4000)
    {
        int edgeStart = (cells + 1) * cells;
        if (rowLen > 0)
        {
            NSEA_VERTEX *src = &m_mesh.m_vertices[edgeStart];
            NSEA_VERTEX *dst = &m_mesh.m_vertices[vertexCount];
            int n = rowLen;
            vertexCount += rowLen;
            CVECTOR dir;
            dir.y = 0.0f;
            do
            {
                CVECTOR pos = src->pos;
                dir.x = pos.x - cam.x;
                dir.z = pos.z - cam.z;
                float len = (float)sqrt(dir.x * dir.x + dir.z * dir.z + dir.y * dir.y);
                CVECTOR scaled = dir / len * 10000.0f;
                dst->pos = MakeVec(scaled.x + cam.x, scaled.y + pos.y, scaled.z + cam.z);
                dst->normal = MakeVec(0.0f, 1.0f, 0.0f);
                ++dst;
                src -= rowLen;
            } while (--n);
        }
        int edgeVertex = edgeStart;
        if (cells > 0)
        {
            int run = vertexCount - rowLen;
            for (;;)
            {
                int previousVertex = edgeVertex;
                t->a = run;
                t->b = run + 1;
                t->c = previousVertex - rowLen;
                t->texture = m_material;
                edgeVertex -= rowLen;
                ++t;
                t->a = edgeVertex;
                t->b = previousVertex;
                t->c = run;
                t->texture = m_material;
                ++run;
                ++t;
                if (run + rowLen - vertexCount >= cells)
                    break;
            }
        }
    }

    m_mesh.m_vertexCount = vertexCount;
    m_mesh.m_triangleCount = (int)(t - m_mesh.m_triangles);
    ColorizeVertices();
    m_service->DrawMesh((dword)&m_mesh);
}
