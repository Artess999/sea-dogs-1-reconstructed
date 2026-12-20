#include "g03_texture.h"

// ---------------------------------------------------------------------------
// Globals owned by the sound translation unit.
// ---------------------------------------------------------------------------
float g_soundVolume;  // sound volume, 0..1
float g_musicVolume;  // music volume, 0..1
dword g_soundLockA;  // 0x7C5514: sound disabled flag
dword g_soundLockB;  // 0x7C5518: music disabled flag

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
    memset(&caps, 0, sizeof(caps));
    caps.dwSize = sizeof(DSCAPS);
    if (m_dsound->GetCaps(&caps) < 0)
        return 0;

    WAVEFORMATEX format;
    memset(&format, 0, sizeof(format));
    format.wFormatTag = WAVE_FORMAT_PCM;
    format.nChannels = 2;
    format.nSamplesPerSec = 44100;
    format.nAvgBytesPerSec = 176400;
    format.nBlockAlign = 4;
    format.wBitsPerSample = 16;
    format.cbSize = sizeof(WAVEFORMATEX);

    DSBUFFERDESC desc;
    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(DSBUFFERDESC);
    desc.dwFlags = DSBCAPS_PRIMARYBUFFER;

    IDirectSoundBuffer *primary = NULL;
    if (m_dsound->CreateSoundBuffer(&desc, &primary, NULL) != DS_OK)
        return 0;
    if (primary->SetFormat(&format) != DS_OK)
        return 0;
    if (m_dsound->SetCooperativeLevel(hwnd, DSSCL_NORMAL) < 0)
        return 0;

    m_musicDisabled = (g_soundLockB != 0);
    m_soundDisabled = (g_soundLockA != 0);
    m_musicVolume = (int)((1.0f - g_musicVolume) * -5000.0f);
    m_soundVolume = (int)((1.0f - g_soundVolume) * -5000.0f);
    m_defaultSub.m_pan = 0;
    m_defaultSub.m_volume = m_soundVolume;
    m_defaultSub.m_mode = 1;
    return 1;
}

// 0x422E80
int CSOUND::LoadSound(int variant)
{
    g_server.NotifyExclusiveLayer();
    if (g_traceEnabled)
    {
        const char *name = m_sounds[m_currentSound].m_fileName;
        if (name)
            G03_LogNoop(&g_server, g_strLoadingSound, name);
        else
            G03_LogNoop(&g_server, g_strLoadingSoundNullName);
    }

    char fileName[256];
    const char *soundName = m_sounds[m_currentSound].m_fileName;
    if (variant >= 0)
        wsprintfA(fileName, g_strResourceSoundsNumberedWavFormat, soundName, variant);
    else
        wsprintfA(fileName, g_strResourceSoundsWavFormat, soundName);

    HMMIO hmmio = mmioOpenA(fileName, NULL, 0x10000u);
    if (!hmmio)
        return 0;

    MMCKINFO riff;
    memset(&riff, 0, sizeof(riff));
    riff.fccType = mmioFOURCC('W', 'A', 'V', 'E');
    if (mmioDescend(hmmio, &riff, NULL, MMIO_FINDRIFF) != 0)
        return 0;

    MMCKINFO fmtChunk;
    memset(&fmtChunk, 0, sizeof(fmtChunk));
    fmtChunk.ckid = mmioFOURCC('f', 'm', 't', ' ');
    if (mmioDescend(hmmio, &fmtChunk, &riff, MMIO_FINDCHUNK) != 0)
        return 0;
    if (mmioRead(hmmio, (HPSTR)&m_waveFormat, 18) == -1)
        return 0;
    if (mmioAscend(hmmio, &fmtChunk, 0) != 0)
        return 0;

    MMCKINFO dataChunk;
    memset(&dataChunk, 0, sizeof(dataChunk));
    dataChunk.ckid = mmioFOURCC('d', 'a', 't', 'a');
    if (mmioDescend(hmmio, &dataChunk, &riff, MMIO_FINDCHUNK) != 0)
        return 0;

    DWORD ckSize = dataChunk.cksize;
    G03_SOUND_ENTRY *entry = &m_sounds[m_currentSound];
    entry->m_dataSize = ckSize;
    entry->m_flags = 1;
    memset(&m_bufferDesc, 0, sizeof(m_bufferDesc));
    m_bufferDesc.dwSize = sizeof(DSBUFFERDESC);
    m_bufferDesc.dwFlags = DSBCAPS_GETCURRENTPOSITION2 | DSBCAPS_CTRLPOSITIONNOTIFY | DSBCAPS_CTRLVOLUME
                           | DSBCAPS_CTRLPAN | DSBCAPS_CTRLFREQUENCY;
    m_bufferDesc.dwBufferBytes = ckSize;
    m_bufferDesc.lpwfxFormat = &m_waveFormat;
    if (m_dsound->CreateSoundBuffer(&m_bufferDesc, &entry->m_buffers[0], NULL) != DS_OK)
    {
        mmioClose(hmmio, 0);
        return 0;
    }

    void *audio1 = NULL;
    DWORD bytes1 = 0;
    void *audio2 = NULL;
    DWORD bytes2 = 0;
    if (entry->m_buffers[0]->Lock(0, ckSize, &audio1, &bytes1, &audio2, &bytes2, 0) != DS_OK)
    {
        mmioClose(hmmio, 0);
        return 0;
    }
    if (mmioRead(hmmio, (HPSTR)audio1, ckSize) == -1)
    {
        mmioClose(hmmio, 0);
        return 0;
    }
    entry->m_buffers[0]->Unlock(audio1, bytes1, audio2, bytes2);
    mmioClose(hmmio, 0);
    return 1;
}

