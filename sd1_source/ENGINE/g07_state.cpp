#include <windows.h>
#include "g07_geometry.h"

byte  *g_geometryBitBuffer = 0;                 // 0x439e10
int    g_geometryBitPosition = 0;               // 0x439e14
double *g_candidateNormal = 0;                  // 0x439e18

int    g_bestTriangleIndex = 0;                 // 0x439cb0
dword  g_tempVertexKey = 0;                     // 0x439cb4
int    g_bestSplitCount = 0;                    // 0x439cb8
dword  g_bestScore = 0;                         // 0x439cbc
int    g_bestBackCount = 0;                     // 0x439cc0
int    g_bestFrontCount = 0;                    // 0x439cc4
int    g_curSplitCount = 0;                     // 0x439cc8
double g_secondEdgeT = 0.0;                     // 0x439cd0
int    g_candidateLoop = 0;                     // 0x439cd8
int    g_otherLoop = 0;                         // 0x439cdc
int    g_prevVertexIndex = 0;                   // 0x439ce0
int    g_curScore = 0;                          // 0x439ce4
int    g_frontCount = 0;                        // 0x439ce8
dword  g_planeKey0 = 0;                         // 0x439cec
dword  g_planeKey1 = 0;                         // 0x439cf0
dword  g_planeKey2 = 0;                         // 0x439cf4
int    g_nodeIdCount = 0;                       // 0x439cf8
int    g_oddVertex = 0;                         // 0x439cfc
int    g_nextVertexKey = 0;                     // 0x439d00
double g_vertexDistances[3] = { 0.0, 0.0, 0.0 }; // 0x439d08
dword *g_bspIdWrite = 0;                        // 0x439d20
double g_candidatePlaneD = 0.0;                 // 0x439d28
GeometryVertexKey g_intersection1;              // 0x439d30
GeometryVertexKey g_intersection2;              // 0x439d50
int    g_nextVertexIndex = 0;                   // 0x439d74
GeometryTriangle *g_currentTriangle = 0;        // 0x439d78
BspNode *g_bspNodeWrite = 0;                    // 0x439d80
GeometryTriangle *g_lastAllocatedTriangle = 0;  // 0x439d84
GeometryTriangle g_planeTriangle;               // 0x439d88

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
