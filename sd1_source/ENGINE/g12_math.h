#ifndef _G12_MATH_H_
#define _G12_MATH_H_

#include <windows.h>
#include "d_types.h"
#include "cvector.h"
#include "g11_skin.h"

// ---------------------------------------------------------------------------
// Shared vertex and geometry helpers used by the projection/clipping routines.
// ---------------------------------------------------------------------------

// The render-device interface behind the pointer at ENGINE+0x9C17C.
// Only vtable slots 22 (render state) and 28 (DrawPrimitive) are used here.

// ---------------------------------------------------------------------------
// Engine renderer/projection state (the large server object used by the
// camera, projection and clipping methods 0x41B470 .. 0x41DF50).
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Globals shared with the engine renderer/geometry code.
// ---------------------------------------------------------------------------
extern byte *g_alphaRamp;                                       // 0x44D710
extern float g_accumulatedArea;                                 // 0x44D5CC (defined in G04 data)
extern float g_projScaleCached;                                 // 0x44D714
extern float g_planeScaleACached;                               // 0x44D718
extern float g_planeScaleBCached;                               // 0x44D71C
extern float g_activeDepthAlphaScale;                           // 0x44D724
extern float g_clipTz;                                          // 0x44D728
extern float g_clipTx;                                          // 0x44D72C
extern float g_clipTy;                                          // 0x44D730
extern float g_clipM01;                                         // 0x44D734
extern float g_clipM00;                                         // 0x44D738
extern float g_clipM02;                                         // 0x44D73C
extern float g_clipM11;                                         // 0x44FF40
extern float g_clipM10;                                         // 0x44FF44
extern float g_clipM12;                                         // 0x44FF48
extern float g_clipM21;                                         // 0x44FF4C
extern float g_clipM20;                                         // 0x44FF50
extern float g_clipM22;                                         // 0x44FF54
extern float g_screenCenterX;                                   // 0x711F58
extern float g_screenCenterY;                                   // 0x711F5C
extern ENGINE_CLIP_COUNTS g_clipCounts;                         // 0x711F6C
extern float g_clipScaleB;                                      // 0x711F70
extern ENGINE_TRANSFORMED_VERTEX g_transformedVertices[32768];  // 0x591F58
extern ENGINE_G12_VERTEX g_screenVertices[256];                 // 0x44FF58

// Constants in .rdata and initialized globals in .data.
extern const float g_f_zero;             // 0x4312A0
extern const double g_d_zero;            // 0x4312A8
extern const double g_d_one;             // 0x4312D0
extern const float g_f_one_1;            // 0x4312DC
extern const float g_f_half;             // 0x43130C
extern const float g_f_depthMask;        // 0x431B50
extern const double g_d_256;             // 0x431B78
extern const float g_f_minTriangleArea;  // 0x431B80
extern const float g_f_areaLimit;        // 0x431B84
extern const float g_f_neg255;           // 0x431B88
extern float g_invZScale;                // 0x4373F8 (1.0f)
extern float g_depthFogScale;            // 0x437404 (G04 owner)

int __stdcall ClipPolygonVertices(ENGINE_G12_VERTEX *verts, const float *plane, float distance, int count);

#endif
