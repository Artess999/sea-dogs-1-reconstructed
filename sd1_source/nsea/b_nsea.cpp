#include <windows.h>
#include <math.h>
#include <string.h>
#include "camera.h"
#include "NSEA.h"

extern CVECTOR g_specularTint;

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
    int lodCount = NSEA_LOD_COUNT;
    do
    {
        lod->m_scale = 10.0f;
        lod->m_size = NSEA_BASE_GRID;
        lod->m_levels = (int)(NSEA_LOD_GRID_LEVEL_COUNT);
        lod->m_spectrum = new NSEA_COMPLEX[NSEA_SPECTRUM_SAMPLES];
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
    } while (--lodCount);
}

#pragma inline_depth()

NSEA::NSEA()
{
    m_gridSize = NSEA_GRID_SIZE;
    m_minGrid = NSEA_MIN_GRID;
    m_lodLimit = NSEA_LOD_LIMIT;
    m_baseGrid = NSEA_BASE_GRID;
    m_cellScale = 0.01f;
    m_mesh.m_flags = 0;
    unk_234 = 0;
    unk_238 = -1;
    m_mesh.m_vertexCount = NSEA_MESH_VERTEX_COUNT;
    m_mesh.m_triangleCount = NSEA_MESH_TRIANGLE_COUNT;
    m_mesh.m_vertices = new NSEA_VERTEX[m_mesh.m_vertexCount];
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
    int lodCount = NSEA_LOD_COUNT;
    do
    {
        --lod;
        for (int n = lod->m_levels - 1; n >= 0; --n)
            delete[] lod->m_grids[n];
        delete[] lod->m_spectrum;
    } while (--lodCount);
}

BOOL NSEA::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!m_api)
        return 0;
    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;
    m_material = m_service->LoadTextureResource((dword) "\\sky\\sky_env.tf");
    int lodLevel = 3;
    NSEA_LOD *lod = m_lods;
    do
    {
        int k = 1 << lodLevel;
        lod->GenerateSpectrum((1.0f / (float)k) * (float)NSEA_SPECTRUM_SAMPLES, (float)k * 2.0e-12f, 20.0f, 1.0f, 0.0f);
        --lodLevel;
        ++lod;
    } while (lodLevel > -1);
    m_flags = 1;
    return 1;
}

long NSEA::Execute(dword delta)
{
    for (int i = 0; i < NSEA_LOD_COUNT; ++i)
        m_lods[i].Update(g_nseaTime);
    m_lods[3].UpdateBounds();
    g_nseaTime += (float)delta * 0.001f;
    return 1;
}

long NSEA::ProcessMessage(LPBYTE pData)
{
    return pData != 0;
}

__declspec(dllexport) Entity *CreateEntity()
{
    return new NSEA;
}

