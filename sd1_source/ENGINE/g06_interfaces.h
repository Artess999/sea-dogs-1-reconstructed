#ifndef _G06_INTERFACES_H_
#define _G06_INTERFACES_H_

#include <windows.h>
#undef DrawText
#include <string.h>
#include "d_types.h"
#include "ENGINE_SERVER_TYPES.h"
#include "g03_sound.h"
#include "g09_layer.h"
#include "g10_render3d.h"

// G06: engine module interfaces and the LAYER implementation object.
//
// Layout of the LAYER object (0xBEB8 bytes):
//   +0x0000  dword m_unk0000
//   +0x0004  dword m_unk0004
//   +0x0008  ENGINE_IDF * m_pIdf
//   +0x000C  API_BASE_CON m_api1      (95-slot interface, vtable 0x4316E8)
//   +0x0018  ENGINE_2D_API m_api2     (16-slot interface, vtable 0x4316A8)
//   +0x0024  ENGINE_CORE_API m_api3   (45-slot interface, vtable 0x4315F4)
//   +0x0030  ENGINE_SOUND_API m_api4  (14-slot interface, vtable 0x4315BC)
// Each embedded interface object is 12 bytes: vfptr, m_nLayerIndex, m_nLayerId.

class ENGINE_IDF;
class LAYER;

extern float flt_4312A4;
extern const float g_f_zero;
extern unsigned int g_gammaRamp[0x4000];

// ---------------------------------------------------------------------------
// Canonical owner-class views (definitions live in the owning groups).
// Method names and signatures match the owner headers so the mangled symbols
// resolve against the owning translation units.
// ---------------------------------------------------------------------------

struct _DDSURFACEDESC2;
struct ENGINE_CONFIG;
struct MESSAGE;
struct ENGINE_SPRITE_INSTANCE;
struct ENGINE_G12_VERTEX;
struct ENGINE_G12_MATRIX4;
struct ENGINE_G12_MESH;
struct G10_LAYER_NODE;
class ENGINE_ENTITY;
struct ENGINE_FONT_DATA;
class ENGINE_LIGHT_ITEM;
struct ENGINE_CAMERA_RECORD;
struct ENGINE_STREAM_PACKET;
struct ENGINE_SERVER_MESSAGE;
struct G04_TRACK;

// Engine context (global lpContext, 0x906390).  G03/G04/G05 methods.

// G03 render-context view of lpContext (G04 implements the methods).
// G04 geometry/animation cache (global g_geometryCache, 0x7C9388).

// Free G04 helper (0x410920).
extern int __stdcall sub_410920(int modelHandle, int coreItemId);

// G07 geometry trace view of g_geometryCache.

// G08 collision query view of g_geometryCache.

// G08 font glyph-page cache (global g_dataTable, 0x7C8900).

// G05 font manager (global g_fontManager, 0x711F78).

// G01/G03 sound object (global g_sound, 0x713488).

// G12 renderer view of lpContext (0x41B870..0x41DF50).

// G10 per-world LAYER tree methods (called on the G06 LAYER object).

// G10 light cache pointed to by global 0x77DD20.

// G01 log object (global g_log, 0x9A2C68).

// G08 geometry buffer container (global g_geometryCache type).

// G01 font table container (global g_dataTable type).

// Small server callback interface (base vtable 0x431CB0, derived 0x431CA8).
class IEngineHook
{
public:
    virtual ~IEngineHook();
    virtual long Hook(long a) { return -1; }
};

// G02 server runtime methods (called on g_server via cast).

class SERVER_HOOK_API : public IEngineHook
{
public:
    virtual long Hook(long a);
};

// A polymorphic layer object stored in LAYER::m_pEntityList.

// ---------------------------------------------------------------------------
// LAYER message buffer at +0x3D4C and the default one at 0x7B54AC.
// ---------------------------------------------------------------------------

// 12-byte chain entry at LAYER+0x3C.

// ---------------------------------------------------------------------------
// Interface 1: 95-slot module/engine API, base vtable 0x431864,
// derived vtable 0x4316E8. Default implementations are inline trivial stubs
// (the reference shares folded bodies for identical stubs).
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Interface 2: 16-slot renderer/2D API, base vtable 0x4319E0,
// derived vtable 0x4316A8.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Interface 3: 45-slot core/system API, base vtable 0x431A20,
// derived vtable 0x4315F4.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Interface 4: 14-slot sound/music API, base vtable 0x431AD4,
// derived vtable 0x4315BC.
// ---------------------------------------------------------------------------

// G01 SERVER object at 0x77DD28 (layout matches G01 SERVER).

// ---------------------------------------------------------------------------
// LAYER object (0xBEB8 bytes). Non-virtual methods from the G06 slice.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Globals.  Core/shared objects are extern (defined by their owning groups).
// ---------------------------------------------------------------------------
extern ENGINE_CONTEXT * lpContext;
extern SERVER g_server;
extern ENGINE_CACHE g_geometryCache;
extern ENGINE_FONT_MANAGER g_fontManager;
extern ENGINE_DATA_TABLE g_dataTable;
extern CSOUND g_sound;
extern LOG_OBJECT g_log;
extern LOG_OBJECT * g_logPointer;
extern dword g_77DD20;
extern dword g_7C75F0;

// Shared owner globals (G03 owns the sound-lock/trace flags).
extern dword g_traceEnabled;      // 0x7C7798 (G03)
extern dword g_soundLockA;        // 0x7C5514 (G03)
extern dword g_soundLockB;        // 0x7C5518 (G03)

// G06-owned shared globals (defined in g06_layer.cpp).
extern dword g_controlFlags;      // 0x7B4840
extern dword g_activeEntityId;    // 0x7B54A8
extern byte  g_global7C87F4;      // 0x7C87F4
extern float g_sensitivity;       // 0x7B489C
extern dword g_displaySizeA;      // 0x7C75F4
extern dword g_displaySizeB;      // 0x7C75F8
extern dword g_displayOtherA;     // 0x7C75FC
extern dword g_displayOtherB;     // 0x7C7600
extern dword g_globalVars1[4];    // 0x71245C .. 0x712468
extern dword g_soundVarsA[3];    // 0x717B20,0x717B24,0x717B28
extern dword g_soundVarsB[3];    // 0x717B38,0x717B3C,0x717B40
extern byte g_global7C54B4;
extern byte g_global7C54C0;
extern byte g_global7C54CC;
extern byte g_global7C54D8;
extern byte g_global7C54F8;
extern ENGINE_MESSAGE_BUFFER g_defaultMessage;
extern word g_screenSaveBuffer[0x800];   // 0x4388B0 screen-save scratch line

// External varargs logger (folded empty body at 0x410B70).
extern void __cdecl Engine_Trace(void * server, const char * fmt, ...);

// Free entity-service thunk (G09 owner).
void ThrowObsoleteCreateEntity();

// Non-class helpers in the G06 slice.
typedef void * (__fastcall * ENGINE_CTOR_FN)(void *);
void __stdcall VectorConstruct(void * base, dword stride, int count,
                               ENGINE_CTOR_FN ctor);
void Engine_NoOpA();
void Engine_NoOpB();

// G01 expects this free wrapper with the same ABI as API_BASE_CON::v46.
int __cdecl ApiBaseConSendMessage(API_BASE_CON * target, long message,
                                  long destination, long source,
                                  const char * format);

#endif
