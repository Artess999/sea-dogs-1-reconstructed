#include "g03_texture.h"
#include "g12_math.h"
#include "sound_api.h"

static const GUID g_clsidFilterGraph = {0xe436ebb3, 0x524f, 0x11ce, {0x9f, 0x53, 0x00, 0x20, 0xaf, 0x0b, 0xa7, 0x70}};
static const GUID g_iidGraphBuilder = {0x56a868a9, 0x0ad4, 0x11ce, {0xb0, 0x3a, 0x00, 0x20, 0xaf, 0x0b, 0xa7, 0x70}};
static const GUID g_iidMediaControl = {0x56a868b1, 0x0ad4, 0x11ce, {0xb0, 0x3a, 0x00, 0x20, 0xaf, 0x0b, 0xa7, 0x70}};
static const GUID g_iidMediaSeeking = {0x36b73880, 0xc2c8, 0x11cf, {0x8b, 0x46, 0x00, 0x80, 0x5f, 0x6c, 0xef, 0x60}};
static const GUID g_iidBasicAudio = {0x56a868b3, 0x0ad4, 0x11ce, {0xb0, 0x3a, 0x00, 0x20, 0xaf, 0x0b, 0xa7, 0x70}};

dword CSOUND::InitDirectSound(HWND hwnd)
{
    if (DirectSoundCreate(NULL, &m_dsound, NULL) < 0)
        return 0;
    if (m_dsound->SetCooperativeLevel(hwnd, DSSCL_EXCLUSIVE) < 0)
        return 0;

    DSCAPS caps;
    caps.dwSize = sizeof(DSCAPS);
    if (m_dsound->GetCaps(&caps) < 0)
        return 0;

    WAVEFORMATEX format;
    memset(&format, 0, sizeof(format));
    format.wFormatTag = WAVE_FORMAT_PCM;
    format.nChannels = 2;
    format.cbSize = sizeof(WAVEFORMATEX);
    format.nSamplesPerSec = 44100;
    format.nBlockAlign = 4;
    format.nAvgBytesPerSec = 176400;
    format.wBitsPerSample = 16;

    DSBUFFERDESC desc;
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(DSBUFFERDESC);
    desc.dwFlags = DSBCAPS_PRIMARYBUFFER;
    desc.dwBufferBytes = 0;
    desc.lpwfxFormat = NULL;

    IDirectSoundBuffer *primary;
    if (m_dsound->CreateSoundBuffer(&desc, &primary, NULL) != DS_OK)
        return 0;
    if (primary->SetFormat(&format) != DS_OK)
        return 0;
    if (m_dsound->SetCooperativeLevel(hwnd, DSSCL_NORMAL) < 0)
        return 0;

    m_musicDisabled = (g_server.m_config.musicOff != 0);
    m_soundDisabled = (g_server.m_config.soundOff != 0);
    m_musicVolume = (int)((1.0f - g_server.m_config.musicVolume) * -5000.0f);
    m_soundVolume = (int)((1.0f - g_server.m_config.soundVolume) * -5000.0f);
    m_defaultSub.m_pan = 0;
    m_defaultSub.m_volume = m_soundVolume;
    m_defaultSub.m_mode = 1;
    return 1;
}

