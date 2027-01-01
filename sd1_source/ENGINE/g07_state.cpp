#include <windows.h>
#include "g07_geometry.h"

byte *g_geometryBitBuffer = 0;
int g_geometryBitPosition = 0;
double *g_candidateNormal = 0;

int g_bestTriangleIndex = 0;
dword g_tempVertexKey = 0;
int g_bestSplitCount = 0;
dword g_bestScore = 0;
int g_bestBackCount = 0;
int g_bestFrontCount = 0;
int g_curSplitCount = 0;
double g_secondEdgeT = 0.0;
int g_candidateLoop = 0;
int g_otherLoop = 0;
int g_prevVertexIndex = 0;
int g_curScore = 0;
int g_frontCount = 0;
dword g_planeKey0 = 0;
dword g_planeKey1 = 0;
dword g_planeKey2 = 0;
int g_nodeIdCount = 0;
int g_oddVertex = 0;
int g_nextVertexKey = 0;
double g_vertexDistances[ENGINE_VERTEX_DISTANCE_COUNT] = {0.0, 0.0, 0.0};
dword *g_bspIdWrite = 0;
double g_candidatePlaneD = 0.0;
GeometryVertexKey g_intersection1;
GeometryVertexKey g_intersection2;
int g_nextVertexIndex = 0;
GeometryTriangle *g_currentTriangle = 0;
BspNode *g_bspNodeWrite = 0;
GeometryTriangle *g_lastAllocatedTriangle = 0;
GeometryTriangle g_planeTriangle;

void GeometryNullStub1()
{
}

void GeometryNullStub2()
{
}

void GeometryNullStub3()
{
}

void GeometryNullStub4()
{
}
