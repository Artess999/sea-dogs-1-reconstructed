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

// ---------------------------------------------------------------------------
// G01 local view of the ENGINE types.  The integrator merges the additions
// (named MCI parameter fields, SERVER / ENGINE_CONTEXT / CSOUND layouts) into
// ENGINE.h.  The layout of every structure below matches ref/ENGINE.exe.
// ---------------------------------------------------------------------------

// Indexed data file reader (same as ENGINE.h; 8 bytes of tail padding bring
// sizeof to 0x222c0 as the reference layout requires for SERVER::m_idf).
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
    IDF_FIELD m_fields[32];    // +0x0014 .. +0x1093
    int m_cacheEnabled;               // +0x1094
    int m_cacheCount;                 // +0x1098
    int m_cacheNext;                  // +0x109C
    dword m_cacheIndices[32];         // +0x10A0 .. +0x111F
    IDF_CACHE_ENTRY m_cache[32]; // +0x1120 .. +0x2219F
    HANDLE m_file;                    // +0x221A0
    int m_cachedRecord;               // +0x221A4
    dword m_unk_221A8;                // +0x221A8
    char m_fileName[260];             // +0x221AC .. +0x222AF
    dword * m_recordOffsets;          // +0x222B0
    dword * m_recordKeys;             // +0x222B4
    byte m_pad_222B8[8];              // +0x222B8 .. +0x222BF
};

// Small API object embedded in SERVER at +0x498F4 (same as ENGINE.h).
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
    int   m_10;             // +0x10 (-1)
    dword m_14;             // +0x14
    dword m_18;             // +0x18 (1)
    byte  m_1C[0x68];       // +0x1C .. +0x83
    byte  m_84[0x40];       // +0x84 .. +0xC3
    byte  m_C4[0x40];       // +0xC4 .. +0x103
    dword m_104[3];         // +0x104 .. +0x10F
    byte  m_110[0x30];      // +0x110 .. +0x13F
    float m_140[6];         // +0x140 .. +0x157
};

// Engine font manager (global g_fontManager in z_entry.cpp, 0x711f78).
struct ENGINE_FONT_COLOR
{
    float m_a;          // +0x00
    float m_b;          // +0x04
    dword m_rgb;        // +0x08
    dword m_alpha;      // +0x0C
    dword m_pad[4];     // +0x10
};

class ENGINE_FONT_MANAGER
{
public:
    ENGINE_FONT_MANAGER();
    virtual ~ENGINE_FONT_MANAGER();

    void * m_fonts[256];            // +0x0004 .. +0x0403
    dword m_unk_0404[2];            // +0x0404
    ENGINE_FONT_COLOR m_colors[6];  // +0x040C .. +0x04CB
    dword m_unk_04CC[6];            // +0x04CC .. +0x04E3
    dword m_unk_04E4[4];            // +0x04E4 .. +0x04F3
    dword m_unk_04F4[0x400];        // +0x04F4 .. +0x14F3
    float m_scaleX;                 // +0x14F4
    float m_scaleY;                 // +0x14F8
    dword m_unk_14FC;               // +0x14FC
};

// Model/geometry cache (global g_geometryCache in z_entry.cpp, 0x7c9388).
struct ENGINE_CACHE_ENTRY
{
    int    m_used;      // +0x00
    void * m_dataA;     // +0x04
    dword  m_pad_08[3]; // +0x08
    void * m_dataB;     // +0x14
    byte   m_pad_18[0x124]; // +0x18 .. +0x13B
};

class ENGINE_CACHE
{
public:
    ENGINE_CACHE();
    ~ENGINE_CACHE();

    int m_count;                    // +0x0000
    int m_total;                    // +0x0004
    dword m_pad_08[9];              // +0x0008 .. +0x002B
    ENGINE_CACHE_ENTRY m_entries[0x1000]; // +0x002C
};

// Engine.ini file-name holder (global g_iniName in z_entry.cpp, 0x7c8d30).
class ENGINE_INI_NAME
{
public:
    ENGINE_INI_NAME(const char * fileName);
    ~ENGINE_INI_NAME();