int CSOUND::LoadSound(int variant)
{
    g_server.NotifyExclusiveLayer();
    if (g_server.m_logLoading)
    {
        const char *name = m_sounds[m_currentSound].m_fileName;
        if (name)
            EngineLogNoop(&g_server, "Loading sound: %s", name);
        else
            EngineLogNoop(&g_server, "Loading sound: error -> zero name pointer");
    }

    char fileName[256];
    if (variant < 0)
        wsprintfA(fileName, "Resource\\Sounds\\%s.wav", m_sounds[m_currentSound].m_fileName);
    else
        wsprintfA(fileName, "Resource\\Sounds\\%s%d.wav", m_sounds[m_currentSound].m_fileName, variant);

    HMMIO hmmio = mmioOpenA(fileName, NULL, 0x10000u);
    if (hmmio)
    {
        MMCKINFO riff;
        riff.fccType = mmioFOURCC('W', 'A', 'V', 'E');
        if (mmioDescend(hmmio, &riff, NULL, MMIO_FINDRIFF) == 0)
        {
            MMCKINFO chunk;
            chunk.ckid = mmioFOURCC('f', 'm', 't', ' ');
            if (mmioDescend(hmmio, &chunk, &riff, MMIO_FINDCHUNK) == 0)
            {
                if (mmioRead(hmmio, (HPSTR)&m_waveFormat, 18) != -1)
                {
                    if (mmioAscend(hmmio, &chunk, 0) == 0)
                    {
                        chunk.ckid = mmioFOURCC('d', 'a', 't', 'a');
                        if (mmioDescend(hmmio, &chunk, &riff, MMIO_FINDCHUNK) == 0)
                        {
                            m_sounds[m_currentSound].m_dataSize = chunk.cksize;
                            m_sounds[m_currentSound].m_flags = 1;
                            memset(&m_bufferDesc, 0, sizeof(m_bufferDesc));
                            m_bufferDesc.dwSize = sizeof(DSBUFFERDESC);
                            m_bufferDesc.dwFlags = DSBCAPS_GETCURRENTPOSITION2 | DSBCAPS_CTRLPOSITIONNOTIFY
                                                   | DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLPAN | DSBCAPS_CTRLFREQUENCY;
                            m_bufferDesc.dwBufferBytes = chunk.cksize;
                            m_bufferDesc.lpwfxFormat = &m_waveFormat;
                            if (m_dsound->CreateSoundBuffer(&m_bufferDesc, &m_sounds[m_currentSound].m_buffers[0], NULL)
                                == DS_OK)
                            {
                                void *audio1;
                                DWORD bytes1;
                                void *audio2;
                                DWORD bytes2;
                                if (m_sounds[m_currentSound].m_buffers[0]->Lock(0, chunk.cksize, &audio1, &bytes1,
                                                                                &audio2, &bytes2, 0)
                                    == DS_OK)
                                {
                                    if (mmioRead(hmmio, (HPSTR)audio1, chunk.cksize) != -1)
                                    {
                                        m_sounds[m_currentSound].m_buffers[0]->Unlock(audio1, bytes1, audio2, bytes2);
                                        mmioClose(hmmio, 0);
                                        return 1;
                                    }
                                }
                            }
                            mmioClose(hmmio, 0);
                        }
                    }
                }
            }
        }
    }
    return 0;
}

unsigned int CSOUND::PlaySoundByName(const char *name, int position, int flags)
{
    if (flags < 0)
    {
        int id = -flags;
        unsigned int soundIdx = (unsigned short)id;
        int sub = id >> 16;
        m_sounds[soundIdx].m_buffers[sub]->Play(0, 0, (m_sounds[soundIdx].m_flags >> 1) & 1);
        return -1;
    }

    int volume = m_defaultSub.m_volume;
    if (!m_dsound || m_soundDisabled)
        return 0;

    m_currentSub = -1;
    m_currentSound = -1;
    int soundIndex = 0;
    int variant = flags;

    while (soundIndex < m_soundCount)
    {
        if (_strcmpi(m_sounds[soundIndex].m_name, name) == 0)
        {
            if (m_currentSound < 0)
            {
                if (m_sounds[soundIndex].m_variantCount > 1)
                    variant = rand() % m_sounds[soundIndex].m_variantCount;
                else
                    variant = -1;
            }
            m_currentSound = soundIndex;
            if (variant < 0 || m_sounds[soundIndex].m_variantIndex == variant)
            {
                if (!(m_sounds[soundIndex].m_flags & 1))
                {
                    if (!LoadSound(variant))
                        return (unsigned int)-100;
                    m_currentSub = 0;
                }
                else
                {
                    if (!AllocateStreamBuffer())
                        return (unsigned int)-100;
                    for (int sub = 0; sub < (int)(sizeof(m_sounds[0].m_buffers) / sizeof(m_sounds[0].m_buffers[0]));
                         ++sub)
                    {
                        IDirectSoundBuffer *soundBuffer = m_sounds[m_currentSound].m_buffers[sub];
                        if (soundBuffer)
                        {
                            DWORD status;
                            soundBuffer->GetStatus(&status);
                            if (status & DSBSTATUS_PLAYING)
                            {
                                volume -= 200;
                                break;
                            }
                        }
                    }
                }
                break;
            }
        }
        else
        {
            if (m_sounds[soundIndex].m_variantCount > 1)
                soundIndex = soundIndex + m_sounds[soundIndex].m_variantCount - 1;
        }
        ++soundIndex;
    }

    if (m_currentSound < 0 || m_currentSub < 0
        || m_currentSub >= (int)(sizeof(m_sounds[0].m_buffers) / sizeof(m_sounds[0].m_buffers[0])))
        return (unsigned int)-100;

    int id = m_currentSound + (m_currentSub << 16);
    m_sounds[m_currentSound].m_subs[m_currentSub] = m_defaultSub;
    m_sounds[m_currentSound].m_subs[m_currentSub].m_volume = volume;
    SetSoundParam((unsigned int)id, 2, volume);
    SetSoundParam((unsigned int)id, 1, m_defaultSub.m_pan);
    SetSoundParam((unsigned int)id, 0, position);

    long currentVolume;
    m_sounds[m_currentSound].m_buffers[m_currentSub]->GetVolume(&currentVolume);
    if (currentVolume <= -10000 && ((flags == 0) & 1))
        return (unsigned int)-1000;
    m_sounds[m_currentSound].m_buffers[m_currentSub]->SetCurrentPosition(0);
    if (flags & 2)
    {
        m_sounds[m_currentSound].m_flags |= 2 * flags;
    }
    else
    {
        m_sounds[m_currentSound].m_buffers[m_currentSub]->Play(0, 0, flags & 1);
    }
    return (unsigned int)id;
}

