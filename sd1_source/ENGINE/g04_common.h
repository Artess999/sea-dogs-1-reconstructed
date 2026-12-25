#ifndef _G04_COMMON_H_
#define _G04_COMMON_H_

#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "../TOOLCHAIN/DX81SDK/include/ddraw.h"
#include "../TOOLCHAIN/DX81SDK/include/d3d.h"
#include "ENGINE.h"
#include "ENGINE_strings.h"
#include "g09_layer.h"
#include "g10_render3d.h"

// ---------------------------------------------------------------------------
// Small view types used by the renderer and the geometry cache.
// ---------------------------------------------------------------------------

struct G04_TEXTURE_INSTANCE;

// ---------------------------------------------------------------------------
// Objects reached through the shared engine globals.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Compatible views of owner classes (prototypes only; definitions live in the
// translation units of the owning groups).  Exact class/method names keep the
// VC6 C++ mangled symbols aligned with those owners.
// ---------------------------------------------------------------------------
struct ENGINE_G12_MESH;
struct G10_LAYER_NODE;
class ENGINE_ENTITY;
class LAYER;

// ---------------------------------------------------------------------------
// Shared globals owned by G01 (canonical names/types from g01_types.h).
// ---------------------------------------------------------------------------
extern ENGINE *lpContext;          // 0x77DD1C
extern SERVER g_server;            // 0x77DD28
extern dword g_lightCache;         // 0x77DD20 (pointer to G10 ENGINE_LIGHT_CACHE)
extern LOG_OBJECT *g_logPointer;   // 0x77DD24
extern LAYER *g_layerList[0x400];  // 0x7C55DC
extern const float g_f_one_1;      // 0x4312DC
extern const float g_f_half;       // 0x43130C
extern const double g_d_zero;      // 0x4312A8

// Globals defined by this group (g04_data.cpp).
extern char g_localErrorText[256];
extern float g_accumulatedArea;
extern int g_animationUpdateCount;
extern float g_secondTextureScale;
extern float g_depthFogScale;
extern char g_strResourceImagesDirG04[17];
extern char g_strIniKeyBpp[4];
extern char g_strIniKeyEax[4];
extern char *g04_iniKeys[17];

// External helpers implemented by other groups.
extern char *__fastcall D3DErrorMessage(int errorCode);         // G08 0x407A70
extern char *__fastcall DirectDrawErrorMessage(int errorCode);  // G08 0x407D20

#endif