long NSEA::Realize(dword, long)
{
    ENGINE_CAMERA_RECORD *view = (ENGINE_CAMERA_RECORD *)m_api->GetCamera(0);
    float height = (float)view->m_height;
    float width = (float)view->m_width;
    UpdateTransform(view->m_vecA.x, view->m_vecA.y, view->m_vecA.z, view->m_vecB.x, view->m_vecB.y, view->m_vecB.z,
                    1.0f / view->m_tan, height / (width * view->m_tan), width, height);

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

void NSEA::UpdateTransform(float x, float y, float z, float ax, float ay, float az, float invTan, float aspect,
                           float viewWidth, float viewHeight)
{
    float originBlockSpan = m_cellScale * 256.0f;
    CVECTOR &cam = m_cam;
    cam.x = x;
    cam.y = y;
    cam.z = z;
    int baseOff = m_gridSize / 512;
    m_origin.x = (float)((int)(m_cam.x / originBlockSpan) - baseOff) * originBlockSpan;
    m_origin.y = 0.2f;
    m_origin.z = (float)((int)(m_cam.z / originBlockSpan) - baseOff) * originBlockSpan;

    CVECTOR vec;
    vec.x = 0.5f / invTan;
    vec.y = 0.5f / aspect;
    vec.z = 1.0f;
    NSEA_MAT3 scaleMatrix;
    NSEA_MAT3 work;
    NSEA_MAT3 mscale;
    mscale = *Mat3Scale(&scaleMatrix, &vec);

    vec.x = viewWidth;
    vec.y = viewHeight;
    vec.z = 1.0f;
    mscale = *Mat3MulMat(&work, Mat3Scale(&scaleMatrix, &vec), &mscale);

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
    vec = m_origin - m_cam;
    originDelta = *Mat3MulVec(&tmpVec, (const NSEA_MAT3 *)m_matrix, &vec);

    m_inv[0] = originDelta.z * cellAxisZ.y - cellAxisZ.z * originDelta.y;
    m_inv[1] = cellAxisZ.z * originDelta.x - originDelta.z * cellAxisZ.x;
    m_inv[2] = originDelta.y * cellAxisZ.x - cellAxisZ.y * originDelta.x;
    m_inv[4] = originDelta.z * cellAxisX.x - cellAxisX.z * originDelta.x;
    m_inv[3] = cellAxisX.z * originDelta.y - cellAxisX.y * originDelta.z;
    m_inv[5] = cellAxisX.y * originDelta.x - originDelta.y * cellAxisX.x;
    m_inv[7] = cellAxisX.z * cellAxisZ.x - cellAxisZ.z * cellAxisX.x;
    m_inv[6] = cellAxisX.y * cellAxisZ.z - cellAxisX.z * cellAxisZ.y;
    m_inv[8] = cellAxisZ.y * cellAxisX.x - cellAxisX.y * cellAxisZ.x;

    float invDet = 1.0f / (originDelta.x * m_inv[6] + originDelta.y * m_inv[7] + originDelta.z * m_inv[8]);
    for (int i = 0; i < (int)(NSEA_MATRIX_ELEMENT_COUNT); ++i)
    {
        m_inv[i] *= invDet;
    }
}

float NSEA::CalcDistanceFactor(CVECTOR point)
{
    CVECTOR local(point.x - m_cam.x, point.y - m_cam.y, point.z - m_cam.z);
    CVECTOR in = local;
    CVECTOR projectedPoint = *Mat3MulVec(&local, (const NSEA_MAT3 *)m_matrix, &in);
    float invW = 1.0f / projectedPoint.z;
    local.x = projectedPoint.x * invW;
    local.y = projectedPoint.y * invW;
    invW = invW * projectedPoint.z;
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
    double logTwo = log(2.0);
    int maxLevel = (int)(log(maxFactor * 100.0f) * 0.5 / logTwo);
    m_lodMax = maxLevel;
    if (maxLevel < 0)
        m_lodMax = 0;
    int minLevel = (int)(log(minFactor * 100.0f) * 0.5 / logTwo);
    m_lodMin = minLevel;
    if (minLevel < 0)
        m_lodMin = 0;
}

int NSEA::TestPoint(CVECTOR point)
{
    int flags = 0;
    if (((point - m_cam) | m_planes[4]) > 0.0f)
        flags = 0x10;
    if (((point - m_cam) | m_planes[0]) > 0.0f)
        flags |= 1;
    if (((point - m_cam) | m_planes[1]) > 0.0f)
        flags |= 2;
    if (((point - m_cam) | m_planes[2]) > 0.0f)
        flags |= 4;
    if (((point - m_cam) | m_planes[3]) > 0.0f)
        flags |= 8;
    return flags;
}

int NSEA::TestBox(CVECTOR min, CVECTOR max)
{
    int cornerFlags = TestPoint(MakeVec(min.x, min.y, min.z));
    int all = (unsigned char)cornerFlags;
    int corner;
    corner = TestPoint(MakeVec(min.x, max.y, min.z));
    all &= corner;
    cornerFlags |= corner;
    corner = TestPoint(MakeVec(max.x, min.y, min.z));
    all &= corner;
    cornerFlags |= corner;
    corner = TestPoint(MakeVec(max.x, max.y, min.z));
    all &= corner;
    cornerFlags |= corner;
    corner = TestPoint(MakeVec(min.x, min.y, max.z));
    all &= corner;
    cornerFlags |= corner;
    corner = TestPoint(MakeVec(min.x, max.y, max.z));
    all &= corner;
    cornerFlags |= corner;
    corner = TestPoint(MakeVec(max.x, min.y, max.z));
    all &= corner;
    cornerFlags |= corner;
    corner = TestPoint(MakeVec(max.x, max.y, max.z));
    all &= corner;
    cornerFlags |= corner;
    if (all != 0)
        return -1;
    return cornerFlags;
}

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
    char cellValue = (char)m_heightMap[level][(y << level) + x];
    if (cellValue == -2)
    {
        x <<= 1;
        y <<= 1;
        ++level;
        byte firstChild = NeighborBottom(x, y, level);
        byte secondChild = NeighborBottom(x + 1, y, level);
        return (firstChild == secondChild) ? firstChild : 0xff;
    }
    while (cellValue == -1)
    {
        x >>= 1;
        y >>= 1;
        --level;
        cellValue = (char)m_heightMap[level][(y << level) + x];
    }
    return cellValue;
}

char NSEA::NeighborTop(int x, int y, int level)
{
    char cellValue = (char)m_heightMap[level][(y << level) + x];
    if (cellValue == -2)
    {
        x <<= 1;
        y <<= 1;
        ++level;
        byte firstChild = NeighborTop(x, y + 1, level);
        byte secondChild = NeighborTop(x + 1, y + 1, level);
        return (firstChild == secondChild) ? firstChild : 0xff;
    }
    while (cellValue == -1)
    {
        x >>= 1;
        y >>= 1;
        --level;
        cellValue = (char)m_heightMap[level][(y << level) + x];
    }
    return cellValue;
}

char NSEA::NeighborLeft(int x, int y, int level)
{
    char cellValue = (char)m_heightMap[level][(y << level) + x];
    if (cellValue == -2)
    {
        x <<= 1;
        y <<= 1;
        ++level;
        byte firstChild = NeighborLeft(x + 1, y, level);
        byte secondChild = NeighborLeft(x + 1, y + 1, level);
        return (firstChild == secondChild) ? firstChild : 0xff;
    }
    while (cellValue == -1)
    {
        x >>= 1;
        y >>= 1;
        --level;
        cellValue = (char)m_heightMap[level][(y << level) + x];
    }
    return cellValue;
}

char NSEA::NeighborRight(int x, int y, int level)
{
    char cellValue = (char)m_heightMap[level][(y << level) + x];
    if (cellValue == -2)
    {
        x <<= 1;
        y <<= 1;
        ++level;
        byte firstChild = NeighborRight(x, y, level);
        byte secondChild = NeighborRight(x, y + 1, level);
        return (firstChild == secondChild) ? firstChild : 0xff;
    }
    while (cellValue == -1)
    {
        x >>= 1;
        y >>= 1;
        --level;
        cellValue = (char)m_heightMap[level][(y << level) + x];
    }
    return cellValue;
}

char NSEA::NeighborBottomLeft(int x, int y, int level)
{
    char cellValue = (char)m_heightMap[level][(y << level) + x];
    while (cellValue == -2)
    {
        y <<= 1;
        x = (x << 1) + 1;
        ++level;
        cellValue = (char)m_heightMap[level][(y << level) + x];
    }
    if (cellValue == -1)
    {
        do
        {
            y >>= 1;
            x >>= 1;
            --level;
            cellValue = (char)m_heightMap[level][(y << level) + x];
        } while (cellValue == -1);
    }
    return cellValue;
}