    char m_fileName[0x108];         // +0x0000
};

// ---------------------------------------------------------------------------
// MCI AVI playback helper (global g_mciVideo in z_entry.cpp, 0x9a3c70).
// Field names for the MCI parameter blocks are added here for 0x417f30 and
// 0x418060; offsets are identical to the old m_unk_008 padding.
// ---------------------------------------------------------------------------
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

// ---------------------------------------------------------------------------
// Frame timer embedded in SERVER at +0x36b1c / +0x36b44 (G03 0x426350/0x426370).
// The inline ctor calls the canonical CSOUND_TIMER::Construct symbol when
// the SERVER members are constructed.
// ---------------------------------------------------------------------------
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

    CSOUND_TIMER();                 // 0x426350 (G03)
    dword Update();                 // 0x426370 (G03)
};

// System message queue entry (SERVER +0x36b80, 12 bytes each).
struct SYSTEM_MESSAGE
{
    dword message;              // +0x00
    dword wParam;               // +0x04
    dword lParam;               // +0x08
};

// ---------------------------------------------------------------------------
// Owner-class views for cross-group calls (G02/G03/G08).
// ---------------------------------------------------------------------------
class ENGINE_SERVER
{
public:
    int  Init(HWND hwnd);                       // 0x41f390 (G02)
    int  Shutdown();                            // 0x41fc80 (G02)
    int  HardwareRestart();                     // 0x41ef10 (G02)
    void Realize();                             // 0x420120 (G02)
    void Realize_Core();                        // 0x420220 (G02)
    void ProcessSystemMessages();               // 0x420d80 (G02)
    int  ProcessMessages();                     // 0x421940 (G02)
    int  PushEvent(dword a, dword b, dword c);  // 0x41eba0 (G02)
};

// Font glyph-page cache (G08 object at +0x9C4B0 and global 0x7C8900).
class FontTextureCache
{
public:
    FontTextureCache * Initialize();            // 0x4084d0 (G08)

    byte m_unk[0x428];                          // +0x000 .. +0x427
};

// G01 global type for 0x7C8900; the inline ctor calls the canonical G08
// FontTextureCache::Initialize entry point (0x4084d0) and the empty
// destructor produces the reference atexit thunk.
class ENGINE_DATA_TABLE : public FontTextureCache
{
public:
    ENGINE_DATA_TABLE() { Initialize(); }
    ~ENGINE_DATA_TABLE() {}
};

// G08 render device object at lpContext (0x906390) -- only the methods
// called by G01 are declared here.
class EngineRenderDevice
{
public:
    char * InitializeDirect3D(int adapterIndex, int width, int height,
                              int colorDepth, dword flags, HWND hwnd); // 0x4088d0
    void FlipToGDISurface();                    // 0x4088b0
};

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

class ENGINE_CONTEXT
{
public:
    ENGINE_CONTEXT();           // 0x41e240
    virtual ~ENGINE_CONTEXT();  // 0x41e280 (body), scalar deleting 0x41e260
    // Slot 1 of vtable 0x431C90 (reference target 0x4088d0); G02 calls this
    // virtual slot on lpContext.
    virtual const char * SetDisplayMode(int mode, int width, int height,
                                        int depth, int flags, HWND hwnd);

    dword SendEntityCommand(dword a2, int a3, dword a4); // 0x4180a0
    int BindTexture(int texIndex, int stage);   // 0x4251f0

    byte m_unk_0004[0x9C17C - 4];       // +0x0004 .. +0x9C17B
    RENDER_DEVICE * m_renderDevice;     // +0x9C17C
    byte m_unk_9C180[0x9C3BC - 0x9C180]; // +0x9C180 .. +0x9C3BB
    dword m_renderCounter;              // +0x9C3BC
    byte m_unk_9C3C0[0x9C4B0 - 0x9C3C0]; // +0x9C3C0 .. +0x9C4AF
    ENGINE_DATA_TABLE m_dataTable;      // +0x9C4B0 .. +0x9C8D7
};

