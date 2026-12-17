#include <windows.h>
#include <string.h>
#include "WATER_TRAIL.h"

extern TRAIL_CLIP_VERTEX g_polyBufferA[16];
extern TRAIL_CLIP_VERTEX g_polyBufferB[16];

int g_frothTexture = -1;
char g_frothTextureName[] = "froth.tf";
int g_trailTexture = -1;
TRAIL_CLIP_VERTEX *g_polyCur = g_polyBufferA;
TRAIL_CLIP_VERTEX *g_polyOut = g_polyBufferB;
char g_trailTextureName[] = "trail.tf";
char g_coordinatorType[] = "coordinator";
char g_coordinatorClass[] = "coordinator";
char g_seaName[] = "sea";

TRAIL_SEA *g_sea;
dword g_bb24;
TRAIL_LINE g_lineB;
dword g_polyCount;
TRAIL_TRIANGLE_RECORD g_renderTriangles[2048];
TRAIL_LINE g_edge2Line;
dword g_47B44;
TRAIL_INDEX g_indices[2048];
TRAIL_LINE g_edge1Line;
int g_candidates[8096];
float g_579D4;
float g_579D8;
dword g_579DC;
float g_579E0;
dword g_579E4;
TRAIL_CLIP_VERTEX g_polyBufferA[16];
TRAIL_CLIP_VERTEX g_polyBufferB[16];
float g_centerX;
float g_centerZ;
TRAIL_LINE g_lineA;
dword g_57C7C;
TRAIL_RENDER_DESC g_renderDesc;
TRAIL_SEA *g_seaObject;
float *g_colorPtr;
byte g_dead_57CE8[0x204];
byte g_dropCandidate;
