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

struct RENDER_DEVICE;

struct RENDER_DEVICE_VTABLE
{
    void(__stdcall *m_unknown[0x70 / 4])();
    dword(__stdcall *m_drawPrimitive)(RENDER_DEVICE *self, dword primitiveType, dword fvf, dword vertices, dword count,
                                      dword flags);
};

struct RENDER_DEVICE
{
    RENDER_DEVICE_VTABLE *m_vtable;
};

typedef void *(__fastcall *ENGINE_CTOR_FN)(void *);
void __stdcall VectorConstruct(void *base, dword stride, int count, ENGINE_CTOR_FN ctor);
void *__fastcall SoundVoiceConstruct(void *voice);
void __cdecl WriteTraceLog(const char *format, ...);
void __cdecl TakeScreenshot();

extern SERVER g_server;
extern ENGINE g_engineContext;
extern CSOUND g_sound;
extern LOG_OBJECT g_log;
extern API_BASE_CON g_apiBaseCon;
extern ENGINE_DATA_TABLE g_dataTable;
extern ENGINE_RENDER_CACHE g_renderCache;

extern ENGINE *lpContext;
extern dword g_lightCache;
extern LOG_OBJECT *g_logPointer;
extern LAYER *g_layerList[0x400];

extern GEOMETRY g_geometryCache;
extern ENGINE_INI_NAME g_iniName;
extern ENGINE_FONT_MANAGER g_fontManager;
extern ENGINE_MCI_VIDEO g_mciVideo;

extern HINSTANCE g_hInstance;
extern HWND g_hWnd;
extern dword g_savedFrameFlags;
extern dword g_engineRunning;
extern word g_windowActivateState;
extern float g_clipScaleB;
extern dword g_typedCharCount;
extern dword g_cheatFlag;
extern dword g_intermediateMoviePlayed;
extern dword g_moviePlaying;
extern char g_typedBuffer[0x40];
extern char *g_traceBuffer;
extern int g_traceLength;

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow);
LRESULT CALLBACK EngineWndProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);

#endif
