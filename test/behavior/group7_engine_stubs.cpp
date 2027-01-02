#include <windows.h>
#include <string.h>
#include "ENGINE/ENGINE_SERVER_TYPES.h"
#include "ENGINE/g05_gdi.h"
#include "ENGINE/g07_geometry.h"
#include "ENGINE/g11_skin.h"
#include "ENGINE/g12_math.h"

ENGINE *lpContext = 0;

void RECT_F::Offset(float dx, float dy)
{
    left = left + dx;
    right = right + dx;
    top = top + dy;
    bottom = bottom + dy;
}

float g_secondTextureScale = 1.0f;
float g_depthFogScale = 0.02f;
float g_accumulatedArea = 0.0f;

byte g_group7SpritePixels[4096];
int g_group7SpritePitchBytes = 2;
int g_group7DrawCalls = 0;
int g_group7CreateSpriteCount = 0;
DDSURFACEDESC2 g_group7Caps;

GEOMETRY::GEOMETRY()
{
    memset(this, 0, sizeof(*this));
}

GEOMETRY::~GEOMETRY()
{
}

GEOMETRY g_geometryCache;

GeometryGroup *GEOMETRY::GetTrack(void **outVertices, void **outTriangles, int, int)
{
    if (outVertices)
        *outVertices = 0;
    if (outTriangles)
        *outTriangles = 0;
    return 0;
}

int GEOMETRY::GetFrameCount(int)
{
    return 0;
}

GeometryVec3 *GeometryVec3::Set(float x, float y, float z)
{
    m_x = x;
    m_y = y;
    m_z = z;
    return this;
}

double __fastcall GeometryLengthSquared(const float *vector)
{
    return (double)vector[0] * vector[0] + (double)vector[1] * vector[1] + (double)vector[2] * vector[2];
}

char *ENGINE::CreateSprite(int *outIndex, const RECT *)
{
    if (outIndex)
        *outIndex = 7;
    ++g_group7CreateSpriteCount;
    return 0;
}

void ENGINE::SetSpriteSystemLocked(int, int)
{
}

void ENGINE::ReleaseSprite(int)
{
}

int ENGINE::GetSpriteLineSize(int)
{
    return g_group7SpritePitchBytes;
}

dword ENGINE::DrawSpriteBlend(int, int, RECT *, RECT *, int)
{
    ++g_group7DrawCalls;
    return 0;
}

void *ENGINE::SpriteLock(long)
{
    return g_group7SpritePixels;
}

int ENGINE::UnlockSprite(int, int)
{
    return 0;
}

char *ENGINE::SetRenderState(int, dword)
{
    return 0;
}

int ENGINE::GetRenderState(int, dword *)
{
    return 0;
}

int ENGINE::CreateTexture(char *fname)
{
    strncpy(lpContext->m_textureSlots[7].m_name, fname, sizeof(lpContext->m_textureSlots[7].m_name) - 1);
    lpContext->m_textureSlots[7].m_name[sizeof(lpContext->m_textureSlots[7].m_name) - 1] = 0;
    return 7;
}

DDSURFACEDESC2 *ENGINE::GetTextureDesc(int)
{
    return &g_group7Caps;
}

int ENGINE::BindTexture(int, int)
{
    return 0;
}

dword ENGINE::SendEntityCommand(dword, int vertexCount, dword)
{
    return (dword)vertexCount;
}
