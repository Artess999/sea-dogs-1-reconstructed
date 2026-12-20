#ifndef _ENGINE_SERVER_TYPES_H_
#define _ENGINE_SERVER_TYPES_H_

// Canonical shared engine object layout and API declarations for the
// reconstructed ENGINE groups.  The original engine had one declaration for
// these objects; keeping a single definition here prevents the g01/g02/g06/
// g03/g04/g05/g07/g10 views from drifting apart.

#include <windows.h>
#include <mmsystem.h>
#include <stdlib.h>
#include <string.h>
#include <objbase.h>
#include "d_types.h"
#include "message.h"
#include "idf.h"
#include "ENGINE_strings.h"
#include "g01_api_base.h"
#include "vec3.h"


// Forward declarations for platform interfaces used through pointers.
struct IDirectDraw4;
struct IDirectDrawSurface4;
struct IDirectDrawSurface7;
struct IDirectDrawGammaControl;
struct IDirect3DTexture2;
struct RENDER_DEVICE;
struct ENGINE_RENDERER;
struct ENGINE_SPRITE_INSTANCE;
struct IDirect3D3;
struct IDirect3DDevice3;
struct IDirect3DViewport3;
struct IDirectDrawClipper;
class FontTexturePage;

// ---------------------------------------------------------------------------
// Indexed data file reader (embedded in SERVER at +0x0824).
// ---------------------------------------------------------------------------
class ENGINE_IDF
{
public:
    ENGINE_IDF();
    virtual ~ENGINE_IDF();
    virtual int Open(const char * fileName);

    int LoadIndex();
    int LoadRecord(int index);

    dword m_header04;                 // +0x0004
    dword m_recordCount;              // +0x0008
    dword m_header0C;                 // +0x000C
    dword m_fieldCount;               // +0x0010
    IDF_FIELD m_fields[32];           // +0x0014 .. +0x1093
    int m_cacheEnabled;               // +0x1094
    int m_cacheCount;                 // +0x1098
    int m_cacheNext;                  // +0x109C
    dword m_cacheIndices[32];         // +0x10A0 .. +0x111F
    IDF_CACHE_ENTRY m_cache[32];      // +0x1120 .. +0x2219F
    HANDLE m_file;                    // +0x221A0
    int m_cachedRecord;               // +0x221A4
    dword m_unk_221A8;                // +0x221A8
    char m_fileName[260];             // +0x221AC .. +0x222AF
    dword * m_recordOffsets;          // +0x222B0
    dword * m_recordKeys;             // +0x222B4
    byte m_pad_222B8[8];              // +0x222B8 .. +0x222BF
};

// Small API object embedded in SERVER at +0x498F4.
class ENGINE_BASE
{
public:
    virtual ~ENGINE_BASE();
    virtual dword InitBase(void * api);
    virtual dword Notify0(void * a) { return 0; }
    virtual dword Notify0b(void * a) { return 0; }
    virtual dword Notify1(void * a, dword b) { return 0; }
    virtual dword Notify2(void * a, dword b, dword c) { return 0; }
    virtual dword Notify3(void * a) { return 0; }
    virtual dword Notify4(void * a) { return 0; }
    virtual dword Notify5(void * a, dword b) { return 0; }
};

class ENGINE_API_OBJECT : public ENGINE_BASE
{
public:
    ENGINE_API_OBJECT();
    virtual ~ENGINE_API_OBJECT() {}
    virtual dword InitBase(void * api);
    virtual dword Notify0b(void * a);
    virtual dword Notify1(void * a, dword b);
    virtual dword Notify3(void * a);
    virtual dword SetValue(dword index, float value);
    virtual dword SetParams(float a, float b, float c, float d, float e, float f);

    dword m_pad_04[2];      // +0x04 .. +0x0B
    dword m_0C;             // +0x0C
    int   m_texture;        // +0x10 (-1 when no cursor texture)
    dword m_14;             // +0x14
    dword m_18;             // +0x18 (1)
    byte  m_1C[0x68];       // +0x1C .. +0x83
    int   m_matrix[16];     // +0x84 .. +0xC3 (camera matrix)
    byte  m_C4[0x40];       // +0xC4 .. +0x103
    dword m_104[3];         // +0x104 .. +0x10F
    float m_49A04;          // +0x110
    float m_49A08;          // +0x114
    dword m_unk_118;        // +0x118
    float m_49A10;          // +0x11C
    int   m_49A14;          // +0x120
    dword m_unk_124;        // +0x124
    int   m_49A1C;          // +0x128
    int   m_49A20;          // +0x12C
    int   m_49A24;          // +0x130
    float m_49A28;          // +0x134
    dword m_unk_138;        // +0x138
    dword m_unk_13C;        // +0x13C
    union {
        float m_cameraParams[6]; // +0x140 .. +0x157
        struct {
            float m_49A34;  // +0x140
            float m_49A38;  // +0x144
            float m_49A3C;  // +0x148
            float m_49A40;  // +0x14C
            float m_49A44;  // +0x150
            float m_49A48;  // +0x154
        };
    };
    dword m_49A4C;          // +0x158
    dword m_49A50;          // +0x15C (sound enabled)
};

// Frame timer embedded in SERVER at +0x36B1C / +0x36B44.
struct CSOUND_TIMER
{
    dword m_lastTick;           // +0x00
    dword m_prevTick;           // +0x04
    dword m_delta;              // +0x08
    dword m_lastSecondFrames;   // +0x0C
    dword m_framesThisSecond;   // +0x10
    dword m_msThisSecond;       // +0x14
    dword m_totalMs;            // +0x18
    dword m_rolledOver;         // +0x1C
    int   m_scaleEnabled;       // +0x20
    float m_scale;              // +0x24

    CSOUND_TIMER();             // 0x426350 (G03)
    dword Update();             // 0x426370 (G03)
};

// System message queue entry (SERVER +0x36B80, 12 bytes each).
struct SYSTEM_MESSAGE
{
    dword message;              // +0x00
    dword wParam;               // +0x04
    dword lParam;               // +0x08
};

// ---------------------------------------------------------------------------
// G02 server support records.
// ---------------------------------------------------------------------------
struct ENGINE_CONFIG
{
    dword unk_00;               // +0x00 (0x477D0)
    dword width;                // +0x04
    dword height;               // +0x08
    dword unk_0C;               // +0x0C
    dword mode;                 // +0x10 (display mode index)
    dword unk_14;               // +0x14
    dword fullscreen;           // +0x18
    dword unk_1C;               // +0x1C
    dword unk_20;               // +0x20
    byte  unk_24[0x2C - 0x24];  // +0x24..+0x2B
    char  coreName[0x6C - 0x2C];// +0x2C..+0x6B
    dword flags;                // +0x6C
    float gamma;                // +0x70
    char  language[0x20];       // +0x74..+0x93
    dword m_unk_94;             // +0x94..+0x97
    byte  unk_98[4];            // +0x98..+0x9B
    dword errorFlag;            // +0x9C
    dword unk_A0;               // +0xA0
    dword unk_A4;               // +0xA4
    dword unk_A8;               // +0xA8
    dword unk_AC;               // +0xAC (0x4787C preserved across copy)
    byte  unk_B0[0xE4 - 0xB0];  // +0xB0..+0xE3
};

struct SERVER_LAYER
{
    dword unk_00;               // +0x00 (printed as layer value)
    byte  unk_04[0x10];         // +0x04..+0x13
    char  name[0x20];           // +0x14..+0x33
};

struct SERVER_EVENT
{
    dword a;                    // +0x00
    dword b;                    // +0x04
    dword c;                    // +0x08
};

