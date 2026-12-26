#define SD1_INLINE_BASE_DESTRUCTORS
#include "g01_types.h"

// ---------------------------------------------------------------------------
// Global engine objects reconstructed by G01 (addresses in the reference
// image are listed in manifest_G01.txt).  They live in one translation unit
// in the reference initializer order.
// ---------------------------------------------------------------------------
ENGINE g_engineContext;                   // 0x906390
GEOMETRY g_geometryCache;                 // 0x7c9388
ENGINE_RENDER_CACHE g_renderCache;        // 0x7c77a8
SERVER g_server;                          // 0x77dd28
CSOUND g_sound;                           // 0x713488
ENGINE_INI_NAME g_iniName("engine.ini");  // 0x7c8d30
LOG_OBJECT g_log;                         // 0x9a2c68
ENGINE_FONT_MANAGER g_fontManager;        // 0x711f78
API_BASE_CON g_apiBaseCon;                // 0x713478
ENGINE_MCI_VIDEO g_mciVideo;              // 0x9a3c70
ENGINE_DATA_TABLE g_dataTable;            // 0x7c8900

// Shared pointer/array globals.  lpContext and g_layerList are set by the
// server initialisation code in G02/G06.
ENGINE *lpContext;          // 0x77dd1c
dword g_lightCache;         // 0x77dd20
LOG_OBJECT *g_logPointer;   // 0x77dd24
LAYER *g_layerList[0x400];  // 0x7c55dc

// Window / input / MCI driver state.
HINSTANCE g_hInstance;     // 0x44d700
HWND g_hWnd;               // 0x44d704
dword g_savedFrameFlags;   // 0x44d708
dword g_engineRunning;     // 0x44d70c
word g_windowActivateState;       // 0x44d6fc
dword g_unk_7C75F0;               // 0x7c75f0
dword g_unk_7C75E8;               // 0x7c75e8
dword g_unk_7C77A4;               // 0x7c77a4
dword g_unk_7C54FC;               // 0x7c54fc
dword g_unk_7C5500;               // 0x7c5500
dword g_typedCharCount;           // 0x9a3dd0
dword g_cheatFlag;                // 0x9a3dd4
dword g_intermediateMoviePlayed;  // 0x9a3dd8
dword g_moviePlaying;             // 0x9a3ddc
char g_typedBuffer[0x40];  // 0x7c9344
// Trace buffer state is also viewed as ENGINE_ERROR_STRING (data at +0,
// capacity at +4) through &g_traceBuffer in the reference, so keep
// g_traceLength directly after it.
#pragma data_seg(".trcb$A")
char *g_traceBuffer = 0;  // 0x7c8e38 (Block)
#pragma data_seg(".trcb$B")
int g_traceLength = 0;  // 0x7c8e3c
#pragma data_seg()

// ---------------------------------------------------------------------------
// Trace buffer lifetime helper (0x41e4f0 initializer, 0x41e510 cleanup).
// ---------------------------------------------------------------------------
static void CleanupTraceBuffer()
{
    free(g_traceBuffer);
    g_traceBuffer = 0;
    g_traceLength = 0;
}

struct TRACE_BUFFER_INIT
{
    TRACE_BUFFER_INIT()
    {
        g_traceBuffer = 0;
        g_traceLength = 0;
        atexit(CleanupTraceBuffer);
    }
};

TRACE_BUFFER_INIT g_traceInit;

// ---------------------------------------------------------------------------
// Trivial static initializers from the reference startup table
// (0x4030f0, 0x403130, 0x404ce0, 0x404cf0, 0x4066a0, 0x4066b0).
// ---------------------------------------------------------------------------
struct ENGINE_EMPTY_INITIALIZER
{
    ENGINE_EMPTY_INITIALIZER()
    {
    }
};

ENGINE_EMPTY_INITIALIZER g_emptyInit1;
ENGINE_EMPTY_INITIALIZER g_emptyInit2;
ENGINE_EMPTY_INITIALIZER g_emptyInit3;
ENGINE_EMPTY_INITIALIZER g_emptyInit4;
ENGINE_EMPTY_INITIALIZER g_emptyInit5;
ENGINE_EMPTY_INITIALIZER g_emptyInit6;
