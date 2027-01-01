#ifndef _ENGINE_MATH_H_
#define _ENGINE_MATH_H_

#include <windows.h>
#include "d_types.h"
#include "cvector.h"
#include "g11_skin.h"

extern byte *g_alphaRamp;
extern float g_accumulatedArea;
extern float g_projScaleCached;
extern float g_planeScaleACached;
extern float g_planeScaleBCached;
extern float g_activeDepthAlphaScale;
extern float g_clipTz;
extern float g_clipTx;
extern float g_clipTy;
extern float g_clipM01;
extern float g_clipM00;
extern float g_clipM02;
extern float g_clipM11;
extern float g_clipM10;
extern float g_clipM12;
extern float g_clipM21;
extern float g_clipM20;
extern float g_clipM22;
extern float g_screenCenterX;
extern float g_screenCenterY;
extern ENGINE_CLIP_COUNTS g_clipCounts;
extern float g_clipScaleB;
extern ENGINE_TRANSFORMED_VERTEX g_transformedVertices[ENGINE_TRANSFORMED_VERTEX_CAPACITY];
extern ENGINE_TL_VERTEX g_screenVertices[ENGINE_SCREEN_VERTEX_CAPACITY];

extern const float g_f_zero;
extern const double g_d_zero;
extern const double g_d_one;
extern const float g_f_half;
extern const float g_f_depthMask;
extern const double g_d_alphaRampScale;
extern const float g_f_minTriangleArea;
extern const float g_f_areaLimit;
extern const float g_f_neg255;
extern float g_invZScale;
extern float g_depthFogScale;

#endif
