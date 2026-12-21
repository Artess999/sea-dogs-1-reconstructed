#ifndef _G02_SERVER_H_
#define _G02_SERVER_H_

#include <windows.h>
#include <mmsystem.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "message.h"
#include "ENGINE_strings.h"
#include "ENGINE_SERVER_TYPES.h"
#include "g03_sound.h"
#include "g09_layer.h"
#include "g10_render3d.h"
#include "g12_math.h"

// ---------------------------------------------------------------------------
// Reconstructed ENGINE server runtime (G02, 0x41EB30..0x422120).
//
// Canonical shared object names/types follow G01 (SERVER g_server at 0x77DD28,
// ENGINE g_engineContext at 0x906390, etc).  ENGINE_SERVER is the
// canonical G02 implementation view (matching the G01 ENGINE_SERVER view of
// these functions) with verified offsets and size 0x49A80; SERVER is the G01
// server type used only to call G01-owned SERVER methods.
// ---------------------------------------------------------------------------

// Packed accessors for the reference's 0x61-byte layer/draw record.
struct PACKED_DWORD
{
    byte bytes[4];

    dword Get() const
    {
        dword value;
        memcpy(&value, bytes, sizeof(value));
        return value;
    }

    int GetInt() const
    {
        int value;
        memcpy(&value, bytes, sizeof(value));
        return value;
    }
};

struct PACKED_FLOAT
{
    byte bytes[4];

    float Get() const
    {
        float value;
        memcpy(&value, bytes, sizeof(value));
        return value;
    }
};

// Engine entity (G09 LAYER_ENTITY layout, 0x160 bytes).  The virtual slot
// order mirrors G09's ENGINE_ENTITY: Destroy/Init/f2/Execute/Realize/
// ProcessMessage(DWORD,DWORD,DWORD)/ProcessMessage(LPBYTE); the reference
// calls slots +0x10 (Realize) and +0x18 (ProcessMessage(LPBYTE)).

// Canonical engine LAYER object (0xBEB8 bytes).  G06 owns the first six
// methods (ctor/dtor/LayerRange/Init/LayerIndex/Reset); G09 owns the entity
// methods (GetEntity/CreateEntityDefault/ProcessInput/SetControlledEntity).

// Local views of owner classes (definitions live in the owner TUs).

class ENGINE_ERROR_STRING
{
public:
    void Clear();
    void Append(const char *text);

    char *data;    // +0x00
    int capacity;  // +0x04
};

inline void AppendErrorMessage(ENGINE_ERROR_STRING *str, const char *text)
{
    if (!text)
        return;

    if (str->data)
    {
        str->capacity += (int)strlen(text);
        str->data = (char *)realloc(str->data, str->capacity);
        if (str->data)
            strcat(str->data, text);
    }
    else
    {
        str->capacity = (int)strlen(text) + 1;
        str->data = (char *)malloc(str->capacity);
        if (str->data)
            strcpy(str->data, text);
    }
}

// G01 shared objects/types.

// G03 owner views.
void __cdecl WriteTraceLog(const char *format, ...);
void __cdecl G03_LogNoop(void *logger, const char *format, ...);

// G04 owner views.
struct G04_INI_CONFIG;
struct G04_TEXTURE_INSTANCE;

// G05 owner free function.
void ENGINE_DrawFormattedText(ENGINE_RENDER_CACHE *font, int x, int y, const char *format, ...);

// G08 owner views.

dword __stdcall SetClipScaleB(dword value);

// G10 owner view.

// G12 owner views.

// The reconstructed SERVER implementation view (layout matches G01 SERVER,
// sizeof 0x49A80).

// G01 SERVER view: methods called by G02 that are implemented by G01.

// ---------------------------------------------------------------------------
// Canonical shared globals (owned by G01/G03/G06/G09/G12; extern only here).
// ---------------------------------------------------------------------------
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
extern byte g_debugLineHeight;
extern dword g_activeEntityId;
extern byte *g_alphaRamp;
extern const float g_f_zero;
extern const float g_f_half;
extern char g_sharedMessageBuffer[256];

// Group-owned globals defined in g02_server.cpp.
extern char g_consoleLines[4][256];
extern int g_renderedItemCount;
extern dword g_renderTicks;
extern int g_frameValue;
extern int g_soundCount;
extern int g_soundBufferCount;
extern char g_dllExtension[5];
extern const float g_mbScale;
extern const unsigned char g_creditsEncoded[0x25];
extern char g_traceMessageBuffer[260];
extern short g_newlineString;
extern const float g_cameraAngleSpeed;

#endif