struct SERVER_MODULE
{
    HMODULE hModule;            // +0x00
    void *(*createProc)(int);   // +0x04 (__cdecl, arg 0)
    char name[0x20];            // +0x08..+0x27
    int refCount;               // +0x28
};

struct SERVER_DATA
{
    char name[0x20];            // +0x00..+0x1F
    int refCount;               // +0x20
};


// Message buffer used by SERVER at +0x37784 and LAYER at +0x3D4C.
struct ENGINE_MESSAGE_BUFFER
{
    dword m_size;        // +0x00
    dword m_message;     // +0x04
    dword m_destination; // +0x08
    dword m_source;      // +0x0C
    byte  m_data[0x3FF0];// +0x10
};

// ---------------------------------------------------------------------------
// Small API objects embedded in SERVER at +0x4778C .. +0x477BB.
// ---------------------------------------------------------------------------
class SERVER_API_BASE_4
{
public:
    virtual ~SERVER_API_BASE_4() {}
    virtual dword PlayMovie(const char * fileName) { return (dword)-1; }
};

class SERVER_API_4 : public SERVER_API_BASE_4
{
public:
    SERVER_API_4() {}
    virtual ~SERVER_API_4();                    // 0x41e710 / 0x41e740
    virtual dword PlayMovie(const char * fileName); // 0x4030d0

    dword m_unk_04;                 // +0x04
    dword m_unk_08;                 // +0x08
};

// EXCLUSIVE_ENTITY at SERVER+0x36B14.
class EXCLUSIVE_ENTITY
{
public:
    virtual ~EXCLUSIVE_ENTITY();                    // slot 0
    virtual void v01();                             // slot 1
    virtual void v02();                             // slot 2
    virtual void Execute(dword delta);              // slot 3 (+0x0C)
};

class LAYER;
class ENGINE_ENTITY;

// ---------------------------------------------------------------------------
// Canonical SERVER implementation layout (0x49A80 bytes).  Field-name aliases
// that survive in individual reconstruction groups are kept as anonymous
// unions at the same offsets; all layout differences now live in one place.
// ---------------------------------------------------------------------------
class ENGINE_SERVER
{
public:
    // runtime / init
    void ChangeMode(const ENGINE_CONFIG * config, int directCopy);
    int  HardwareRestart();
    int  Init(HWND hwnd);
    int  Shutdown();
    int  OpenResourceStub(int a, dword b);
    int  LoadResourceByName(int type, const char * name);
    void ReleaseLoadedResource(void * resource);
    int  SetErrorText(const char * text);

    // frame
    void Realize();
    void Realize_Core();
    void Realize_Layers();
    int  SetWorldState(int mode, int handle, int value);

    // messages / cores
    int  QueueMessage(const void * message);
    int  PushEvent(dword a, dword b, dword c);
    void ProcessSystemMessages();
    void * ProcessSystemMessage(MESSAGE * message);
    int  ProcessMessages();
    void * TransferMessage(MESSAGE * message);
    int  CreateCore(const char * fileName);
    int  GetCoreIndex(int handle);
    int  GetCoreId(int handle);
    int  DestroyCore(int handle);
    int  IsCoreValid(int handle);
    int  SetCoreState(int handle, int a3, int a4, int a5);
    void * GetCoreVisual(int handle);
    int  MoveCoreZOrder(int handle, int direction);
    void RenderCoreItem(int handle, int itemIndex);

    // modules / resource names
    int  LoadModule(const char * name);
    int  RegisterData(const char * name);
    int  OpenResourceByName(const char * moduleName, const char * dataName);
    int  InvokeModuleCreate(dword handle);
    void ReleaseResource(dword handle);
    int  GetResourceNames(dword handle, char ** moduleName, char ** dataName);
    void ReleaseModule(int index);
    void ReleaseModuleByName(const char * name);
    void UnloadByName(const char * a, const char * b);
    int  FindModule(const char * name);
    int  FindResourceHandle(const char * a, const char * b);

    // layout: layers A (20 x 52) and B (20 x 52)
    union { SERVER_LAYER m_layersA[20]; byte m_unk_0000[0x410]; };
    union { SERVER_LAYER m_layersB[20]; byte m_unk_0410[0x410]; };
    union { int m_tableLayerCount; dword m_unk_0820; };
    ENGINE_IDF m_idf;                   // +0x0824..+0x22AE3 (0x222C0)
    union { SERVER_MODULE m_modules[1024]; byte m_zero_22AE4[0xB000]; };
    SERVER_DATA m_data[1024];           // +0x2DAE4..+0x36AE3
    HANDLE m_mutex;                     // +0x36AE4
    union { dword m_field_36AE8; dword m_unk_36AE8; };
    union { int m_moduleCount; dword m_unk_36AEC; };
    union { int m_dataCount; dword m_unk_36AF0; };
    union { char m_coreName[0x20]; byte m_unk_36AF4[0x20]; };
    union { ENGINE_ENTITY *m_coreModule; EXCLUSIVE_ENTITY *m_exclusiveEntity; };
    HWND m_hwnd;                        // +0x36B18
    CSOUND_TIMER m_timer1;              // +0x36B1C..+0x36B43
    CSOUND_TIMER m_timer2;              // +0x36B44..+0x36B6B
    union { dword m_delta; dword m_deltaTime; };
    dword m_unk_36B70;                  // +0x36B70
    union { float m_unk_36B74; float m_timeScale; };
    dword m_unk_36B78;                  // +0x36B78
    union { dword m_quitFlag; dword m_unk_36B7C; };
    union { SERVER_EVENT m_events[256]; SYSTEM_MESSAGE m_messages[256]; };
    union { int m_eventCount; dword m_messageCount; };
    ENGINE_MESSAGE_BUFFER m_defaultMessage; // +0x37784..+0x3B783
    byte m_unk_3B784[0xC000];           // +0x3B784..+0x47783
    union { char *m_messageBuffer; char *m_traceBuffer; };
    union { int m_messageSize; dword m_traceSize; };
    ENGINE_CORE_API m_api1;             // +0x4778C..+0x47797
    ENGINE_2D_API m_api2;               // +0x47798..+0x477A3
    ENGINE_SOUND_API m_api3;            // +0x477A4..+0x477AF
    SERVER_API_4 m_api4;                // +0x477B0..+0x477BB
    union { int m_savedState; dword m_unk_477BC; };
    union { int m_objectCount; dword m_unk_477C0; };
    dword m_unk_477C4;                  // +0x477C4
    dword m_unk_477C8;                  // +0x477C8
    int   m_messageAbort;               // +0x477CC
    ENGINE_CONFIG m_config;             // +0x477D0..+0x478B3
    union { LAYER *m_cores[1024]; LAYER *m_layerPtrs[0x400]; };
    union { int m_coreIndexMap[1024]; dword m_layerFlags[0x400]; };
    union { int m_coreCount; dword m_layerCount; };
    union { HANDLE m_handle_498B8; dword m_unk_498B8; };
    dword m_unk_498BC;                  // +0x498BC
    union { dword m_state; dword m_frameFlags; };
    dword m_cursorTexture;              // +0x498C4 active cursor texture handle
    union { int m_showIntroFlag; dword m_cursorMode; };
    POINT m_cursorPos;                  // +0x498CC
    POINT m_cursorCenter;               // +0x498D4
    POINT m_cursorSaved;                // +0x498DC
    dword m_timing[4];                  // +0x498E4..+0x498F3
    ENGINE_API_OBJECT m_api;            // +0x498F4..+0x49A53
    union { dword m_flag_49A54; dword m_unk_49A54; };
    union { int m_flag_49A58; dword m_unk_49A58; };
    union { int m_value_49A5C; dword m_unk_49A5C; };
    dword m_unk_49A60;                  // +0x49A60
    dword m_unk_49A64;                  // +0x49A64
    dword m_unk_49A68;                  // +0x49A68
    union { int m_loadedModules; dword m_unk_49A6C; };
    union { int m_logLoading; dword m_unk_49A70; };
    union { int m_flag_49A74; dword m_unk_49A74; };
    union { int m_flag_49A78; dword m_unk_49A78; };
    dword m_unk_49A7C;                  // +0x49A7C
};

