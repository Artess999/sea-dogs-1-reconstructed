#include <windows.h>
#include <math.h>
#include <string.h>
#include "NSEA.h"

// Linker placement (see a_base.cpp): 0x1000b7e0 holds the ambient colour the
// terrain shading uses.
extern NSEA_VEC3 g_deadVecA;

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
        int dim = lod->m_size;
        int levels = lod->m_levels;
        if (levels > 0)
        {
            NSEA_GRID_CELL **grid = &lod->m_grids[0];
            int i = 0;
            do
            {
                int cells = dim * dim;
                *grid = new NSEA_GRID_CELL[cells];
                dim >>= 1;
                ++i;
                ++grid;
            } while (i < levels);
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
    m_mesh.m_triangles = new NSEA_TRI[0x2200];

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
    byte *buffer = new byte[total];
    int offset = 0;
    if (m_gridSize >= m_minGrid)
    {
        int i = 0;
        byte **out = m_heightMap;
        do
        {
            *out = buffer + offset;
            int count = (1 << i) * (1 << i);
            offset += count;
            ++i;
            ++out;
        } while ((m_gridSize >> i) >= m_minGrid);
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
    m_service->SetRenderState(0x1c, 1);
    m_service->SetRenderState(0x22, 0x77aa);
    m_service->SetRenderState(0x16, 1);
    m_service->SetRenderState(7, 1);
    m_service->SetRenderState(0x0f, 0);
    m_service->SetRenderState(0x1b, 0);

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
    m_cam[0] = x;
    m_cam[2] = z;
    m_cam[1] = y;
    int baseOff = m_gridSize / 512;
    int ix = (int)(m_cam[0] / cell256) - baseOff;
    int iz = (int)(m_cam[2] / cell256) - baseOff;
    m_origin[1] = 0.2f;
    m_origin[0] = (float)ix * cell256;
    m_origin[2] = (float)iz * cell256;

    NSEA_VEC3 vec;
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

    NSEA_VEC3 tmpVec;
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

    Mat3MulMat(&work, &mscale, (const NSEA_MAT3 *)m_matrix);
    memcpy(m_matrix, &work, sizeof(work));

    NSEA_VEC3 cellAxisX;
    NSEA_VEC3 cellAxisZ;
    NSEA_VEC3 originDelta;
    vec.x = m_cellScale;
    vec.y = 0.0f;
    vec.z = 0.0f;
    Mat3MulVec(&tmpVec, &work, &vec);
    cellAxisX = tmpVec;
    vec.x = 0.0f;
    vec.y = 0.0f;
    vec.z = m_cellScale;
    Mat3MulVec(&tmpVec, &work, &vec);
    cellAxisZ = tmpVec;
    vec.x = m_origin[0] - m_cam[0];
    vec.y = m_origin[1] - m_cam[1];
    vec.z = m_origin[2] - m_cam[2];
    Mat3MulVec(&originDelta, &work, &vec);

    m_inv[0] = originDelta.z * cellAxisZ.y - cellAxisZ.z * originDelta.y;
    m_inv[1] = cellAxisZ.z * originDelta.x - originDelta.z * cellAxisZ.x;
    m_inv[2] = originDelta.y * cellAxisZ.x - cellAxisZ.y * originDelta.x;
    m_inv[3] = cellAxisX.z * originDelta.y - cellAxisX.y * originDelta.z;
    m_inv[4] = originDelta.z * cellAxisX.x - cellAxisX.z * originDelta.x;
    m_inv[5] = cellAxisX.y * originDelta.x - originDelta.y * cellAxisX.x;
    m_inv[6] = cellAxisX.y * cellAxisZ.z - cellAxisX.z * cellAxisZ.y;
    m_inv[7] = cellAxisX.z * cellAxisZ.x - cellAxisZ.z * cellAxisX.x;
    m_inv[8] = cellAxisZ.y * cellAxisX.x - cellAxisX.y * cellAxisZ.x;

    float invDet = 1.0f / (originDelta.x * m_inv[6] + originDelta.y * m_inv[7] + originDelta.z * m_inv[8]);
    m_inv[0] = invDet * m_inv[0];
    m_inv[1] = invDet * m_inv[1];
    m_inv[2] = invDet * m_inv[2];
    m_inv[3] = invDet * m_inv[3];
    m_inv[4] = invDet * m_inv[4];
    m_inv[5] = invDet * m_inv[5];
    m_inv[6] = invDet * m_inv[6];
    m_inv[7] = invDet * m_inv[7];
    m_inv[8] = invDet * m_inv[8];
}

float NSEA::CalcDistanceFactor(NSEA_VEC3 point)
{
    point.x = point.x - m_cam[0];
    point.y = point.y - m_cam[1];
    point.z = point.z - m_cam[2];
    NSEA_VEC3 in = point;
    Mat3MulVec(&point, (const NSEA_MAT3 *)m_matrix, &in);
    float invW = 1.0f / point.z;
    float projX = point.x * invW;
    float projY = point.y * invW;
    invW = invW * point.z;
    float denom = projX * m_inv[6] + projY * m_inv[7] + invW * m_inv[8];
    float invDenomSq = 1.0f / (denom * denom);
    float jacobian00 =
        (denom * m_inv[0] - (projX * m_inv[0] + projY * m_inv[1] + invW * m_inv[2]) * m_inv[6]) * invDenomSq;
    float jacobian01 =
        (denom * m_inv[1] - (projX * m_inv[0] + projY * m_inv[1] + invW * m_inv[2]) * m_inv[7]) * invDenomSq;
    float jacobian10 =
        (denom * m_inv[3] - (projX * m_inv[3] + projY * m_inv[4] + invW * m_inv[5]) * m_inv[6]) * invDenomSq;
    float jacobian11 =
        (denom * m_inv[4] - (projX * m_inv[3] + projY * m_inv[4] + invW * m_inv[5]) * m_inv[7]) * invDenomSq;
    return jacobian00 * jacobian00 + jacobian01 * jacobian01 + jacobian10 * jacobian10 + jacobian11 * jacobian11;
}

void NSEA::UpdateLodLevels(float x0, float y0, float z0, float x1, float y1, float z1)
{
    float minFactor = CalcDistanceFactor(MakeVec(x0, m_origin[1], z0));
    float maxFactor = minFactor;
    float factor = CalcDistanceFactor(MakeVec(x1, m_origin[1], z0));
    if (factor <= maxFactor)
    {
        if (factor < minFactor)
            minFactor = factor;
    }
    else
    {
        maxFactor = factor;
    }
    factor = CalcDistanceFactor(MakeVec(x0, m_origin[1], z1));
    if (factor <= maxFactor)
    {
        if (factor < minFactor)
            minFactor = factor;
    }
    else
    {
        maxFactor = factor;
    }
    factor = CalcDistanceFactor(MakeVec(x1, m_origin[1], z1));
    if (factor <= maxFactor)
    {
        if (factor < minFactor)
            minFactor = factor;
    }
    else
    {
        maxFactor = factor;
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

static inline float TestPlane(NSEA_VEC3 point, const NSEA_VEC3 *plane, const float *cam)
{
    return (point.x - cam[0]) * plane->x + (point.y - cam[1]) * plane->y + (point.z - cam[2]) * plane->z;
}

int NSEA::TestPoint(NSEA_VEC3 p)
{
    int flags = 0;
    if (TestPlane(p, &m_planes[4], m_cam) > 0.0f)
        flags = 0x10;
    if (TestPlane(p, &m_planes[0], m_cam) > 0.0f)
        flags |= 1;
    if (TestPlane(p, &m_planes[1], m_cam) > 0.0f)
        flags |= 2;
    if (TestPlane(p, &m_planes[2], m_cam) > 0.0f)
        flags |= 4;
    if (TestPlane(p, &m_planes[3], m_cam) > 0.0f)
        flags |= 8;
    return flags;
}

int NSEA::TestBox(float x0, float y0, float z0, float x1, float y1, float z1)
{
    int result = TestPoint(MakeVec(x0, y0, z0));
    int all = (unsigned char)result;
    int corner;
    corner = TestPoint(MakeVec(x0, y1, z0));
    all &= corner;
    result |= corner;
    corner = TestPoint(MakeVec(x1, y0, z0));
    all &= corner;
    result |= corner;
    corner = TestPoint(MakeVec(x1, y1, z0));
    all &= corner;
    result |= corner;
    corner = TestPoint(MakeVec(x0, y0, z1));
    all &= corner;
    result |= corner;
    corner = TestPoint(MakeVec(x0, y1, z1));
    all &= corner;
    result |= corner;
    corner = TestPoint(MakeVec(x1, y0, z1));
    all &= corner;
    result |= corner;
    corner = TestPoint(MakeVec(x1, y1, z1));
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
    int cells = 0;
    for (;;)
    {
        cells = m_gridSize >> level;
        float step = (float)cells * m_cellScale;
        float x0 = (float)x * step + m_origin[0];
        float z0 = (float)y * step + m_origin[2];
        float y0 = m_lods[3].m_minHeight + m_origin[1];
        float x1 = x0 + step;
        float y1 = (m_lods[3].m_maxHeight - m_lods[3].m_minHeight) + y0;
        float z1 = z0 + step;
        if (visible)
        {
            visible = TestBox(x0, y0, z0, x1, y1, z1);
            if (visible == -1)
            {
                m_heightMap[level][x + (y << level)] = 0xfd;
                return;
            }
        }
        UpdateLodLevels(x0, y0, z0, x1, y1, z1);
        if ((visible & 0x10) != 0)
            m_lodMin = 0;
        if ((cells >> m_lodMin) <= m_lodLimit)
        {
            if (cells == m_minGrid)
                break;
            if ((cells >> m_lodMax) < 2 || m_lodMax - m_lodMin <= 1)
                break;
        }
        m_heightMap[level][x + (y << level)] = 0xfe;
        int nx = 2 * x;
        int ny = 2 * y;
        ++level;
        BuildQuadtree(nx, ny, level, visible);
        x = nx + 1;
        BuildQuadtree(x, ny, level, visible);
        y = ny + 1;
        BuildQuadtree(nx, y, level, visible);
    }
    while ((1 << (m_lodMin + 1)) > cells)
        m_lodMin = m_lodMin - 1;
    m_heightMap[level][x + (y << level)] = (byte)m_lodMin;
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
            y >>= 1;
            x >>= 1;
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
            y >>= 1;
            x >>= 1;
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
    int rowOffset = (unsigned int)y << level;
    unsigned char cell = m_heightMap[level][rowOffset + x];
    if (cell == 0xfd)
        return;

    int oddX = 0;
    while (true)
    {
        if (cell == 0xfe)
        {
            y <<= 1;
            x <<= 1;
            GeneratePatch(x, y, level + 1);
            oddX = x + 1;
            GeneratePatch(oddX, y, level + 1);
            ++y;
        }
        else
        {
            int size = m_gridSize >> level;
            int dim = 1 << level;
            int px = x * size;
            int py = y * size;
            int flags = 0;
            bool subdivide = false;
            if (y > 0)
            {
                unsigned char neighbor = (unsigned char)NeighborTop(x, y - 1, level);
                if (neighbor == 0xff)
                    subdivide = true;
                else if (neighbor != 0xfd && cell < neighbor)
                    flags = 0x200;
            }
            else
            {
                flags = 0x2000;
            }
            if (!subdivide)
            {
                if (y < dim - 1)
                {
                    unsigned char neighbor = (unsigned char)NeighborBottom(x, y + 1, level);
                    if (neighbor == 0xff)
                        subdivide = true;
                    else if (neighbor != 0xfd && cell < neighbor)
                        flags |= 0x100;
                }
                else
                {
                    flags |= 0x1000;
                }
            }
            if (!subdivide)
            {
                if (x > 0)
                {
                    unsigned char neighbor = (unsigned char)NeighborLeft(x - 1, y, level);
                    if (neighbor == 0xff)
                        subdivide = true;
                    else if (neighbor != 0xfd && cell < neighbor)
                        flags |= 0x400;
                }
                else
                {
                    flags |= 0x4000;
                }
            }
            if (!subdivide)
            {
                if (x < dim - 1)
                {
                    unsigned char neighbor = (unsigned char)NeighborRight(x + 1, y, level);
                    if (neighbor == 0xff)
                        subdivide = true;
                    else if (neighbor != 0xfd && cell < neighbor)
                        flags |= 0x800;
                }
                else
                {
                    flags |= 0x8000;
                }
            }
            if (!subdivide && x > 0 && y > 0)
            {
                unsigned char neighbor = (unsigned char)NeighborTopLeft(x - 1, y - 1, level);
                if (neighbor != 0xfd)
                {
                    int diff = (int)neighbor - cell;
                    if (diff > 1)
                        flags |= 2;
                    if (diff > 0)
                        flags |= 0x20;
                }
            }
            if (!subdivide && x < dim - 1 && y > 0)
            {
                unsigned char neighbor = (unsigned char)NeighborTopRight(x + 1, y - 1, level);
                if (neighbor != 0xfd)
                {
                    int diff = (int)neighbor - cell;
                    if (diff > 1)
                        flags |= 8;
                    if (diff > 0)
                        flags |= 0x80;
                }
            }
            if (!subdivide && x > 0 && y < dim - 1)
            {
                unsigned char neighbor = (unsigned char)NeighborBottomLeft(x - 1, y + 1, level);
                if (neighbor != 0xfd)
                {
                    int diff = (int)neighbor - cell;
                    if (diff > 1)
                        flags |= 1;
                    if (diff > 0)
                        flags |= 0x10;
                }
            }
            if (!subdivide && x < dim - 1 && y < dim - 1)
            {
                unsigned char neighbor = (unsigned char)NeighborBottomRight(x + 1, y + 1, level);
                if (neighbor != 0xfd)
                {
                    int diff = (int)neighbor - cell;
                    if (diff > 1)
                        flags |= 4;
                    if (diff > 0)
                        flags |= 0x40;
                }
            }
            if (!subdivide)
            {
                BuildPatch(px, py, size, cell, flags);
                return;
            }

            y <<= 1;
            byte *next = m_heightMap[level + 1];
            m_heightMap[level][rowOffset + x] = 0xfe;
            x <<= 1;
            int nextLevel = level + 1;
            next[(y << nextLevel) + x] = cell;
            next[(y << nextLevel) + x + 1] = cell;
            next[((y + 1) << nextLevel) + x] = cell;
            next[((y + 1) << nextLevel) + x + 1] = cell;
            GeneratePatch(x, y, nextLevel);
            oddX = x + 1;
            GeneratePatch(oddX, y, nextLevel);
            ++y;
        }

        ++level;
        GeneratePatch(x, y, level);
        rowOffset = (unsigned int)y << level;
        cell = m_heightMap[level][rowOffset + oddX];
        if (cell == 0xfd)
            return;
        x = oddX;
    }
}

// ---------------------------------------------------------------------------
// Vertex colour / environment mapping.
// ---------------------------------------------------------------------------

void NSEA::ColorizeVertices()
{
    NSEA_VERTEX *v = m_mesh.m_vertices;
    NSEA_VERTEX *end = v + m_mesh.m_vertexCount;
    while (v < end)
    {
        float dx = v->x - m_cam[0];
        float dy = v->y - m_cam[1];
        float dz = v->z - m_cam[2];
        float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
        NSEA_VEC3 vdir;
        vdir.x = dx / dist;
        vdir.y = dy / dist;
        vdir.z = dz / dist;
        NSEA_VEC3 n;
        n.x = v->nx;
        n.y = v->ny;
        n.z = v->nz;
        float nlen = (float)sqrt(n.x * n.x + n.y * n.y + n.z * n.z);
        NSEA_VEC3 nn;
        Vec3Div(&nn, &n, nlen);
        float nd = -(nn.x * vdir.x + nn.y * vdir.y + nn.z * vdir.z);
        float two = nd + nd;
        float rx = nn.x * two + vdir.x;
        float ry = nn.y * two + vdir.y;
        float rz = nn.z * two + vdir.z;
        float refractedCos = (float)sqrt((nd * nd - 1.0f) * 0.5625f + 1.0f);
        float fresnelP =
            (nd - refractedCos * 0.75f) / (refractedCos * 0.75f - (nn.z * vdir.z + nn.y * vdir.y + nn.x * vdir.x));
        float fresnelS = (nd * 0.75f - refractedCos) / (nd * 0.75f + refractedCos);
        float reflectance = (fresnelS * fresnelS + fresnelP * fresnelP) * 0.25f;
        int gray = (int)(reflectance * 255.0f);
        v->diffuse = (dword)(gray | ((gray | (gray << 8)) << 8));
        float ambientScale = 1.0f - reflectance;
        NSEA_VEC3 tmp;
        Vec3Set(&tmp, ambientScale * g_deadVecA.x, ambientScale * g_deadVecA.y, ambientScale * g_deadVecA.z);
        NSEA_VEC3 color;
        color.Copy(&tmp);
        int fog = (int)(exp(-0.01f * dist) * 255.0);
        int red = (int)(color.x * 255.0f);
        int green = (int)(color.y * 255.0f);
        int blue = (int)(color.z * 255.0f);
        v->specular = ((dword)fog << 24) | ((dword)red << 16) | ((dword)green << 8) | (dword)blue;
        float reflectDenom = ry + 1.0f;
        v->u = (rx / reflectDenom + 1.0f) * 0.5f;
        v->v = (rz / reflectDenom + 1.0f) * 0.5f;
        ++v;
    }
}

// ---------------------------------------------------------------------------
// Patch vertex assembly (0x10003320, 0x38B0, 0x3B10, 0x3DA0).
// ---------------------------------------------------------------------------

void NSEA::FillPatchVertices(NSEA_VERTEX *verts, int x0, int z0, int cells, int lod)
{
    float step = (float)(1 << lod) * m_cellScale;
    float z = (float)z0 * step + m_origin[2];
    if (cells >= 0)
    {
        NSEA_VERTEX *p = verts;
        int rows = cells + 1;
        for (int r = 0; r < rows; ++r)
        {
            float x = (float)x0 * step + m_origin[0];
            for (int c = 0; c < rows; ++c)
            {
                p->nz = 0.0f;
                p->x = x;
                p->y = m_origin[1];
                p->z = z;
                p->nx = 0.0f;
                p->ny = m_cellScale;
                p->nz = 0.0f;
                x += step;
                ++p;
            }
            z += step;
        }
    }

    int rowLen = cells + 1;
    NSEA_VERTEX *p = verts;
    for (int layer = 0; layer < 4; ++layer)
    {
        if (lod >= layer + 5)
            continue;
        if (lod < layer)
        {
            int shift = layer - lod;
            int factor = 1 << shift;
            int count = cells >> shift;
            NSEA_GRID_CELL *grid = m_lods[layer].m_grids[0];
            int dim = m_baseGrid;
            int startX = x0 >> shift;
            int startZ = z0 >> shift;
            float inv = 1.0f / (float)factor;
            int endZ = startZ + count;
            int endX = startX + count;
            float heightStep = 0.0f;
            float normalXStep = 0.0f;
            float normalZStep = 0.0f;
            int colEnd = startX;

            p = verts;
            int row = startZ;
            if (startZ < endZ)
            {
                while (1)
                {
                    int col = startX;
                    if (col < endX)
                    {
                        while (1)
                        {
                            int rowBase = dim * (row & (dim - 1));
                            int nextBase = dim * ((row + 1) & (dim - 1));
                            int c0 = col & (dim - 1);
                            NSEA_GRID_CELL *n00 = &grid[rowBase + c0];
                            float h0 = n00->m_height.m_re;
                            float nx0 = n00->m_normal.m_re;
                            float nz0 = n00->m_normal.m_im;
                            float dh0 = (grid[nextBase + c0].m_height.m_re - h0) * inv;
                            float dnx0 = (grid[nextBase + c0].m_normal.m_re - nx0) * inv;
                            ++col;
                            int c1 = col & (dim - 1);
                            NSEA_GRID_CELL *n01 = &grid[rowBase + c1];
                            float h1 = n01->m_height.m_re;
                            float nx1 = n01->m_normal.m_re;
                            float nz1 = n01->m_normal.m_im;
                            float dh1 = (grid[nextBase + c1].m_height.m_re - h1) * inv;
                            float dnx1 = (grid[nextBase + c1].m_normal.m_re - nx1) * inv;
                            float dnz1 = (grid[nextBase + c1].m_normal.m_im - nz1) * inv;
                            heightStep = dh1;
                            normalXStep = dnx1;
                            normalZStep = dnz1;
                            if (factor > 0)
                            {
                                for (int rr = 0; rr < factor; ++rr)
                                {
                                    float hc = h0;
                                    float nxc = nx0;
                                    float nzc = nz0;
                                    for (int cc = 0; cc < factor; ++cc)
                                    {
                                        p->y += hc;
                                        p->nx += nxc;
                                        p->nz += nzc;
                                        ++p;
                                        hc += (h1 - h0) * inv;
                                        nxc += (nx1 - nx0) * inv;
                                        nzc += (nz1 - nz0) * inv;
                                    }
                                    h0 += dh0;
                                    h1 += dh1;
                                    nx0 += dnx0;
                                    nx1 += dnx1;
                                    nz0 += dnx0;
                                    nz1 += dnz1;
                                    p += rowLen - factor;
                                }
                            }
                            p += factor - (rowLen << shift);
                            if (col >= endX)
                                break;
                        }
                    }
                    colEnd = col;
                    {
                        int c = colEnd & (dim - 1);
                        int rbase = dim * (row & (dim - 1));
                        NSEA_GRID_CELL *node = &grid[rbase + c];
                        float h = node->m_height.m_re;
                        float nx = node->m_normal.m_re;
                        float nz = node->m_normal.m_im;
                        if (factor > 0)
                        {
                            for (int rr = 0; rr < factor; ++rr)
                            {
                                p->y += h;
                                p->nx += nx;
                                p->nz += nz;
                                h += heightStep;
                                nx += normalXStep;
                                nz += normalZStep;
                                p += rowLen;
                            }
                        }
                    }
                    ++row;
                    p += 1 - rowLen;
                    if (row >= endZ)
                        break;
                }
            }
            int col2 = startX;
            int right = startX + count;
            while (col2 < right)
            {
                int rbase = dim * (row & (dim - 1));
                NSEA_GRID_CELL *n0 = &grid[rbase + (col2 & (dim - 1))];
                int nextCol = col2 + 1;
                NSEA_GRID_CELL *n1 = &grid[rbase + (nextCol & (dim - 1))];
                float h = n0->m_height.m_re;
                float nx = n0->m_normal.m_re;
                float nz = n0->m_normal.m_im;
                float dh = (n1->m_height.m_re - h) * inv;
                float dnx = (n1->m_normal.m_re - nx) * inv;
                float dnz = (n1->m_normal.m_im - nz) * inv;
                if (factor > 0)
                {
                    for (int rr = 0; rr < factor; ++rr)
                    {
                        p->y += h;
                        p->nx += nx;
                        p->nz += nz;
                        ++p;
                        h += dh;
                        nx += dnx;
                        nz += dnz;
                    }
                }
                col2 = nextCol;
            }
            {
                int c = col2 & (dim - 1);
                int rbase = dim * (row & (dim - 1));
                NSEA_GRID_CELL *node = &grid[rbase + c];
                p->y += node->m_height.m_re;
                p->nx += node->m_normal.m_re;
                p->nz += node->m_normal.m_im;
                ++p;
            }
        }
        else
        {
            int idx = lod - layer;
            int dim = m_baseGrid >> idx;
            NSEA_GRID_CELL *grid = m_lods[layer].m_grids[idx];
            int endZ = z0 + cells;
            int endX = x0 + cells;
            p = verts;
            for (int r = z0; r <= endZ; ++r)
            {
                for (int c = x0; c <= endX; ++c)
                {
                    NSEA_GRID_CELL *node = &grid[(r & (dim - 1)) * dim + (c & (dim - 1))];
                    p->y += node->m_height.m_re;
                    p->nx += node->m_normal.m_re;
                    p->nz += node->m_normal.m_im;
                    ++p;
                }
            }
        }
    }
}

void NSEA::AddRowCorrection(NSEA_VERTEX *verts, int x, int z, int cells, int lod)
{
    if (cells >= 0)
    {
        NSEA_VERTEX *p = verts;
        for (int i = 0; i <= cells; ++i)
        {
            p->nz = 0.0f;
            p->y = m_origin[1];
            p->nx = 0.0f;
            p += 2;
        }
    }
    NSEA_VERTEX *p = verts;
    for (int layer = 0; layer < 4; ++layer)
    {
        if (lod < layer + 5)
        {
            if (lod < layer)
            {
                int shift = layer - lod;
                int factor = 1 << shift;
                int dim = m_baseGrid;
                NSEA_GRID_CELL *grid = m_lods[layer].m_grids[0];
                int startX = x >> shift;
                int startZ = z >> shift;
                int endX = startX + (cells >> shift);
                float inv = 1.0f / (float)factor;
                p = verts;
                if (startX < endX)
                {
                    int rowBase = (startZ & (dim - 1)) * dim;
                    int col = startX;
                    do
                    {
                        int c0 = col & (dim - 1);
                        int c1 = (col + 1) & (dim - 1);
                        NSEA_GRID_CELL *n0 = &grid[rowBase + c0];
                        NSEA_GRID_CELL *n1 = &grid[rowBase + c1];
                        float h = n0->m_height.m_re;
                        float dh = n1->m_height.m_re - h;
                        float nx = n0->m_normal.m_re;
                        float dnx = n1->m_normal.m_re - nx;
                        float nz = n0->m_normal.m_im;
                        float dnz = n1->m_normal.m_im - nz;
                        if (factor > 0)
                        {
                            for (int rr = 0; rr < factor; ++rr)
                            {
                                p->y += h;
                                p->nx += nx;
                                p->nz += nz;
                                p += 2;
                                h = dh * inv + h;
                                nx = dnx * inv + nx;
                                nz = nz + dnz * inv;
                            }
                        }
                        ++col;
                    } while (col < endX);
                    int c = col & (dim - 1);
                    NSEA_GRID_CELL *n = &grid[rowBase + c];
                    p->y += n->m_height.m_re;
                    p->nx += n->m_normal.m_re;
                    p->nz += n->m_normal.m_im;
                }
            }
            else
            {
                int idx = lod - layer;
                int dim = m_baseGrid >> idx;
                NSEA_GRID_CELL *grid = m_lods[layer].m_grids[idx];
                if (x <= x + cells)
                {
                    int endX = x + cells;
                    int col = x;
                    p = verts;
                    do
                    {
                        NSEA_GRID_CELL *n = &grid[(col & (dim - 1)) + (z & (dim - 1)) * dim];
                        p->y += n->m_height.m_re;
                        p->nx += n->m_normal.m_re;
                        p->nz += n->m_normal.m_im;
                        p += 2;
                        ++col;
                    } while (col <= endX);
                }
            }
        }
    }
}

void NSEA::AddColumnCorrection(NSEA_VERTEX *verts, int x, int z, int cells, int lod)
{
    int stride = cells * 4 + 2;
    if (cells >= 0)
    {
        NSEA_VERTEX *p = verts;
        int n = cells + 1;
        do
        {
            p->nz = 0.0f;
            p->y = m_origin[1];
            p->nx = 0.0f;
            p += stride;
        } while (--n);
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
                int endZ = z + cells;
                if (z <= endZ)
                {
                    int col = x & (dim - 1);
                    int row = z;
                    do
                    {
                        NSEA_GRID_CELL *cell = &grid[(row & (dim - 1)) * dim + col];
                        p->y += cell->m_height.m_re;
                        p->nx += cell->m_normal.m_re;
                        p->nz += cell->m_normal.m_im;
                        p += stride;
                        ++row;
                    } while (row <= endZ);
                }
            }
            else
            {
                int shift = layer - lod;
                int factor = 1 << shift;
                int dim = m_baseGrid;
                int mask = dim - 1;
                NSEA_GRID_CELL *grid = *gridBase;
                int startX = x >> shift;
                int startZ = z >> shift;
                int endZ = startZ + (cells >> shift);
                float inv = 1.0f / (float)factor;
                if (startZ < endZ)
                {
                    int col = startX & mask;
                    int row = startZ;
                    do
                    {
                        NSEA_GRID_CELL *n0 = &grid[(row & mask) * dim + col];
                        ++row;
                        NSEA_GRID_CELL *n1 = &grid[(row & mask) * dim + col];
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
                                p->y += h;
                                p->nx += nx;
                                p->nz += nz;
                                p += stride;
                                h += dh;
                                nx += dnx;
                                nz += dnz;
                            } while (--k);
                        }
                    } while (row < endZ);
                    NSEA_GRID_CELL *end = &grid[(row & mask) * dim + col];
                    p->y += end->m_height.m_re;
                    p->nx += end->m_normal.m_re;
                    p->nz += end->m_normal.m_im;
                }
            }
        }
        ++layer;
        --level;
        gridBase += sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *);
        gridLevel += sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *) - 1;
    } while (layer < 4);
}

