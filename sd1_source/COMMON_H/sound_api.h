#ifndef _SOUND_API_H_
#define _SOUND_API_H_

#include "d_types.h"
#include "cvector.h"

// ControlSound/ReleaseSound id selecting the whole sound table.
enum
{
    SOUND_ID_ALL = -1
};

// The engine sound/music interface returned by VAPI::v59(VAPI::v50(), 3).
// Slot layout matches the engine's ISoundApi; modules only call a subset.
class SOUND_API
{
public:
    virtual ~SOUND_API();                                                         // +0x00
    virtual long PlaySoundByName(const char *name, dword position, dword flags);  // +0x04 play sound
    virtual long SetSoundParam(dword id, dword type, dword value);                // +0x08
    virtual void ControlSound(dword id, void *active);                            // +0x0C stop sound
    virtual void PlayMusic(char *name, dword loop);                               // +0x10 play music
    virtual void SetSoundParams(CVECTOR position, CVECTOR angles);                // +0x14
    virtual void ControlMusic(dword value);                             // +0x18
    virtual float GetMusicProgress(dword name);                         // +0x1C
    virtual void ReleaseSound(dword id);                                // +0x20
    virtual void SetMasterVolume(float volume);                         // +0x24
    virtual dword IsMusicEnabled();                                     // +0x28
    virtual dword IsSoundEnabled();                                     // +0x2C
    virtual dword IsSoundPlayingById(dword id);                         // +0x30
    virtual dword IsSoundPlaying(char *name);                           // +0x34
};

#endif