// G01 SERVER methods layered on the shared layout.
class SERVER : public ENGINE_SERVER
{
public:
    SERVER();                       // 0x41e530
    ~SERVER();                      // 0x41e760

    MCIERROR PlayMovie(const char * fileName);  // 0x41e7a0
    dword ProcessSystemMessageDirect(dword msg, dword wParam, dword lParam); // 0x41e820
    int Execute();                  // 0x422240
    dword SetFrameFlags(dword flags); // 0x422910
    dword SetCursorValue(dword value); // 0x422930
    void SetupCursor(dword mode, POINT * pos); // 0x422950
    dword GetCursorValue();         // 0x422a10
    POINT * GetCursorPosPtr();      // 0x422a20
    void AppendTrace(const char * text); // 0x422a30
    void NotifyExclusiveLayer();    // 0x422b90
    void SetSoundEnabled(dword enabled); // 0x422bc0
};


// ---------------------------------------------------------------------------
// Canonical shared engine objects used by multiple reconstruction groups.
// ---------------------------------------------------------------------------

// Log sink (global g_log at 0x9a2c68, sizeof 0x1008; next global g_mciVideo is
// at 0x9a3c70, so the size is confirmed by the reference global spacing).
class LOG_BASE
{
public:
    virtual ~LOG_BASE() {}
    virtual void v01(const char * text) {}
};

class LOG_OBJECT : public LOG_BASE
{
public:
    LOG_OBJECT();
    virtual ~LOG_OBJECT();
    virtual void v01(const char * text);

    byte m_unk_004[0x1004];     // +0x004 .. +0x1007
};

// Font rendering structures (G05/G08).  LAYOUT NOTES: the reference
// ENGINE_FONT_MANAGER ctor at 0x40d590 zeros +0x404..+0x4c3 (the six
// ENGINE_GDRAW_VERTEX entries) and writes vertex color fields at +0x40c,
// +0x410, +0x414, +0x418, stride 0x20; DrawGlyphQuad uses +0x4c4/+0x4d4/
// +0x4e4 as temp/glyph/clip rects.
struct ENGINE_GLYPH_BOUNDS
{
    float m_x0;                 // +0x00
    float m_x1;                 // +0x04
    float m_y0;                 // +0x08
    float m_y1;                 // +0x0C
};

struct ENGINE_FONT_DATA
{
    int m_glyphCount;                       // +0x0000
    ENGINE_GLYPH_BOUNDS m_glyphs[256];      // +0x0004 .. +0x1003
    byte m_charMap[256];                    // +0x1004
    char m_fontName[260];                   // +0x1104
    char m_fileName[260];                   // +0x1208
    int m_textureHandle;                    // +0x130C
    int m_refCount;                         // +0x1310
    int m_fontHeight;                       // +0x1314
    int m_spacing;                          // +0x1318
};

struct ENGINE_GDRAW_VERTEX
{
    float m_x;                 // +0x00
    float m_y;                 // +0x04
    float m_a;                 // +0x08
    float m_b;                 // +0x0C
    dword m_rgb;               // +0x10
    dword m_alpha;             // +0x14
    float m_u;                 // +0x18
    float m_v;                 // +0x1C
};

struct ENGINE_FONT_COLOR
{
    float m_a;                 // +0x00
    float m_b;                 // +0x04
    dword m_rgb;               // +0x08
    dword m_alpha;             // +0x0C
    dword m_pad[4];            // +0x10
};

class ENGINE_FONT_MANAGER
{
public:
    ENGINE_FONT_MANAGER();
    virtual ~ENGINE_FONT_MANAGER();

    ENGINE_FONT_DATA * GetFont(int index);
    int LoadFont(const char * name, const char * fileName);
    int DrawGlyphQuad(int fontIndex, float * position, unsigned char ch);
    int MeasureWord(int fontIndex, const char * text);
    int MeasureText(int fontIndex, const char * text);
    void DrawText(int fontIndex, float * rect, const char * text, int flags);
    int WrapText(int fontIndex, void ** lineStarts, const char * text);

    ENGINE_FONT_DATA * m_fonts[256];        // +0x0004 .. +0x0403
    ENGINE_GDRAW_VERTEX m_vertices[6];      // +0x0404 .. +0x04C3
    RECT_F m_tempRect;                      // +0x04C4 .. +0x04D3
    RECT_F m_glyphRect;                     // +0x04D4 .. +0x04E3
    RECT_F m_clipRect;                      // +0x04E4 .. +0x04F3
    int m_lineStarts[0x400];                // +0x04F4 .. +0x14F3
    float m_scaleX;                         // +0x14F4
    float m_scaleY;                         // +0x14F8
    dword m_unk_14FC;                       // +0x14FC
};

// Font glyph texture cache (global g_dataTable at 0x7c8900, sizeof 0x428).
class FontTextureCache
{
public:
    FontTextureCache * Initialize();
    dword SetDevice(void * device);
    void ReleaseAllPages();
    int LoadPage(const char * faceName, int number, int style);
    int SetCurrentPage(int index);
    void ReleasePage(int index);
    dword SetPose(const dword * state);
    dword ApplyColor(byte r, byte g, byte b);
    dword SetPageField3C(dword value);
    dword GetPageField4C();
    dword MeasureCurrentText(byte * text);
    dword DrawCurrentPage(int a2, int dy, byte * a4);

    int m_initialized;                  // +0x000
    int m_current;                      // +0x004
    void * m_device;                    // +0x008
    FontTexturePage * m_pages[0x100];   // +0x00C .. +0x40B
    dword m_state[4];                   // +0x40C .. +0x41B
    dword m_hasPose;                    // +0x41C
    dword m_unk_420;                    // +0x420
};

class ENGINE_DATA_TABLE : public FontTextureCache
{
public:
    ENGINE_DATA_TABLE() { Initialize(); }
    ~ENGINE_DATA_TABLE() {}
};

// Renderer cache (global g_renderCache at 0x7c77a8, sizeof 0x1058).
struct ENGINE_FONT_COLOR_ENTRY
{
    byte m_bytes[6];        // +0x00 .. +0x05
    byte m_handleBytes[4];  // +0x06 .. +0x09 (unaligned texture index)

    int GetHandle() const
    {
        int h;
        memcpy(&h, m_handleBytes, 4);
        return h;
    }
    void SetHandle(int h)
    {
        memcpy(m_handleBytes, &h, 4);
    }
};

class ENGINE_RENDER_CACHE
{
public:
    ENGINE_RENDER_CACHE();
    ~ENGINE_RENDER_CACHE();
    int Load(const void * data);
    int AddColor(unsigned char r, unsigned char g, unsigned char b,
                 unsigned char a, unsigned char c, unsigned char d);
    int ResetColors();

    ENGINE_FONT_COLOR_ENTRY m_entries[4];   // +0x0000 .. +0x0027
    int m_colorCount;                       // +0x0028
    int m_loaded;                           // +0x002C
    int m_header[5];                        // +0x0030
    RECT m_glyphRects[256];                 // +0x0044 .. +0x1043
    const void * m_pixelData;               // +0x1044
    int m_currentHandle;                    // +0x1048
    int m_lineHeight;                       // +0x104C
    int m_targetLayer;                      // +0x1050
    byte m_maxComponent;                    // +0x1054
    byte m_pad_1055[3];                     // +0x1055
};