char NSEA::NeighborBottomRight(int x, int y, int level)
{
    char cellValue = (char)m_heightMap[level][(y << level) + x];
    while (cellValue == -2)
    {
        y <<= 1;
        x <<= 1;
        ++level;
        cellValue = (char)m_heightMap[level][(y << level) + x];
    }
    if (cellValue == -1)
    {
        do
        {
            x >>= 1;
            y >>= 1;
            --level;
            cellValue = (char)m_heightMap[level][(y << level) + x];
        } while (cellValue == -1);
    }
    return cellValue;
}

char NSEA::NeighborTopLeft(int x, int y, int level)
{
    char cellValue = (char)m_heightMap[level][(y << level) + x];
    while (cellValue == -2)
    {
        y = (y << 1) + 1;
        x = (x << 1) + 1;
        ++level;
        cellValue = (char)m_heightMap[level][(y << level) + x];
    }
    if (cellValue == -1)
    {
        do
        {
            x >>= 1;
            y >>= 1;
            --level;
            cellValue = (char)m_heightMap[level][(y << level) + x];
        } while (cellValue == -1);
    }
    return cellValue;
}

char NSEA::NeighborTopRight(int x, int y, int level)
{
    char cellValue = (char)m_heightMap[level][(y << level) + x];
    while (cellValue == -2)
    {
        y = (y << 1) + 1;
        x <<= 1;
        ++level;
        cellValue = (char)m_heightMap[level][(y << level) + x];
    }
    if (cellValue == -1)
    {
        do
        {
            y >>= 1;
            x >>= 1;
            --level;
            cellValue = (char)m_heightMap[level][(y << level) + x];
        } while (cellValue == -1);
    }
    return cellValue;
}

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

