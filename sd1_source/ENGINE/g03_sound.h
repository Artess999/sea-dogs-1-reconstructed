#ifndef _ENGINE_SOUND_H_
#define _ENGINE_SOUND_H_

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

#define ENGINE_SOUND_CAPACITY 768
#define ENGINE_SOUND_BUFFER_COUNT 16
#define ENGINE_SOUND_VOICE_COUNT 16
#define ENGINE_MUSIC_ENTRY_CAPACITY 32

#define ENGINE_SOUND_NAME_CAPACITY 40
#define ENGINE_SOUND_INI_LINE_CAPACITY 256

struct SOUND_VOICE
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

        float m_pos[ENGINE_VECTOR_COMPONENT_COUNT];
    };
};

struct SOUND_ENTRY
{
    char m_name[ENGINE_SOUND_NAME_CAPACITY];
    char m_fileName[ENGINE_SOUND_NAME_CAPACITY];
    int m_variantCount;
    int m_variantIndex;
    int m_dataSize;
    dword m_flags;
    SOUND_VOICE m_subs[ENGINE_SOUND_VOICE_COUNT];
    IDirectSoundBuffer *m_buffers[ENGINE_SOUND_BUFFER_COUNT];
};

struct MUSIC_ENTRY
{
    wchar_t m_wzFileName[MAX_PATH];
    char m_name[ENGINE_SOUND_NAME_CAPACITY];
    byte m_pad[2];
};

inline bool IsIniLineTerminator(char ch, const char *buffer, int count)
{
    return ch == '\n' && count > 0 && buffer[count - 1] == '\r';
}

inline void ResetSoundEntryLoadState(SOUND_ENTRY &entry)
{
    entry.m_dataSize = 0;
    entry.m_flags = 0;
    entry.m_buffers[0] = NULL;
}

inline void ClearSoundEntryBuffers(SOUND_ENTRY &entry)
{
    ResetSoundEntryLoadState(entry);
    for (int i = 0; i < (int)(ENGINE_SOUND_BUFFER_COUNT); ++i)
    {
        entry.m_buffers[i] = NULL;
    }
}

inline void CloneSoundVariant(SOUND_ENTRY &source, SOUND_ENTRY &target, int variantIndex)
{
    strcpy(target.m_name, source.m_name);
    strcpy(target.m_fileName, source.m_fileName);
    target.m_variantIndex = variantIndex;
    ClearSoundEntryBuffers(target);
}

class CSOUND;

extern SERVER g_server;

void __cdecl EngineLogNoop(void *logger, const char *format, ...);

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
    char m_musicName[ENGINE_SOUND_NAME_CAPACITY];
    byte m_musicActive;
    byte m_musicLoop;
    byte m_pad_04A[6];

    MUSIC_ENTRY m_musicEntries[ENGINE_MUSIC_ENTRY_CAPACITY];

    int m_activePrimary;
    int m_activeBuffers;
    GAME_VECTOR m_listenerPos;
    GAME_VECTOR m_prevListenerPos;
    GAME_VECTOR m_listenerDir;
    GAME_VECTOR m_prevListenerDir;
    SOUND_VOICE m_defaultSub;
    int m_musicVolume;
    int m_soundVolume;
    byte m_musicDisabled;
    byte m_soundDisabled;
    byte m_pad_46EA[2];

    SOUND_ENTRY m_sounds[ENGINE_SOUND_CAPACITY];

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