// Renderer device (global lpContext object at 0x906390).  The COM interfaces
// are used only through pointers; declarations remain compatible with both
// the C++ DDraw view (G04/G05) and the CINTERFACE view (G08).
struct EngineTexSlot
{
    void * m_ptr;               // +0x00
    dword  m_pad[3];            // +0x04
};

class EngineRenderDevice
{
public:
    char * InitializeDirect3D(int adapterIndex, int width, int height,
                              int colorDepth, dword flags, HWND hwnd);
    char * ResetDirect3D(int width, int height);
    void ShutdownDirect3D();
    void FlipToGDISurface();

    byte  m_pad_00000[0x90164];             // +0x00000 .. +0x90163
    IDirectDraw4 * m_ddraw;                 // +0x90164
    IDirectDrawSurface4 * m_primarySurface; // +0x90168
    IDirectDrawSurface4 * m_renderSurface;  // +0x9016C
    IDirectDrawSurface4 * m_zbufferSurface; // +0x90170
    IDirectDrawGammaControl * m_gamma;      // +0x90174
    EngineTexSlot m_texSlots[0x800];        // +0x90178 .. +0x98177
    void * m_modelPtrs[0x400];              // +0x98178 .. +0x99177
    dword m_modelFlags[0x400];              // +0x99178 .. +0x9A177
    byte  m_pad_9A178[0x2000];              // +0x9A178 .. +0x9C177
    IDirect3D3 * m_d3d;                     // +0x9C178
    IDirect3DDevice3 * m_device;            // +0x9C17C
    IDirect3DViewport3 * m_viewport;        // +0x9C180
    IDirectDrawClipper * m_clipper;         // +0x9C184
    dword m_vidMemCaps10002000Free;         // +0x9C188
    dword m_vidMemCaps1000Free;             // +0x9C18C
    dword m_unk_9C190;                      // +0x9C190
    GUID  m_adapterGuids[16];               // +0x9C194 .. +0x9C293
    byte  m_pad_9C294[0x9C36C - 0x9C294];   // +0x9C294 .. +0x9C36B
    dword m_unk_9C36C;                      // +0x9C36C
    dword m_is565;                          // +0x9C370
    float m_halfWidth;                      // +0x9C374
    float m_halfHeight;                     // +0x9C378
    byte  m_pad_9C37C[0x9C38C - 0x9C37C];   // +0x9C37C .. +0x9C38B
    float m_unk_9C38C;                      // +0x9C38C
    byte  m_pad_9C390[0x9C3F0 - 0x9C390];   // +0x9C390 .. +0x9C3EF
    int   m_width;                          // +0x9C3F0
    int   m_height;                         // +0x9C3F4
    dword m_flags;                          // +0x9C3F8
    HWND  m_hwnd;                           // +0x9C3FC
    byte  m_pad_9C400[0x9C4AC - 0x9C400];   // +0x9C400 .. +0x9C4AB
    float m_unk_9C4AC;                      // +0x9C4AC
};

// Model/geometry cache (global g_geometryCache at 0x7c9388).  Reference
// ENGINE_CACHE::ENGINE_CACHE (0x40ec50) clears +0 (count), +4 (total), and
// for each of 0x1000 records clears +0x2c (partCount) and +0x40 (extra);
// LoadFile (0x40ecd0) indexes records at index*0x13c and tests +0x2c.
struct ENGINE_GEOM_VERTEX
{
    float m_x;              // +0x00
    float m_y;              // +0x04
    float m_z;              // +0x08
    float m_u;              // +0x0C
    float m_v;              // +0x10
    dword m_color;          // +0x14
    dword m_unk18;          // +0x18
    float m_nx;             // +0x1C
    float m_ny;             // +0x20
    float m_nz;             // +0x24
};

struct ENGINE_GEOM_MATERIAL
{
    dword m_unk[9];         // +0x00 .. +0x23
    int m_subRecordCount;   // +0x24
};

struct ENGINE_GEOM_SUBMESH
{
    dword m_skinCount;      // +0x00
    dword m_textureHandle;  // +0x04
    dword m_vertexCount;    // +0x08
    dword m_indexCount;     // +0x0C
    dword m_field10;        // +0x10
    dword m_field14;        // +0x14
    dword m_field18;        // +0x18
    dword m_field1C;        // +0x1C
    dword m_flags;          // +0x20
    dword m_field24;        // +0x24
    ENGINE_GEOM_MATERIAL m_material; // +0x28 .. +0x4F
    void * m_subRecords;    // +0x50
    byte m_zero54[0x40];    // +0x54 .. +0x93
};

struct ENGINE_GEOM_SUBHDR
{
    dword m_field00;        // +0x00
    dword m_field04;        // +0x04
    dword m_field08;        // +0x08
    float m_scale;          // +0x0C
    dword m_field10;        // +0x10
    dword m_materialIndex;  // +0x14
    dword m_vertexCount;    // +0x18
    dword m_indexCount;     // +0x1C
    dword m_flags;          // +0x20
    dword m_skinCount;      // +0x24
    dword m_field28;        // +0x28
};

struct ENGINE_GEOM_PART
{
    dword m_submeshCount;                   // +0x00
    dword m_maxSkinCount;                   // +0x04
    dword m_totalSize;                      // +0x08
    ENGINE_GEOM_SUBMESH * m_submeshes[1];   // +0x0C (trailing variable array)

    ENGINE_GEOM_SUBMESH ** Submeshes() { return m_submeshes; }
    byte * DataStart() { return (byte *)(&m_submeshes[m_submeshCount]); }
};

union ENGINE_GEOM_EXTRA
{
    LONG m_offset;
    void * m_pointer;
};

struct ENGINE_GEOM_RECORD
{
    int m_field00;                  // +0x0000 (record 0: cache count)
    int m_field04;                  // +0x0004 (record 0: cache total)
    int m_field08;                  // +0x0008
    int m_field0C;                  // +0x000C
    float m_extentX;                // +0x0010
    float m_extentY;                // +0x0014
    float m_extentZ;                // +0x0018
    float m_minX;                   // +0x001C
    float m_minY;                   // +0x0020
    float m_minZ;                   // +0x0024
    float m_radius;                 // +0x0028
    int m_partCount;                // +0x002C
    ENGINE_GEOM_PART * m_parts[4];  // +0x0030 .. +0x003F
    ENGINE_GEOM_EXTRA m_extra;      // +0x0040
    char m_fileName[0xF8];          // +0x0044 .. +0x013B
};

class ENGINE_CACHE
{
public:
    ENGINE_CACHE();
    ~ENGINE_CACHE();
    int LoadFile(const char * fileName, long pos);

    ENGINE_GEOM_RECORD m_records[0x1000]; // +0x0000
};

// Engine.ini file-name holder (global g_iniName at 0x7c8d30).
class ENGINE_INI_NAME
{
public:
    ENGINE_INI_NAME(const char * fileName);
    ~ENGINE_INI_NAME();

    char m_fileName[0x108];         // +0x0000 .. +0x0107
};

// MCI AVI playback helper (global g_mciVideo at 0x9a3c70).
class ENGINE_MCI_VIDEO
{
public:
    ENGINE_MCI_VIDEO();
    ~ENGINE_MCI_VIDEO();

    void SetWnd(HWND hwnd);                 // 0x417f20
    MCIERROR Play(const char * fileName);   // 0x417f30
    MCIERROR Stop();                        // 0x418060

