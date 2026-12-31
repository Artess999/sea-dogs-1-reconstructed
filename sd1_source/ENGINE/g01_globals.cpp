#define SD1_INLINE_BASE_DESTRUCTORS
#include "g01_types.h"

ENGINE g_engineContext;
GEOMETRY g_geometryCache;
ENGINE_RENDER_CACHE g_renderCache;
SERVER g_server;
CSOUND g_sound;
ENGINE_INI_NAME g_iniName("engine.ini");
LOG_OBJECT g_log;
ENGINE_FONT_MANAGER g_fontManager;
API_BASE_CON g_apiBaseCon;
ENGINE_MCI_VIDEO g_mciVideo;
ENGINE_DATA_TABLE g_dataTable;

ENGINE *lpContext;
dword g_lightCache;
LOG_OBJECT *g_logPointer;
LAYER *g_layerList[ENGINE_LAYER_LIST_CAPACITY];

HINSTANCE g_hInstance;
HWND g_hWnd;
dword g_savedFrameFlags;
dword g_engineRunning;
word g_windowActivateState;
dword g_typedCharCount;
dword g_cheatFlag;
dword g_intermediateMoviePlayed;
dword g_moviePlaying;
char g_typedBuffer[ENGINE_TYPED_BUFFER_CAPACITY];
#pragma data_seg(".data$A")
char *g_traceBuffer = 0;
#pragma data_seg(".data$B")
int g_traceLength = 0;
#pragma data_seg()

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
