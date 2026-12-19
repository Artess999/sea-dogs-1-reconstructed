#ifndef _G03_SOUND_H_
#define _G03_SOUND_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <mmsystem.h>
#include <dsound.h>
#include <objbase.h>
#include <strmif.h>
#include <control.h>
#include "ENGINE.h"
#include "ENGINE_strings.h"

// ---------------------------------------------------------------------------
// Per-buffer 3D/2D parameters (one sound can own sixteen duplicated buffers).
// ---------------------------------------------------------------------------
struct G03_SUBSOUND
{
    int   m_volume;     // +0x00  -10000..0
    int   m_pan;        // +0x04  -10000..10000
    int   m_mode;       // +0x08  0 = 3D positional, 1 = 2D default
    float m_x;          // +0x0C
    float m_y;          // +0x10
    float m_z;          // +0x14
};

struct G03_SOUND_ENTRY
{
    char m_name[40];                    // +0x000
    char m_fileName[40];                // +0x028
    int  m_variantCount;                // +0x050
    int  m_variantIndex;                // +0x054
    int  m_dataSize;                    // +0x058
    dword m_flags;                      // +0x05C
    G03_SUBSOUND m_subs[16];            // +0x060 .. +0x1DF
    IDirectSoundBuffer *m_buffers[16];  // +0x1E0 .. +0x21F
};

struct G03_MUSIC_ENTRY
{
    wchar_t m_wzFileName[260];  // +0x000
    char    m_name[40];         // +0x208
    byte    m_pad[2];           // +0x230
};

// ---------------------------------------------------------------------------
// Views of canonical owner objects (G01/G02/G04).  Only the methods called by
// G03 are redeclared here so the mangled symbols match the owners.
// ---------------------------------------------------------------------------
class CSOUND;

class SERVER
{
public:
    void NotifyExclusiveLayer();        // 0x422B90 (G01)
    void AppendTrace(const char *text); // 0x422A30 (G01)
};

extern SERVER g_server;                 // 0x77DD28 (G01)

class ENGINE_SERVER
{
public:
    int SetErrorText(const char *text); // 0x420020 (G02)
};

// Empty varargs logging stub (reference 0x410B70 is a bare ret).
void __cdecl G03_LogNoop(void *logger, const char *format, ...);

// ---------------------------------------------------------------------------
// Shared engine globals (owner definitions live in G01/G06; see manifest).
// ---------------------------------------------------------------------------
extern CSOUND g_sound;          // 0x713488 (G01)
extern dword g_7C5564;          // 0x7C5564 (G01)
extern dword g_soundLockA;      // 0x7C5514 (defined in g03_sound.cpp; G06 name)
extern dword g_soundLockB;      // 0x7C5518 (defined in g03_sound.cpp; G06 name)
extern dword g_traceEnabled;    // 0x7C7798 (defined in g03_util.cpp; G06 name)

// ---------------------------------------------------------------------------
// Sound / music manager (canonical G01 class name CSOUND, global g_sound).
// ---------------------------------------------------------------------------
class CSOUND
{
public:
    dword InitDirectSound(HWND hwnd);                                    // 422CA0
    int LoadSound(int variant);                                          // 422E80
    unsigned int PlaySoundByName(const char *name, int position, int flags); // 423140
    int AllocateStreamBuffer();                                          // 4234C0
    char ControlSound(unsigned int id, char start);                      // 423590
    void ReleaseSound(unsigned int id);                                  // 423660
    dword StopAllVoices();                                               // 423770
    int SetSoundParam(unsigned int id, int type, int value);             // 4237F0
    dword Execute(dword deltaTime);                                      // 423BF0
    dword LoadConfig();                                                  // 424110
    float GetMusicProgress(char *name);                                  // 4244A0
    int PlayMusic(const char *name, char fromStart);                     // 424550
    int ControlMusic(int value);                                         // 4246B0
    int InitMusic();                                                     // 424790
    dword ReleaseStreams();                                              // 424830
    dword SetMasterVolume(float volume);                                 // 424890
    int IsSoundPlaying(const char *name);                                // 4249B0
    int IsSoundPlayingId(unsigned int id);                               // 424A50

    // Music interfaces: +0x00 media control, +0x04 media seeking,
    // +0x08 basic audio, +0x10 filter graph (base).
    IMediaControl *m_mediaControl;      // +0x000
    IMediaSeeking *m_mediaSeeking;      // +0x004
    IBasicAudio   *m_basicAudio;        // +0x008
    dword          m_unk_00C;           // +0x00C
    IGraphBuilder *m_graph;             // +0x010
    dword          m_unk_014;           // +0x014
    __int64        m_musicLength;       // +0x018
    char           m_musicName[40];     // +0x020
    byte           m_musicActive;       // +0x048
    byte           m_musicPaused;       // +0x049
    byte           m_pad_04A[6];        // +0x04A

    G03_MUSIC_ENTRY m_musicEntries[32]; // +0x050 .. +0x4690

    int            m_activePrimary;     // +0x4690
    int            m_activeBuffers;     // +0x4694
    float          m_listenerPos[3];    // +0x4698
    float          m_prevListenerPos[3];// +0x46A4
    float          m_listenerDir[3];    // +0x46B0
    float          m_prevListenerDir[3];// +0x46BC
    G03_SUBSOUND   m_defaultSub;        // +0x46C8
    int            m_musicVolume;       // +0x46E0
    int            m_soundVolume;       // +0x46E4
    byte           m_musicDisabled;     // +0x46E8
    byte           m_soundDisabled;     // +0x46E9
    byte           m_pad_46EA[2];       // +0x46EA

    G03_SOUND_ENTRY m_sounds[768];      // +0x46EC .. +0x6A6EC

    int            m_soundCount;        // +0x6A6EC
    int            m_musicCount;        // +0x6A6F0
    IDirectSound  *m_dsound;            // +0x6A6F4
    DSBUFFERDESC   m_bufferDesc;        // +0x6A6F8 .. +0x6A71C
    WAVEFORMATEX   m_waveFormat;        // +0x6A71C .. +0x6A72E
    byte           m_pad_6A72E[0x4A];   // +0x6A72E .. +0x6A778
    int            m_timeAccum;         // +0x6A778
    int            m_musicFadeRemaining;// +0x6A77C
    byte           m_pad_6A780;         // +0x6A780
    byte           m_musicFading;       // +0x6A781
    byte           m_pad_6A782[2];      // +0x6A782
    int            m_currentSound;      // +0x6A784
    int            m_currentSub;        // +0x6A788
};

// Reads one CRLF-terminated, comma-separated line from an ini stream.
int __stdcall G03_ReadIniLine(FILE *stream, char *buffer);

#endif