void NSEA::AddCornerVertex(NSEA_VERTEX *vert, int x, int z, int lod)
{
    int layer = 0;
    int level = lod;
    NSEA_GRID_CELL **gridBase = &m_lods[0].m_grids[0];
    NSEA_GRID_CELL **gridLevel = &m_lods[0].m_grids[lod];
    vert->y = m_origin[1];
    vert->nz = 0.0f;
    vert->nx = 0.0f;
    do
    {
        if (lod < layer + 5)
        {
            if (lod >= layer)
            {
                int dim = m_baseGrid >> level;
                int mask = dim - 1;
                NSEA_GRID_CELL *grid = *gridLevel;
                NSEA_GRID_CELL *cell = &grid[(mask & x) + (mask & z) * dim];
                vert->y += cell->m_height.m_re;
                vert->nx += cell->m_normal.m_re;
                vert->nz += cell->m_normal.m_im;
            }
            else
            {
                int shift = layer - lod;
                int dim = m_baseGrid;
                int mask = dim - 1;
                NSEA_GRID_CELL *grid = *gridBase;
                NSEA_GRID_CELL *cell = &grid[(mask & (x >> shift)) + (mask & (z >> shift)) * dim];
                vert->y += cell->m_height.m_re;
                vert->nx += cell->m_normal.m_re;
                vert->nz += cell->m_normal.m_im;
            }
        }
        ++layer;
        --level;
        gridBase += sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *);
        gridLevel += sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *) - 1;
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
    float camX = m_cam[0];
    float camZ = m_cam[2];

    // Top skirt.
    if (flags & 0x2000)
    {
        if (rowLen > 0)
        {
            NSEA_VERTEX *src = m_mesh.m_vertices;
            NSEA_VERTEX *dst = &m_mesh.m_vertices[vertexCount];
            int n = rowLen;
            vertexCount += rowLen;
            do
            {
                float oy = src->y;
                NSEA_VEC3 dir;
                dir.x = src->x - camX;
                dir.y = 0.0f;
                dir.z = src->z - camZ;
                float len = (float)sqrt(dir.x * dir.x + dir.z * dir.z + dir.y * dir.y);
                float yoff = (dir.y / len) * 10000.0f;
                float zoff = (dir.z / len) * 10000.0f;
                dst->x = (dir.x / len) * 10000.0f + camX;
                dst->y = yoff + oy;
                dst->z = zoff + camZ;
                NSEA_VEC3 normal;
                normal.x = 0.0f;
                normal.y = 1.0f;
                normal.z = 0.0f;
                dst->nx = normal.x;
                dst->ny = normal.y;
                dst->nz = normal.z;
                ++src;
                ++dst;
                --n;
            } while (n);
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
            do
            {
                float oy = src->y;
                float dx = src->x - camX;
                float dz = src->z - camZ;
                float len = (float)sqrt(dz * dz + dx * dx + 0.0f);
                float yoff = (0.0f / len) * 10000.0f;
                dz = (dz / len) * 10000.0f;
                dst->x = (dx / len) * 10000.0f + camX;
                dst->y = yoff + oy;
                dst->z = dz + camZ;
                dst->nx = 0.0f;
                dst->ny = 1.0f;
                dst->nz = 0.0f;
                ++dst;
                --src;
                --n;
            } while (n);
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
            do
            {
                float oy = src->y;
                float dx = src->x - camX;
                float dz = src->z - camZ;
                float len = (float)sqrt(dz * dz + dx * dx + 0.0f);
                float yoff = (0.0f / len) * 10000.0f;
                dz = (dz / len) * 10000.0f;
                dst->x = (dx / len) * 10000.0f + camX;
                dst->y = yoff + oy;
                dst->z = dz + camZ;
                dst->nx = 0.0f;
                dst->ny = 1.0f;
                dst->nz = 0.0f;
                ++dst;
                src += rowLen;
                --n;
            } while (n);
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
            do
            {
                float oy = src->y;
                float dx = src->x - camX;
                float dz = src->z - camZ;
                float len = (float)sqrt(dz * dz + dx * dx + 0.0f);
                float yoff = (0.0f / len) * 10000.0f;
                dz = (dz / len) * 10000.0f;
                dst->x = (dx / len) * 10000.0f + camX;
                dst->y = yoff + oy;
                dst->z = dz + camZ;
                dst->nx = 0.0f;
                dst->ny = 1.0f;
                dst->nz = 0.0f;
                ++dst;
                src -= rowLen;
                --n;
            } while (n);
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
