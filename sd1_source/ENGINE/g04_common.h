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
extern ENGINE_CONTEXT * lpContext;        // 0x77DD1C
extern SERVER g_server;                   // 0x77DD28
extern dword g_77DD20;                    // 0x77DD20 (pointer to G10 ENGINE_LIGHT_CACHE)
extern LOG_OBJECT * g_logPointer;         // 0x77DD24
extern LAYER * g_layerList[0x400];        // 0x7C55DC

// Globals defined by this group (g04_data.cpp).
extern char byte_44D4CC[256];
extern float dword_44D5CC;
extern int dword_44D6D4;
extern float dword_4373F4;
extern float flt_437404;
extern char g04_aResourceImages[17];
extern char g04_aBpp[4];
extern char g04_aEax[4];
extern char * g04_iniKeys[17];

// External helpers implemented by other groups.
extern char * __fastcall D3DErrorMessage(int errorCode);         // G08 0x407A70
extern char * __fastcall DirectDrawErrorMessage(int errorCode);  // G08 0x407D20
extern int __stdcall sub_410920(int modelHandle, int coreItemId);

#endif