// 0x423140
unsigned int CSOUND::PlaySoundByName(const char *name, int position, int flags)
{
    if (flags < 0)
    {
        int id = -flags;
        unsigned int soundIdx = (unsigned short)id;
        int sub = (short)(id >> 16);
        G03_SOUND_ENTRY *entry = &m_sounds[soundIdx];
        IDirectSoundBuffer *buf = entry->m_buffers[sub];
        buf->Play(0, 0, (entry->m_flags >> 1) & 1);
        return (unsigned int)-1;
    }

    int volume = m_defaultSub.m_volume;
    if (!m_dsound || m_soundDisabled)
        return 0;

    int count = m_soundCount;
    m_currentSub = -1;
    m_currentSound = -1;
    int idx = 0;
    int variant = flags;
    int chosen = -1;

    for (;;)
    {
        if (idx >= count)
            break;
        G03_SOUND_ENTRY *entry = &m_sounds[idx];
        if (_strcmpi(entry->m_name, name) != 0)
        {
            if (entry->m_variantCount > 1)
                idx = idx + entry->m_variantCount - 1;
            ++idx;
            continue;
        }
        int match = idx;
        if (m_currentSound < 0)
        {
            if (entry->m_variantCount <= 1)
                variant = -1;
            else
                variant = rand() % entry->m_variantCount;
            match = idx;
        }
        m_currentSound = match;
        if (variant < 0 || m_sounds[match].m_variantIndex == variant)
        {
            chosen = match;
            break;
        }
        idx = match + 1;
    }

    if (chosen >= 0)
    {
        if (m_sounds[chosen].m_flags & 1)
        {
            if (!AllocateStreamBuffer())
                return (unsigned int)-100;
            for (int sub = 0; sub < 16; ++sub)
            {
                IDirectSoundBuffer *buf = m_sounds[chosen].m_buffers[sub];
                if (buf)
                {
                    DWORD status = 0;
                    buf->GetStatus(&status);
                    if (status & DSBSTATUS_PLAYING)
                    {
                        volume -= 200;
                        break;
                    }
                }
            }
        }
        else
        {
            if (!LoadSound(variant))
                return (unsigned int)-100;
            m_currentSub = 0;
        }
    }

    int soundIdx = m_currentSound;
    if (soundIdx < 0)
        return (unsigned int)-100;
    unsigned int sub = (unsigned int)m_currentSub;
    if (sub >= 16)
        return (unsigned int)-100;

    unsigned int id = (unsigned int)soundIdx | (sub << 16);
    m_sounds[soundIdx].m_subs[sub] = m_defaultSub;
    m_sounds[soundIdx].m_subs[sub].m_volume = volume;
    SetSoundParam(id, 2, volume);
    SetSoundParam(id, 1, m_defaultSub.m_pan);
    SetSoundParam(id, 0, position);

    IDirectSoundBuffer *buf = m_sounds[soundIdx].m_buffers[sub];
    int currentVolume = 0;
    buf->GetVolume((LPLONG)&currentVolume);
    if (currentVolume <= -10000 && flags == 0)
        return (unsigned int)-1000;
    buf->SetCurrentPosition(0);
    if (flags & 2)
    {
        m_sounds[m_currentSound].m_flags |= 2 * flags;
    }
    else
    {
        m_sounds[m_currentSound].m_buffers[m_currentSub]->Play(0, 0, flags & 1);
    }
    return id;
}

