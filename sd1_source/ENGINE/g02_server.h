#ifndef _G02_SERVER_H_
#define _G02_SERVER_H_

#include <windows.h>
#include <mmsystem.h>
#include <string.h>
#include "d_types.h"
#include "message.h"
#include "ENGINE_strings.h"

// ---------------------------------------------------------------------------
// Reconstructed ENGINE server runtime (G02, 0x41EB30..0x422120).
//
// Canonical shared object names/types follow G01 (SERVER g_server at 0x77DD28,
// ENGINE_CONTEXT g_engineContext at 0x906390, etc).  ENGINE_SERVER is the
// canonical G02 implementation view (matching the G01 ENGINE_SERVER view of
// these functions) with verified offsets and size 0x49A80; SERVER is the G01
// server type used only to call G01-owned SERVER methods.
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
    byte  unk_74[0x9C - 0x74];  // +0x74..+0x9B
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

struct SERVER_EMBEDDED_API
{
    void *vtable;               // +0x00 (0x498F4)
    dword unk_04[2];            // +0x04..+0x0B
    dword field_0C;             // +0x0C (0x49900)
    dword texture;              // +0x10 (0x49904)
    dword unk_14;               // +0x14
    dword unk_18;               // +0x18
    byte  unk_1C[0x68];         // +0x1C..+0x83
    int   rect[16];             // +0x84..+0xC3 (0x49978)
    byte  unk_C4[0x40];         // +0xC4..+0x103
    dword unk_104[3];           // +0x104..+0x10F
    float m_49A04;              // +0x110 (0x49A04)
    float m_49A08;              // +0x114
    dword unk_118;              // +0x118
    float m_49A10;              // +0x11C
    int   m_49A14;              // +0x120
    dword unk_124;              // +0x124
    int   m_49A1C;              // +0x128
    int   m_49A20;              // +0x12C
    int   m_49A24;              // +0x130
    float m_49A28;              // +0x134
    dword unk_138;              // +0x138
    dword unk_13C;              // +0x13C
    float m_49A34;              // +0x140
    float m_49A38;              // +0x144
    float m_49A3C;              // +0x148
    float m_49A40;              // +0x14C
    float m_49A44;              // +0x150
    float m_49A48;              // +0x154
    dword m_49A4C;              // +0x158
    dword m_49A50;              // +0x15C
};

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

struct CORE_LAYER
{
    PACKED_FLOAT m_color;       // +0x00 (0x206C)
    PACKED_DWORD unk_04;        // +0x04
    PACKED_FLOAT m_arg0;        // +0x08 (0x2074)
    PACKED_FLOAT m_arg1;        // +0x0C
    PACKED_FLOAT m_arg2;        // +0x10
    PACKED_FLOAT m_arg3;        // +0x14
    PACKED_FLOAT m_arg4;        // +0x18
    PACKED_FLOAT m_arg5;        // +0x1C
    PACKED_DWORD m_rect[4];     // +0x20..+0x2F (0x208C)
    byte  unk_30[0x1C];         // +0x30..+0x4B
    byte  m_active;             // +0x4C (0x20B8)
    PACKED_FLOAT m_param;       // +0x4D (0x20B9)
    byte  unk_51[0x10];         // +0x51..+0x60
};

// Engine entity (G09 LAYER_ENTITY layout, 0x160 bytes).  The virtual slot
// order mirrors G09's ENGINE_ENTITY: Destroy/Init/Execute/Realize/f4/f5/
// ProcessMessage; the reference calls slots +0x10 (f4) and +0x18.
class ENGINE_ENTITY
{
public:
    virtual void Destroy(dword flags);
    virtual dword Init(void * service);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword a, dword b, dword c);
    virtual dword ProcessMessage(void * message);

    dword m_id;                 // +0x04
    dword unk_08;               // +0x08
    dword m_flags;              // +0x0C
    dword unk_10;               // +0x10
    dword unk_14;               // +0x14
    dword m_enabled;            // +0x18
    dword unk_1C;               // +0x1C
    int   m_subtype;            // +0x20
    dword unk_24[3];            // +0x24..+0x2F
    dword m_time;               // +0x30
    byte  unk_34[0x50];         // +0x34..+0x83
    int   m_rect[4];            // +0x84..+0x93
    byte  unk_94[0x70];         // +0x94..+0x103
    float m_x;                  // +0x104
    float m_y;                  // +0x108
    float m_z;                  // +0x10C
    byte  unk_110[0x30];        // +0x110..+0x13F
    float m_pose[6];            // +0x140..+0x157
    byte  unk_158[8];           // +0x158..+0x15F
};

