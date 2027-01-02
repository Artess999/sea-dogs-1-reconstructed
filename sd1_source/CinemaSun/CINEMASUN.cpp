#include <windows.h>
#include "engine_views.h"
#include "sea_entity.h"
#include "cvector.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "sky/sky.h"
#include "CINEMASUN.h"
#include "coordinator.h"
#include "message_cursor.h"

static char g_defaultTexture[] = "";

static inline void ColorToVec(long color, CVECTOR *out)
{
    out->x = (float)((color >> 16) & 0xFF) * 0.0039215689f;
    out->y = (float)((color >> 8) & 0xFF) * 0.0039215689f;
    out->z = (float)(color & 0xFF) * 0.0039215689f;
}

static CINEMASUN *g_cinemaSun = 0;
static HINSTANCE g_hInstance = 0;

static void AppendTextBounded(char *destination, int capacity, const char *source)
{
    if (capacity <= 0)
    {
        return;
    }
    int length = (int)strlen(destination);
    int remaining = capacity - 1 - length;
    if (remaining <= 0)
    {
        return;
    }
    strncpy(destination + length, source, remaining);
    destination[capacity - 1] = 0;
}

CINEMASUN::CINEMASUN()
{
    m_active = 0;
    m_api = 0;
    m_renderer = 0;
    m_count = 0;
    m_presetIndex = 9;
    m_dayFlag = 1;
}

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpReserved)
{
    if (fdwReason == DLL_PROCESS_ATTACH)
        g_hInstance = hinstDLL;
    return TRUE;
}

__declspec(dllexport) Entity *CreateEntity()
{
    return new CINEMASUN;
}

CINEMASUN::~CINEMASUN()
{
}

BOOL CINEMASUN::Init(void *api)
{
    g_cinemaSun = this;
    m_active = 0;
    m_api = (VAPI *)api;
    if (!m_api)
    {
        return 0;
    }
    m_renderer = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_renderer)
    {
        return 0;
    }
    m_flags = 1;
    m_dayFlag = 1;
    m_sunAzimuth = 0.0f;
    m_sunElevation = 0.785375f;
    m_sunSize = 100.0f;
    unk_7350 = 0;
    m_presetIndex = 9;
    m_count = 0;
    LoadWeatherIni();
    return 1;
}

long CINEMASUN::Execute(dword delta)
{
    return 1;
}

long CINEMASUN::ProcessMessage(dword, dword, dword)
{
    return 1;
}

long CINEMASUN::Realize(dword, long)
{

    if (!m_active)
        return 0;

    m_renderer->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_INVDESTCOLOR);
    m_renderer->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);
    m_renderer->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);

    long selectedTexture = m_dayFlag ? m_textureSun : m_textureMoon;
    m_renderer->DrawGridSprite(m_sun.x, m_sun.y, m_sun.z, m_sunSize, (dword)selectedTexture, 0.0f, 1, 1, 0);

    m_renderer->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ONE);
    m_renderer->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ZERO);
    m_renderer->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    return 1;
}