int CSOUND::AllocateStreamBuffer()
{
    int bufferIndex = 0;
    for (; bufferIndex < (int)(sizeof(m_sounds[0].m_buffers) / sizeof(m_sounds[0].m_buffers[0])); ++bufferIndex)
    {
        IDirectSoundBuffer *soundBuffer = m_sounds[m_currentSound].m_buffers[bufferIndex];
        if (!soundBuffer)
        {
            if (bufferIndex == 0)
                return 0;
            if (m_dsound->DuplicateSoundBuffer(m_sounds[m_currentSound].m_buffers[0],
                                               &m_sounds[m_currentSound].m_buffers[bufferIndex])
                != DS_OK)
                return 0;
            m_sounds[m_currentSound].m_buffers[0]->AddRef();
            break;
        }
        DWORD status;
        soundBuffer->GetStatus(&status);
        if (!(status & DSBSTATUS_PLAYING))
            break;
    }
    m_currentSub = bufferIndex;
    return 1;
}

char CSOUND::ControlSound(unsigned int id, char start)
{
    if (m_dsound && !m_soundDisabled)
    {
        int soundIdx = id & 0xFFFF;
        int sub = (int)id >> 16;
        if (soundIdx >= 0 && soundIdx < (int)(sizeof(m_sounds) / sizeof(m_sounds[0])) && sub >= 0
            && sub < (int)(sizeof(m_sounds[0].m_buffers) / sizeof(m_sounds[0].m_buffers[0])))
        {
            if (start && m_sounds[soundIdx].m_buffers[sub])
                return (char)m_sounds[soundIdx].m_buffers[sub]->Play(0, 0, 0);
            if (m_sounds[soundIdx].m_buffers[sub])
                return (char)m_sounds[soundIdx].m_buffers[sub]->Stop();
        }
        else if (id == SOUND_ID_ALL)
        {
            for (int i = 0; i < (int)(sizeof(m_sounds) / sizeof(m_sounds[0])); ++i)
            {
                for (int subIdx = 0; subIdx < (int)(sizeof(m_sounds[0].m_buffers) / sizeof(m_sounds[0].m_buffers[0]));
                     ++subIdx)
                {
                    IDirectSoundBuffer *soundBuffer = m_sounds[i].m_buffers[subIdx];
                    if (soundBuffer)
                        soundBuffer->Stop();
                }
            }
        }
    }
}

void CSOUND::ReleaseSound(unsigned int id)
{
    if (!m_dsound)
        return;

    int soundIdx = id & 0xFFFF;
    int sub = (int)id >> 16;
    if (soundIdx >= 0 && soundIdx < (int)(sizeof(m_sounds) / sizeof(m_sounds[0])) && sub >= 0
        && sub < (int)(sizeof(m_sounds[0].m_buffers) / sizeof(m_sounds[0].m_buffers[0])))
    {
        if (m_sounds[soundIdx].m_buffers[sub])
        {
            m_sounds[soundIdx].m_buffers[sub]->Stop();
            do
            {
            } while (m_sounds[soundIdx].m_buffers[sub]->Release() != 0);
            m_sounds[soundIdx].m_buffers[sub] = NULL;
            if (sub == 0)
                m_sounds[soundIdx].m_flags = 0;
        }
    }
    else if (id == SOUND_ID_ALL)
    {
        for (int i = 0; i < (int)(sizeof(m_sounds) / sizeof(m_sounds[0])); ++i)
        {
            for (int subIdx = 0; subIdx < (int)(sizeof(m_sounds[0].m_buffers) / sizeof(m_sounds[0].m_buffers[0]));
                 ++subIdx)
            {
                if (m_sounds[i].m_buffers[subIdx])
                {
                    m_sounds[i].m_buffers[subIdx]->Stop();
                    do
                    {
                    } while (m_sounds[i].m_buffers[subIdx]->Release() != 0);
                    m_sounds[i].m_buffers[subIdx] = NULL;
                    if (subIdx == 0)
                        m_sounds[i].m_flags = 0;
                }
            }
        }
    }
}

