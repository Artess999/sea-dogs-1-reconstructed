#ifndef _G08_GEOMETRY_H_
#define _G08_GEOMETRY_H_

#ifndef CINTERFACE
#define CINTERFACE
#endif
#include <windows.h>
#include "d_types.h"
#include <objbase.h>
#include <ddraw.h>
#include <d3d.h>
#include <d3dcaps.h>
#include "ENGINE_SERVER_TYPES.h"

extern CollisionQueryState g_collisionQuery;

class FontTexturePage;

extern unsigned int g_gammaRamp[ENGINE_GAMMA_RAMP_ENTRIES];
extern byte *g_alphaRamp;

extern const GUID g_guidDirect3DHalDevice;
extern const GUID g_guidDirect3D3;
extern const GUID g_guidDirectDrawGammaControl;
extern const GUID g_guidDirectDraw4;
extern const GUID g_guidDirectDrawClass;

char *__fastcall D3DErrorMessage(int errorCode);
char *__fastcall DirectDrawErrorMessage(int errorCode);

#endif
