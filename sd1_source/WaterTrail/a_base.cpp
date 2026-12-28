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

dword GAME_ENTITY::SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5)
{
    m_value[0] = value0;
    m_value[1] = value1;
    m_value[2] = value2;
    m_value[3] = value3;
    m_value[4] = value4;
    m_value[5] = value5;
    return 1;
}

dword GAME_ENTITY::SetValue(dword index, float value)
{
    m_value[index] = value;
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

// ---- module data ---------------------------------------------------------

extern TRAIL_CLIP_VERTEX g_polyBufferA[16];
extern TRAIL_CLIP_VERTEX g_polyBufferB[16];

int g_frothTexture = INVALID_TEXTURE;
char g_frothTextureName[] = "froth.tf";
int g_trailTexture = INVALID_TEXTURE;
TRAIL_CLIP_VERTEX *g_polyCur = g_polyBufferA;
TRAIL_CLIP_VERTEX *g_polyOut = g_polyBufferB;
char g_trailTextureName[] = "trail.tf";
char g_coordinatorType[] = "coordinator";
char g_coordinatorClass[] = "coordinator";
char g_seaName[] = "sea";

SEA *g_sea;
dword g_unk_bb24;
TRAIL_LINE g_lineB;
dword g_polyCount;
TRAIL_TRIANGLE_RECORD g_renderTriangles[2048];
TRAIL_LINE g_edge2Line;
dword g_unk_47B44;
TRAIL_INDEX g_indices[2048];
TRAIL_LINE g_edge1Line;
int g_candidates[8096];
float g_centerDistanceB;
float g_edgeLengthScale;
dword g_projectionMode;
float g_centerDistanceA;
dword g_unk_579E4;
TRAIL_CLIP_VERTEX g_polyBufferA[16];
TRAIL_CLIP_VERTEX g_polyBufferB[16];
float g_centerX;
float g_centerZ;
TRAIL_LINE g_lineA;
dword g_unk_57C7C;
TRAIL_RENDER_DESC g_renderDesc;
float g_trailMatrix[16];
SEA *g_seaObject;
float *g_colorPtr;
byte g_unk_57CE8[0x204];
byte g_dropCandidate;
