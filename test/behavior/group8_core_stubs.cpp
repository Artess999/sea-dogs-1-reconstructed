#include <windows.h>
#include <string.h>
#include "log.h"
#include "sound_api.h"
#include "game_entity.h"

GAME_ENTITY::GAME_ENTITY()
{
}

BOOL GAME_ENTITY::Init(void *)
{
    return 0;
}

long GAME_ENTITY::Execute(dword)
{
    return 0;
}

long GAME_ENTITY::Realize(dword, long)
{
    return 0;
}

long GAME_ENTITY::ProcessMessage(LPBYTE)
{
    return 0;
}

dword GAME_ENTITY::SetValue(dword, float)
{
    return 0;
}

dword GAME_ENTITY::SetAllValues(float, float, float, float, float, float)
{
    return 0;
}

LOG::~LOG()
{
}

void LOG::AppendTrace(void *)
{
}

SOUND_API::~SOUND_API()
{
}

long SOUND_API::PlaySoundByName(const char *, dword, dword)
{
    return 0;
}

long SOUND_API::SetSoundParam(dword, dword, dword)
{
    return 0;
}

void SOUND_API::ControlSound(dword, void *)
{
}

void SOUND_API::PlayMusic(char *, dword)
{
}

void SOUND_API::SetSoundParams(CVECTOR, CVECTOR)
{
}

void SOUND_API::ControlMusic(dword)
{
}

float SOUND_API::GetMusicProgress(dword)
{
    return 0.0f;
}

void SOUND_API::ReleaseSound(dword)
{
}

void SOUND_API::SetMasterVolume(float)
{
}

dword SOUND_API::IsMusicEnabled()
{
    return 0;
}

dword SOUND_API::IsSoundEnabled()
{
    return 0;
}

dword SOUND_API::IsSoundPlayingById(dword)
{
    return 0;
}

dword SOUND_API::IsSoundPlaying(char *)
{
    return 0;
}
