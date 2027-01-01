#ifndef _ENGINE_SKIN_H_
#define _ENGINE_SKIN_H_

#include <windows.h>
#include "ENGINE.h"

struct ENGINE_TRANSFORMED_VERTEX
{
    float clipX;
    float clipY;
    float clipZ;
    byte clipFlags[ENGINE_CLIP_PLANE_COUNT];
    float screenX;
    float screenY;
    float fog;
    float invZ;
    dword diffuse;
    dword color;
    float texU;
    float texV;
};

struct ENGINE_SCREEN_VERTEX
{
    float screenX;
    float screenY;
    float fog;
    float invZ;
    dword diffuse;
    dword specular;
    float tex0u;
    float tex0v;
    float tex1u;
    float tex1v;
};

struct ENGINE_CLIP_COUNTS
{
    byte plane0;
    byte plane1;
    byte plane2;
    byte plane3;
};

extern ENGINE_SCREEN_VERTEX g_geometryVertexBuffer[ENGINE_GEOMETRY_VERTEX_CAPACITY];
extern ENGINE_SCREEN_VERTEX g_clippedVertexBuffer[ENGINE_CLIPPED_VERTEX_CAPACITY];
extern dword g_geometryCullFlag;

extern byte *g_alphaRamp;
extern float g_secondTextureScale;
extern float g_invZScale;
extern float g_depthFogScale;
extern float g_clipScaleB;
extern float g_activeDepthAlphaScale;

extern float g_clipM00;
extern float g_clipM01;
extern float g_clipM02;
extern float g_clipTx;
extern float g_clipM10;
extern float g_clipM11;
extern float g_clipM12;
extern float g_clipTy;
extern float g_clipM20;
extern float g_clipM21;
extern float g_clipM22;
extern float g_clipTz;

extern ENGINE_TRANSFORMED_VERTEX g_transformedVertices[ENGINE_TRANSFORMED_VERTEX_CAPACITY];
extern ENGINE_CLIP_COUNTS g_clipCounts;
extern GEOMETRY g_geometryCache;

#endif
