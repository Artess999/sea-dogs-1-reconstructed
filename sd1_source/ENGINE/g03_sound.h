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

struct G03_SUBSOUND
{
    int m_volume;
    int m_pan;
    int m_mode;

    union
    {
        struct
        {
            float m_x;
            float m_y;
            float m_z;
        };

        float m_pos[3];
    };
};

struct G03_SOUND_ENTRY
{
    char m_name[40];
    char m_fileName[40];
    int m_variantCount;
    int m_variantIndex;
    int m_dataSize;
    dword m_flags;
    G03_SUBSOUND m_subs[16];
    IDirectSoundBuffer *m_buffers[16];
};

struct G03_MUSIC_ENTRY
{
    wchar_t m_wzFileName[260];
    char m_name[40];
    byte m_pad[2];
};

class CSOUND;

extern SERVER g_server;

void __cdecl G03_LogNoop(void *logger, const char *format, ...);

extern CSOUND g_sound;
extern float g_f_negOne;

class CSOUND
{
public:
    CSOUND();
    ~CSOUND();

    dword InitDirectSound(HWND hwnd);
    int LoadSound(int variant);
    unsigned int PlaySoundByName(const char *name, int position, int flags);
    int AllocateStreamBuffer();
    char ControlSound(unsigned int id, char start);
    void ReleaseSound(unsigned int id);
    dword StopAllVoices();
    int SetSoundParam(unsigned int id, int type, int value);
    dword Execute(dword deltaTime);
    dword LoadConfig();
    int ReadIniLine(FILE *stream, char *buffer);
    float GetMusicProgress(char *name);
    int PlayMusic(const char *name, char loop);
    int ControlMusic(int value);
    int InitMusic();
    dword ReleaseStreams();
    void SetMasterVolume(float volume);
    int IsSoundPlaying(const char *name);
    int IsSoundPlayingId(unsigned int id);

    IMediaControl *m_mediaControl;
    IMediaSeeking *m_mediaSeeking;
    IBasicAudio *m_basicAudio;
    dword m_unk_00C;
    IGraphBuilder *m_graph;
    dword m_unk_014;
    __int64 m_musicLength;
    char m_musicName[40];
    byte m_musicActive;
    byte m_musicLoop;
    byte m_pad_04A[6];

    G03_MUSIC_ENTRY m_musicEntries[32];

    int m_activePrimary;
    int m_activeBuffers;
    GAME_VECTOR m_listenerPos;
    GAME_VECTOR m_prevListenerPos;
    GAME_VECTOR m_listenerDir;
    GAME_VECTOR m_prevListenerDir;
    G03_SUBSOUND m_defaultSub;
    int m_musicVolume;
    int m_soundVolume;
    byte m_musicDisabled;
    byte m_soundDisabled;
    byte m_pad_46EA[2];

    G03_SOUND_ENTRY m_sounds[768];

    int m_soundCount;
    int m_musicCount;
    IDirectSound *m_dsound;
    DSBUFFERDESC m_bufferDesc;
    WAVEFORMATEX m_waveFormat;
    byte m_pad_6A72E[0x4A];
    int m_timeAccum;
    int m_musicFadeRemaining;
    byte m_pad_6A780;
    byte m_musicFading;
    byte m_pad_6A782[2];
    int m_currentSound;
    int m_currentSub;
};

#endif