long CINEMASUN::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return -1;

    MESSAGE *message = (MESSAGE *)pData;
    MESSAGE_HEAD head = message->head;
    dword *payload = &message->reserved;
    head.id -= sizeof(MESSAGE_HEAD);

    switch (head.type)
    {
        case MSG_CINEMASUN_SELECT_PRESET:
        {
            int index = (int)*payload;
            if (index > 0 && index < m_count)
            {
                m_current = m_presets[index];
                m_presetIndex = index;
                Apply();
                break;
            }
        }
        break;

        case MSG_ENGINE_SET_DATA:
            head.id -= sizeof(dword);
            ++payload;
            if (head.id == sizeof(CINEMASUN_COMPACT_STATE))
            {
                CINEMASUN_COMPACT_STATE *state = (CINEMASUN_COMPACT_STATE *)payload;
                WEATHER_PRESET *current = &m_current;

                memset(current, 0, sizeof(*current));
                memcpy(current, state, sizeof(CINEMASUN_COMPACT_STATE));
                for (int textureIndex = 0; textureIndex < WEATHER_TEXTURE_COUNT; ++textureIndex)
                    memcpy(m_current.m_textures[textureIndex], state->m_textures[textureIndex],
                           sizeof(state->m_textures[textureIndex]));

                if (m_current.m_sunSize == 0.0f)
                {
                    *current = m_presets[9];
                    m_presetIndex = 9;
                    Apply();
                    break;
                }

                m_sunSize = m_current.m_sunSize;
                m_sunAzimuth = m_current.m_sunAzimuth;
                m_sunElevation = current->m_angle;
                if (m_sunSize < 0.0f)
                {
                    m_dayFlag = 0;
                    m_sunSize = m_sunSize * -1.0f;
                }
                Apply();
                break;
            }
            else if (head.id == sizeof(CINEMASUN_MESSAGE_SEA))
            {
                CINEMASUN_MESSAGE_SEA *sea = (CINEMASUN_MESSAGE_SEA *)payload;
                m_current.m_seaAmplitude = sea->m_seaAmplitude;
                m_current.m_seaSpeed = sea->m_seaSpeed;
                m_current.m_seaFrequency = sea->m_seaFrequency;
                m_current.m_seaTile = sea->m_seaTile;
                m_current.m_waterTransparency = sea->m_waterTransparency;
                if (sea->m_textureSea[0])
                    memcpy(m_current.m_textureSea, sea->m_textureSea, sizeof(sea->m_textureSea));
                Apply();
                break;
            }
            break;

        case MSG_ENGINE_SET_PARAMETER:
        {
            float value = ((MESSAGE_PAYLOAD_FLOAT *)payload)->value;
            for (int presetSlot = 0; presetSlot < m_count - 1; ++presetSlot)
            {
                if (value >= m_presets[presetSlot].m_angle && value < m_presets[presetSlot + 1].m_angle)
                {
                    m_presetIndex = presetSlot;
                    m_current = m_presets[presetSlot];
                    Apply();
                }
            }
        }
        break;
    }

    return 1;
}

