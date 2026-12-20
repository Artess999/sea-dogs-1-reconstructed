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

// ---------------------------------------------------------------------------
// Collision object view (shared global state lives in G01/G02/G07/G09/G12).
// ---------------------------------------------------------------------------

// Global collision query workspace, reference 0x439E20 (size 0x20FC).

extern CollisionQueryState g_collisionQuery;

// ---------------------------------------------------------------------------
// Font glyph-page cache (reference methods 0x4084D0..0x408850).
// Pages are G05 FontTexturePage instances (0x40C850..0x40D580).
// ---------------------------------------------------------------------------
class FontTexturePage;

// ---------------------------------------------------------------------------
// Direct3D render-device context (reference object accessed at +0x90164...).
// ---------------------------------------------------------------------------

// Gamma/alpha ramp globals: buffer 0x43D4CC is G08-owned; pointer 0x44D710
// is canonical G12 g_alphaRamp (byte*).
extern unsigned int g_gammaRamp[0x4000];
extern byte * g_alphaRamp;

// Reference GUID constants (module .rdata at 0x431D2C..0x431D7B).
extern const GUID g_guidDirect3DHalDevice;
extern const GUID g_guidDirect3D3;
extern const GUID g_guidDirectDrawGammaControl;
extern const GUID g_guidDirectDraw4;
extern const GUID g_guidDirectDrawClass;

// Error mapping helpers (407A70, 407D20).
char * __fastcall D3DErrorMessage(int errorCode);
char * __fastcall DirectDrawErrorMessage(int errorCode);

#endif
