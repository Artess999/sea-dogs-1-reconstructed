#include "g03_texture.h"
#include "g12_math.h"

// ---------------------------------------------------------------------------
// Globals owned by the sound translation unit.
// ---------------------------------------------------------------------------
// DirectShow CLSIDs/IIDs used for the music player (reference .rdata 0x431db0).
static const GUID g03_clsidFilterGraph = {0xe436ebb3, 0x524f, 0x11ce, {0x9f, 0x53, 0x00, 0x20, 0xaf, 0x0b, 0xa7, 0x70}};
static const GUID g03_iidGraphBuilder = {0x56a868a9, 0x0ad4, 0x11ce, {0xb0, 0x3a, 0x00, 0x20, 0xaf, 0x0b, 0xa7, 0x70}};
static const GUID g03_iidMediaControl = {0x56a868b1, 0x0ad4, 0x11ce, {0xb0, 0x3a, 0x00, 0x20, 0xaf, 0x0b, 0xa7, 0x70}};
static const GUID g03_iidMediaSeeking = {0x36b73880, 0xc2c8, 0x11cf, {0x8b, 0x46, 0x00, 0x80, 0x5f, 0x6c, 0xef, 0x60}};
static const GUID g03_iidBasicAudio = {0x56a868b3, 0x0ad4, 0x11ce, {0xb0, 0x3a, 0x00, 0x20, 0xaf, 0x0b, 0xa7, 0x70}};

// 0x422CA0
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
    m_musicVolume = (int)((g_f_one_1 - g_server.m_config.musicVolume) * -5000.0f);
    m_soundVolume = (int)((g_f_one_1 - g_server.m_config.soundVolume) * -5000.0f);
    m_defaultSub.m_pan = 0;
    m_defaultSub.m_volume = m_soundVolume;
    m_defaultSub.m_mode = 1;
    return 1;
}