dword CSOUND::StopAllVoices()
{
    dword result = (dword)m_dsound;
    if (result != 0)
    {
        SOUND_ENTRY *sound = m_sounds;
        int soundCount = (int)(sizeof(m_sounds) / sizeof(m_sounds[0]));
        do
        {
            IDirectSoundBuffer **buffers = sound->m_buffers;
            int subCount = (int)(sizeof(m_sounds[0].m_buffers) / sizeof(m_sounds[0].m_buffers[0]));
            do
            {
                if (*buffers)
                {
                    (*buffers)->Stop();
                    do
                    {
                    } while ((*buffers)->Release() != 0);
                }
                ++buffers;
            } while (--subCount);
            ++sound;
        } while (--soundCount);

        result = m_dsound->Release();
        m_dsound = NULL;
    }
    return result;
}

int CSOUND::SetSoundParam(unsigned int id, int type, int value)
{
    if (!m_dsound || m_soundDisabled)
        return 0;

    int soundIdx = value;
    int sub;
    if ((int)id >= 0)
    {
        soundIdx = id & 0xFFFF;
        sub = (int)id >> 16;
        if (soundIdx >= (int)(sizeof(m_sounds) / sizeof(m_sounds[0]))
            || sub >= (int)(sizeof(m_sounds[0].m_buffers) / sizeof(m_sounds[0].m_buffers[0]))
            || !m_sounds[soundIdx].m_buffers[sub])
            return 0;
    }
    else
    {
        sub = value;
    }

    switch (type)
    {
        case 3:
            m_defaultSub.m_volume = m_soundVolume;
            m_defaultSub.m_pan = 0;
            m_defaultSub.m_mode = 1;
            return 1;

        case 0:
            if ((int)id >= 0)
            {
                if (value == 0)
                {
                    m_sounds[soundIdx].m_subs[sub].m_mode = 1;
                    m_sounds[soundIdx].m_buffers[sub]->SetPan(m_sounds[soundIdx].m_subs[sub].m_pan);
                    m_sounds[soundIdx].m_buffers[sub]->SetVolume(m_sounds[soundIdx].m_subs[sub].m_volume);
                }
                else
                {
                    const float *pos = (const float *)value;
                    m_sounds[soundIdx].m_subs[sub].m_mode = 0;
                    float pc[3];
                    memcpy(pc, pos, sizeof(pc));
                    for (int i = 0; i < 3; ++i)
                        m_sounds[soundIdx].m_subs[sub].m_pos[i] = pos[i];
                    float dx = pc[0] - m_listenerPos.x;
                    float dy = pc[1] - m_listenerPos.y;
                    float dz = pc[2] - m_listenerPos.z;
                    float dist = sqrt(dz * dz + dy * dy + dx * dx);
                    int vol = m_sounds[soundIdx].m_subs[sub].m_volume;
                    if (dist >= 1.0f)
                        vol = (int)((float)vol - (dist - 1.0f) * 200.0f);
                    if (vol > 0)
                        vol = 0;
                    else if (vol < -10000)
                        vol = -10000;
                    m_sounds[soundIdx].m_buffers[sub]->SetVolume(vol);

                    float axis1Dot = dz * lpContext->m_camMatrix[2] + dy * lpContext->m_camMatrix[1]
                                     + dx * lpContext->m_camMatrix[0];
                    float axis2Dot = dz * lpContext->m_camMatrix[8] + dy * lpContext->m_camMatrix[7]
                                     + dx * lpContext->m_camMatrix[6];
                    int pan = m_sounds[soundIdx].m_subs[sub].m_pan;
                    float posPan = dist * 200.0f;
                    int newPan;
                    if (axis1Dot > g_f_zero)
                        newPan = (int)(cos(atan(axis2Dot / axis1Dot)) * posPan + pan);
                    else
                        newPan = (int)(pan - cos(atan(axis2Dot / axis1Dot)) * posPan);
                    if (newPan > 10000)
                    {
                        newPan = 10000;
                    }
                    else if (newPan < -10000)
                        newPan = -10000;
                    m_sounds[soundIdx].m_buffers[sub]->SetPan(newPan);
                }
            }
            return 1;

        case 1:
        {
            int pan = value;
            if ((int)id < 0)
            {
                m_defaultSub.m_pan = pan;
                return 1;
            }
            if (pan > 10000)
                pan = 10000;
            else if (pan < -10000)
                pan = -10000;
            m_sounds[soundIdx].m_subs[sub].m_pan = pan;
            m_sounds[soundIdx].m_buffers[sub]->SetPan(pan);
            return 1;
        }

        case 2:
        {
            int vol = value;
            if ((int)id < 0)
            {
                m_defaultSub.m_volume = vol;
                return 1;
            }
            if (vol > 0)
                vol = 0;
            else if (vol < -10000)
                vol = -10000;
            m_sounds[soundIdx].m_buffers[sub]->SetVolume(vol);
            m_sounds[soundIdx].m_subs[sub].m_volume = vol;
            return 1;
        }
    }
    return 1;
}