    MCIDEVICEID m_device;                   // +0x000
    dword m_closeParms;                     // +0x004
    MCI_PLAY_PARMS m_play;                  // +0x008 .. +0x013
    MCI_OPEN_PARMSA m_open;                 // +0x014 .. +0x027
    MCI_ANIM_WINDOW_PARMSA m_window;        // +0x028 .. +0x037
    MCI_ANIM_RECT_PARMS m_rect;             // +0x038 .. +0x04B
    MCI_BREAK_PARMS m_break;                // +0x04C .. +0x057
    HWND m_hwnd;                            // +0x058
    char m_errorText[0x100];                // +0x05C .. +0x15B
    byte m_pad_15C[4];                      // +0x15C .. +0x15F
};


// G04 animation/geometry cache types.
struct G04_TEXTURE_ENTRY
{
    void * m_data;      // +0x00
    dword  m_field4;    // +0x04
    dword  m_field8;    // +0x08
    dword  m_bpp;       // +0x0C
};

struct G04_RENDER_SLOT
{
    byte m_name[0x100];              // +0x000 .. +0x0FF
    dword m_width;                   // +0x100
    dword m_height;                  // +0x104
    dword m_usage;                   // +0x108
    dword m_pixelFormat;             // +0x10C
    dword m_lastUsedFrame;           // +0x110
    G04_TEXTURE_ENTRY * m_data;      // +0x114
    IUnknown * m_surface;            // +0x118
    IUnknown * m_texture;            // +0x11C
};

struct G04_KEYFRAME
{
    float m_posX;       // +0x00
    float m_posY;       // +0x04
    float m_posZ;       // +0x08
    float m_rotX;       // +0x0C
    float m_rotY;       // +0x10
    float m_rotZ;       // +0x14
    float m_unk18;      // +0x18
};

struct G04_TRACK
{
    int m_count;        // +0x00
    int m_unk04;        // +0x04
    int m_frameBase;    // +0x08
    int m_keyOffset;    // +0x0C
    float m_radius;     // +0x10
    float m_centerX;    // +0x14
    float m_centerY;    // +0x18
    float m_centerZ;    // +0x1C
    dword m_flags;      // +0x20 (bit 0x10: skip lighting)
    byte  m_pad24[0x30];// +0x24 .. +0x53
    union {
        float m_matrix[16]; // +0x54 .. +0x93 (translation at [12..14])
        struct {
            float m_mat00;  // +0x54
            float m_mat01;  // +0x58
            float m_mat02;  // +0x5C
            float m_unk60;  // +0x60
            float m_mat10;  // +0x64
            float m_mat11;  // +0x68
            float m_mat12;  // +0x6C
            float m_unk70;  // +0x70
            float m_mat20;  // +0x74
            float m_mat21;  // +0x78
            float m_mat22;  // +0x7C
            float m_unk80;  // +0x80
            float m_transX; // +0x84
            float m_transY; // +0x88
            float m_transZ; // +0x8C
            float m_unk90;  // +0x90
        };
    };
    byte  m_keyData[1]; // +0x94 (variable keyframe table)

    G04_KEYFRAME * KeyframeAt(int frame)
    {
        int byteOffset = 40 * m_frameBase + 6 * m_keyOffset + 28 * frame;
        return (G04_KEYFRAME *)&m_keyData[byteOffset];
    }
};

struct G04_ANIM_SET
{
    int m_count;        // +0x00
    int m_length;       // +0x04
    int m_unk08;        // +0x08
    G04_TRACK * m_tracks[64]; // +0x0C ..
};

struct G04_TEXTURE_INSTANCE;

struct G04_CACHE_RECORD
{
    int m_headerCount;  // +0x00 (cache destructor count for record 0)
    int m_headerMax;    // +0x04 (cache record count for record 0)
    int m_animIndex;    // +0x08
    float m_animTime;   // +0x0C
    float m_unk10;      // +0x10
    float m_unk14;      // +0x14
    float m_unk18;      // +0x18
    float m_unk1C;      // +0x1C
    float m_unk20;      // +0x20
    float m_unk24;      // +0x24
    float m_unk28;      // +0x28
    int m_count;        // +0x2C
    G04_ANIM_SET * m_frames[4]; // +0x30 .. +0x3F
    void * m_extra;     // +0x40
    byte m_pad44[0x13C - 0x44]; // +0x44 .. +0x13B
};

class G04_CACHE
{
public:
    void DeleteRecord(int index);
    int GetFrameCount(int index);
    G04_TRACK * GetTrack(void ** outKeyBase, void ** outKeyBase2,
                         int index, int subIndex);
    int GetAnimIndex(int index);
    int SetAnimIndex(int index, int newIndex);
    float GetAnimTime(int index);
    double ComputeAnimation(int index, float time);
    float GetBounds(int index, float * outA, float * outB);
    int DrawInstance(int modelHandle, int coreItemId);
    int DrawInstanceSimple(G04_TEXTURE_INSTANCE * instance);
    float GetInstanceDistance(int modelHandle, int coreItemId);
    int AnimateInstance(int modelHandle, int index);

    G04_CACHE_RECORD m_records[0x1000]; // +0x0000
};

struct G04_TEXTURE_INSTANCE
{
    byte pad_00[0x0C];
    dword m_flags;      // +0x0C
    int m_recordIndex;  // +0x10
    byte pad_14[0xB4 - 0x14];
    float m_posX;       // +0xB4
    float m_posY;       // +0xB8
    float m_posZ;       // +0xBC
    byte pad_C0[0x120 - 0xC0];
    float m_field120;   // +0x120
    byte pad_124[0x134 - 0x124];
    float m_radius;     // +0x134
};

struct G04_INI_CONFIG
{
    int m_windowMode;       // +0x00
    int m_windowWidth;      // +0x04
    int m_windowHeight;     // +0x08
    int m_bpp;              // +0x0C
    int m_ddrawDevice;      // +0x10
    int m_antialiasMode;    // +0x14
    int m_soundOnRaw;       // +0x18
    int m_soundOff;         // +0x1C
    int m_musicOff;         // +0x20
    float m_soundVol;       // +0x24
    float m_musicVol;       // +0x28
    char m_moduleName[0x44]; // +0x2C
    float m_gamma;          // +0x70
    char m_language[0x24];  // +0x74
    int m_textureDetail;    // +0x98
    int m_systemMonitor;    // +0x9C
    int m_unkA0;            // +0xA0
    int m_eax;              // +0xA4
    int m_unkA8;            // +0xA8
    int m_sleepTime;        // +0xAC
};

class G04_INI_FILE
{
public:
    int Parse(G04_INI_CONFIG * config);
    int Save(G04_INI_CONFIG * config);

    char m_fileName[0x108]; // +0x0000
};

// G12 math/renderer data (renderer object lives at +0x9C17C-sized state).
struct ENGINE_G12_VERTEX
{
    float x;                // +0x00
    float y;                // +0x04
    float z;                // +0x08
    float rhw;              // +0x0C
    dword color0;           // +0x10
    dword color1;           // +0x14
    float u;                // +0x18
    float v;                // +0x1C
};

struct ENGINE_G12_MATRIX4
{
    float m[4][4];          // +0x00 .. +0x3C
};

struct ENGINE_G12_MODEL_VERTEX
{
    float x;                // +0x00
    float y;                // +0x04
    float z;                // +0x08
    float unk_0C;           // +0x0C
    float unk_10;           // +0x10
    float unk_14;           // +0x14
    float u;                // +0x18
    float v;                // +0x1C
    dword color0;           // +0x20
    dword color1;           // +0x24
};

struct ENGINE_G12_TRIANGLE
{
    int index[3];           // +0x00, +0x04, +0x08
    int group;              // +0x0C
};

