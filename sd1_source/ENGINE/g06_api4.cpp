#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "g06_interfaces.h"
#include "ENGINE_strings.h"

// ---------------------------------------------------------------------------
// ENGINE_SOUND_API: 14-slot sound/music interface implementation.
// Reference vtables: derived 0x4315BC, base 0x431AD4.
// ---------------------------------------------------------------------------

long ENGINE_SOUND_API::PlaySound(char * name, dword a, dword b)
{
    if (!g_server.m_api.m_49A50)
        return -1;
    return (long)g_sound.PlaySoundByName(name, (int)a, (int)b);
}

long ENGINE_SOUND_API::SoundMethod2(dword a, dword b, dword c)
{
    if (!g_server.m_api.m_49A50)
        return 0;
    return (long)g_sound.SetSoundParam((unsigned int)a, (int)b, (int)c);
}

void ENGINE_SOUND_API::SoundMethod3(dword a, void * b)
{
    if (!g_server.m_api.m_49A50)
        return;
    g_sound.ControlSound((unsigned int)a, (char)(b != 0));
}

void ENGINE_SOUND_API::LoadMusic(char * name, void * flag)
{
    if (!g_server.m_api.m_49A50)
        return;

    if (g_traceEnabled)
    {
        if (name)
            Engine_Trace(&g_server, aLoadingMusicS, name);
        else
            Engine_Trace(&g_server, aLoadingMusicEr);
    }

    g_sound.PlayMusic((const char *)name, (char)(flag != 0));
}

void ENGINE_SOUND_API::SetSoundParams(dword a, dword b, dword c,
                                      dword d, dword e, dword f)
{
    if (!g_server.m_api.m_49A50)
        return;
    g_soundVarsA[0] = a;
    g_soundVarsA[1] = b;
    g_soundVarsA[2] = c;
    g_soundVarsB[0] = d;
    g_soundVarsB[1] = e;
    g_soundVarsB[2] = f;
}

void ENGINE_SOUND_API::SoundMethod6(dword a)
{
    if (!g_server.m_api.m_49A50)
        return;
    g_sound.ControlMusic((int)a);
}

float ENGINE_SOUND_API::GetSoundFloat7(dword a)
{
    if (!g_server.m_api.m_49A50)
        return flt_4312A4;
    return g_sound.GetMusicProgress((char *)a);
}

void ENGINE_SOUND_API::SoundMethod8(dword a)
{
    if (!g_server.m_api.m_49A50)
        return;
    g_sound.ReleaseSound((unsigned int)a);
}

void ENGINE_SOUND_API::SoundMethod9(float a)
{
    if (!g_server.m_api.m_49A50)
        return;
    g_sound.SetMasterVolume(a);
}

dword ENGINE_SOUND_API::IsSoundFlag10()
{
    return g_soundLockB == 0;
}

dword ENGINE_SOUND_API::IsSoundFlag11()
{
    return g_soundLockA == 0;
}

dword ENGINE_SOUND_API::SoundMethod12(dword a)
{
    return (dword)g_sound.IsSoundPlayingId((unsigned int)a);
}

dword ENGINE_SOUND_API::SoundMethod13(char * name)
{
    return (dword)g_sound.IsSoundPlaying((const char *)name);
}