dword CSOUND::Execute(dword deltaTime)
{
    DWORD status;
    __int64 currentPos = 0;
    __int64 stopPos = 0;
    __int64 pos;

    if (!m_dsound)
        return 0;

    m_timeAccum += deltaTime;
    srand(m_timeAccum);
    if ((unsigned int)m_timeAccum > 0x7530u)
    {
        m_activeBuffers = 0;
        m_activePrimary = 0;
        m_timeAccum = 0;
        for (int i = 0; i < (int)(sizeof(m_sounds) / sizeof(m_sounds[0])); ++i)
        {
            for (int sub = (int)(sizeof(m_sounds[0].m_buffers) / sizeof(m_sounds[0].m_buffers[0])) - 1; sub >= 0; --sub)
            {
                if (!m_sounds[i].m_buffers[sub])
                    continue;
                if (sub == 0)
                    ++m_activePrimary;
                ++m_activeBuffers;
                if (m_sounds[i].m_flags & 4)
                    break;
                m_sounds[i].m_buffers[sub]->GetStatus(&status);
                if (status & DSBSTATUS_PLAYING)
                    continue;
                ULONG refs = m_sounds[i].m_buffers[sub]->Release();
                --m_activeBuffers;
                if (refs == 0)
                {
                    m_sounds[i].m_buffers[sub] = NULL;
                    if (sub == 0)
                        --m_activePrimary;
                    m_sounds[i].m_flags = 0;
                }
            }
        }
    }

    if (g_server.m_config.changeFlags & 1)
    {
        int vol = (int)((1.0f - g_server.m_config.soundVolume) * -5000.0f);
        int i;
        if (g_server.m_config.soundOff)
        {
            for (i = 0; i < m_soundCount; ++i)
            {
                for (int sub = 0; sub < (int)(sizeof(m_sounds[0].m_buffers) / sizeof(m_sounds[0].m_buffers[0])); ++sub)
                {
                    if (m_sounds[i].m_buffers[sub])
                        m_sounds[i].m_buffers[sub]->Stop();
                }
            }
            m_soundDisabled = 1;
        }
        else
        {
            m_soundDisabled = 0;
        }
        if (m_soundVolume != vol)
        {
            for (i = 0; i < m_soundCount; ++i)
            {
                for (int sub = 0; sub < (int)(sizeof(m_sounds[0].m_buffers) / sizeof(m_sounds[0].m_buffers[0])); ++sub)
                {
                    if (m_sounds[i].m_buffers[sub])
                    {
                        int id = i + (sub << 16);
                        m_sounds[i].m_subs[sub].m_volume = vol;
                        m_defaultSub.m_volume = vol;
                        if (m_sounds[i].m_subs[sub].m_mode == 1)
                            SetSoundParam((unsigned int)id, 2, m_sounds[i].m_subs[sub].m_volume);
                        else
                            SetSoundParam((unsigned int)id, 0, (int)&m_sounds[i].m_subs[sub].m_x);
                    }
                }
            }
            m_soundVolume = vol;
            m_defaultSub.m_volume = vol;
        }
        g_server.m_config.changeFlags &= ~1;
    }

    if (g_server.m_config.changeFlags & 2)
    {
        int vol = (int)((1.0f - g_server.m_config.musicVolume) * -5000.0f);
        if (g_server.m_config.musicOff)
        {
            ControlMusic(0);
            m_musicDisabled = 1;
        }
        else if (m_musicDisabled)
        {
            m_musicDisabled = 0;
            PlayMusic(m_musicName, 1);
        }
        if (m_musicVolume != vol)
        {
            if (m_basicAudio)
            {
                m_basicAudio->put_Volume(vol);
                m_musicVolume = vol;
            }
        }
        g_server.m_config.changeFlags &= ~2;
    }

    if (m_listenerPos.x != m_prevListenerPos.x || m_listenerPos.y != m_prevListenerPos.y
        || m_listenerPos.z != m_prevListenerPos.z || m_listenerDir.x != m_prevListenerDir.x
        || m_listenerDir.y != m_prevListenerDir.y || m_listenerDir.z != m_prevListenerDir.z)
    {
        m_prevListenerPos.x = m_listenerPos.x;
        m_prevListenerPos.y = m_listenerPos.y;
        m_prevListenerPos.z = m_listenerPos.z;
        memcpy(m_prevListenerDir.v, m_listenerDir.v, sizeof(m_listenerDir.v));
        for (int i = 0; i < m_soundCount; ++i)
        {
            for (int sub = 0; sub < (int)(sizeof(m_sounds[0].m_buffers) / sizeof(m_sounds[0].m_buffers[0])); ++sub)
            {
                if (m_sounds[i].m_buffers[sub] && (m_sounds[i].m_subs[sub].m_mode == 0) & 1)
                {
                    m_sounds[i].m_buffers[sub]->GetStatus(&status);
                    if (status & DSBSTATUS_PLAYING)
                        SetSoundParam((unsigned int)(i + (sub << 16)), 0, (int)&m_sounds[i].m_subs[sub].m_x);
                }
            }
        }
    }

    if (m_musicActive)
    {
        if (m_musicLoop)
        {
            m_mediaSeeking->GetPositions(&pos, NULL);
            if (pos >= m_musicLength)
            {
                m_mediaControl->Stop();
                m_mediaSeeking->SetPositions(&currentPos, 1, &stopPos, 0);
                m_mediaControl->Run();
            }
        }
        if (m_musicFading)
        {
            m_musicFadeRemaining -= deltaTime;
            if (m_musicFadeRemaining <= 0)
                deltaTime = 0;
            ControlMusic(deltaTime);
        }
    }
    return 1;
}

