#ifndef _G02_SERVER_H_
#define _G02_SERVER_H_

#include <windows.h>
#include <mmsystem.h>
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
// ENGINE_CONTEXT g_engineContext at 0x906390, etc).  ENGINE_SERVER is the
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
// order mirrors G09's ENGINE_ENTITY: Destroy/Init/Execute/Realize/f4/f5/
// ProcessMessage; the reference calls slots +0x10 (f4) and +0x18.

// Canonical engine LAYER object (0xBEB8 bytes).  G06 owns the first six
// methods (ctor/dtor/LayerRange/Init/LayerIndex/Reset); G09 owns the entity
// methods (GetEntity/CreateEntityDefault/ProcessInput/SetControlledEntity).

// Local views of owner classes (definitions live in the owner TUs).

class ENGINE_ERROR_STRING
{
public:
    void Clear();
    void Append(const char * text);

    char *data;                 // +0x00
    int   capacity;             // +0x04
};

// G01 shared objects/types.

// G03 owner views.
void __cdecl WriteTraceLog(const char * format, ...);
void __cdecl G03_LogNoop(void * logger, const char * format, ...);

// G04 owner views.
struct G04_INI_CONFIG;
struct G04_TEXTURE_INSTANCE;

// G05 owner free function.
void ENGINE_DrawFormattedText(ENGINE_RENDER_CACHE * font, int x, int y,
                              const char * format, ...);

// G08 owner views.

dword __stdcall SetGlobal711F70(dword value);

// G10 owner view.

// G12 owner views.

// The reconstructed SERVER implementation view (layout matches G01 SERVER,
// sizeof 0x49A80).

// G01 SERVER view: methods called by G02 that are implemented by G01.

// ---------------------------------------------------------------------------
// Canonical shared globals (owned by G01/G03/G06/G09/G12; extern only here).
// ---------------------------------------------------------------------------
extern SERVER g_server;
extern ENGINE_CONTEXT g_engineContext;
extern ENGINE_CONTEXT *lpContext;
extern dword g_77DD20;
extern LOG_OBJECT *g_logPointer;
extern char *g_traceBuffer;
extern dword g_traceLength;
extern ENGINE_DATA_TABLE g_dataTable;
extern ENGINE_RENDER_CACHE g_renderCache;
extern ENGINE_CACHE g_geometryCache;
extern ENGINE_INI_NAME g_iniName;
extern ENGINE_MCI_VIDEO g_mciVideo;
extern CSOUND g_sound;
extern API_BASE_CON g_apiBaseCon;
extern dword g_7C5564;
extern dword g_9A3DD4;
extern dword g_9A3DDC;
extern int dword_9A3DE8;
extern int dword_9A3DEC;
extern int dword_9A3DF0;
extern byte g_global7C87F4;
extern dword g_activeEntityId;
extern byte *g_alphaRamp;
extern const float g_f_zero;
extern const float g_f_half;
extern char byte_7C8E44[256];

// Group-owned globals defined in g02_server.cpp.
extern char g_consoleLines[4][256];
extern int g_renderedItemCount;
extern dword g_renderTicks;
extern int g_frameValue;
extern int g_717B18;
extern int g_717B1C;
extern char g_dllExtension[5];
extern const float g_mbScale;
extern const unsigned char g_creditsEncoded[0x25];
extern char byte_77DC1C[260];
extern short word_437814;
extern const float flt_431B54;

#endif