// ---------------------------------------------------------------------------
// LOG object at 0x9a2c68 (dword_77dd24 points to it).
// ---------------------------------------------------------------------------
class LOG_BASE
{
public:
    virtual ~LOG_BASE() {}                          // 0x41e3f0-like scalar dtor
    virtual void v01(const char * text) {}            // 0x4119f0 (G06)
};

class LOG_OBJECT : public LOG_BASE
{
public:
    LOG_OBJECT();                                   // 0x41e3b0
    virtual ~LOG_OBJECT();                          // 0x41e3e0, scalar 0x41e3c0
    virtual void v01(const char * text);            // 0x4267c0 (G06)

    byte m_unk_004[0x1004];                         // +0x004 .. +0x1007
};

// ---------------------------------------------------------------------------
// Renderer/cache object at 0x7c77a8 (ctor 0x40e1d0, dtor 0x40e230 in G05).
// ---------------------------------------------------------------------------
class ENGINE_RENDER_CACHE
{
public:
    ENGINE_RENDER_CACHE();                          // 0x40e1d0 (G05)
    ~ENGINE_RENDER_CACHE();                         // 0x40e230 (G05)

    byte m_unk[0x1058];                             // +0x000 .. +0x1057
};

// ---------------------------------------------------------------------------
// Sound object at 0x713488 (G03 canonical CSOUND layout, 0x6a78c bytes).
// ---------------------------------------------------------------------------
struct G03_SUBSOUND
{
    int   m_volume;             // +0x00
    int   m_pan;                // +0x04
    int   m_mode;               // +0x08
    float m_x;                  // +0x0C
    float m_y;                  // +0x10
    float m_z;                  // +0x14
};

struct G03_SOUND_ENTRY
{
    char m_name[40];            // +0x000
    char m_fileName[40];        // +0x028
    int  m_variantCount;        // +0x050
    int  m_variantIndex;        // +0x054
    int  m_dataSize;            // +0x058
    dword m_flags;              // +0x05C
    G03_SUBSOUND m_subs[16];    // +0x060 .. +0x1DF
    byte m_buffers[0x40];       // +0x1E0 .. +0x21F
};

class CSOUND
{
public:
    CSOUND();                   // 0x422bf0 (G01)
    ~CSOUND();                  // 0x422c80 (G01)

    dword InitDirectSound(HWND hwnd);    // 0x422ca0 (G03)
    int LoadSound(int variant);          // 0x422e80 (G03)
    unsigned int PlaySoundByName(const char * name, int position, int flags); // 0x423140
    int AllocateStreamBuffer();          // 0x4234c0 (G03)
    char ControlSound(unsigned int id, char start); // 0x423590 (G03)
    void ReleaseSound(unsigned int id);  // 0x423660 (G03)
    dword StopAllVoices();               // 0x423770 (G03)
    int SetSoundParam(unsigned int id, int type, int value); // 0x4237f0 (G03)
    dword Execute(dword delta);          // 0x423bf0 (G03)
    dword LoadConfig();                  // 0x424110 (G03)
    float GetMusicProgress(char * name); // 0x4244a0 (G03)
    int PlayMusic(const char * name, char fromStart); // 0x424550 (G03)
    int ControlMusic(int value);         // 0x4246b0 (G03)
    int InitMusic();                     // 0x424790 (G03)
    dword ReleaseStreams();              // 0x424830 (G03)
    dword SetMasterVolume(float volume); // 0x424890 (G03)
    int IsSoundPlaying(const char * name); // 0x4249b0 (G03)
    int IsSoundPlayingId(unsigned int id); // 0x424a50 (G03)