int CSOUND::ReadIniLine(FILE *stream, char *buffer)
{
    for (;;)
    {
        int count = 0;
        int endOfLine = 0;
        char *cursor = buffer;
        while (count < 256)
        {
            if (fread(cursor, 1, 1, stream))
            {
                if (*cursor == ',')
                    *cursor = 0;
                if (*cursor == '\n' && buffer[count - 1] == '\r')
                {
                    endOfLine = 1;
                    break;
                }
            }
            ++count;
            ++cursor;
        }
        if (endOfLine && *buffer != ';' && count >= 6)
        {
            buffer[count - 1] = 0;
            return 1;
        }
        if ((stream->_flag & 0x10) == 0)
            continue;
        return 0;
    }
}

dword CSOUND::LoadConfig()
{
    FILE *stream = fopen("Resource\\Sounds\\msound.ini", "rb");
    if (!stream)
        return 0;

    char buffer[256];
    int i = 0;
    while (i < (int)(sizeof(m_sounds) / sizeof(m_sounds[0])))
    {
        m_sounds[i].m_flags = 0;
        m_sounds[i].m_variantIndex = 0;
        if (ReadIniLine(stream, buffer))
        {
            strcpy(m_sounds[i].m_name, buffer);
            int nameLen = (int)strlen(buffer) + 1;
            strcpy(m_sounds[i].m_fileName, &buffer[nameLen]);
            int fileNameLen = (int)strlen(&buffer[nameLen]) + 1;
            m_sounds[i].m_variantCount = atoi(&buffer[nameLen + fileNameLen]);
            m_soundCount = i + 1;
        }
        for (int j = 0; j < (int)(sizeof(m_sounds[0].m_buffers) / sizeof(m_sounds[0].m_buffers[0])); ++j)
            m_sounds[i].m_buffers[j] = 0;

        int target = 16;
        if (m_sounds[i].m_variantCount > 1)
        {
            for (int variant = 1; variant < m_sounds[i].m_variantCount; ++variant)
            {
                target = i + variant;
                if (target == (int)(sizeof(m_sounds) / sizeof(m_sounds[0])))
                    break;
                strcpy(m_sounds[target].m_name, m_sounds[i].m_name);
                strcpy(m_sounds[target].m_fileName, m_sounds[i].m_fileName);
                m_sounds[target].m_variantIndex = variant;
                for (int j = 0; j < (int)(sizeof(m_sounds[0].m_buffers) / sizeof(m_sounds[0].m_buffers[0])); ++j)
                    m_sounds[variant].m_buffers[j] = 0;
            }
            i = target;
            if (target >= (int)(sizeof(m_sounds) / sizeof(m_sounds[0])))
                break;
            m_soundCount = target + 1;
        }
        ++i;
    }
    fclose(stream);

    stream = fopen("Resource\\Music\\mmusic.ini", "rb");
    if (!stream)
        return 0;

    char multiByte[256];
    for (i = 0; i < (int)(sizeof(m_musicEntries) / sizeof(m_musicEntries[0])); ++i)
    {
        m_musicEntries[i].m_pad[0] = 0;
        if (ReadIniLine(stream, buffer))
        {
            strcpy(m_musicEntries[i].m_name, buffer);
            wsprintfA(multiByte, "Resource\\Music\\%s.mp3", &buffer[strlen(buffer) + 1]);
            MultiByteToWideChar(0, 0, multiByte, -1, m_musicEntries[i].m_wzFileName,
                                sizeof(m_musicEntries[i].m_wzFileName) / sizeof(m_musicEntries[i].m_wzFileName[0]));
            m_musicCount = i + 1;
        }
    }
    fclose(stream);
    return 1;
}