struct ENGINE_G12_MESH
{
    dword flags;                        // +0x00
    ENGINE_G12_MODEL_VERTEX * verts;    // +0x04
    ENGINE_G12_TRIANGLE * tris;         // +0x08
    int vertCount;                      // +0x0C
    int triCount;                       // +0x10
};

class ENGINE_G12_DEVICE
{
public:
    virtual int __stdcall Unk00() = 0;
    virtual int __stdcall Unk01() = 0;
    virtual int __stdcall Unk02() = 0;
    virtual int __stdcall Unk03() = 0;
    virtual int __stdcall Unk04() = 0;
    virtual int __stdcall Unk05() = 0;
    virtual int __stdcall Unk06() = 0;
    virtual int __stdcall Unk07() = 0;
    virtual int __stdcall Unk08() = 0;
    virtual int __stdcall Unk09() = 0;
    virtual int __stdcall Unk10() = 0;
    virtual int __stdcall Unk11() = 0;
    virtual int __stdcall Unk12() = 0;
    virtual int __stdcall Unk13() = 0;
    virtual int __stdcall Unk14() = 0;
    virtual int __stdcall Unk15() = 0;
    virtual int __stdcall Unk16() = 0;
    virtual int __stdcall Unk17() = 0;
    virtual int __stdcall Unk18() = 0;
    virtual int __stdcall Unk19() = 0;
    virtual int __stdcall Unk20() = 0;
    virtual int __stdcall Unk21() = 0;
    virtual int __stdcall SetRenderState(dword state, dword value) = 0;
    virtual int __stdcall Unk23() = 0;
    virtual int __stdcall Unk24() = 0;
    virtual int __stdcall Unk25() = 0;
    virtual int __stdcall Unk26() = 0;
    virtual int __stdcall Unk27() = 0;
    virtual int __stdcall DrawPrimitive(dword primitive, dword fvf,
                                        const void * vertices, dword count,
                                        dword flags) = 0;
};

class ENGINE_G12_RENDERER
{
public:
    void SetupCamera(float posX, float posY, float posZ,
                     float angleX, float angleY, float angleZ);
    void UpdateCamera(float posX, float posY, float posZ,
                      float angleX, float angleY, float angleZ);
    void ApplyCamera(float posX, float posY, float posZ,
                     float angleX, float angleY, float angleZ,
                     ENGINE_G12_MATRIX4 * matrix, int useMatrix);
    void DrawClippedPolygon(int textureId,
                            const ENGINE_G12_VERTEX * verts, int mode);
    void DrawGridSprite(float x, float y, float z, float size, int layer,
                        float alpha, int columns, int rows, int frame);
    void DrawProjectedTriangles(const ENGINE_G12_VERTEX * verts,
                                int textureId);
    void DrawMesh(ENGINE_G12_MESH * mesh);
    void ApplyTransform(const ENGINE_G12_MATRIX4 * matrix);

    byte m_unk_0000[0x9C17C];               // +0x000000
    ENGINE_G12_DEVICE * m_device;           // +0x9C17C
    byte m_unk_9C180[0x9C1D8 - 0x9C180];    // +0x9C180
    double m_clipX[10];                     // +0x9C1D8
    double m_clipY[10];                     // +0x9C228
    double m_clipZ[10];                     // +0x9C278
    float m_polyU[10];                      // +0x9C2C8
    float m_polyV[10];                      // +0x9C2F0
    dword m_polyColor0[10];                 // +0x9C318
    dword m_polyColor1[10];                 // +0x9C340
    int m_polyCount;                        // +0x9C368
    dword m_unk_9C36C;                      // +0x9C36C
    dword m_unk_9C370;                      // +0x9C370
    float m_centerX;                        // +0x9C374
    float m_centerY;                        // +0x9C378
    float m_clipLeft;                       // +0x9C37C
    float m_clipRight;                      // +0x9C380
    float m_clipTop;                        // +0x9C384
    float m_clipBottom;                     // +0x9C388
    float m_projScale;                      // +0x9C38C
    float m_orient[9];                      // +0x9C390
    dword m_unk_9C3B4;                      // +0x9C3B4
    dword m_unk_9C3B8;                      // +0x9C3B8
    int m_statVertices;                     // +0x9C3BC
    VEC3 m_frustum[4];                      // +0x9C3C0 .. +0x9C3EC
    int m_screenWidth;                      // +0x9C3F0
    int m_screenHeight;                     // +0x9C3F4
    int m_unk_9C3F8;                        // +0x9C3F8
    int m_unk_9C3FC;                        // +0x9C3FC
    float m_angleX;                         // +0x9C400
    float m_angleY;                         // +0x9C404
    float m_angleZ;                         // +0x9C408
    float m_posX;                           // +0x9C40C
    float m_posY;                           // +0x9C410
    float m_posZ;                           // +0x9C414
    float m_cosY;                           // +0x9C418
    float m_sinY;                           // +0x9C41C
    float m_cosX;                           // +0x9C420
    float m_sinX;                           // +0x9C424
    float m_cosZ;                           // +0x9C428
    float m_sinZ;                           // +0x9C42C
    float m_cosNegY;                        // +0x9C430
    float m_sinNegY;                        // +0x9C434
    float m_cosNegX;                        // +0x9C438
    float m_sinNegX;                        // +0x9C43C
    float m_cosNegZ;                        // +0x9C440
    float m_sinNegZ;                        // +0x9C444
    float m_projTan;                        // +0x9C448
    float m_projAspect;                     // +0x9C44C
    float m_projInvTan;                     // +0x9C450
    float m_projInvAspect;                  // +0x9C454
    float m_view[9];                        // +0x9C458
    float m_cameraRotation[3][3];           // +0x9C47C .. +0x9C49B
    float m_cameraPosition[3];              // +0x9C4A0 .. +0x9C4AB
};

// Geometry queries (G07) operate on the shared ENGINE_CACHE.
struct BspNode;
struct GeometryMesh;

class EngineGeometry : public ENGINE_CACHE
{
public:
    BspNode * LoadGeometry(int model, HANDLE hFile);
    double TraceModel(int model, const float * start, const float * end,
                      dword * objectIdOut, dword * groupOut,
                      dword * triangleOut, float * normalOut,
                      char flags, const dword * idList);
    char TraceMeshTriangles(const float * start, const float * end,
                            int model);
    char TraceBsp(BspNode * node, const double * start,
                  const double * end);
    char IntersectMesh(GeometryMesh * mesh, const float * start,
                       const float * end);
};

// Collision workspace (G08) shared with G07 view.
struct CollisionObject
{
    byte  m_unk_00[4];       // +0x00
    dword m_id;              // +0x04
    dword m_filterIdB;       // +0x08
    dword m_flags;           // +0x0C
    int   m_sectorIndex;     // +0x10
    byte  m_unk_14[0x20];    // +0x14 .. +0x33
    dword m_filterIdC;       // +0x34
    byte  m_unk_38[0x4C];    // +0x38 .. +0x83
    float m_rotation[3][4];  // +0x84 .. +0xB3
    float m_position[3];     // +0xB4 .. +0xBF
    byte  m_unk_C0[0x74];    // +0xC0 .. +0x133
    float m_radius;          // +0x134
};

struct CollisionMeshVertex
{
    float x;                  // +0x00
    float y;                  // +0x04
    float z;                  // +0x08
    byte  m_pad[28];          // +0x0C .. +0x27
};

struct CollisionMesh
{
    byte  m_unk_00[8];        // +0x00
    dword m_vertexCount;      // +0x08
    byte  m_unk_0C[0x88];     // +0x0C .. +0x93
    CollisionMeshVertex m_vertices[1]; // +0x94