    void * m_mediaControl;              // +0x000
    void * m_mediaSeeking;              // +0x004
    void * m_basicAudio;                // +0x008
    dword  m_unk_00C;                   // +0x00C
    void * m_graph;                     // +0x010
    dword  m_unk_014;                   // +0x014
    __int64 m_musicLength;              // +0x018
    char   m_musicName[40];             // +0x020
    byte   m_musicActive;               // +0x048
    byte   m_musicPaused;               // +0x049
    byte   m_pad_04A[6];                // +0x04A
    byte   m_musicEntries[0x4690 - 0x050]; // +0x050 .. +0x468F
    int    m_activePrimary;             // +0x4690
    int    m_activeBuffers;             // +0x4694
    float  m_listenerPos[3];            // +0x4698
    float  m_prevListenerPos[3];        // +0x46A4
    float  m_listenerDir[3];            // +0x46B0
    float  m_prevListenerDir[3];        // +0x46BC
    G03_SUBSOUND m_defaultSub;          // +0x46C8
    int    m_musicVolume;               // +0x46E0
    int    m_soundVolume;               // +0x46E4
    byte   m_musicDisabled;             // +0x46E8
    byte   m_soundDisabled;             // +0x46E9
    byte   m_pad_46EA[2];               // +0x46EA
    G03_SOUND_ENTRY m_sounds[768];      // +0x46EC .. +0x6A6EB
    int    m_soundCount;                // +0x6A6EC
    int    m_musicCount;                // +0x6A6F0
    dword  m_dsound;                    // +0x6A6F4
    byte   m_bufferDesc[0x24];          // +0x6A6F8 .. +0x6A71B
    byte   m_waveFormat[0x12];          // +0x6A71C .. +0x6A72D
    byte   m_pad_6A72E[0x4A];           // +0x6A72E .. +0x6A777
    int    m_timeAccum;                 // +0x6A778
    int    m_musicFadeRemaining;        // +0x6A77C
    byte   m_pad_6A780;                 // +0x6A780
    byte   m_musicFading;               // +0x6A781
    byte   m_pad_6A782[2];              // +0x6A782 .. +0x6A783
    int    m_currentSound;              // +0x6A784
    int    m_currentSub;                // +0x6A788
    byte   m_pad_6A78C[4];              // tail padding to ref spacing
};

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
class LAYER
{
public:
    dword Execute(dword delta); // 0x413700 (G09)

    byte m_unk_0000[0xBD9C];    // +0x0000 .. +0xBD9B
    dword m_kind;               // +0xBD9C
};

// EXCLUSIVE_ENTITY at SERVER+0x36B14; only the vtable slot 3 Execute(delta)
// call is visible here.
class EXCLUSIVE_ENTITY
{
public:
    virtual ~EXCLUSIVE_ENTITY();                    // slot 0
    virtual void v01();                             // slot 1
    virtual void v02();                             // slot 2
    virtual void Execute(dword delta);              // slot 3 (+0x0C)
};

// Four small interface objects embedded in SERVER at +0x4778c .. +0x477b7.
// The first three use the canonical G06 interface classes (g01_api_base.h);
// the fourth owns its destructors (0x41e710 body,
// 0x41e720 base scalar deleting destructor, 0x41e740 derived scalar deleting
// destructor) and its PlayMovie virtual slot 0x4030d0.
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

// ---------------------------------------------------------------------------
// SERVER object at 0x77dd28, size 0x49a80.
// ---------------------------------------------------------------------------
class SERVER
{
public:
    SERVER();                       // 0x41e530
    ~SERVER();                      // 0x41e760

    // G01 methods.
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