float CSOUND::GetMusicProgress(char *name)
{
    if (name)
        strcpy(name, m_musicName);
    if (!m_musicActive)
        return g_f_negOne;
    __int64 current;
    m_mediaSeeking->GetPositions(&current, NULL);
    __int64 total = m_musicLength;
    if (current >= total)
        return 1.0f;
    return (float)(100 * current / total) * 0.01f;
}

int CSOUND::PlayMusic(const char *name, char loop)
{
    int musicIndex = 0;
    __int64 currentPos = 0;
    __int64 stopPos = 0;
    if (m_musicDisabled)
        return 0;
    m_musicFading = 0;
    for (;;)
    {
        if (musicIndex >= m_musicCount)
            return 1;
        if (_strcmpi(m_musicEntries[musicIndex].m_name, name) == 0)
            break;
        ++musicIndex;
    }
    if (_strcmpi(name, m_musicName) != 0)
    {
        if (!InitMusic())
            return 0;
        if (m_graph->RenderFile(m_musicEntries[musicIndex].m_wzFileName, NULL) < 0)
            return 0;
        m_mediaSeeking->GetDuration(&m_musicLength);
        strcpy(m_musicName, name);
    }
    m_mediaControl->Stop();
    m_mediaSeeking->SetPositions(&currentPos, 1, &stopPos, 0);
    m_basicAudio->put_Volume(m_musicVolume);
    m_mediaControl->Run();
    m_musicActive = 1;
    m_musicLoop = loop;
    return 1;
}

int CSOUND::ControlMusic(int value)
{
    if (m_musicDisabled || !m_basicAudio)
        return 0;
    if (value == -1)
    {
        m_musicLoop = 0;
        return 1;
    }
    if (value == 0)
    {
        m_mediaControl->Stop();
        m_musicFading = 0;
        m_musicActive = 0;
        m_musicLoop = 0;
        return 1;
    }
    if (!m_musicFading)
    {
        m_musicFadeRemaining = value;
        m_musicFading = 1;
        return 1;
    }
    long volume = m_musicFadeRemaining / value;
    float fscaled = (float)volume;
    m_basicAudio->get_Volume(&volume);
    int delta = (int)(-8000.0f / fscaled);
    volume += delta;
    m_basicAudio->put_Volume(volume);
    return 1;
}