    CollisionMeshVertex * VertexAt(unsigned short index)
    {
        return &m_vertices[index];
    }
    unsigned short * IndexArray()
    {
        return (unsigned short *)(m_vertices + m_vertexCount);
    }
};

struct CollisionMeshTable
{
    byte m_unk_00[0x0C];              // +0x00
    CollisionMesh * m_meshes[0x8000]; // +0x0C
};

struct CollisionNode
{
    CollisionNode * m_left;       // +0x00
    CollisionNode * m_right;      // +0x04
    float m_plane[3];             // +0x08
    float m_planeDist;            // +0x14
    dword m_faces[1024];          // +0x18 (bit 31 marks the last face)
};

struct CollisionSector
{
    byte m_unk_00[0x30];              // +0x00
    CollisionMeshTable * m_meshTable; // +0x30
    byte m_unk_34[0x0C];              // +0x34 .. +0x3F
    CollisionNode * m_rootNode;       // +0x40
    byte m_unk_44[0x13C - 0x44];      // +0x44 .. +0x13B
};

struct CollisionHit
{
    dword m_objectId;         // +0x00
    dword m_faceIndex;        // +0x04
};

struct CollisionQueryState
{
    float m_origin[3];                 // +0x000
    byte  m_pad_0C[0x0C];              // +0x00C
    float m_corner0[3];                // +0x018
    byte  m_pad_24[4];                 // +0x024
    float m_corner1[3];                // +0x028
    byte  m_pad_34[4];                 // +0x034
    float m_corner2[3];                // +0x038
    byte  m_pad_44[0x20];              // +0x044
    int   m_scanStart;                 // +0x064
    float m_slabWidth[3];              // +0x068
    byte  m_pad_74[4];                 // +0x074
    float m_planes[3][3];              // +0x078
    int   m_hitCount;                  // +0x09C
    dword m_endMarker;                 // +0x0A0
    dword m_flags;                     // +0x0A4
    CollisionMesh ** m_meshTable;      // +0x0A8
    byte  m_pad_AC[0x0C];              // +0x0AC
    float m_transformedOrigin[3];      // +0x0B8
    float m_tolerance;                 // +0x0C4
    float m_rotRow0[3];                // +0x0C8
    byte  m_pad_D4[4];                 // +0x0D4
    float m_rotRow1[3];                // +0x0D8
    byte  m_pad_E4[4];                 // +0x0E4
    float m_rotRow2[3];                // +0x0E8
    byte  m_pad_F4[4];                 // +0x0F4
    CollisionHit m_hits[0x400];        // +0x0F8 .. +0x20F7
    byte  m_pad_20F8[4];               // +0x20F8
};

class CollisionWorld
{
public:
    void * TestObject(CollisionObject * obj);
    void * Query(int layerHandle, float * origin, float * angles,
                 float * extents, int * outCount, int flags,
                 int * handles);

    CollisionSector m_sectors[0x400];
};

// G11 engine renderer state object.
struct ENGINE_VECTOR3F
{
    float x;
    float y;
    float z;
};

class ENGINE_RENDER_DEVICE;

class ENGINE
{
public:
    void RenderGeometry(int geometryIndex, int meshIndex, dword flags);
    void RenderClippedGeometry(int geometryIndex, int meshIndex, dword flags);
    int ClipPolygon();

    byte m_unknown_0000[0x9C17C];        // +0x000000 .. +0x09C17B
    ENGINE_RENDER_DEVICE * m_device;     // +0x09C17C
    byte m_unknown_0180[0x58];           // +0x09C180 .. +0x09C1D7
    double m_clipA[10];                  // +0x09C1D8
    double m_clipB[10];                  // +0x09C228
    double m_clipC[10];                  // +0x09C278
    float  m_clipU[10];                  // +0x09C2C8
    float  m_clipV[10];                  // +0x09C2F0
    dword  m_clipColor0[10];             // +0x09C318
    dword  m_clipColor1[10];             // +0x09C340
    int    m_clipCount;                  // +0x09C368
    dword  m_unknown_036C[2];            // +0x09C36C
    float  m_screenOffsetX;              // +0x09C374
    float  m_screenOffsetY;              // +0x09C378
    float  m_clipLeft;                   // +0x09C37C
    float  m_clipRight;                  // +0x09C380
    float  m_clipTop;                    // +0x09C384
    float  m_clipBottom;                 // +0x09C388
    float  m_projScale;                  // +0x09C38C
    byte   m_unknown_0390[0x2C];         // +0x09C390 .. +0x09C3BB
    dword  m_processedTriangles;         // +0x09C3BC
    ENGINE_VECTOR3F m_frustumPlane[4];   // +0x09C3C0 .. +0x09C3EF
    byte   m_unknown_03F0[0x58];         // +0x09C3F0 .. +0x09C447
    float  m_planeScaleA;                // +0x09C448
    float  m_planeScaleB;                // +0x09C44C
    float  m_planeInvA;                  // +0x09C450
    float  m_planeInvB;                  // +0x09C454
    byte   m_unknown_0458[0x24];         // +0x09C458 .. +0x09C47B
    float  m_cameraRotation[3][3];       // +0x09C47C .. +0x09C49B
    float  m_cameraPosition[3];          // +0x09C4A0 .. +0x09C4AB
};


// G03 texture-cache descriptors (view over ENGINE_CONTEXT texture slots).
struct G03_TEXTURE_DATA
{
    byte * m_pixels;        // +0x00
    int    m_width;         // +0x04
    int    m_height;        // +0x08
    int    m_flags;         // +0x0C
};

struct G03_TEXTURE_ENTRY
{
    char m_name[256];                   // +0x000
    int  m_width;                       // +0x100
    int  m_height;                      // +0x104
    int  m_usage;                       // +0x108
    int  m_pixelFormat;                 // +0x10C
    int  m_lastUsedFrame;               // +0x110
    G03_TEXTURE_DATA * m_data;          // +0x114
    IDirectDrawSurface4 * m_surface;    // +0x118
    IDirect3DTexture2 * m_texture;      // +0x11C
};

// Canonical engine context (global lpContext at 0x906390).
// Verified offsets: ctor 0x41e240 calls FontTextureCache::Initialize at
// +0x9c4b0 and writes vtable 0x431c90; g02 SetDisplayMode uses slot +4;
// g03 texture cache uses +0x9000c/+0x90010..+0x90164 and +0x9c3f0/+0x9c3f4;
// g04 renderer uses +0x9c164..+0x9c4ac; g05/G12 view uses +0x9c374..+0x9c4ab.
class ENGINE_CONTEXT
{
public:
    ENGINE_CONTEXT();
    virtual ~ENGINE_CONTEXT();
    virtual const char * SetDisplayMode(int mode, int width, int height,
                                        int depth, int flags, HWND hwnd);

    dword SendEntityCommand(dword a2, int a3, dword a4);
    int BindTexture(int texIndex, int stage);