// Canonical engine LAYER object (0xBEB8 bytes).  G06 owns the first six
// methods (ctor/dtor/LayerRange/Init/LayerIndex/Reset); G09 owns the entity
// methods (GetEntity/CreateEntityDefault/ProcessInput/SetControlledEntity).
class LAYER
{
public:
    LAYER();
    ~LAYER();

    long SetLayerRange(long a, long b);
    int  Init(class ENGINE_IDF * idf, long layerId, long layerIndex);
    void SetLayerIndex(long index);
    long Reset();

    ENGINE_ENTITY * GetEntity(int handle);
    int CreateEntityDefault(const char * name, int type, int initArg);
    int ProcessInput(int a, int b, int c);
    int SetControlledEntity(int handle);

    byte  unk_0000[0x0C];       // +0x0000..+0x000B
    byte  m_embedded[0x206C - 0x0C]; // +0x000C..+0x206B
    CORE_LAYER m_layers[32];    // +0x206C..+0x2C8B
    byte  unk_2C8C[0x2D00 - 0x2C8C]; // +0x2C8C..+0x2CFF
    dword m_field_2D00;         // +0x2D00
    dword m_field_2D04;         // +0x2D04
    byte  unk_2D08[0x2D18 - 0x2D08]; // +0x2D08..+0x2D17
    dword m_field_2D18;         // +0x2D18
    byte  unk_2D1C[0x3D24 - 0x2D1C]; // +0x2D1C..+0x3D23
    ENGINE_ENTITY * m_controller; // +0x3D24
    ENGINE_ENTITY **m_items;    // +0x3D28
    int   m_itemCount;          // +0x3D2C
    byte  unk_3D30[0x3D3C - 0x3D30]; // +0x3D30..+0x3D3B
    int   m_id;                 // +0x3D3C
    int   m_layerCount;         // +0x3D40
    int   m_state;              // +0x3D44
    byte  unk_3D48[0xBD98 - 0x3D48]; // +0x3D48..+0xBD97
    byte  m_flags;              // +0xBD98
    byte  unk_BD99[3];          // +0xBD99..+0xBD9B
    int   m_status;             // +0xBD9C
    int   m_paused;             // +0xBDA0
    int   m_extra;              // +0xBDA4
    byte  unk_BDA8[0xBDB0 - 0xBDA8]; // +0xBDA8..+0xBDAF
    int   m_currentItem;        // +0xBDB0
    byte  unk_BDB4[0xBEB8 - 0xBDB4]; // +0xBDB4..+0xBEB7
};

// Local views of owner classes (definitions live in the owner TUs).
class ENGINE_IDF
{
public:
    byte m_unk[0x222C0];
};

class ENGINE_CONTEXT
{
public:
    virtual void slot0();
    virtual const char *SetDisplayMode(int mode, int width, int height,
                                       int depth, int flags, HWND hwnd);
    virtual void slot2();
    virtual void slot3();

    int SetGamma(float gamma);      // G05 0x40C790
    int EnumerateDisplayDevices(char * namesBuffer);
    int ClearViewport();
    char * BeginFrame();
    int EndScene();
    void FlipFrame();
    void FlipFrameSimple();
    int FillSprite(int index, dword color);
    void SetProjection(float fov, float width, float height,
                       float centerX, float centerY);
    char * SetRenderState(int state, dword value);
    int SetTextureStageState(dword stage, dword type, dword value);
    int LoadTextureResource(const char * fileName);