int CSOUND::InitMusic()
{
    ReleaseStreams();
    if (CoCreateInstance(g_clsidFilterGraph, NULL, CLSCTX_INPROC_SERVER, g_iidGraphBuilder, (LPVOID *)&m_graph) >= 0)
    {
        if (m_graph->QueryInterface(g_iidMediaControl, (void **)&m_mediaControl) < 0)
        {
            ReleaseStreams();
            return 0;
        }
        if (m_graph->QueryInterface(g_iidMediaSeeking, (void **)&m_mediaSeeking) < 0)
        {
            ReleaseStreams();
            return 0;
        }
        if (m_graph->QueryInterface(g_iidBasicAudio, (void **)&m_basicAudio) < 0)
        {
            ReleaseStreams();
            return 0;
        }
        m_musicDisabled = 0;
        return 1;
    }
    m_graph = NULL;
    return 0;
}

#pragma auto_inline(off)
#pragma warning(push)
#pragma warning(disable : 4716)
dword CSOUND::ReleaseStreams()
{
    if (m_graph)
    {
        m_graph->Release();
        m_graph = NULL;
    }
    if (m_mediaControl)
    {
        m_mediaControl->Release();
        m_mediaControl = NULL;
    }
    if (m_mediaSeeking)
    {
        m_mediaSeeking->Release();
        m_mediaSeeking = NULL;
    }
    if (m_basicAudio)
    {
        m_basicAudio->Release();
        m_basicAudio = NULL;
    }
    m_musicDisabled = 1;
}

#pragma warning(pop)
#pragma auto_inline(on)

void CSOUND::SetMasterVolume(float factor)
{
    if (m_basicAudio)
    {
        float musicRange = (float)(-10000 - m_musicVolume);
        int volume = (int)(musicRange * (1.0f - factor) + (float)m_musicVolume);
        m_basicAudio->put_Volume(volume);
    }
    float soundRange = (float)(-10000 - m_soundVolume);
    int soundVolume = (int)(soundRange * (1.0f - factor) + (float)m_soundVolume);
    for (int i = 0; i < m_soundCount; ++i)
    {
        for (int sub = 0; sub < (int)(sizeof(m_sounds[0].m_buffers) / sizeof(m_sounds[0].m_buffers[0])); ++sub)
        {
            m_sounds[i].m_subs[sub].m_volume = soundVolume;
            m_defaultSub.m_volume = soundVolume;
            int id = i + (sub << 16);
            if (m_sounds[i].m_subs[sub].m_mode == 1)
                SetSoundParam((unsigned int)id, 2, m_sounds[i].m_subs[sub].m_volume);
            else
                SetSoundParam((unsigned int)id, 0, (int)&m_sounds[i].m_subs[sub].m_x);
        }
    }
}

int CSOUND::IsSoundPlaying(const char *name)
{
    int soundIndex = 0;
    if (m_soundCount <= 0)
        return 0;
    while (soundIndex < m_soundCount)
    {
        if (_strcmpi(m_sounds[soundIndex].m_name, name) == 0)
        {
            for (int sub = 0; sub < (int)(sizeof(m_sounds[0].m_buffers) / sizeof(m_sounds[0].m_buffers[0])); ++sub)
            {
                IDirectSoundBuffer *soundBuffer = m_sounds[soundIndex].m_buffers[sub];
                if (soundBuffer)
                {
                    DWORD status;
                    soundBuffer->GetStatus(&status);
                    if (status & DSBSTATUS_PLAYING)
                        return 1;
                }
            }
        }
        else
        {
            if (m_sounds[soundIndex].m_variantCount > 1)
                soundIndex += m_sounds[soundIndex].m_variantCount - 1;
        }
        ++soundIndex;
    }
    return 0;
}

int CSOUND::IsSoundPlayingId(unsigned int id)
{
    int soundIdx = id & 0xFFFF;
    int sub = id >> 16;
    if (soundIdx < 0 || soundIdx >= m_soundCount)
        return 0;
    if (sub < 0 || sub >= (int)(sizeof(m_sounds[0].m_buffers) / sizeof(m_sounds[0].m_buffers[0])))
        return 0;
    IDirectSoundBuffer *soundBuffer = m_sounds[soundIdx].m_buffers[sub];
    if (!soundBuffer)
        return 0;
    DWORD status;
    soundBuffer->GetStatus(&status);
    int playing = 1;
    if (!(status & DSBSTATUS_PLAYING))
        playing = 0;
    return playing;
}