    byte m_unk_0000[0x410];         // +0x0000 .. +0x040F
    byte m_unk_0410[0x410];         // +0x0410 .. +0x081F
    dword m_unk_0820;               // +0x0820
    ENGINE_IDF m_idf;               // +0x0824 .. +0x22AE3 (sizeof 0x222c0)
    byte m_zero_22AE4[0xB000];      // +0x22AE4 .. +0x2DAE3
    byte m_unk_2DAE4[0x9004];       // +0x2DAE4 .. +0x36AE7
    dword m_unk_36AE8;              // +0x36AE8
    dword m_unk_36AEC;              // +0x36AEC
    dword m_unk_36AF0;              // +0x36AF0
    byte m_unk_36AF4[0x20];         // +0x36AF4 .. +0x36B13
    EXCLUSIVE_ENTITY * m_exclusiveEntity; // +0x36B14
    HWND m_hwnd;                    // +0x36B18
    CSOUND_TIMER m_timer1;        // +0x36B1C .. +0x36B43
    CSOUND_TIMER m_timer2;        // +0x36B44 .. +0x36B6B
    dword m_deltaTime;              // +0x36B6C
    dword m_unk_36B70;              // +0x36B70
    float m_timeScale;              // +0x36B74
    dword m_unk_36B78;              // +0x36B78
    dword m_unk_36B7C;              // +0x36B7C
    SYSTEM_MESSAGE m_messages[256]; // +0x36B80 .. +0x3777F
    dword m_messageCount;           // +0x37780
    byte m_unk_37784[0x10000];      // +0x37784 .. +0x47783
    char * m_traceBuffer;           // +0x47784
    dword m_traceSize;              // +0x47788
    ENGINE_CORE_API m_api1;         // +0x4778C .. +0x47797 (vtable 0x4315f4)
    ENGINE_2D_API m_api2;           // +0x47798 .. +0x477A3 (vtable 0x4316a8)
    ENGINE_SOUND_API m_api3;        // +0x477A4 .. +0x477AF (vtable 0x4315bc)
    SERVER_API_4 m_api4;            // +0x477B0 .. +0x477BB (vtable 0x431ca8)
    dword m_unk_477BC;              // +0x477BC
    dword m_unk_477C0;              // +0x477C0
    byte m_unk_477C4[0x0C];         // +0x477C4 .. +0x477CF
    dword m_configUnk00;            // +0x477D0
    int m_displayWidth;             // +0x477D4
    int m_displayHeight;            // +0x477D8
    byte m_unk_477DC[0x477EC - 0x477DC]; // +0x477DC .. +0x477EB
    dword m_unk_477EC;              // +0x477EC
    dword m_unk_477F0;              // +0x477F0
    byte m_unk_477F4[0x50];         // +0x477F4 .. +0x47843
    char m_language[0x20];          // +0x47844 .. +0x47863 ("ENGLISH")
    dword m_unk_47864;              // +0x47864
    byte m_unk_47868[0x04];         // +0x47868 .. +0x4786B
    dword m_unk_4786C;              // +0x4786C
    byte m_unk_47870[0x0C];         // +0x47870 .. +0x4787B
    dword m_unk_4787C;              // +0x4787C (sleep time)
    byte m_unk_47880[0x34];         // +0x47880 .. +0x478B3
    LAYER * m_layerPtrs[0x400];     // +0x478B4 .. +0x488B3
    dword m_layerFlags[0x400];      // +0x488B4 .. +0x498B3
    dword m_layerCount;             // +0x498B4
    dword m_unk_498B8;              // +0x498B8
    dword m_unk_498BC;              // +0x498BC
    dword m_frameFlags;             // +0x498C0
    dword m_cursorTexture;          // +0x498C4 active cursor texture handle (-1 = none)
    dword m_cursorMode;             // +0x498C8
    POINT m_cursorPos;              // +0x498CC
    POINT m_cursorCenter;           // +0x498D4
    POINT m_cursorSaved;            // +0x498DC
    byte m_unk_498E4[0x10];         // +0x498E4 .. +0x498F3
    ENGINE_API_OBJECT m_apiObject;  // +0x498F4 .. +0x49A4B
    dword m_unk_49A4C;              // +0x49A4C
    dword m_unk_49A50;              // +0x49A50
    dword m_unk_49A54;              // +0x49A54
    dword m_unk_49A58;              // +0x49A58
    dword m_unk_49A5C;              // +0x49A5C
    dword m_unk_49A60;              // +0x49A60
    dword m_unk_49A64;              // +0x49A64
    dword m_unk_49A68;              // +0x49A68
    dword m_unk_49A6C;              // +0x49A6C
    dword m_unk_49A70;              // +0x49A70
    dword m_unk_49A74;              // +0x49A74
    dword m_unk_49A78;              // +0x49A78
    dword m_unk_49A7C;              // +0x49A7C
};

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
