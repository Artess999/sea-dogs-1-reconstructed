#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "g06_interfaces.h"
#include "ENGINE_strings.h"

long ENGINE_SOUND_API::PlaySoundByName(const char *name, dword position, dword flags)
{
    if (!g_server.m_api.m_soundEnabled)
        return -1;
    return (long)g_sound.PlaySoundByName(name, (int)position, (int)flags);
}

long ENGINE_SOUND_API::SetSoundParam(dword id, dword type, dword value)
{
    if (!g_server.m_api.m_soundEnabled)
        return 0;
    return (long)g_sound.SetSoundParam((unsigned int)id, (int)type, (int)value);
}

void ENGINE_SOUND_API::ControlSound(dword id, void *active)
{
    if (!g_server.m_api.m_soundEnabled)
        return;
    g_sound.ControlSound((unsigned int)id, (char)(active != 0));
}

void ENGINE_SOUND_API::PlayMusic(char *name, dword loop)
{
    if (!g_server.m_api.m_soundEnabled)
        return;

    if (g_server.m_logLoading)
    {
        if (name)
            Engine_Trace(&g_server, "Loading music: %s", name);
        else
            Engine_Trace(&g_server, "Loading music: error -> zero name pointer");
    }

    g_sound.PlayMusic(name, (char)(loop != 0));
}

void ENGINE_SOUND_API::SetSoundParams(CVECTOR position, CVECTOR angles)
{
    if (!g_server.m_api.m_soundEnabled)
        return;
    memcpy(g_soundVarsA, &position, sizeof(position));
    memcpy(g_soundVarsB, &angles, sizeof(angles));
}

void ENGINE_SOUND_API::ControlMusic(dword value)
{
    if (!g_server.m_api.m_soundEnabled)
        return;
    g_sound.ControlMusic((int)value);
}

float ENGINE_SOUND_API::GetMusicProgress(dword name)
{
    if (!g_server.m_api.m_soundEnabled)
        return g_f_negOne;
    return g_sound.GetMusicProgress((char *)name);
}

void ENGINE_SOUND_API::ReleaseSound(dword id)
{
    if (!g_server.m_api.m_soundEnabled)
        return;
    g_sound.ReleaseSound((unsigned int)id);
}

void ENGINE_SOUND_API::SetMasterVolume(float volume)
{
    if (!g_server.m_api.m_soundEnabled)
        return;
    g_sound.SetMasterVolume(volume);
}

dword ENGINE_SOUND_API::IsMusicEnabled()
{
    return g_server.m_config.musicOff == 0;
}

dword ENGINE_SOUND_API::IsSoundEnabled()
{
    return g_server.m_config.soundOff == 0;
}

dword ENGINE_SOUND_API::IsSoundPlayingById(dword id)
{
    return (dword)g_sound.IsSoundPlayingId((unsigned int)id);
}

dword ENGINE_SOUND_API::IsSoundPlaying(char *name)
{
    return (dword)g_sound.IsSoundPlaying((const char *)name);
}