void CINEMASUN::Apply()
{
    long coordinatorHandle = (long)m_api->FindEntityByName("coordinator", "coordinator");
    COORDINATOR *coordinator = (COORDINATOR *)m_api->GetEntity(coordinatorHandle);
    if (!coordinator)
        return;

    if (!m_current.m_textureSun[0] || !m_current.m_textureMoon[0] || !m_current.m_textureSky[0]
        || !m_current.m_textureSea[0])
        return;

    CVECTOR workVector;
    ColorToVec(m_current.m_directSpectrum, &workVector);
    CVECTOR directColor = workVector;
    coordinator->SetVec3(0, &directColor);

    coordinator->SetFloat(3, m_current.m_fogDensity);
    coordinator->SetInt(0, m_current.m_fogMax);
    coordinator->SetFloat(2, m_current.m_ambient);

    float cosElevation = (float)cos(m_sunElevation);
    m_sun.x = (float)sin(m_sunAzimuth) * cosElevation * 1000.0f;
    m_sun.y = (float)sin(m_sunElevation) * 1000.0f;
    m_sun.z = (float)cos(m_sunAzimuth) * cosElevation * 1000.0f;

    workVector.x = m_sun.x;
    workVector.y = m_sun.y;
    workVector.z = m_sun.z;

    CVECTOR sunDirVector = workVector;
    float sunLength = (float)sqrt(sunDirVector.x * sunDirVector.x + sunDirVector.y * sunDirVector.y
                                  + sunDirVector.z * sunDirVector.z);
    float invLength = 1.0f / sunLength;
    sunDirVector.x *= invLength;
    sunDirVector.y *= invLength;
    sunDirVector.z *= invLength;
    coordinator->SetVec3(1, &sunDirVector);

    coordinator->SetInt(2, m_current.m_fogColor);

    ColorToVec(m_current.m_ambientSpectrum, &workVector);
    CVECTOR ambientColor = workVector;
    coordinator->SetVec3(2, &ambientColor);

    coordinator->SetFloat(4, m_current.m_specular);
    coordinator->SetInt(1, 0);
    coordinator->SetFloat(6, m_current.m_seaSpeed);
    coordinator->SetFloat(7, m_current.m_seaAmplitude);
    coordinator->SetFloat(8, m_current.m_waterTransparency);
    coordinator->SetInt(3, m_current.m_seaFrequency);
    coordinator->SetInt(4, m_current.m_skyColor);
    coordinator->SetInt(5, m_current.m_skySpecular);
    coordinator->SetInt(6, (int)m_current.m_skyBrightArea);

    long skyId = (long)m_api->FindEntityByName("sky", 0);
    if (skyId != -1)
    {
        (VAPI_SEND_MESSAGE_OF(m_api))(
            m_api, MSG_ENGINE_SET_DATA, skyId & 0xFFFF, 0, "ffllllffff", m_current.m_skyTile, m_current.m_skySpeed,
            ((-1 - m_current.m_skyFogNear) << 24), m_current.m_skySpecular, ((-1 - m_current.m_skyFogFar) << 24),
            m_current.m_skyColor, sunDirVector.x, sunDirVector.y, sunDirVector.z, m_current.m_skyBrightArea);
    }

    m_textureSun = m_renderer->LoadTextureResource((dword)m_current.m_textureSun);
    m_textureMoon = m_renderer->LoadTextureResource((dword)m_current.m_textureMoon);

    SKY *sky = (SKY *)m_api->GetEntity(m_api->FindEntityByName("sky", 0));
    if (sky)
    {
        long skyTexture = m_renderer->LoadTextureResource((dword)m_current.m_textureSky);
        if (skyTexture >= 0)
            sky->m_texture = skyTexture;
    }

    long seaHandle = (long)m_api->FindEntityByName("sea", 0);
    SEA *sea = (SEA *)m_api->GetEntity(seaHandle);
    if (sea)
    {
        long seaTexture = m_renderer->LoadTextureResource((dword)m_current.m_textureSea);
        if (seaTexture >= 0)
            sea->SetSaved((dword)seaTexture);
    }

    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_DATA, seaHandle, 0, "ffff_ll_fff_f", m_current.m_seaSpeed,
                                  m_current.m_seaAmplitude, m_current.m_seaTile, m_current.m_waterTransparency,
                                  m_current.m_seaFrequency, (long)m_api->FindEntityByName("model", 0), m_sun.x, m_sun.y,
                                  m_sun.z, m_current.m_ambient);

    m_active = 1;
}

