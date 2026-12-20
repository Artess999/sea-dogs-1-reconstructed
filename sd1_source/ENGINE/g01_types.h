#ifndef _G01_TYPES_H_
#define _G01_TYPES_H_

#include <windows.h>
#include <mmsystem.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "log.h"
#include "idf.h"
#include "ENGINE_strings.h"
#include "g01_api_base.h"
#include "ENGINE_SERVER_TYPES.h"
#include "g03_sound.h"
#include "g09_layer.h"

// ---------------------------------------------------------------------------
// G01 local view of the ENGINE types.  The integrator merges the additions
// (named MCI parameter fields, SERVER / ENGINE_CONTEXT / CSOUND layouts) into
// ENGINE.h.  The layout of every structure below matches ref/ENGINE.exe.
// ---------------------------------------------------------------------------

// Indexed data file reader (same as ENGINE.h; 8 bytes of tail padding bring
// sizeof to 0x222c0 as the reference layout requires for SERVER::m_idf).

// Small API object embedded in SERVER at +0x498F4 (same as ENGINE.h).

// Engine font manager (global g_fontManager in z_entry.cpp, 0x711f78).

// Model/geometry cache (global g_geometryCache in z_entry.cpp, 0x7c9388).

// Engine.ini file-name holder (global g_iniName in z_entry.cpp, 0x7c8d30).

// ---------------------------------------------------------------------------
// MCI AVI playback helper (global g_mciVideo in z_entry.cpp, 0x9a3c70).
// Field names for the MCI parameter blocks are added here for 0x417f30 and
// 0x418060; offsets are identical to the old m_unk_008 padding.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Frame timer embedded in SERVER at +0x36b1c / +0x36b44 (G03 0x426350/0x426370).
// The inline ctor calls the canonical CSOUND_TIMER::Construct symbol when
// the SERVER members are constructed.
// ---------------------------------------------------------------------------

// System message queue entry (SERVER +0x36b80, 12 bytes each).

// ---------------------------------------------------------------------------
// Owner-class views for cross-group calls (G02/G03/G08).
// ---------------------------------------------------------------------------

// Font glyph-page cache (G08 object at +0x9C4B0 and global 0x7C8900).

// G01 global type for 0x7C8900; the inline ctor calls the canonical G08
// FontTextureCache::Initialize entry point (0x4084d0) and the empty
// destructor produces the reference atexit thunk.

// G08 render device object at lpContext (0x906390) -- only the methods
// called by G01 are declared here.

struct RENDER_DEVICE;

struct RENDER_DEVICE_VTABLE
{
    void (__stdcall * m_unknown[0x70 / 4])();
    dword (__stdcall * m_slot70)(RENDER_DEVICE * self, dword a, dword b,
                                 dword c, dword d, dword e);
};

struct RENDER_DEVICE
{
    RENDER_DEVICE_VTABLE * m_vtable;    // +0x00
};

// ---------------------------------------------------------------------------
// LOG object at 0x9a2c68 (dword_77dd24 points to it).
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Renderer/cache object at 0x7c77a8 (ctor 0x40e1d0, dtor 0x40e230 in G05).
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Sound object at 0x713488 (G03 canonical CSOUND layout, 0x6a78c bytes).
// ---------------------------------------------------------------------------

// External helpers (owner-canonical names).
typedef void * (__fastcall * ENGINE_CTOR_FN)(void *);
void __stdcall VectorConstruct(void * base, dword stride, int count,
                               ENGINE_CTOR_FN ctor); // 0x403100 (G06)
void * __fastcall SoundVoiceConstruct(void * voice);  // 0x422c70 (G01)
void __cdecl WriteTraceLog(const char * format, ...); // 0x426410 (G03)
void __cdecl TakeScreenshot();                          // 0x4264e0 (G03)

// ---------------------------------------------------------------------------
// LAYER object (G09 canonical method name/signature).
// ---------------------------------------------------------------------------

// EXCLUSIVE_ENTITY at SERVER+0x36B14; only the vtable slot 3 Execute(delta)
// call is visible here.

// Four small interface objects embedded in SERVER at +0x4778c .. +0x477b7.
// The first three use the canonical G06 interface classes (g01_api_base.h);
// the fourth owns its destructors (0x41e710 body,
// 0x41e720 base scalar deleting destructor, 0x41e740 derived scalar deleting
// destructor) and its PlayMovie virtual slot 0x4030d0.

// ---------------------------------------------------------------------------
// SERVER object at 0x77dd28, size 0x49a80.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Globals.
// ---------------------------------------------------------------------------
extern SERVER g_server;                         // 0x77dd28
extern ENGINE_CONTEXT g_engineContext;          // 0x906390
extern CSOUND g_sound;                          // 0x713488
extern LOG_OBJECT g_log;                        // 0x9a2c68
extern API_BASE_CON g_apiBaseCon;               // 0x713478
extern ENGINE_DATA_TABLE g_dataTable;           // 0x7c8900
extern ENGINE_RENDER_CACHE g_renderCache;       // 0x7c77a8

extern ENGINE_CONTEXT * lpContext;              // 0x77dd1c
extern dword g_77DD20;                          // 0x77dd20
extern LOG_OBJECT * g_logPointer;               // 0x77dd24
extern LAYER * g_layerList[0x400];              // 0x7c55dc

// Objects already defined by z_entry.cpp.
extern ENGINE_CACHE g_geometryCache;            // 0x7c9388
extern ENGINE_INI_NAME g_iniName;               // 0x7c8d30
extern ENGINE_FONT_MANAGER g_fontManager;       // 0x711f78
extern ENGINE_MCI_VIDEO g_mciVideo;             // 0x9a3c70

// Window / input / MCI driver state.
extern HINSTANCE g_hInstance;                   // 0x44d700
extern HWND g_hWnd;                             // 0x44d704
extern dword g_44D708;                          // 0x44d708
extern dword g_44D70C;                          // 0x44d70c
extern word g_44D6FC;                           // 0x44d6fc
extern float g_clipScaleB;                      // 0x711f70
extern dword g_7C75F0;                          // 0x7c75f0
extern dword g_7C75E8;                          // 0x7c75e8
extern dword g_7C77A4;                          // 0x7c77a4
extern dword g_7C54FC;                          // 0x7c54fc
extern dword g_7C5500;                          // 0x7c5500
extern dword g_7C5564;                          // 0x7c5564
extern dword g_9A3DD0;                          // 0x9a3dd0
extern dword g_9A3DD4;                          // 0x9a3dd4
extern dword g_9A3DD8;                          // 0x9a3dd8
extern dword g_9A3DDC;                          // 0x9a3ddc
extern char g_typedBuffer[0x40];                // 0x7c9344
extern char * g_traceBuffer;                    // 0x7c8e38 (Block)
extern dword g_traceLength;                     // 0x7c8e3c

// Functions implemented by G01.
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                   LPSTR lpCmdLine, int nCmdShow);
LRESULT CALLBACK EngineWndProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);
dword __stdcall SetGlobal711F70(dword value);

#endif
