#include <windows.h>
#include <string.h>
#include "WATER_TRAIL.h"

GAME_ENTITY::GAME_ENTITY()
{
    memset(&m_matrix, 0, sizeof(m_matrix));
    memset(m_angles.v, 0, sizeof(m_angles.v));
    memset(m_value, 0, sizeof(m_value));
    m_active = 1;
    m_handle = -1;
}

BOOL GAME_ENTITY::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

dword GAME_ENTITY::SetAllValues(float posX, float posY, float posZ, float dirX, float dirY, float dirZ)
{
    m_value[0] = posX;
    m_value[1] = posY;
    m_value[2] = posZ;
    m_value[3] = dirX;
    m_value[4] = dirY;
    m_value[5] = dirZ;
    return 1;
}

dword GAME_ENTITY::SetValue(dword componentIndex, float componentValue)
{
    if (componentIndex >= GAME_ENTITY_VALUE_COUNT)
    {
        return 0;
    }
    m_value[componentIndex] = componentValue;
    return 1;
}

long GAME_ENTITY::Execute(dword delta)
{
    return 0;
}

long GAME_ENTITY::ProcessMessage(LPBYTE pData)
{
    return 0;
}

long GAME_ENTITY::Realize(dword, long)
{
    return 1;
}

extern TRAIL_CLIP_VERTEX g_polyBufferA[WATERTRAIL_POLY_BUFFER_CAPACITY];
extern TRAIL_CLIP_VERTEX g_polyBufferB[WATERTRAIL_POLY_BUFFER_CAPACITY];

int g_frothTexture = INVALID_TEXTURE;
int g_trailTexture = INVALID_TEXTURE;
TRAIL_CLIP_VERTEX *g_polyCur = g_polyBufferA;
TRAIL_CLIP_VERTEX *g_polyOut = g_polyBufferB;

SEA *g_sea;
dword g_unk_bb24;
TRAIL_LINE g_lineB;
dword g_polyCount;
TRAIL_TRIANGLE_RECORD g_renderTriangles[WATERTRAIL_RENDER_TRIANGLE_CAPACITY];
TRAIL_LINE g_edge2Line;
dword g_unk_47B44;
TRAIL_INDEX g_indices[WATERTRAIL_INDEX_CAPACITY];
TRAIL_LINE g_edge1Line;
int g_candidates[WATERTRAIL_CANDIDATE_CAPACITY];
float g_centerDistanceB;
float g_edgeLengthScale;
dword g_projectionMode;
float g_centerDistanceA;
dword g_unk_579E4;
TRAIL_CLIP_VERTEX g_polyBufferA[WATERTRAIL_POLY_BUFFER_CAPACITY];
TRAIL_CLIP_VERTEX g_polyBufferB[WATERTRAIL_POLY_BUFFER_CAPACITY];
float g_centerX;
float g_centerZ;
TRAIL_LINE g_lineA;
dword g_unk_57C7C;
TRAIL_RENDER_DESC g_renderDesc;
float g_trailMatrix[WATERTRAIL_MATRIX_ELEMENT_COUNT];
SEA *g_seaObject;
float *g_colorPtr;
byte g_unk_57CE8[0x204];
byte g_dropCandidate;