void NSEA::ColorizeVertices()
{
    NSEA_VERTEX *vertex = m_mesh.m_vertices;
    while (vertex < m_mesh.m_vertices + m_mesh.m_vertexCount)
    {
        CVECTOR vdir = MakeVec(vertex->pos.x - m_cam.x, vertex->pos.y - m_cam.y, vertex->pos.z - m_cam.z);
        float dist = (float)sqrt(~vdir);
        vdir = vdir / dist;
        CVECTOR normal(vertex->normal.x, vertex->normal.y, vertex->normal.z);
        float nlen = (float)sqrt(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
        CVECTOR divTmp;
        CVECTOR nn = *Vec3Div(&divTmp, &normal, nlen);
        float nd = -(nn | vdir);
        CVECTOR refl = nn * (nd + nd) + vdir;
        float refractedCos = (float)sqrt((nd * nd - 1.0f) * 0.5625f + 1.0f);
        float fresnelP = (nd - refractedCos * 0.75f) / (refractedCos * 0.75f + nd);
        float fresnelS = (nd * 0.75f - refractedCos) / (nd * 0.75f + refractedCos);
        float reflectance = (fresnelS * fresnelS + fresnelP * fresnelP) * 0.25f;
        int gray = (int)(reflectance * 255.0f);
        vertex->diffuse = (dword)(gray | ((gray | (gray << 8)) << 8));
        CVECTOR setTmp;
        CVECTOR specularColor =
            *Vec3Set(&setTmp, (1.0f - reflectance) * g_specularTint.x, (1.0f - reflectance) * g_specularTint.y,
                     (1.0f - reflectance) * g_specularTint.z);
        CVECTOR color;
        color.Copy(&specularColor);
        int fog = (int)(exp(-0.01f * dist) * 255.0);
        int red = (int)(color.x * 255.0f);
        int green = (int)(color.y * 255.0f);
        int blue = (int)(color.z * 255.0f);
        vertex->specular = ((dword)fog << 24) | ((dword)red << 16) | ((dword)green << 8) | (dword)blue;
        float reflectDenom = refl.y + 1.0f;
        vertex->u = (refl.x / reflectDenom + 1.0f) * 0.5f;
        vertex->v = (refl.z / reflectDenom + 1.0f) * 0.5f;
        ++vertex;
    }
}

void NSEA::FillPatchVertices(NSEA_VERTEX *verts, int originX, int originZ, int cells, int lod)
{
    float step = (float)(1 << lod) * m_cellScale;
    float z = (float)originZ * step + m_origin.z;
    if (cells >= 0)
    {
        NSEA_VERTEX *vertex = verts;
        int rows = cells + 1;
        float startX = (float)originX * step + m_origin.x;
        int rowCount = rows;
        do
        {
            float x = startX;
            int columnCount = rows;
            do
            {
                vertex->normal.z = 0.0f;
                vertex->pos.x = x;
                vertex->pos.y = m_origin.y;
                vertex->normal.x = 0.0f;
                vertex->pos.z = z;
                vertex->normal.y = m_cellScale;
                x += step;
                ++vertex;
            } while (--columnCount);
            z += step;
        } while (--rowCount);
    }

    int layer = 0;
    int level = lod;
    NSEA_GRID_CELL **gridBase = &m_lods[0].m_grids[0];
    NSEA_GRID_CELL **gridLevel = &m_lods[0].m_grids[lod];
    do
    {
        if (lod < layer + 5)
        {
            NSEA_VERTEX *vertex = verts;
            if (lod >= layer)
            {
                int dim = m_baseGrid >> level;
                NSEA_GRID_CELL *grid = *gridLevel;
                int endZ = originZ + cells;
                if (originZ <= endZ)
                {
                    int endX = originX + cells;
                    int row = originZ;
                    do
                    {
                        int col = originX;
                        do
                        {
                            NSEA_GRID_CELL *cell = &grid[(row & (dim - 1)) * dim + (col & (dim - 1))];
                            vertex->pos.y += cell->m_height.m_re;
                            vertex->normal.x += cell->m_normal.m_re;
                            vertex->normal.z += cell->m_normal.m_im;
                            ++vertex;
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
                int cellCount = cells >> shift;
                int dim = m_baseGrid;
                NSEA_GRID_CELL *grid = *gridBase;
                int startX = originX >> shift;
                int startZ = originZ >> shift;
                int endZ = startZ + cellCount;
                int endX = startX + cellCount;
                float inv = 1.0f / (float)factor;
                float rightHeightStep;
                float rightNormalXStep;
                float rightNormalZStep;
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
                                int leftColumn = col & (dim - 1);
                                NSEA_GRID_CELL *leftCell = &grid[rowBase + leftColumn];
                                float leftHeight = leftCell->m_height.m_re;
                                float leftHeightStep = (grid[nextBase + leftColumn].m_height.m_re - leftHeight) * inv;
                                float leftNormalX = leftCell->m_normal.m_re;
                                float leftNormalXStep = (grid[nextBase + leftColumn].m_normal.m_re - leftNormalX) * inv;
                                float leftNormalZ = leftCell->m_normal.m_im;
                                ++col;
                                int rightColumn = col & (dim - 1);
                                NSEA_GRID_CELL *rightCell = &grid[rowBase + rightColumn];
                                float rightHeight = rightCell->m_height.m_re;
                                rightHeightStep = (grid[nextBase + rightColumn].m_height.m_re - rightHeight) * inv;
                                float rightNormalX = rightCell->m_normal.m_re;
                                rightNormalXStep = (grid[nextBase + rightColumn].m_normal.m_re - rightNormalX) * inv;
                                float rightNormalZ = rightCell->m_normal.m_im;
                                rightNormalZStep = (grid[nextBase + rightColumn].m_normal.m_im - rightNormalZ) * inv;
                                if (factor > 0)
                                {
                                    for (int rr = 0; rr < factor; ++rr)
                                    {
                                        float hc = leftHeight;
                                        float nxc = leftNormalX;
                                        float nzc = leftNormalZ;
                                        for (int cc = 0; cc < factor; ++cc)
                                        {
                                            vertex->pos.y += hc;
                                            vertex->normal.x += nxc;
                                            vertex->normal.z += nzc;
                                            ++vertex;
                                            hc = (rightHeight - leftHeight) * inv + hc;
                                            nxc = (rightNormalX - leftNormalX) * inv + nxc;
                                            nzc = nzc + (rightNormalZ - leftNormalZ) * inv;
                                        }
                                        leftHeight += leftHeightStep;
                                        rightHeight += rightHeightStep;
                                        leftNormalX += leftNormalXStep;
                                        rightNormalX += rightNormalXStep;
                                        leftNormalZ += leftNormalXStep;
                                        rightNormalZ += rightNormalZStep;
                                        vertex += (cells + 1) - factor;
                                    }
                                }
                                vertex += factor - ((cells + 1) << shift);
                            } while (col < endX);
                        }
                        {
                            NSEA_GRID_CELL *node = &grid[(row & (dim - 1)) * dim + (col & (dim - 1))];
                            float height = node->m_height.m_re;
                            float nx = node->m_normal.m_re;
                            float nz = node->m_normal.m_im;
                            if (factor > 0)
                            {
                                for (int rr = 0; rr < factor; ++rr)
                                {
                                    vertex->pos.y += height;
                                    vertex->normal.x += nx;
                                    vertex->normal.z += nz;
                                    height += rightHeightStep;
                                    nx += rightNormalXStep;
                                    nz += rightNormalZStep;
                                    vertex += cells + 1;
                                }
                            }
                        }
                        ++row;
                        vertex -= cells;
                    } while (row < endZ);
                }
                int col = startX;
                if (col < endX)
                {
                    int rowBase = (row & (dim - 1)) * dim;
                    do
                    {
                        NSEA_GRID_CELL *edgeCell = &grid[rowBase + (col & (dim - 1))];
                        ++col;
                        NSEA_GRID_CELL *nextEdgeCell = &grid[rowBase + (col & (dim - 1))];
                        float edgeHeight = edgeCell->m_height.m_re;
                        float edgeHeightStep = (nextEdgeCell->m_height.m_re - edgeHeight) * inv;
                        float edgeNormalX = edgeCell->m_normal.m_re;
                        float edgeNormalXStep = (nextEdgeCell->m_normal.m_re - edgeNormalX) * inv;
                        float edgeNormalZ = edgeCell->m_normal.m_im;
                        float edgeNormalZStep = (nextEdgeCell->m_normal.m_im - edgeNormalZ) * inv;
                        if (factor > 0)
                        {
                            for (int rr = 0; rr < factor; ++rr)
                            {
                                vertex->pos.y += edgeHeight;
                                vertex->normal.x += edgeNormalX;
                                vertex->normal.z += edgeNormalZ;
                                ++vertex;
                                edgeHeight += edgeHeightStep;
                                edgeNormalX += edgeNormalXStep;
                                edgeNormalZ += edgeNormalZStep;
                            }
                        }
                    } while (col < endX);
                }
                NSEA_GRID_CELL *node = &grid[(row & (dim - 1)) * dim + (col & (dim - 1))];
                vertex->pos.y += node->m_height.m_re;
                vertex->normal.x += node->m_normal.m_re;
                vertex->normal.z += node->m_normal.m_im;
            }
        }
        ++layer;
        --level;
        gridBase += sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *);
        gridLevel += (sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *)) - 1;
    } while (layer < NSEA_LOD_COUNT);
}