    byte  unk_0004[0x9000C - 4];    // +0x0004..+0x9000B
    dword m_modeCounter;            // +0x9000C
    byte  unk_90010[0x98178 - 0x90010]; // +0x90010..+0x98177
    dword m_textureHandles[1024];   // +0x98178..+0x99177
    byte  unk_99178[0x9C17C - 0x99178]; // +0x99178..+0x9C17B
    dword m_surface;                // +0x9C17C
    byte  unk_9C180[0x9C3F0 - 0x9C180]; // +0x9C180..+0x9C3EF
    int   m_width;                  // +0x9C3F0
    int   m_height;                 // +0x9C3F4
    dword m_flags;                  // +0x9C3F8
    HWND  m_hwnd;                   // +0x9C3FC
    byte  unk_9C400[0x9C4AC - 0x9C400]; // +0x9C400..+0x9C4AB
    float m_value;                  // +0x9C4AC
};

class ENGINE_ERROR_STRING
{
public:
    void Clear();
    void Append(const char * text);

    char *data;                 // +0x00
    int   capacity;             // +0x04
};

// G01 shared objects/types.
class ENGINE_DATA_TABLE
{
public:
    byte m_unk[0x428];
};

class ENGINE_RENDER_CACHE
{
public:
    int Load(const void * data);
    int ResetColors();
};

class ENGINE_CACHE
{
public:
    int LoadFile(const char * fileName, long pos);
};

class ENGINE_INI_NAME
{
public:
    char m_fileName[0x108];
};

class ENGINE_MCI_VIDEO
{
public:
    void SetWnd(HWND hwnd);
    MCIERROR Play(const char * fileName);
};

class CSOUND
{
public:
    dword InitDirectSound(HWND hwnd);
    dword StopAllVoices();
    dword ReleaseStreams();
    byte m_unk[1];
};

class LOG_BASE
{
public:
    virtual ~LOG_BASE();
    virtual void v01(const char * text) {}
};

class LOG_OBJECT : public LOG_BASE
{
public:
    virtual ~LOG_OBJECT();
    virtual void v01(const char * text);
};

class API_BASE_CON
{
public:
    void *vtable;               // +0x00
    dword m_destination;        // +0x04 (dword_71347C)
    dword m_unk_08;             // +0x08 (dword_713480)
    dword m_unk_0C;             // +0x0C
};

// G03 owner views.
void __cdecl WriteTraceLog(const char * format, ...);
void __cdecl G03_LogNoop(void * logger, const char * format, ...);

// G04 owner views.
struct G04_INI_CONFIG;
struct G04_TEXTURE_INSTANCE;

class G04_INI_FILE
{
public:
    int Parse(G04_INI_CONFIG * config);
    int Save(G04_INI_CONFIG * config);
    char m_fileName[0x108];
};

class G04_CACHE
{
public:
    void DeleteRecord(int index);
    float GetBounds(int index, float * outA, float * outB);
    int DrawInstance(int modelHandle, int coreItemId);
    int DrawInstanceSimple(G04_TEXTURE_INSTANCE * instance);
};

// G05 owner free function.
void ENGINE_DrawFormattedText(ENGINE_RENDER_CACHE * font, int x, int y,
                              const char * format, ...);

// G08 owner views.
class EngineRenderDevice
{
public:
    char * ResetDirect3D(int width, int height);
    void ShutdownDirect3D();
    void FlipToGDISurface();
};

class FontTextureCache
{
public:
    dword SetDevice(void * device);
    void ReleaseAllPages();
};

dword __stdcall SetGlobal711F70(dword value);

// G10 owner view.
class ENGINE_LIGHT_CACHE
{
public:
    ENGINE_LIGHT_CACHE(void * context, void * cache);
    void RealizeLayer(int layerSlot, int, int);

    byte m_unk[0x810C];
};

// G12 owner views.
struct ENGINE_G12_MATRIX4
{
    float m[4][4];
};

class ENGINE_G12_RENDERER
{
public:
    void SetupCamera(float posX, float posY, float posZ,
                     float angleX, float angleY, float angleZ);
    void ApplyCamera(float posX, float posY, float posZ,
                     float angleX, float angleY, float angleZ,
                     ENGINE_G12_MATRIX4 * matrix, int useMatrix);
};

