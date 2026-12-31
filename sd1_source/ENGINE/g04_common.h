#ifndef _ENGINE_COMMON_H_
#define _ENGINE_COMMON_H_

#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "../TOOLCHAIN/DX81SDK/include/ddraw.h"
#include "../TOOLCHAIN/DX81SDK/include/d3d.h"
#include "ENGINE.h"
#include "ENGINE_strings.h"
#include "g09_layer.h"
#include "g10_render3d.h"

#define ENGINE_INI_KEY_COUNT 17

#define ENGINE_LOCAL_ERROR_TEXT_CAPACITY 256

struct ENGINE_GEOM_INSTANCE;

struct ENGINE_MESH;
struct ENGINE_LAYER_NODE;
class ENGINE_ENTITY;
class LAYER;

extern ENGINE *lpContext;
extern SERVER g_server;
extern dword g_lightCache;
extern LOG_OBJECT *g_logPointer;
extern LAYER *g_layerList[ENGINE_LAYER_LIST_CAPACITY];
extern const float g_f_half;
extern const double g_d_zero;

extern char g_localErrorText[ENGINE_LOCAL_ERROR_TEXT_CAPACITY];
extern float g_accumulatedArea;
extern int g_animationUpdateCount;
extern float g_secondTextureScale;
extern float g_depthFogScale;
extern char *g_iniKeyNames[17];

extern char *__fastcall D3DErrorMessage(int errorCode);
extern char *__fastcall DirectDrawErrorMessage(int errorCode);

#endif