void NSEA::AddRowCorrection(NSEA_VERTEX *verts, int x, int z, int cells, int lod)
{
    NSEA_VERTEX *vertex = verts;
    if (cells >= 0)
    {
        for (int i = 0; i <= cells; ++i)
        {
            vertex->pos.y = m_origin.y;
            vertex->normal.z = 0.0f;
            vertex->normal.x = 0.0f;
            vertex += NSEA_CORRECTION_VERTEX_STRIDE;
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
        vertex = verts;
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
                        vertex->pos.y += grid[(col & mask) + (z & mask) * dim].m_height.m_re;
                        vertex->normal.x += grid[(col & mask) + (z & mask) * dim].m_normal.m_re;
                        vertex->normal.z += grid[(col & mask) + (z & mask) * dim].m_normal.m_im;
                        vertex += NSEA_CORRECTION_VERTEX_STRIDE;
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
                        float height =
                            grid[(startZ & (m_baseGrid - 1)) * m_baseGrid + (col & (m_baseGrid - 1))].m_height.m_re;
                        float dh = (grid[(startZ & (m_baseGrid - 1)) * m_baseGrid + ((col + 1) & (m_baseGrid - 1))]
                                        .m_height.m_re
                                    - height)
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
                                vertex->pos.y += height;
                                vertex->normal.x += nx;
                                vertex->normal.z += nz;
                                vertex += NSEA_CORRECTION_VERTEX_STRIDE;
                                height += dh;
                                nx += dnx;
                                nz += dnz;
                            } while (--k);
                        }
                        ++col;
                    } while (col < startX + (cells >> shift));
                }
                vertex->pos.y +=
                    grid[(startZ & (m_baseGrid - 1)) * m_baseGrid + (col & (m_baseGrid - 1))].m_height.m_re;
                vertex->normal.x +=
                    grid[(startZ & (m_baseGrid - 1)) * m_baseGrid + (col & (m_baseGrid - 1))].m_normal.m_re;
                vertex->normal.z +=
                    grid[(startZ & (m_baseGrid - 1)) * m_baseGrid + (col & (m_baseGrid - 1))].m_normal.m_im;
            }
        }
        ++layer;
        gridLevel += (sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *)) - 1;
        --level;
        gridBase += sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *);
    } while (layer < NSEA_LOD_COUNT);
}
void NSEA::AddColumnCorrection(NSEA_VERTEX *verts, int x, int z, int cells, int lod)
{
    NSEA_VERTEX *vertex = verts;
    int stride = cells * 4 + 2;
    if (cells >= 0)
    {
        int vertexCount = cells + 1;
        do
        {
            vertex->pos.y = m_origin.y;
            vertex->normal.z = 0.0f;
            vertex->normal.x = 0.0f;
            vertex += stride;
        } while (--vertexCount);
    }
    int level = lod;
    int layer = 0;
    NSEA_GRID_CELL **gridBase = &m_lods[0].m_grids[0];
    NSEA_GRID_CELL **gridLevel = &m_lods[0].m_grids[lod];
    NSEA_GRID_CELL *grid;
    do
    {
        vertex = verts;
        if (lod < layer + 5)
        {
            if (lod >= layer)
            {
                grid = *gridLevel;
                int dim = m_baseGrid >> level;
                int endZ = z + cells;
                for (int row = z; row <= endZ; ++row)
                {
                    vertex->pos.y += grid[(row & (dim - 1)) * dim + (x & (dim - 1))].m_height.m_re;
                    vertex->normal.x += grid[(row & (dim - 1)) * dim + (x & (dim - 1))].m_normal.m_re;
                    vertex->normal.z += grid[(row & (dim - 1)) * dim + (x & (dim - 1))].m_normal.m_im;
                    vertex += stride;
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
                    NSEA_GRID_CELL *rowCell = &grid[(row & mask) * dim + (startX & mask)];
                    NSEA_GRID_CELL *nextRowCell = &grid[((row + 1) & mask) * dim + (startX & mask)];
                    float height = rowCell->m_height.m_re;
                    float dh = (nextRowCell->m_height.m_re - height) * inv;
                    float nx = rowCell->m_normal.m_re;
                    float dnx = (nextRowCell->m_normal.m_re - nx) * inv;
                    float nz = rowCell->m_normal.m_im;
                    float dnz = (nextRowCell->m_normal.m_im - nz) * inv;
                    if (factor > 0)
                    {
                        int k = factor;
                        do
                        {
                            vertex->pos.y += height;
                            vertex->normal.x += nx;
                            vertex->normal.z += nz;
                            vertex += stride;
                            height += dh;
                            nx += dnx;
                            nz += dnz;
                        } while (--k);
                    }
                        ++row;
                }
                NSEA_GRID_CELL *end = &grid[(row & mask) * dim + (startX & mask)];
                vertex->pos.y += end->m_height.m_re;
                vertex->normal.x += end->m_normal.m_re;
                vertex->normal.z += end->m_normal.m_im;
            }
        }
        ++layer;
        gridLevel += (sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *)) - 1;
        --level;
        gridBase += sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *);
    } while (layer < NSEA_LOD_COUNT);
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
        gridLevel += (sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *)) - 1;
        --level;
        gridBase += sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *);
    } while (layer < NSEA_LOD_COUNT);
}