    int ReleaseLostTextures();
    int UpdateTextureCache();
    void * LockScreen(int * outPitch);
    int IsScreenFlipped();
    void UnlockScreen();
    int EnumerateDisplayDevices(char * namesBuffer);
    int ClearViewport();
    char * BeginFrame();
    int EndScene();
    void FlipFrame();
    void FlipFrameSimple();
    char * LoadSprite(int * outIndex, const char * fileName);
    char * CreateSprite(int * outIndex, const RECT * rect);
    void SetSpriteSystemLocked(int index, int locked);
    void ReleaseSprite(int index);
    RECT * GetSpriteRect(int index, RECT * outRect);
    int GetSpriteLineSize(int index);
    void DrawSpriteProjected(int index, float leftFrac, float topFrac,
                             float rightFrac, int flags);
    void DrawSpriteBlend(int destId, int srcId, RECT * destRect,
                         RECT * srcRect, int flags);
    void DrawSpriteClipped(int srcId, RECT * destRect, RECT * srcRect,
                           dword flags);
    int FillSprite(int index, dword color);
    void * LockSprite(int index);
    int UnlockSprite(int index, int unused);
    void SetProjection(float fov, float width, float height,
                       float centerX, float centerY);
    char * LoadTexture(const char * fileName, int * outIndex);
    void FreeTexture(int index);
    void * GetTextureInfo(int index, dword * outA, dword * outB, dword * outC);
    void TextureSlotUnused(int x);
    int BindTextureSlot(int slot, int textureIndex);
    void BlendRawSprite(int destId, int srcId, RECT * srcRect,
                        RECT * destRect);
    char * SetRenderState(int state, dword value);
    int GetRenderState(int state, dword * out);
    int ReleaseSpriteDC(int index, HDC hdc);
    void * GetSpriteDC(int index);
    bool SetGlobalParam(int index, dword value, float param);
    int SetTextureStageState(dword stage, dword type, dword value);
    float * ProjectToScreen(const float * world, float * screen);
    float * UnprojectFromScreen(const float * screen, float * world);
    int SetGamma(float gamma);
    void DrawSpriteQuads(int unused, int textureId, int gridWidth,
                         int gridHeight, int count,
                         ENGINE_SPRITE_INSTANCE * sprites);
    int GetFreeVideoMemory();
    int InitTextureCache();
    int ReleaseTextures();
    int CreateTextureResource(const char * name, int unused, int width,
                              int height, int format, int * outDataIndex);
    int LoadTextureResource(const char * fileName);
    struct _DDSURFACEDESC2 * GetTextureDesc(int index);

    byte m_unk_0004[0x0008];                    // +0x000004 .. +0x00000B (vptr at +0)
    union {
        G04_RENDER_SLOT m_slots[0x800];         // +0x00000C .. +0x09000B
        G03_TEXTURE_ENTRY m_textureEntries[0x800]; // G03 view
    };
    union {
        int m_deviceCount;                      // +0x09000C (G04)
        int m_modeCounter;                      // +0x09000C (G02)
        dword m_unk_9000C;
    };
    int m_textureTimeout;                       // +0x090010
    int m_textureStages[8];                     // +0x090014 .. +0x090033
    union {
        dword m_unk_90034[0x4C];                // +0x090034 .. +0x090163
        struct {
            dword m_reserved90034[0x48];        // +0x090034 .. +0x090153
            int m_lowDetail;                    // +0x090154
            int m_frameCounter;                 // +0x090158
            int m_availableVidMem;              // +0x09015C
            dword m_unk_90160;                  // +0x090160
        };
    };
    IDirectDraw4 * m_ddraw;                     // +0x090164
    IDirectDrawSurface7 * m_surface0;           // +0x090168
    IDirectDrawSurface7 * m_surface1;           // +0x09016C
    IDirectDrawSurface7 * m_surface2;           // +0x090170
    union {
        ENGINE_RENDERER * m_gammaDevice;        // +0x090174 (G05)
        IDirectDrawGammaControl * m_gammaControl;
        dword m_unk_90174;
    };
    union {
        G04_TEXTURE_ENTRY m_textures[0x800];    // +0x090178 .. +0x098177
        G03_TEXTURE_DATA m_textureData[0x800];
    };
    union {
        void * m_sprites[0x400];                // +0x098178 .. +0x099177
        void * m_modelPtrs[0x400];
        dword m_textureHandles[0x400];
    };
    union {
        dword m_spriteFlags[0x400];             // +0x099178 .. +0x09A177
        dword m_modelFlags[0x400];
    };
    dword m_spriteHeights[0x400];               // +0x09A178 .. +0x09B177
    dword m_spriteWidths[0x400];                // +0x09B178 .. +0x09C177
    IDirect3D3 * m_d3d;                         // +0x09C178
    union {
        IDirect3DDevice3 * m_device;            // +0x09C17C
        RENDER_DEVICE * m_renderDevice;
        ENGINE_RENDERER * m_renderer;
        dword m_surface;
    };
    IDirect3DViewport3 * m_viewport;            // +0x09C180
    IDirectDrawClipper * m_clipper;             // +0x09C184
    dword m_vidmemTotal;                        // +0x09C188
    dword m_vidmemFree;                         // +0x09C18C
    dword m_unk_9C190;                          // +0x09C190
    GUID m_deviceGuids[4];                      // +0x09C194 .. +0x09C1D3
    char * m_deviceNames;                       // +0x09C1D4
    byte m_pad_9C1D8[0x9C36C - 0x9C1D8];        // +0x09C1D8 .. +0x09C36B
    void * m_lockedScreen;                      // +0x09C36C
    union {
        dword m_unk_9C370;
        int m_flipScreen;
    };
    union {
        float m_centerX;                        // +0x09C374
        float m_screenCenterX;
    };
    union {
        float m_centerY;                        // +0x09C378
        float m_screenCenterY;
    };
    union { float m_boundLeft; float m_clipLeft; };     // +0x09C37C
    union { float m_boundRight; float m_clipRight; };   // +0x09C380
    union { float m_boundTop; float m_clipTop; };       // +0x09C384
    union { float m_boundBottom; float m_clipBottom; }; // +0x09C388
    union {
        float m_projScale;                      // +0x09C38C
        float m_projectionScale;
    };
    byte m_pad_9C390[0x9C3BC - 0x9C390];        // +0x09C390 .. +0x09C3BB
    dword m_renderCounter;                      // +0x09C3BC
    float m_corners[4][3];                      // +0x09C3C0 .. +0x09C3EF
    union {
        int m_width;                            // +0x09C3F0
        int m_screenWidth;
        dword m_unk_9C3F0;
    };
    union {
        int m_height;                           // +0x09C3F4
        int m_screenHeight;
        dword m_unk_9C3F4;
    };
    dword m_flags;                              // +0x09C3F8
    union {
        HWND m_hwnd;                            // +0x09C3FC
        dword m_unk_9C3FC;
    };
    byte m_pad_9C400[0x9C40C - 0x9C400];        // +0x09C400 .. +0x09C40B
    union { float m_camX; float m_cameraX; };   // +0x09C40C
    union { float m_camY; float m_cameraY; };   // +0x09C410
    union { float m_camZ; float m_cameraZ; };   // +0x09C414
    float m_invProj[6];                         // +0x09C418 .. +0x09C42F
    byte m_pad_9C430[0x9C448 - 0x9C430];        // +0x09C430 .. +0x09C447
    float m_tanHalfFov;                         // +0x09C448
    float m_unk_9C44C;                          // +0x09C44C
    float m_unk_9C450;                          // +0x09C450
    float m_unk_9C454;                          // +0x09C454
    union {
        float m_camMatrix[9];                   // +0x09C458 .. +0x09C47B
        struct {
            float m_viewRow0[3];
            float m_viewRow1[3];
            float m_viewRow2[3];
        };
        struct {
            float m_dotAxis1[3];
            float m_dotAxisPad[3];
            float m_dotAxis2[3];
        };
    };
    byte m_pad_9C47C[0x9C4A0 - 0x9C47C];        // +0x09C47C .. +0x09C49F
    float m_lightDir[3];                        // +0x09C4A0 .. +0x09C4AB
    union {
        float m_gamma;                          // +0x09C4AC
        float m_value;
        float m_unk_9C4AC;
    };
    ENGINE_DATA_TABLE m_dataTable;              // +0x09C4B0 .. +0x09C8D7
};

extern SERVER g_server;

#endif
