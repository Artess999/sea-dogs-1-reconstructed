#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "g06_interfaces.h"
#include "ENGINE_strings.h"

// ---------------------------------------------------------------------------
// ENGINE_SOUND_API: 14-slot sound/music interface implementation.
// Reference vtables: derived 0x4315BC, base 0x431AD4.
// ---------------------------------------------------------------------------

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

void ENGINE_SOUND_API::PlayMusic(char *name, void *loop)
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

    g_sound.PlayMusic((const char *)name, (char)(loop != 0));
}

void ENGINE_SOUND_API::SetSoundParams(dword soundParam0, dword soundParam1, dword soundParam2, dword soundParam3,
                                      dword soundParam4, dword soundParam5)
{
    if (!g_server.m_api.m_soundEnabled)
        return;
    g_soundVarsA[0] = soundParam0;
    g_soundVarsA[1] = soundParam1;
    g_soundVarsA[2] = soundParam2;
    g_soundVarsB[0] = soundParam3;
    g_soundVarsB[1] = soundParam4;
    g_soundVarsB[2] = soundParam5;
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