// 0x422E80
int CSOUND::LoadSound(int variant)
{
    g_server.NotifyExclusiveLayer();
    if (g_server.m_logLoading)
    {
        const char *name = m_sounds[m_currentSound].m_fileName;
        if (name)
            G03_LogNoop(&g_server, g_strLoadingSound, name);
        else
            G03_LogNoop(&g_server, g_strLoadingSoundNullName);
    }

    char fileName[256];
    if (variant < 0)
        wsprintfA(fileName, g_strResourceSoundsWavFormat, m_sounds[m_currentSound].m_fileName);
    else
        wsprintfA(fileName, g_strResourceSoundsNumberedWavFormat, m_sounds[m_currentSound].m_fileName, variant);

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

// 0x423140
unsigned int CSOUND::PlaySoundByName(const char *name, int position, int flags)
{
    if (flags < 0)
    {
        int id = -flags;
        unsigned int soundIdx = (unsigned short)id;
        int sub = id >> 16;
        m_sounds[soundIdx].m_buffers[sub]->Play(0, 0, (m_sounds[soundIdx].m_flags >> 1) & 1);
        return (unsigned int)-1;
    }

    int volume = m_defaultSub.m_volume;
    if (!m_dsound || m_soundDisabled)
        return 0;

    m_currentSub = -1;
    m_currentSound = -1;
    int idx = 0;
    int variant = flags;

    while (idx < m_soundCount)
    {
        if (_strcmpi(m_sounds[idx].m_name, name) == 0)
        {
            if (m_currentSound < 0)
            {
                if (m_sounds[idx].m_variantCount > 1)
                    variant = rand() % m_sounds[idx].m_variantCount;
                else
                    variant = -1;
            }
            m_currentSound = idx;
            if (variant < 0 || m_sounds[idx].m_variantIndex == variant)
            {
                if (!(m_sounds[idx].m_flags & 1))
                {
                    if (!LoadSound(variant))
                        return (unsigned int)-100;
                    m_currentSub = 0;
                }
                else
                {
                    if (!AllocateStreamBuffer())
                        return (unsigned int)-100;
                    for (int sub = 0; sub < 16; ++sub)
                    {
                        IDirectSoundBuffer *buf = m_sounds[m_currentSound].m_buffers[sub];
                        if (buf)
                        {
                            DWORD status;
                            buf->GetStatus(&status);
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
            if (m_sounds[idx].m_variantCount > 1)
                idx = idx + m_sounds[idx].m_variantCount - 1;
        }
        ++idx;
    }

    if (m_currentSound < 0 || m_currentSub < 0 || m_currentSub >= 16)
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

// 0x4232C0-ish helper: 0x4234C0
int CSOUND::AllocateStreamBuffer()
{
    int idx = 0;
    for (; idx < 16; ++idx)
    {
        IDirectSoundBuffer *buf = m_sounds[m_currentSound].m_buffers[idx];
        if (!buf)
        {
            if (idx == 0)
                return 0;
            if (m_dsound->DuplicateSoundBuffer(m_sounds[m_currentSound].m_buffers[0],
                                               &m_sounds[m_currentSound].m_buffers[idx])
                != DS_OK)
                return 0;
            m_sounds[m_currentSound].m_buffers[0]->AddRef();
            break;
        }
        DWORD status;
        buf->GetStatus(&status);
        if (!(status & DSBSTATUS_PLAYING))
            break;
    }
    m_currentSub = idx;
    return 1;
}

// 0x423590
char CSOUND::ControlSound(unsigned int id, char start)
{
    if (m_dsound && !m_soundDisabled)
    {
        int soundIdx = id & 0xFFFF;
        int sub = (int)id >> 16;
        if (soundIdx >= 0 && soundIdx < 0x300 && sub >= 0 && sub < 16)
        {
            if (start && m_sounds[soundIdx].m_buffers[sub])
                return (char)m_sounds[soundIdx].m_buffers[sub]->Play(0, 0, 0);
            if (m_sounds[soundIdx].m_buffers[sub])
                return (char)m_sounds[soundIdx].m_buffers[sub]->Stop();
        }
        else if (id == (unsigned int)-1)
        {
            for (int i = 0; i < 768; ++i)
            {
                for (int subIdx = 0; subIdx < 16; ++subIdx)
                {
                    IDirectSoundBuffer *buf = m_sounds[i].m_buffers[subIdx];
                    if (buf)
                        buf->Stop();
                }
            }
        }
    }
}

// 0x423660
void CSOUND::ReleaseSound(unsigned int id)
{
    if (!m_dsound)
        return;

    int soundIdx = id & 0xFFFF;
    int sub = (int)id >> 16;
    if (soundIdx >= 0 && soundIdx < 0x300 && sub >= 0 && sub < 16)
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
    else if (id == (unsigned int)-1)
    {
        for (int i = 0; i < 768; ++i)
        {
            for (int subIdx = 0; subIdx < 16; ++subIdx)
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

// 0x423770
dword CSOUND::StopAllVoices()
{
    dword result = (dword)m_dsound;
    if (result != 0)
    {
        G03_SOUND_ENTRY *sound = m_sounds;
        int soundCount = 768;
        do
        {
            IDirectSoundBuffer **buffers = sound->m_buffers;
            int subCount = 16;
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

// 0x4237F0
int CSOUND::SetSoundParam(unsigned int id, int type, int value)
{
    if (!m_dsound || m_soundDisabled)
        return 0;

    int soundIdx;
    int sub;
    if ((int)id >= 0)
    {
        soundIdx = id & 0xFFFF;
        sub = (int)id >> 16;
        if (soundIdx >= 0x300 || sub >= 16 || !m_sounds[soundIdx].m_buffers[sub])
            return 0;
    }
    else
    {
        soundIdx = value;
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
                    return 1;
                }
                else
                {
                    const float *pos = (const float *)value;
                    m_sounds[soundIdx].m_subs[sub].m_mode = 0;
                    float pc[3];
                    memcpy(pc, pos, sizeof(pc));
                    for (int i = 0; i < 3; ++i)
                        m_sounds[soundIdx].m_subs[sub].m_pos[i] = pos[i];
                    int vol = m_sounds[soundIdx].m_subs[sub].m_volume;
                    float dx = pc[0] - m_listenerPos[0];
                    float dy = pc[1] - m_listenerPos[1];
                    float dz = pc[2] - m_listenerPos[2];
                    float dist = sqrt(dz * dz + dy * dy + dx * dx);
                    if (dist >= g_f_one_1)
                        vol = (int)((float)vol - (dist - g_f_one_1) * 200.0f);
                    if (vol > 0)
                        vol = 0;
                    else if (vol < -10000)
                        vol = -10000;
                    m_sounds[soundIdx].m_buffers[sub]->SetVolume(vol);

                    float axis1Dot =
                        dz * lpContext->m_dotAxis1[2] + dy * lpContext->m_dotAxis1[1] + dx * lpContext->m_dotAxis1[0];
                    float axis2Dot =
                        dz * lpContext->m_dotAxis2[2] + dy * lpContext->m_dotAxis2[1] + dx * lpContext->m_dotAxis2[0];
                    int pan = m_sounds[soundIdx].m_subs[sub].m_pan;
                    float posPan = dist * 200.0f;
                    int newPan;
                    if (axis1Dot > g_f_zero)
                        newPan = (int)(cos(atan(axis2Dot / axis1Dot)) * posPan + pan);
                    else
                        newPan = (int)(pan - cos(atan(axis2Dot / axis1Dot)) * posPan);
                    if (newPan > 10000)
                    {
                        m_sounds[soundIdx].m_buffers[sub]->SetPan(10000);
                        return 1;
                    }
                    if (newPan < -10000)
                        newPan = -10000;
                    m_sounds[soundIdx].m_buffers[sub]->SetPan(newPan);
                    return 1;
                }
            }
            return 1;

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

        default:
            return 1;
    }
}

// 0x423BF0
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
        for (int i = 0; i < 768; ++i)
        {
            for (int sub = 15; sub >= 0; --sub)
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
        int vol = (int)((g_f_one_1 - g_server.m_config.soundVolume) * -5000.0f);
        int i;
        if (g_server.m_config.soundOff)
        {
            for (i = 0; i < m_soundCount; ++i)
            {
                for (int sub = 0; sub < 16; ++sub)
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
                for (int sub = 0; sub < 16; ++sub)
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
        int vol = (int)((g_f_one_1 - g_server.m_config.musicVolume) * -5000.0f);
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

    if (m_listenerPos[0] != m_prevListenerPos[0] || m_listenerPos[1] != m_prevListenerPos[1]
        || m_listenerPos[2] != m_prevListenerPos[2] || m_listenerDir[0] != m_prevListenerDir[0]
        || m_listenerDir[1] != m_prevListenerDir[1] || m_listenerDir[2] != m_prevListenerDir[2])
    {
        m_prevListenerPos[0] = m_listenerPos[0];
        m_prevListenerPos[1] = m_listenerPos[1];
        m_prevListenerPos[2] = m_listenerPos[2];
        memcpy(m_prevListenerDir, m_listenerDir, sizeof(m_listenerDir));
        for (int i = 0; i < m_soundCount; ++i)
        {
            for (int sub = 0; sub < 16; ++sub)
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

// 0x424430
int CSOUND::ReadIniLine(FILE *stream, char *buffer)
{
    for (;;)
    {
        int count = 0;
        int endOfLine = 0;
        char *p = buffer;
        while (count < 256)
        {
            if (fread(p, 1, 1, stream))
            {
                if (*p == ',')
                    *p = 0;
                if (*p == '\n' && buffer[count - 1] == '\r')
                {
                    endOfLine = 1;
                    break;
                }
            }
            ++count;
            ++p;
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

// 0x424110
dword CSOUND::LoadConfig()
{
    FILE *stream = fopen(g_strResourceSoundsIni, g_strFileModeReadBinary);
    if (!stream)
        return 0;

    char buffer[256];
    int i = 0;
    while (i < 768)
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
        for (int j = 0; j < 16; ++j)
            m_sounds[i].m_buffers[j] = 0;

        int target = 16;
        if (m_sounds[i].m_variantCount > 1)
        {
            for (int variant = 1; variant < m_sounds[i].m_variantCount; ++variant)
            {
                target = i + variant;
                if (target == 768)
                    break;
                strcpy(m_sounds[target].m_name, m_sounds[i].m_name);
                strcpy(m_sounds[target].m_fileName, m_sounds[i].m_fileName);
                m_sounds[target].m_variantIndex = variant;
                for (int j = 0; j < 16; ++j)
                    m_sounds[variant].m_buffers[j] = 0;
            }
            i = target;
            if (target >= 768)
                break;
            m_soundCount = target + 1;
        }
        ++i;
    }
    fclose(stream);

    stream = fopen(g_strResourceMusicIni, g_strFileModeReadBinaryAlt);
    if (!stream)
        return 0;

    char multiByte[256];
    for (i = 0; i < 32; ++i)
    {
        m_musicEntries[i].m_pad[0] = 0;
        if (ReadIniLine(stream, buffer))
        {
            strcpy(m_musicEntries[i].m_name, buffer);
            wsprintfA(multiByte, g_strResourceMusicMp3Format, &buffer[strlen(buffer) + 1]);
            MultiByteToWideChar(0, 0, multiByte, -1, m_musicEntries[i].m_wzFileName, 260);
            m_musicCount = i + 1;
        }
    }
    fclose(stream);
    return 1;
}

// 0x4244A0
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
        return g_f_one_1;
    return (float)(100 * current / total) * 0.01f;
}

// 0x424550
int CSOUND::PlayMusic(const char *name, char loop)
{
    int idx = 0;
    __int64 currentPos = 0;
    __int64 stopPos = 0;
    if (m_musicDisabled)
        return 0;
    m_musicFading = 0;
    for (;;)
    {
        if (idx >= m_musicCount)
            return 1;
        if (_strcmpi(m_musicEntries[idx].m_name, name) == 0)
            break;
        ++idx;
    }
    if (_strcmpi(name, m_musicName) != 0)
    {
        if (!InitMusic())
            return 0;
        if (m_graph->RenderFile(m_musicEntries[idx].m_wzFileName, NULL) < 0)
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

// 0x4246B0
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

// 0x424790
int CSOUND::InitMusic()
{
    ReleaseStreams();
    if (CoCreateInstance(g03_clsidFilterGraph, NULL, CLSCTX_INPROC_SERVER, g03_iidGraphBuilder, (LPVOID *)&m_graph)
        >= 0)
    {
        if (m_graph->QueryInterface(g03_iidMediaControl, (void **)&m_mediaControl) < 0)
        {
            ReleaseStreams();
            return 0;
        }
        if (m_graph->QueryInterface(g03_iidMediaSeeking, (void **)&m_mediaSeeking) < 0)
        {
            ReleaseStreams();
            return 0;
        }
        if (m_graph->QueryInterface(g03_iidBasicAudio, (void **)&m_basicAudio) < 0)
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

// 0x424830
// Keep the reference call boundary: the original rebuild calls ReleaseStreams
// from InitMusic instead of expanding it at the four call sites.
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

// 0x424890
void CSOUND::SetMasterVolume(float factor)
{
    if (m_basicAudio)
    {
        float musicRange = (float)(-10000 - m_musicVolume);
        int volume = (int)(musicRange * (g_f_one_1 - factor) + (float)m_musicVolume);
        m_basicAudio->put_Volume(volume);
    }
    float soundRange = (float)(-10000 - m_soundVolume);
    int soundVolume = (int)(soundRange * (g_f_one_1 - factor) + (float)m_soundVolume);
    for (int i = 0; i < m_soundCount; ++i)
    {
        for (int sub = 0; sub < 16; ++sub)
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

// 0x4249B0
int CSOUND::IsSoundPlaying(const char *name)
{
    int idx = 0;
    if (m_soundCount <= 0)
        return 0;
    while (idx < m_soundCount)
    {
        if (_strcmpi(m_sounds[idx].m_name, name) == 0)
        {
            for (int sub = 0; sub < 16; ++sub)
            {
                IDirectSoundBuffer *buf = m_sounds[idx].m_buffers[sub];
                if (buf)
                {
                    DWORD status;
                    buf->GetStatus(&status);
                    if (status & DSBSTATUS_PLAYING)
                        return 1;
                }
            }
        }
        else
        {
            if (m_sounds[idx].m_variantCount > 1)
                idx += m_sounds[idx].m_variantCount - 1;
        }
        ++idx;
    }
    return 0;
}

// 0x424A50
int CSOUND::IsSoundPlayingId(unsigned int id)
{
    int soundIdx = id & 0xFFFF;
    int sub = id >> 16;
    if (soundIdx < 0 || soundIdx >= m_soundCount)
        return 0;
    if (sub < 0 || sub >= 16)
        return 0;
    IDirectSoundBuffer *buf = m_sounds[soundIdx].m_buffers[sub];
    if (!buf)
        return 0;
    DWORD status;
    buf->GetStatus(&status);
    int playing = 1;
    if (!(status & DSBSTATUS_PLAYING))
        playing = 0;
    return playing;
}
