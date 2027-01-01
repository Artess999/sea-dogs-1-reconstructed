#ifndef _ENGINE_SERVER_H_
#define _ENGINE_SERVER_H_

#include <windows.h>
#include <mmsystem.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "message.h"
#include "ENGINE_strings.h"
#include "ENGINE_SERVER_TYPES.h"
#include "g09_layer.h"

#define ENGINE_CONSOLE_LINE_COUNT 4

#define ENGINE_CREDITS_ENCODED_COUNT 37

#define ENGINE_TRACE_MESSAGE_CAPACITY 260

#define ENGINE_CONSOLE_LINE_CAPACITY 256
class CSOUND;

class ENGINE_ERROR_STRING
{
public:
    void Clear();
    void Append(const char *text);

    char *data;
    int capacity;
};

inline void AppendErrorMessage(ENGINE_ERROR_STRING *str, const char *text)
{
    if (!text)
        return;

    if (!str->data)
    {
        str->capacity = (int)strlen(text) + 1;
        str->data = (char *)malloc(str->capacity);
        if (str->data)
            strcpy(str->data, text);
    }
    else
    {
        str->capacity += (int)strlen(text);
        str->data = (char *)realloc(str->data, str->capacity);
        if (str->data)
            strcat(str->data, text);
    }
}

void __cdecl WriteTraceLog(const char *format, ...);
void __cdecl EngineLogNoop(void *logger, const char *format, ...);

struct ENGINE_GEOM_INSTANCE;

void ENGINE_DrawFormattedText(ENGINE_RENDER_CACHE *font, int x, int y, const char *format, ...);

extern SERVER g_server;
extern ENGINE g_engineContext;
extern ENGINE *lpContext;
extern dword g_lightCache;
extern LOG_OBJECT *g_logPointer;
extern char *g_traceBuffer;
extern int g_traceLength;
extern ENGINE_DATA_TABLE g_dataTable;
extern ENGINE_RENDER_CACHE g_renderCache;
extern GEOMETRY g_geometryCache;
extern ENGINE_INI_NAME g_iniName;
extern ENGINE_MCI_VIDEO g_mciVideo;
extern CSOUND g_sound;
extern API_BASE_CON g_apiBaseCon;
extern dword g_cheatFlag;
extern dword g_moviePlaying;
extern int g_textureNameCount;
extern int g_loadedTextureCount;
extern int g_loadedTextureBytes;
extern int g_debugLineHeight;
extern dword g_activeEntityId;
extern byte *g_alphaRamp;
extern const float g_f_zero;
extern const float g_f_half;
extern char g_sharedMessageBuffer[ENGINE_SHARED_MESSAGE_CAPACITY];

extern char g_consoleLines[ENGINE_CONSOLE_LINE_COUNT][ENGINE_CONSOLE_LINE_CAPACITY];
extern int g_renderedItemCount;
extern dword g_renderTicks;
extern int g_frameValue;
extern int g_soundCount;
extern int g_soundBufferCount;
extern const float g_mbScale;
extern const unsigned char g_creditsEncoded[ENGINE_CREDITS_ENCODED_COUNT];
extern char g_traceMessageBuffer[ENGINE_TRACE_MESSAGE_CAPACITY];
extern const float g_cameraAngleSpeed;

#endif