void NSEA::BuildPatch(int x, int y, int size, int lod, int flags)
{
    int cells = size >> lod;
    int originX = x >> lod;
    int originZ = y >> lod;
    int rowLen = cells + 1;

    FillPatchVertices(m_mesh.m_vertices, originX, originZ, cells, lod);
    if (flags & 0x200)
        AddRowCorrection(m_mesh.m_vertices, originX >> 1, originZ >> 1, cells >> 1, lod + 1);
    if (flags & 0x400)
        AddColumnCorrection(m_mesh.m_vertices, originX >> 1, originZ >> 1, cells >> 1, lod + 1);
    if (flags & 0x100)
        AddRowCorrection(m_mesh.m_vertices + cells * rowLen, originX >> 1, (originZ + cells) >> 1, cells >> 1, lod + 1);
    if (flags & 0x800)
        AddColumnCorrection(m_mesh.m_vertices + rowLen - 1, (originX + cells) >> 1, originZ >> 1, cells >> 1, lod + 1);

    if (flags & 2)
        AddCornerVertex(m_mesh.m_vertices, originX >> 2, originZ >> 2, lod + 2);
    else if (flags & 0x20)
        AddCornerVertex(m_mesh.m_vertices, originX >> 1, originZ >> 1, lod + 1);
    if (flags & 8)
        AddCornerVertex(m_mesh.m_vertices + rowLen - 1, (originX + cells) >> 2, originZ >> 2, lod + 2);
    else if (flags & 0x80)
        AddCornerVertex(m_mesh.m_vertices + rowLen - 1, (originX + cells) >> 1, originZ >> 1, lod + 1);
    if (flags & 1)
        AddCornerVertex(m_mesh.m_vertices + cells * rowLen, originX >> 2, (originZ + cells) >> 2, lod + 2);
    else if (flags & 0x10)
        AddCornerVertex(m_mesh.m_vertices + cells * rowLen, originX >> 1, (originZ + cells) >> 1, lod + 1);
    if (flags & 4)
        AddCornerVertex(m_mesh.m_vertices + rowLen * rowLen - 1, (originX + cells) >> 2, (originZ + cells) >> 2,
                        lod + 2);
    else if (flags & 0x40)
        AddCornerVertex(m_mesh.m_vertices + rowLen * rowLen - 1, (originX + cells) >> 1, (originZ + cells) >> 1,
                        lod + 1);

    NSEA_TRI *triangle = m_mesh.m_triangles;

    if (1 < cells - 1)
    {
        int row = 1;
        int base = rowLen;
        do
        {
            int column = 1;
            do
            {
                if (((column + originX) ^ (row + originZ)) & 1)
                {
                    int topRight = column + 1 + base;
                    triangle->vertexB = column + base;
                    int bottomLeft = base + rowLen + column;
                    triangle->vertexA = topRight;
                    triangle->vertexC = bottomLeft;
                    triangle->texture = m_material;
                    ++triangle;
                    triangle->vertexA = bottomLeft;
                    triangle->vertexB = base + rowLen + 1 + column;
                    triangle->vertexC = topRight;
                    triangle->texture = m_material;
                    ++triangle;
                }
                else
                {
                    int nextRowBase = base + rowLen;
                    triangle->vertexA = column + base;
                    triangle->vertexB = column + 1 + base;
                    triangle->vertexC = nextRowBase + 1 + column;
                    triangle->texture = m_material;
                    ++triangle;
                    triangle->vertexA = nextRowBase + 1 + column;
                    triangle->vertexB = nextRowBase + column;
                    triangle->vertexC = column + base;
                    triangle->texture = m_material;
                    ++triangle;
                }
                ++column;
            } while (column < cells - 1);
            ++row;
            base += rowLen;
        } while (row < cells - 1);
    }

    int half = cells >> 1;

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
                triangle->vertexA = innerOdd;
                triangle->vertexC = topOdd;
                triangle->vertexB = topEven - 2;
                triangle->texture = m_material;
                ++triangle;
                triangle->vertexB = topEven;
                triangle->vertexA = topOdd;
                triangle->vertexC = innerOdd;
                triangle->texture = m_material;
                ++triangle;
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
            triangle->vertexC = topEven;
            triangle->vertexA = cells + topEven;
            triangle->vertexB = topEven - 2;
            triangle->texture = m_material;
            ++triangle;
            topEven += 2;
            --cnt;
        } while (cnt);
    }

    int innerBandCount = half - 1;

    if (innerBandCount > 0)
    {
        int topEven = 2;
        int innerEven = cells + 3;
        int cnt = innerBandCount;
        do
        {
            triangle->vertexA = innerEven;
            triangle->vertexB = innerEven - 1;
            triangle->vertexC = topEven;
            triangle->texture = m_material;
            ++triangle;
            triangle->vertexB = innerEven + 1;
            triangle->texture = m_material;
            triangle->vertexA = topEven;
            triangle->vertexC = innerEven;
            ++triangle;
            topEven += 2;
            innerEven += 2;
            --cnt;
        } while (cnt);
    }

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
                triangle->vertexA = neighborVertex;
                triangle->vertexC = sideEdgeVertex;
                triangle->vertexB = sideEdgeVertex - rowLen;
                triangle->texture = m_material;
                ++triangle;
                triangle->vertexB = sideEdgeVertex + rowLen;
                triangle->texture = m_material;
                triangle->vertexA = sideEdgeVertex;
                triangle->vertexC = neighborVertex;
                ++triangle;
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
            triangle->vertexC = neighborVertex;
            int offsetVertex = (-1 - rowLen) + neighborVertex;
            neighborVertex += stepRows;
            triangle->vertexA = offsetVertex;
            triangle->vertexB = sideEdgeVertex - rowLen;
            triangle->texture = m_material;
            sideEdgeVertex += stepRows;
            ++triangle;
            --cnt;
        } while (cnt);
    }

    {
        int innerVertex = cells + rowLen * 2;
        if (innerBandCount > 0)
        {
            int adjacentVertex = innerVertex - 1;
            int triangleCount = innerBandCount;
            do
            {
                triangle->vertexA = adjacentVertex;
                triangle->vertexC = innerVertex;
                triangle->vertexB = (innerVertex - rowLen) - 1;
                triangle->texture = m_material;
                ++triangle;
                int offsetVertex = cells + innerVertex;
                innerVertex += stepRows;
                triangle->vertexA = (innerVertex - stepRows);
                triangle->vertexB = offsetVertex;
                triangle->vertexC = adjacentVertex;
                triangle->texture = m_material;
                ++triangle;
                adjacentVertex += stepRows;
                --triangleCount;
            } while (triangleCount);
        }
    }

    if ((flags & 0x100) == 0)
    {
        if (half > 0)
        {
            int edgeVertex = rowLen * rowLen;
            int triangleCount = half;
            do
            {
                int nextEdgeVertex = edgeVertex - 2;
                triangle->vertexB = edgeVertex - 1;
                triangle->vertexC = nextEdgeVertex;
                triangle->vertexA = nextEdgeVertex - rowLen;
                triangle->texture = m_material;
                ++triangle;
                triangle->vertexC = nextEdgeVertex - rowLen;
                triangle->texture = m_material;
                triangle->vertexA = nextEdgeVertex;
                triangle->vertexB = edgeVertex - 3;
                ++triangle;
                --triangleCount;
                edgeVertex = nextEdgeVertex;
            } while (triangleCount);
        }
    }
    else if (half > 0)
    {
        int edgeVertex = rowLen * rowLen;
        int triangleCount = half;
        do
        {
            triangle->vertexA = (edgeVertex - 2) - rowLen;
            triangle->vertexB = edgeVertex - 1;
            triangle->vertexC = edgeVertex - 3;
            triangle->texture = m_material;
            ++triangle;
            --triangleCount;
            edgeVertex -= 2;
        } while (triangleCount);
    }

    {
        int edgeVertex = rowLen * rowLen - 3;
        if (innerBandCount > 0)
        {
            int triangleCount = innerBandCount;
            do
            {
                triangle->vertexC = edgeVertex;
                int innerVertex = edgeVertex - rowLen;
                triangle->vertexA = innerVertex;
                triangle->vertexB = innerVertex + 1;
                triangle->texture = m_material;
                ++triangle;
                triangle->vertexC = innerVertex;
                triangle->texture = m_material;
                triangle->vertexA = edgeVertex;
                triangle->vertexB = innerVertex - 1;
                ++triangle;
                edgeVertex -= 2;
                --triangleCount;
            } while (triangleCount);
        }
    }

    if ((flags & 0x400) == 0)
    {
        int edgeVertex = (cells - 1) * rowLen;
        if (half > 0)
        {
            int innerVertex = edgeVertex + 1;
            int triangleCount = half;
            do
            {
                triangle->vertexA = innerVertex;
                triangle->vertexB = innerVertex - 1 + rowLen;
                triangle->texture = m_material;
                triangle->vertexC = edgeVertex;
                ++triangle;
                triangle->vertexB = edgeVertex - rowLen;
                triangle->texture = m_material;
                triangle->vertexA = edgeVertex;
                triangle->vertexC = innerVertex;
                ++triangle;
                edgeVertex -= 2 * rowLen;
                innerVertex -= 2 * rowLen;
                --triangleCount;
            } while (triangleCount);
        }
    }
    else
    {
        int edgeVertex = (cells - 1) * rowLen;
        if (half > 0)
        {
            int innerVertex = edgeVertex + rowLen;
            int triangleCount = half;
            do
            {
                triangle->vertexB = innerVertex;
                int adjacentVertex = (1 - rowLen) + innerVertex;
                innerVertex -= 2 * rowLen;
                triangle->vertexA = adjacentVertex;
                adjacentVertex = edgeVertex - rowLen;
                edgeVertex -= 2 * rowLen;
                triangle->vertexC = adjacentVertex;
                triangle->texture = m_material;
                ++triangle;
                --triangleCount;
            } while (triangleCount);
        }
    }

    {
        int edgeVertex = (cells - 2) * rowLen;
        if (innerBandCount > 0)
        {
            int innerVertex = edgeVertex + 1;
            int triangleCount = innerBandCount;
            do
            {
                triangle->vertexA = innerVertex;
                triangle->vertexB = innerVertex + rowLen;
                triangle->texture = m_material;
                triangle->vertexC = edgeVertex;
                ++triangle;
                triangle->vertexB = (edgeVertex - rowLen) + 1;
                triangle->texture = m_material;
                triangle->vertexA = edgeVertex;
                triangle->vertexC = innerVertex;
                ++triangle;
                edgeVertex -= 2 * rowLen;
                innerVertex -= 2 * rowLen;
                --triangleCount;
            } while (triangleCount);
        }
    }

    int total = rowLen * rowLen;
    int vertexCount = total;
    CVECTOR cam;
    cam.x = m_cam.x;
    cam.z = m_cam.z;

    if (flags & 0x2000)
    {
        if (rowLen > 0)
        {
            NSEA_VERTEX *src = m_mesh.m_vertices;
            NSEA_VERTEX *dst = &m_mesh.m_vertices[vertexCount];
            int triangleCount = rowLen;
            vertexCount += rowLen;
            do
            {
                CVECTOR pos = src->pos;
                CVECTOR dir = MakeVec(pos.x - cam.x, 0.0f, pos.z - cam.z);
                float length = (float)sqrt(dir.z * dir.z + dir.y * dir.y + dir.x * dir.x);
                CVECTOR scaled = dir / length * 10000.0f;
                dst->pos = MakeVec(scaled.x + cam.x, scaled.y + pos.y, scaled.z + cam.z);
                dst->normal = MakeVec(0.0f, 1.0f, 0.0f);
                ++src;
                ++dst;
            } while (--triangleCount);
        }
        if (cells > 0)
        {
            int j = vertexCount - rowLen;
            for (int c = 1; c <= cells; ++c)
            {
                int base = j + c - 1;
                triangle->vertexA = base;
                triangle->vertexB = j + c;
                triangle->vertexC = c;
                triangle->texture = m_material;
                ++triangle;
                triangle->vertexA = c;
                triangle->vertexB = c - 1;
                triangle->vertexC = base;
                triangle->texture = m_material;
                ++triangle;
            }
        }
    }

    if (flags & 0x1000)
    {
        int last = total - 1;
        if (rowLen > 0)
        {
            NSEA_VERTEX *src = &m_mesh.m_vertices[last];
            NSEA_VERTEX *dst = &m_mesh.m_vertices[vertexCount];
            int triangleCount = rowLen;
            vertexCount += rowLen;
            do
            {
                CVECTOR pos = src->pos;
                CVECTOR dir = MakeVec(pos.x - cam.x, 0.0f, pos.z - cam.z);
                float length = (float)sqrt(dir.x * dir.x + dir.z * dir.z + dir.y * dir.y);
                CVECTOR scaled = dir / length * 10000.0f;
                dst->pos = MakeVec(scaled.x + cam.x, scaled.y + pos.y, scaled.z + cam.z);
                dst->normal = MakeVec(0.0f, 1.0f, 0.0f);
                ++dst;
                --src;
            } while (--triangleCount);
        }
        int edgeVertex = last;
        if (cells > 0)
        {
            int run = vertexCount - rowLen;
            int previousEdgeVertex = last - 1;
            for (;;)
            {
                triangle->vertexA = run;
                triangle->vertexB = run + 1;
                triangle->vertexC = previousEdgeVertex;
                triangle->texture = m_material;
                ++triangle;
                triangle->vertexA = previousEdgeVertex;
                triangle->vertexB = edgeVertex;
                triangle->vertexC = run;
                triangle->texture = m_material;
                ++run;
                --edgeVertex;
                --previousEdgeVertex;
                ++triangle;
                if (run + rowLen - vertexCount >= cells)
                    break;
            }
        }
    }

    if (flags & 0x8000)
    {
        if (rowLen > 0)
        {
            NSEA_VERTEX *src = &m_mesh.m_vertices[cells];
            NSEA_VERTEX *dst = &m_mesh.m_vertices[vertexCount];
            int triangleCount = rowLen;
            vertexCount += rowLen;
            do
            {
                CVECTOR pos = src->pos;
                CVECTOR dir = MakeVec(pos.x - cam.x, 0.0f, pos.z - cam.z);
                float length = (float)sqrt(dir.x * dir.x + dir.z * dir.z + dir.y * dir.y);
                CVECTOR scaled = dir / length * 10000.0f;
                dst->pos = MakeVec(scaled.x + cam.x, scaled.y + pos.y, scaled.z + cam.z);
                dst->normal = MakeVec(0.0f, 1.0f, 0.0f);
                ++dst;
                src += rowLen;
            } while (--triangleCount);
        }
        int edgeVertex = cells;
        if (cells > 0)
        {
            int run = vertexCount - rowLen;
            int nextEdgeVertex = cells + cells + 1;
            for (;;)
            {
                triangle->vertexA = run;
                triangle->vertexB = run + 1;
                triangle->vertexC = nextEdgeVertex;
                triangle->texture = m_material;
                ++triangle;
                triangle->vertexA = nextEdgeVertex;
                triangle->vertexB = edgeVertex;
                triangle->vertexC = run;
                triangle->texture = m_material;
                ++run;
                edgeVertex += rowLen;
                nextEdgeVertex += rowLen;
                ++triangle;
                if (run + rowLen - vertexCount >= cells)
                    break;
            }
        }
    }

    if (flags & 0x4000)
    {
        int edgeStart = (cells + 1) * cells;
        if (rowLen > 0)
        {
            NSEA_VERTEX *src = &m_mesh.m_vertices[edgeStart];
            NSEA_VERTEX *dst = &m_mesh.m_vertices[vertexCount];
            int triangleCount = rowLen;
            vertexCount += rowLen;
            do
            {
                CVECTOR pos = src->pos;
                CVECTOR dir = MakeVec(pos.x - cam.x, 0.0f, pos.z - cam.z);
                float length = (float)sqrt(dir.x * dir.x + dir.z * dir.z + dir.y * dir.y);
                CVECTOR scaled = dir / length * 10000.0f;
                dst->pos = MakeVec(scaled.x + cam.x, scaled.y + pos.y, scaled.z + cam.z);
                dst->normal = MakeVec(0.0f, 1.0f, 0.0f);
                ++dst;
                src -= rowLen;
            } while (--triangleCount);
        }
        int edgeVertex = edgeStart;
        if (cells > 0)
        {
            int run = vertexCount - rowLen;
            for (;;)
            {
                int previousVertex = edgeVertex;
                triangle->vertexA = run;
                triangle->vertexB = run + 1;
                triangle->vertexC = previousVertex - rowLen;
                triangle->texture = m_material;
                edgeVertex -= rowLen;
                ++triangle;
                triangle->vertexA = edgeVertex;
                triangle->vertexB = previousVertex;
                triangle->vertexC = run;
                triangle->texture = m_material;
                ++run;
                ++triangle;
                if (run + rowLen - vertexCount >= cells)
                    break;
            }
        }
    }

    m_mesh.m_vertexCount = vertexCount;
    m_mesh.m_triangleCount = (int)(triangle - m_mesh.m_triangles);
    ColorizeVertices();
    m_service->DrawMesh((dword)&m_mesh);
}