// The reconstructed SERVER implementation view (layout matches G01 SERVER,
// sizeof 0x49A80).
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
    SERVER_LAYER m_layersA[20];         // +0x0000..+0x040F
    SERVER_LAYER m_layersB[20];         // +0x0410..+0x081F
    int   m_layerCount;                 // +0x0820
    ENGINE_IDF m_idf;                   // +0x0824..+0x22AE3 (0x222C0)
    SERVER_MODULE m_modules[1024];      // +0x22AE4..+0x2DAE3
    SERVER_DATA m_data[1024];           // +0x2DAE4..+0x36AE3
    HANDLE m_mutex;                     // +0x36AE4
    dword m_field_36AE8;                // +0x36AE8
    int   m_moduleCount;                // +0x36AEC
    int   m_dataCount;                  // +0x36AF0
    char  m_coreName[0x20];             // +0x36AF4..+0x36B13
    ENGINE_ENTITY *m_coreModule;        // +0x36B14
    HWND  m_hwnd;                       // +0x36B18
    byte  m_unk_36B1C[0x28];            // +0x36B1C..+0x36B43
    byte  m_unk_36B44[0x28];            // +0x36B44..+0x36B6B
    dword m_delta;                      // +0x36B6C
    dword m_unk_36B70;                  // +0x36B70
    float m_unk_36B74;                  // +0x36B74
    dword m_unk_36B78;                  // +0x36B78
    dword m_quitFlag;                   // +0x36B7C
    SERVER_EVENT m_events[256];         // +0x36B80..+0x3777F
    int   m_eventCount;                 // +0x37780
    byte  m_unk_37784[0x10000];         // +0x37784..+0x47783
    char *m_messageBuffer;              // +0x47784
    int   m_messageSize;                // +0x47788
    byte  m_unk_4778C[0x477B0 - 0x4778C]; // +0x4778C..+0x477AF
    void *m_vtable_477B0;               // +0x477B0
    dword m_unk_477B4;                  // +0x477B4
    int   m_errorActive;                // +0x477B8
    int   m_savedState;                 // +0x477BC
    int   m_objectCount;                // +0x477C0
    dword m_unk_477C4;                  // +0x477C4
    dword m_unk_477C8;                  // +0x477C8
    int   m_messageAbort;               // +0x477CC
    ENGINE_CONFIG m_config;             // +0x477D0..+0x478B3
    LAYER *m_cores[1024];               // +0x478B4..+0x488B3
    int   m_coreIndexMap[1024];         // +0x488B4..+0x498B3
    int   m_coreCount;                  // +0x498B4
    HANDLE m_handle_498B8;              // +0x498B8
    dword m_unk_498BC;                  // +0x498BC
    dword m_state;                      // +0x498C0
    dword m_cursorTexture;              // +0x498C4 active cursor texture handle
    int   m_showIntroFlag;              // +0x498C8
    int   m_centerX;                    // +0x498CC
    int   m_centerY;                    // +0x498D0
    int   m_screenCenterX;              // +0x498D4
    int   m_screenCenterY;              // +0x498D8
    int   m_cursorX;                    // +0x498DC
    int   m_cursorY;                    // +0x498E0
    dword m_timing[4];                  // +0x498E4..+0x498F3
    SERVER_EMBEDDED_API m_api;          // +0x498F4..+0x49A53
    dword m_flag_49A54;                 // +0x49A54
    int   m_flag_49A58;                 // +0x49A58
    int   m_value_49A5C;                // +0x49A5C
    dword m_unk_49A60;                  // +0x49A60
    dword m_unk_49A64;                  // +0x49A64
    dword m_unk_49A68;                  // +0x49A68
    int   m_loadedModules;              // +0x49A6C
    int   m_logLoading;                 // +0x49A70
    int   m_flag_49A74;                 // +0x49A74
    int   m_flag_49A78;                 // +0x49A78
    dword m_unk_49A7C;                  // +0x49A7C (G01 SERVER tail)
};

// G01 SERVER view: methods called by G02 that are implemented by G01.
class SERVER : public ENGINE_SERVER
{
public:
    dword ProcessSystemMessageDirect(dword msg, dword wParam, dword lParam);
    void SetupCursor(dword mode, POINT * pos);
};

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
