#ifndef _SOUND_API_H_
#define _SOUND_API_H_

#include "d_types.h"
#include "cvector.h"

enum
{
    SOUND_ID_ALL = -1
};

class SOUND_API
{
public:
    virtual ~SOUND_API();
    virtual long PlaySoundByName(const char *name, dword position, dword flags);
    virtual long SetSoundParam(dword id, dword type, dword value);
    virtual void ControlSound(dword id, void *active);
    virtual void PlayMusic(char *name, dword loop);
    virtual void SetSoundParams(CVECTOR position, CVECTOR angles);
    virtual void ControlMusic(dword value);
    virtual float GetMusicProgress(dword name);
    virtual void ReleaseSound(dword id);
    virtual void SetMasterVolume(float volume);
    virtual dword IsMusicEnabled();
    virtual dword IsSoundEnabled();
    virtual dword IsSoundPlayingById(dword id);
    virtual dword IsSoundPlaying(char *name);
};

#endif