void CINEMASUN::LoadWeatherIni()
{
    int periodIndex = 0;
    char tokenBufferStorage[256];
    char (&tokenBuffer)[256] = tokenBufferStorage;
    char headerBuffer[32];
    char *endPtr;
    DWORD bytesRead;
    int currentKey;
    int headerIndex;
    HANDLE fileHandle;
    char discardChar;
    int lineIndex;
    int periodValid = 1;

    for (int presetSlot = 0; presetSlot < (int)(CINEMASUN_PRESET_COUNT); ++presetSlot)
    {
        for (int textureIndex = 0; textureIndex < WEATHER_TEXTURE_COUNT; ++textureIndex)
            strcpy(m_presets[presetSlot].m_textures[textureIndex], g_defaultTexture);
    }

    char keyNames[CINEMASUN_KEY_NAME_COUNT][CINEMASUN_KEY_NAME_CAPACITY] = {"__THE__NEXT__TIME__PERIOD__",
                                                                            "angle",
                                                                            "fog_color",
                                                                            "fog_max",
                                                                            "fog_density",
                                                                            "ambient",
                                                                            "ambient_spectrum",
                                                                            "sky_bright_area",
                                                                            "direct_spectrum",
                                                                            "specular",
                                                                            "contrast",
                                                                            "sky_speed",
                                                                            "sky_fog_near",
                                                                            "sky_specular",
                                                                            "sky_fog_far",
                                                                            "sky_color",
                                                                            "sky_tile",
                                                                            "sea_speed",
                                                                            "sea_amplitude",
                                                                            "sea_frequency",
                                                                            "water_transparency",
                                                                            "sea_tile",
                                                                            "sun_size",
                                                                            "moon_size",
                                                                            "moon_angle",
                                                                            "flags",
                                                                            "texture_sun",
                                                                            "texture_moon",
                                                                            "texture_sky",
                                                                            "texture_sea",
                                                                            "wind_speed"};

    fileHandle = CreateFileA("RESOURCE\\weather.ini", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                             FILE_ATTRIBUTE_NORMAL, NULL);
    if (fileHandle != INVALID_HANDLE_VALUE)
    {
        headerIndex = 0;
        while (1)
        {
            if (!ReadFile(fileHandle, &headerBuffer[headerIndex], 1, &bytesRead, NULL) || !bytesRead)
            {
                break;
            }
            if (headerBuffer[headerIndex] == '\n')
            {
                break;
            }
            if (headerIndex < (int)sizeof(headerBuffer) - 1)
            {
                ++headerIndex;
            }
        }
        headerBuffer[headerIndex] = 0;

        int tokenLength;
        for (;;)
        {
            tokenLength = 0;
            memset(tokenBuffer, 0, sizeof(tokenBuffer));
            while (1)
            {
                if (tokenLength >= (int)sizeof(tokenBuffer) - 1)
                {
                    while (ReadFile(fileHandle, &discardChar, 1, &bytesRead, NULL) && bytesRead == 1
                           && discardChar != '\n')
                    {
                    }
                    tokenLength = 0;
                    break;
                }
                if (!ReadFile(fileHandle, &tokenBuffer[tokenLength], sizeof(tokenBuffer[0]), &bytesRead, NULL)
                    || !bytesRead)
                    goto done;
                ++tokenLength;
                char tokenChar = tokenBuffer[tokenLength - 1];
                if (tokenChar == ' ' || tokenChar == '\t' || tokenChar == '\n')
                {
                    break;
                }
            }
            if (tokenLength == 0)
            {
                continue;
            }

            tokenBuffer[tokenLength - 1] = 0;
            SetFilePointer(fileHandle, -1, NULL, FILE_CURRENT);

            for (currentKey = 0; currentKey < (int)(CINEMASUN_KEY_NAME_COUNT); ++currentKey)
            {
                if (lstrcmpiA(tokenBuffer, keyNames[currentKey]) == 0)
                    break;
            }
            if (currentKey >= CINEMASUN_KEY_NAME_COUNT)
            {
                while (ReadFile(fileHandle, &discardChar, 1, &bytesRead, NULL) && bytesRead == 1 && discardChar != '\n')
                {
                }
                if (!bytesRead)
                {
                    goto done;
                }
                continue;
            }

            while (1)
            {
                if (!ReadFile(fileHandle, tokenBuffer, sizeof(tokenBuffer[0]), &bytesRead, NULL) || !bytesRead)
                    goto done;
                if (tokenBuffer[0] != '\t' && tokenBuffer[0] != ' ')
                    break;
            }
            SetFilePointer(fileHandle, -1, NULL, FILE_CURRENT);

            lineIndex = 0;
            while (1)
            {
                if (lineIndex >= (int)sizeof(tokenBuffer) - 1)
                {
                    while (ReadFile(fileHandle, &discardChar, 1, &bytesRead, NULL) && bytesRead == 1
                           && discardChar != '\n')
                    {
                    }
                    tokenBuffer[lineIndex] = 0;
                    break;
                }
                if (!ReadFile(fileHandle, &tokenBuffer[lineIndex], 1, &bytesRead, NULL))
                {
                    goto done;
                }
                if (!bytesRead)
                {
                    tokenBuffer[lineIndex] = 0;
                    break;
                }
                ++lineIndex;
                char readChar = tokenBuffer[lineIndex - 1];
                if (readChar == '\n' || readChar == ' ' || readChar == '\t')
                {
                    if (readChar != '\n')
                    {
                        do
                        {
                        } while (ReadFile(fileHandle, &discardChar, sizeof(discardChar), &bytesRead, NULL) == 1
                                 && bytesRead == 1 && discardChar != '\n');
                    }
                    if (readChar == '\n')
                    {
                        if (lineIndex >= 2)
                        {
                            tokenBuffer[lineIndex - 2] = 0;
                        }
                        else
                        {
                            tokenBuffer[0] = 0;
                        }
                    }
                    else
                    {
                        tokenBuffer[lineIndex - 1] = 0;
                    }
                    break;
                }
            }

            if (currentKey != 0 && !periodValid)
            {
                continue;
            }

                    switch (currentKey)
                    {
                        case 0:
                        {
                            int parsedPeriod = (int)strtoul(tokenBuffer, &endPtr, 0);
                            if (parsedPeriod >= 0 && parsedPeriod < CINEMASUN_PRESET_COUNT)
                            {
                                periodIndex = parsedPeriod;
                                periodValid = 1;
                            }
                            else
                            {
                                periodValid = 0;
                            }
                        }
                            break;
                        case 1:
                            m_presets[periodIndex].m_angle = (float)strtoul(tokenBuffer, &endPtr, 0) * 24.0f;
                            m_presets[periodIndex].m_angle += (float)strtod(endPtr + 1, &endPtr);
                            break;
                        case 2:
                            m_presets[periodIndex].m_fogColor = (dword)strtoul(tokenBuffer, &endPtr, 0) << 16;
                            m_presets[periodIndex].m_fogColor |= (dword)strtoul(endPtr + 1, &endPtr, 0) << 8;
                            m_presets[periodIndex].m_fogColor |= (dword)strtoul(endPtr + 1, &endPtr, 0);
                            break;
                        case 3:
                            m_presets[periodIndex].m_fogMax = (int)strtoul(tokenBuffer, &endPtr, 0);
                            break;
                        case 4:
                            m_presets[periodIndex].m_fogDensity = (float)strtod(tokenBuffer, &endPtr);
                            break;
                        case 5:
                            m_presets[periodIndex].m_ambient = (float)strtod(tokenBuffer, &endPtr);
                            break;
                        case 6:
                            m_presets[periodIndex].m_ambientSpectrum = (dword)strtoul(tokenBuffer, &endPtr, 0) << 16;
                            m_presets[periodIndex].m_ambientSpectrum |= (dword)strtoul(endPtr + 1, &endPtr, 0) << 8;
                            m_presets[periodIndex].m_ambientSpectrum |= (dword)strtoul(endPtr + 1, &endPtr, 0);
                            break;
                        case 7:
                            m_presets[periodIndex].m_skyBrightArea = (float)strtod(tokenBuffer, &endPtr);
                            break;
                        case 8:
                            m_presets[periodIndex].m_directSpectrum = (dword)strtoul(tokenBuffer, &endPtr, 0) << 16;
                            m_presets[periodIndex].m_directSpectrum |= (dword)strtoul(endPtr + 1, &endPtr, 0) << 8;
                            m_presets[periodIndex].m_directSpectrum |= (dword)strtoul(endPtr + 1, &endPtr, 0);
                            break;
                        case 9:
                            m_presets[periodIndex].m_specular = (float)strtod(tokenBuffer, &endPtr);
                            break;
                        case 10:
                            m_presets[periodIndex].m_contrast = (float)strtod(tokenBuffer, &endPtr);
                            break;
                        case 11:
                            m_presets[periodIndex].m_skySpeed = (float)strtod(tokenBuffer, &endPtr);
                            break;
                        case 12:
                            m_presets[periodIndex].m_skyFogNear = (int)strtoul(tokenBuffer, &endPtr, 0);
                            break;
                        case 13:
                            m_presets[periodIndex].m_skySpecular = (dword)strtoul(tokenBuffer, &endPtr, 0) << 16;
                            m_presets[periodIndex].m_skySpecular |= (dword)strtoul(endPtr + 1, &endPtr, 0) << 8;
                            m_presets[periodIndex].m_skySpecular |= (dword)strtoul(endPtr + 1, &endPtr, 0);
                            break;
                        case 14:
                            m_presets[periodIndex].m_skyFogFar = (int)strtoul(tokenBuffer, &endPtr, 0);
                            break;
                        case 15:
                            m_presets[periodIndex].m_skyColor = (dword)strtoul(tokenBuffer, &endPtr, 0) << 16;
                            m_presets[periodIndex].m_skyColor |= (dword)strtoul(endPtr + 1, &endPtr, 0) << 8;
                            m_presets[periodIndex].m_skyColor |= (dword)strtoul(endPtr + 1, &endPtr, 0);
                            break;
                        case 16:
                            m_presets[periodIndex].m_skyTile = (float)strtod(tokenBuffer, &endPtr);
                            break;
                        case 17:
                            m_presets[periodIndex].m_seaSpeed = (float)strtod(tokenBuffer, &endPtr);
                            break;
                        case 18:
                            m_presets[periodIndex].m_seaAmplitude = (float)strtod(tokenBuffer, &endPtr);
                            break;
                        case 19:
                            m_presets[periodIndex].m_seaFrequency = (int)strtoul(tokenBuffer, &endPtr, 0);
                            break;
                        case 20:
                            m_presets[periodIndex].m_waterTransparency = (float)strtod(tokenBuffer, &endPtr);
                            break;
                        case 21:
                            m_presets[periodIndex].m_seaTile = (float)strtod(tokenBuffer, &endPtr);
                            break;
                        case 22:
                            m_presets[periodIndex].m_sunSize = (float)strtod(tokenBuffer, &endPtr);
                            break;
                        case 23:
                            m_presets[periodIndex].m_moonSize = (float)strtod(tokenBuffer, &endPtr);
                            break;
                        case 24:
                            m_presets[periodIndex].m_moonAngle = (float)strtod(tokenBuffer, &endPtr);
                            break;
                        case 25:
                            m_presets[periodIndex].m_flags = (int)strtoul(tokenBuffer, &endPtr, 0);
                            break;
                        case 26:
                            AppendTextBounded(
                                m_presets[periodIndex].m_textureSun,
                                WEATHER_TEXTURE_PATH_CAPACITY,
                                tokenBuffer);
                            break;
                        case 27:
                            AppendTextBounded(
                                m_presets[periodIndex].m_textureMoon,
                                WEATHER_TEXTURE_PATH_CAPACITY,
                                tokenBuffer);
                            break;
                        case 28:
                            AppendTextBounded(
                                m_presets[periodIndex].m_textureSky,
                                WEATHER_TEXTURE_PATH_CAPACITY,
                                tokenBuffer);
                            break;
                        case 29:
                            AppendTextBounded(
                                m_presets[periodIndex].m_textureSea,
                                WEATHER_TEXTURE_PATH_CAPACITY,
                                tokenBuffer);
                            break;
                        default:
                            break;
                    }
        }
done:
        if (periodIndex < 0)
        {
            periodIndex = 0;
        }
        if (periodIndex >= CINEMASUN_PRESET_COUNT)
        {
            periodIndex = CINEMASUN_PRESET_COUNT - 1;
        }
        m_count = periodIndex + 1;
        CloseHandle(fileHandle);
    }
}