// 0x4232C0-ish helper: 0x4234C0
int CSOUND::AllocateStreamBuffer()
{
    int idx = 0;
    for (;;)
    {
        IDirectSoundBuffer *buf = m_sounds[m_currentSound].m_buffers[idx];
        if (!buf)
            break;
        DWORD status = 0;
        buf->GetStatus(&status);
        if (!(status & DSBSTATUS_PLAYING))
        {
            m_currentSub = idx;
            return 1;
        }
        ++idx;
        if (idx >= 16)
        {
            m_currentSub = idx;
            return 1;
        }
    }
    if (idx == 0)
        return 0;
    if (m_dsound->DuplicateSoundBuffer(m_sounds[m_currentSound].m_buffers[0], &m_sounds[m_currentSound].m_buffers[idx])
        != DS_OK)
        return 0;
    m_sounds[m_currentSound].m_buffers[0]->AddRef();
    m_currentSub = idx;
    return 1;
}

// 0x423590
char CSOUND::ControlSound(unsigned int id, char start)
{
    if (!m_dsound)
        return 0;
    if (m_soundDisabled)
        return 0;

    unsigned int soundIdx = id & 0xFFFF;
    int sub = (int)id >> 16;
    if (soundIdx < 0x300 && sub >= 0 && sub < 16)
    {
        IDirectSoundBuffer *buf = m_sounds[soundIdx].m_buffers[sub];
        if (buf)
        {
            if (start)
                buf->Play(0, 0, 0);
            else
                buf->Stop();
        }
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
    return 0;
}

// 0x423660
void CSOUND::ReleaseSound(unsigned int id)
{
    if (!m_dsound)
        return;

    unsigned int soundIdx = id & 0xFFFF;
    int sub = (int)id >> 16;
    if (soundIdx < 0x300 && sub >= 0 && sub < 16)
    {
        IDirectSoundBuffer *buf = m_sounds[soundIdx].m_buffers[sub];
        if (buf)
        {
            buf->Stop();
            ULONG refs;
            do
            {
                refs = buf->Release();
            } while (refs != 0);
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
                IDirectSoundBuffer *buf = m_sounds[i].m_buffers[subIdx];
                if (buf)
                {
                    buf->Stop();
                    ULONG refs;
                    do
                    {
                        refs = buf->Release();
                    } while (refs != 0);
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
    if (!m_dsound)
        return 0;
    for (int i = 0; i < 768; ++i)
    {
        for (int sub = 0; sub < 16; ++sub)
        {
            IDirectSoundBuffer *buf = m_sounds[i].m_buffers[sub];
            if (buf)
            {
                buf->Stop();
                while (buf->Release() != 0)
                    ;
            }
        }
    }
    dword result = m_dsound->Release();
    m_dsound = NULL;
    return result;
}

// 0x4237F0
int CSOUND::SetSoundParam(unsigned int id, int type, int value)
{
    if (!m_dsound || m_soundDisabled)
        return 0;

    unsigned int soundIdx;
    unsigned int sub;
    if ((int)id < 0)
    {
        soundIdx = (unsigned int)value;
        sub = (unsigned int)value;
    }
    else
    {
        soundIdx = id & 0xFFFF;
        sub = id >> 16;
        if (soundIdx >= 0x300 || sub >= 16 || !m_sounds[soundIdx].m_buffers[sub])
            return 0;
    }

    switch (type)
    {
        case 3:
            m_defaultSub.m_volume = m_soundVolume;
            m_defaultSub.m_pan = 0;
            m_defaultSub.m_mode = 1;
            return 1;

        case 0:
            if ((int)id < 0)
                return 1;
            if (value == 0)
            {
                G03_SUBSOUND &s = m_sounds[soundIdx].m_subs[sub];
                s.m_mode = 1;
                IDirectSoundBuffer *buf = m_sounds[soundIdx].m_buffers[sub];
                buf->SetPan(s.m_pan);
                buf->SetVolume(s.m_volume);
                return 1;
            }
            else
            {
                const float *pos = (const float *)value;
                G03_SUBSOUND &s = m_sounds[soundIdx].m_subs[sub];
                s.m_mode = 0;
                s.m_x = pos[0];
                s.m_y = pos[1];
                s.m_z = pos[2];
                int vol = s.m_volume;
                float dx = pos[0] - m_listenerPos[0];
                float dy = pos[1] - m_listenerPos[1];
                float dz = pos[2] - m_listenerPos[2];
                float dist = sqrt(dz * dz + dy * dy + dx * dx);
                if (dist >= 1.0f)
                    vol = (int)((float)vol - (dist - 1.0f) * 200.0f);
                if (vol <= 0)
                {
                    if (vol < -10000)
                        vol = -10000;
                }
                else
                {
                    vol = 0;
                }
                IDirectSoundBuffer *buf = m_sounds[soundIdx].m_buffers[sub];
                buf->SetVolume(vol);

                float axis1Dot =
                    dz * lpContext->m_dotAxis1[2] + dy * lpContext->m_dotAxis1[1] + dx * lpContext->m_dotAxis1[0];
                float axis2Dot =
                    dz * lpContext->m_dotAxis2[2] + dy * lpContext->m_dotAxis2[1] + dx * lpContext->m_dotAxis2[0];
                int pan = s.m_pan;
                float posPan = dist * 200.0f;
                float result;
                if (axis1Dot <= 0.0f)
                    result = (float)pan - cos(atan2(axis2Dot / axis1Dot, 1.0f)) * posPan;
                else
                    result = cos(atan2(axis2Dot / axis1Dot, 1.0f)) * posPan + (float)pan;
                int newPan = (int)result;
                if (newPan > 10000)
                {
                    buf->SetPan(10000);
                    return 1;
                }
                if (newPan < -10000)
                    newPan = -10000;
                buf->SetPan(newPan);
                return 1;
            }

        case 1:
            if ((int)id < 0)
            {
                m_defaultSub.m_pan = value;
                return 1;
            }
            else
            {
                int pan = value;
                if (pan > 10000)
                    pan = 10000;
                else if (pan < -10000)
                    pan = -10000;
                m_sounds[soundIdx].m_subs[sub].m_pan = pan;
                m_sounds[soundIdx].m_buffers[sub]->SetPan(pan);
                return 1;
            }

        case 2:
            if ((int)id < 0)
            {
                m_defaultSub.m_volume = value;
                return 1;
            }
            else
            {
                int vol = value;
                if (vol > 0)
                    vol = 0;
                else if (vol < -10000)
                    vol = -10000;
                m_sounds[soundIdx].m_buffers[sub]->SetVolume(vol);
                m_sounds[soundIdx].m_subs[sub].m_volume = vol;
                return 1;
            }

        default:
            return 1;
    }
}

// 0x423BF0
dword CSOUND::Execute(dword deltaTime)
{
    if (!m_dsound)
        return 0;

    int accum = m_timeAccum + deltaTime;
    m_timeAccum = accum;
    srand(accum);
    if ((unsigned int)m_timeAccum > 0x7530u)
    {
        m_activeBuffers = 0;
        m_activePrimary = 0;
        m_timeAccum = 0;
        for (int i = 0; i < 768; ++i)
        {
            G03_SOUND_ENTRY *entry = &m_sounds[i];
            for (int sub = 15; sub >= 0; --sub)
            {
                IDirectSoundBuffer *buf = entry->m_buffers[sub];
                if (!buf)
                    continue;
                if (sub == 0)
                    ++m_activePrimary;
                ++m_activeBuffers;
                if (entry->m_flags & 4)
                    break;
                DWORD status = 0;
                buf->GetStatus(&status);
                if (status & DSBSTATUS_PLAYING)
                    continue;
                ULONG refs = buf->Release();
                --m_activeBuffers;
                if (refs == 0)
                {
                    entry->m_buffers[sub] = NULL;
                    if (sub == 0)
                        --m_activePrimary;
                    entry->m_flags = 0;
                }
            }
        }
    }

    if (g_soundStateFlags & 1)
    {
        int vol = (int)((1.0f - g_soundVolume) * -5000.0f);
        if (g_soundLockA)
        {
            for (int i = 0; i < m_soundCount; ++i)
            {
                for (int sub = 0; sub < 16; ++sub)
                {
                    IDirectSoundBuffer *buf = m_sounds[i].m_buffers[sub];
                    if (buf)
                        buf->Stop();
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
            for (int i = 0; i < m_soundCount; ++i)
            {
                for (int sub = 0; sub < 16; ++sub)
                {
                    G03_SOUND_ENTRY *entry = &m_sounds[i];
                    if (entry->m_buffers[sub])
                    {
                        int id = i + (sub << 16);
                        entry->m_subs[sub].m_volume = vol;
                        m_defaultSub.m_volume = vol;
                        if (entry->m_subs[sub].m_mode == 1)
                            SetSoundParam((unsigned int)id, 2, entry->m_subs[sub].m_volume);
                        else
                            SetSoundParam((unsigned int)id, 0, (int)&entry->m_subs[sub].m_x);
                    }
                }
            }
            m_soundVolume = vol;
            m_defaultSub.m_volume = vol;
        }
        g_soundStateFlags &= ~1;
    }

    if (g_soundStateFlags & 2)
    {
        int vol = (int)((1.0f - g_musicVolume) * -5000.0f);
        if (g_soundLockB)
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
        g_soundStateFlags &= ~2;
    }

    if (m_listenerPos[0] != m_prevListenerPos[0] || m_listenerPos[1] != m_prevListenerPos[1]
        || m_listenerPos[2] != m_prevListenerPos[2] || m_listenerDir[0] != m_prevListenerDir[0]
        || m_listenerDir[1] != m_prevListenerDir[1] || m_listenerDir[2] != m_prevListenerDir[2])
    {
        m_prevListenerPos[0] = m_listenerPos[0];
        m_prevListenerPos[1] = m_listenerPos[1];
        m_prevListenerPos[2] = m_listenerPos[2];
        m_prevListenerDir[0] = m_listenerDir[0];
        m_prevListenerDir[1] = m_listenerDir[1];
        m_prevListenerDir[2] = m_listenerDir[2];
        for (int i = 0; i < m_soundCount; ++i)
        {
            for (int sub = 0; sub < 16; ++sub)
            {
                G03_SOUND_ENTRY *entry = &m_sounds[i];
                if (entry->m_buffers[sub])
                {
                    if (entry->m_subs[sub].m_mode == 0)
                    {
                        DWORD status = 0;
                        entry->m_buffers[sub]->GetStatus(&status);
                        if (status & DSBSTATUS_PLAYING)
                            SetSoundParam((unsigned int)(i + (sub << 16)), 0, (int)&entry->m_subs[sub].m_x);
                    }
                }
            }
        }
    }

    if (m_musicActive)
    {
        if (m_musicPaused)
        {
            __int64 pos = 0;
            m_mediaSeeking->GetPositions(&pos, NULL);
            if (pos >= m_musicLength)
            {
                m_mediaControl->Stop();
                __int64 currentPos = 0;
                __int64 stopPos = 0;
                m_mediaSeeking->SetPositions(&currentPos, 1, &stopPos, 0);
                m_mediaControl->Run();
            }
        }
        if (m_musicFading)
        {
            int remaining = m_musicFadeRemaining - deltaTime;
            m_musicFadeRemaining = remaining;
            int fadeArg = (remaining <= 0) ? 0 : deltaTime;
            ControlMusic(fadeArg);
        }
    }
    return 1;
}

// 0x424430
int __stdcall G03_ReadIniLine(FILE *stream, char *buffer)
{
    for (;;)
    {
        int count = 0;
        int endOfLine = 0;
        char *p = buffer;
        for (;;)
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
            if (count >= 256)
                break;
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
        G03_SOUND_ENTRY *entry = &m_sounds[i];
        entry->m_flags = 0;
        entry->m_variantIndex = 0;
        if (G03_ReadIniLine(stream, buffer))
        {
            strcpy(entry->m_name, buffer);
            int nameLen = (int)strlen(buffer) + 1;
            strcpy(entry->m_fileName, &buffer[nameLen]);
            entry->m_variantCount = atol(&buffer[nameLen + 1 + strlen(&buffer[nameLen])]);
            m_soundCount = i + 1;
        }
        memset(entry->m_buffers, 0, sizeof(entry->m_buffers));

        if (entry->m_variantCount > 1)
        {
            int last = i;
            int variant;
            for (variant = 1; variant < entry->m_variantCount; ++variant)
            {
                int target = i + variant;
                if (target == 768)
                {
                    last = 768;
                    break;
                }
                G03_SOUND_ENTRY *clone = &m_sounds[target];
                strcpy(clone->m_name, entry->m_name);
                strcpy(clone->m_fileName, entry->m_fileName);
                clone->m_variantIndex = variant;
                memset(clone->m_buffers, 0, sizeof(clone->m_buffers));
                last = target;
            }
            if (last < 768)
            {
                if (last > i)
                {
                    m_soundCount = last + 1;
                    i = last;
                }
            }
            else
            {
                break;
            }
        }
        ++i;
    }
    fclose(stream);

    FILE *musicStream = fopen(g_strResourceMusicIni, g_strFileModeReadBinaryAlt);
    if (!musicStream)
        return 0;

    char multiByte[256];
    for (int m = 0; m < 32; ++m)
    {
        G03_MUSIC_ENTRY *music = &m_musicEntries[m];
        music->m_pad[0] = 0;
        if (G03_ReadIniLine(musicStream, buffer))
        {
            strcpy(music->m_name, buffer);
            wsprintfA(multiByte, g_strResourceMusicMp3Format, &buffer[strlen(buffer) + 1]);
            MultiByteToWideChar(0, 0, multiByte, -1, music->m_wzFileName, 260);
            m_musicCount = m + 1;
        }
    }
    fclose(musicStream);
    return 1;
}

// 0x4244A0
float CSOUND::GetMusicProgress(char *name)
{
    if (name)
        strcpy(name, m_musicName);
    if (!m_musicActive)
        return -1.0f;
    __int64 current = 0;
    m_mediaSeeking->GetPositions(&current, NULL);
    __int64 total = m_musicLength;
    if (current < total)
        return (float)((int)(100 * current / total)) * 0.01f;
    return 1.0f;
}

// 0x424550
int CSOUND::PlayMusic(const char *name, char fromStart)
{
    if (m_musicDisabled)
        return 0;
    int count = m_musicCount;
    m_musicFading = 0;
    if (count > 0)
    {
        int idx = 0;
        for (;;)
        {
            if (idx >= count)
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
        __int64 currentPos = 0;
        __int64 stopPos = 0;
        m_mediaSeeking->SetPositions(&currentPos, 1, &stopPos, 0);
        m_basicAudio->put_Volume(m_musicVolume);
        m_mediaControl->Run();
        m_musicActive = 1;
        m_musicPaused = fromStart;
    }
    return 1;
}

// 0x4246B0
int CSOUND::ControlMusic(int value)
{
    if (m_musicDisabled)
        return 0;
    if (!m_basicAudio)
        return 0;
    if (value == -1)
    {
        m_musicPaused = 0;
        return 1;
    }
    if (value != 0)
    {
        if (m_musicFading)
        {
            int scaled = m_musicFadeRemaining / value;
            float fscaled = (float)scaled;
            long volume = 0;
            m_basicAudio->get_Volume(&volume);
            int delta = (int)(-8000.0f / fscaled);
            volume += delta;
            m_basicAudio->put_Volume(volume);
        }
        else
        {
            m_musicFadeRemaining = value;
            m_musicFading = 1;
        }
        return 1;
    }
    m_mediaControl->Stop();
    m_musicFading = 0;
    m_musicActive = 0;
    m_musicPaused = 0;
    return 1;
}

// 0x424790
int CSOUND::InitMusic()
{
    ReleaseStreams();
    if (CoCreateInstance(g03_clsidFilterGraph, NULL, CLSCTX_INPROC_SERVER, g03_iidGraphBuilder, (LPVOID *)&m_graph) < 0)
    {
        m_graph = NULL;
        return 0;
    }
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

// 0x424830
dword CSOUND::ReleaseStreams()
{
    int result = 0;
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
        result = m_basicAudio->Release();
        m_basicAudio = NULL;
    }
    m_musicDisabled = 1;
    return result;
}

// 0x424890
dword CSOUND::SetMasterVolume(float factor)
{
    if (m_basicAudio)
    {
        int volume = (int)((float)(-10000 - m_musicVolume) * (1.0f - factor) + (float)m_musicVolume);
        m_basicAudio->put_Volume(volume);
    }
    int soundVolume = (int)((float)(-10000 - m_soundVolume) * (1.0f - factor) + (float)m_soundVolume);
    for (int i = 0; i < m_soundCount; ++i)
    {
        for (int sub = 0; sub < 16; ++sub)
        {
            G03_SUBSOUND &s = m_sounds[i].m_subs[sub];
            s.m_volume = soundVolume;
            m_defaultSub.m_volume = soundVolume;
            int id = i + (sub << 16);
            if (s.m_mode == 1)
                SetSoundParam((unsigned int)id, 2, s.m_volume);
            else
                SetSoundParam((unsigned int)id, 0, (int)&s.m_x);
        }
    }
    return 1;
}

// 0x4249B0
int CSOUND::IsSoundPlaying(const char *name)
{
    int idx = 0;
    if (m_soundCount <= 0)
        return 0;
    for (;;)
    {
        G03_SOUND_ENTRY *entry = &m_sounds[idx];
        if (_strcmpi(entry->m_name, name) == 0)
        {
            for (int sub = 0; sub < 16; ++sub)
            {
                IDirectSoundBuffer *buf = entry->m_buffers[sub];
                if (buf)
                {
                    DWORD status = 0;
                    buf->GetStatus(&status);
                    if (status & DSBSTATUS_PLAYING)
                        return 1;
                }
            }
        }
        else
        {
            if (entry->m_variantCount > 1)
                idx += entry->m_variantCount - 1;
        }
        ++idx;
        if (idx >= m_soundCount)
            return 0;
    }
}

// 0x424A50
int CSOUND::IsSoundPlayingId(unsigned int id)
{
    unsigned int soundIdx = id & 0xFFFF;
    unsigned int sub = id >> 16;
    if (soundIdx >= (unsigned int)m_soundCount)
        return 0;
    if (sub >= 16)
        return 0;
    IDirectSoundBuffer *buf = m_sounds[soundIdx].m_buffers[sub];
    if (!buf)
        return 0;
    DWORD status = 0;
    buf->GetStatus(&status);
    if ((status & DSBSTATUS_PLAYING) == 0)
        return 0;
    return 1;
}
