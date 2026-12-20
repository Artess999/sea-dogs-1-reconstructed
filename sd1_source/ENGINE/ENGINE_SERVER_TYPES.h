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
#include "d_types.h"
#include "message.h"
#include "idf.h"
#include "ENGINE_strings.h"
#include "g01_api_base.h"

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

extern SERVER g_server;

#endif
