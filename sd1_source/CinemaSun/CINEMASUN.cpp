#include <windows.h>
#include "engine_views.h"
#include "cvector.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "CINEMASUN.h"
#include "message_cursor.h"

// Module string data (placed in .data like the reference literals).
static char g_coordinatorClass[] = "coordinator";
static char g_coordinatorType[] = "coordinator";
static char g_sky[] = "sky";
static char g_skyFormat[] = "ffllllffff";
static char g_skyAgain[] = "sky";
static char g_sea[] = "sea";
static char g_model[] = "model";
static char g_modelFormat[] = "ffff_ll_fff_f";
static char g_weatherIni[] = "RESOURCE\\weather.ini";
static char g_defaultTexture[] = "";

static inline void ColorToVec(long color, CVECTOR *out)
{
    out->x = (float)((color >> 16) & 0xFF) * 0.0039215689f;
    out->y = (float)((color >> 8) & 0xFF) * 0.0039215689f;
    out->z = (float)(color & 0xFF) * 0.0039215689f;
}

// Global pointer written by Init at 0x100089C8 and the DLL instance handle.
static CINEMASUN *g_cinemaSun = 0;
static HINSTANCE g_hInstance = 0;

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

dword CINEMASUN::Init(void *api)
{
    g_cinemaSun = this;
    m_active = 0;
    m_api = (VAPI *)api;
    m_renderer = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    m_flags = 1;
    m_dayFlag = 1;
    m_sunAzimuth = 0.0f;
    m_sunElevation = 0.785375f;
    m_sunSize = 100.0f;
    unk_7350 = 0;
    m_presetIndex = 9;
    LoadWeatherIni();
    return 1;
}

dword CINEMASUN::Execute(dword delta)
{
    return 1;
}

dword CINEMASUN::ProcessMessage(dword, dword, dword)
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
    m_renderer->DrawGridSprite(m_sunX, m_sunY, m_sunZ, m_sunSize, (dword)selectedTexture, 0.0f, 1, 1, 0);

    m_renderer->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ONE);
    m_renderer->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ZERO);
    m_renderer->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    return 1;
}

dword CINEMASUN::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return -1;

    MESSAGE *message = (MESSAGE *)pData;
    MESSAGE_HEAD head = message->head;
    // head.id carries the message byte size; the payload starts after the header.
    dword *payload = &message->reserved;
    head.id -= sizeof(MESSAGE_HEAD);

    switch (head.type)
    {
        case 0x4020:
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

        case 0x0E:
            // The message argument follows the reserved dword.
            head.id -= sizeof(dword);
            payload += 1;
            if (head.id == sizeof(CINEMASUN_COMPACT_STATE))
            {
                CINEMASUN_COMPACT_STATE *state = (CINEMASUN_COMPACT_STATE *)payload;
                CINEMASUN_PRESET *current = &m_current;

                memset(current, 0, sizeof(*current));
                memcpy(current, state, 0x128);
                for (int textureIndex = 0; textureIndex < 4; ++textureIndex)
                    memcpy(m_current.m_textures[textureIndex], state->m_textures[textureIndex], 0x30);

                if (m_current.m_sunSize == 0.0f)
                {
                    *current = m_presets[9];
                    m_presetIndex = 9;
                    Apply();
                    break;
                }

                m_sunSize = m_current.m_sunSize;
                m_sunAzimuth = m_current.unk_18;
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
                    memcpy(m_current.m_textureSea, sea->m_textureSea, 0x30);
                Apply();
                break;
            }
            break;

        case 0x0D:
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
    long coordinatorHandle = (long)m_api->FindEntityByName(g_coordinatorType, g_coordinatorClass);
    COORDINATOR_API *coordinator = (COORDINATOR_API *)m_api->GetEntity(coordinatorHandle);
    if (!coordinator)
        return;

    if (!m_current.m_textureSun[0] || !m_current.m_textureMoon[0] || !m_current.m_textureSky[0]
        || !m_current.m_textureSea[0])
        return;

    CVECTOR temp;
    ColorToVec(m_current.m_directSpectrum, &temp);
    CVECTOR directColor = temp;
    coordinator->SetVec3(0, &directColor);

    coordinator->SetFloat(3, m_current.m_fogDensity);
    coordinator->SetInt(0, m_current.m_fogMax);
    coordinator->SetFloat(2, m_current.m_ambient);

    float cosElevation = (float)cos(m_sunElevation);
    m_sunX = (float)sin(m_sunAzimuth) * cosElevation * 1000.0f;
    m_sunY = (float)sin(m_sunElevation) * 1000.0f;
    m_sunZ = (float)cos(m_sunAzimuth) * cosElevation * 1000.0f;

    temp.x = m_sunX;
    temp.y = m_sunY;
    temp.z = m_sunZ;

    CVECTOR sunDirVector = temp;
    float sunLength = (float)sqrt(sunDirVector.x * sunDirVector.x + sunDirVector.y * sunDirVector.y
                                  + sunDirVector.z * sunDirVector.z);
    float invLength = 1.0f / sunLength;
    sunDirVector.x *= invLength;
    sunDirVector.y *= invLength;
    sunDirVector.z *= invLength;
    coordinator->SetVec3(1, &sunDirVector);

    coordinator->SetInt(2, m_current.m_fogColor);

    ColorToVec(m_current.m_ambientSpectrum, &temp);
    CVECTOR ambientColor = temp;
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

    long skyId = (long)m_api->FindEntityByName(g_sky, 0);
    if (skyId != -1)
    {
        (VAPI_SEND_MESSAGE_OF(m_api))(
            m_api, 0x0E, skyId & 0xFFFF, 0, g_skyFormat, m_current.m_skyTile, m_current.m_skySpeed,
            ((-1 - m_current.m_skyFogNear) << 24), m_current.m_skySpecular, ((-1 - m_current.m_skyFogFar) << 24),
            m_current.m_skyColor, sunDirVector.x, sunDirVector.y, sunDirVector.z, m_current.m_skyBrightArea);
    }

    m_textureSun = m_renderer->LoadTextureResource((dword)m_current.m_textureSun);
    m_textureMoon = m_renderer->LoadTextureResource((dword)m_current.m_textureMoon);

    CINEMASUN_SKY *sky = (CINEMASUN_SKY *)m_api->GetEntity(m_api->FindEntityByName(g_skyAgain, 0));
    if (sky)
    {
        long skyTexture = m_renderer->LoadTextureResource((dword)m_current.m_textureSky);
        if (skyTexture >= 0)
            sky->m_texture = skyTexture;
    }

    long seaHandle = (long)m_api->FindEntityByName(g_sea, 0);
    SEA_API *sea = (SEA_API *)m_api->GetEntity(seaHandle);
    if (sea)
    {
        long seaTexture = m_renderer->LoadTextureResource((dword)m_current.m_textureSea);
        if (seaTexture >= 0)
            sea->SetSaved((dword)seaTexture);
    }

    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x0E, seaHandle, 0, g_modelFormat, m_current.m_seaSpeed,
                                  m_current.m_seaAmplitude, m_current.m_seaTile, m_current.m_waterTransparency,
                                  m_current.m_seaFrequency, (long)m_api->FindEntityByName(g_model, 0), m_sunX, m_sunY,
                                  m_sunZ, m_current.m_ambient);

    m_active = 1;
}

void CINEMASUN::LoadWeatherIni()
{
    int periodIndex = 0;
    char tokenBuffer[256];
    char headerBuffer[32];
    char *endPtr;
    DWORD bytesRead;
    int currentKey;
    HANDLE fileHandle;
    char discardChar;
    char *lineCursor;
    int lineIndex;

    for (int presetSlot = 0; presetSlot < 25; ++presetSlot)
    {
        for (int textureIndex = 0; textureIndex < 4; ++textureIndex)
            strcpy(m_presets[presetSlot].m_textures[textureIndex], g_defaultTexture);
    }

    char keyNames[31][36] = {"__THE__NEXT__TIME__PERIOD__",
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

    fileHandle =
        CreateFileA(g_weatherIni, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (fileHandle != INVALID_HANDLE_VALUE)
    {
        currentKey = 0;
        ReadFile(fileHandle, headerBuffer, 1, &bytesRead, NULL);
        if (headerBuffer[0] != '\n')
        {
            char *readPtr = headerBuffer;
            do
            {
                ++readPtr;
                ++currentKey;
                ReadFile(fileHandle, readPtr, 1, &bytesRead, NULL);
            } while (*readPtr != '\n');
        }
        headerBuffer[currentKey - 1] = 0;

        int tokenLength;
        for (;;)
        {
            lineCursor = tokenBuffer - 1;
            tokenLength = 0;
            memset(tokenBuffer, 0, sizeof(tokenBuffer));
            while (1)
            {
                if (!ReadFile(fileHandle, &tokenBuffer[tokenLength], 1, &bytesRead, NULL) || !bytesRead)
                    goto done;
                char tokenChar = tokenBuffer[tokenLength++];
                if (tokenChar == ' ' || tokenChar == '\t')
                    break;
            }

            tokenBuffer[tokenLength - 1] = 0;
            SetFilePointer(fileHandle, -1, NULL, FILE_CURRENT);

            currentKey = 0;
            while (lstrcmpiA(tokenBuffer, keyNames[currentKey]) != 0)
            {
                ++currentKey;
                if (currentKey >= 31)
                    break;
            }
            if (currentKey >= 31)
                continue;

            while (1)
            {
                if (!ReadFile(fileHandle, tokenBuffer, 1, &bytesRead, NULL) || !bytesRead)
                    goto done;
                if (tokenBuffer[0] != '\t' && tokenBuffer[0] != ' ')
                    break;
            }
            SetFilePointer(fileHandle, -1, NULL, FILE_CURRENT);

            lineIndex = 0;
            while (1)
            {
                if (!ReadFile(fileHandle, &lineCursor[lineIndex + 1], 1, &bytesRead, NULL))
                    goto done;
                char readChar = lineCursor[++lineIndex];
                if (readChar == '\n' || readChar == ' ' || readChar == '\t' || bytesRead != 1)
                {
                    if (lineCursor[lineIndex] != '\n')
                    {
                        while (1)
                        {
                            if (ReadFile(fileHandle, &discardChar, 1, &bytesRead, NULL) != 1)
                                break;
                            if (bytesRead != 1 || discardChar == '\n')
                                break;
                        }
                    }
                    if (lineCursor[lineIndex] == '\n')
                        lineCursor[lineIndex - 1] = 0;
                    else if (bytesRead == 1)
                        lineCursor[lineIndex] = 0;

                    switch (currentKey)
                    {
                        case 0:
                            periodIndex = (int)strtoul(tokenBuffer, &endPtr, 0);
                            break;
                        case 1:
                            m_presets[periodIndex].m_angle = (float)strtoul(tokenBuffer, &endPtr, 0) * 24.0f;
                            m_presets[periodIndex].m_angle =
                                (float)(strtod(endPtr + 1, &endPtr) + m_presets[periodIndex].m_angle);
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
                            strcat(m_presets[periodIndex].m_textureSun, tokenBuffer);
                            break;
                        case 27:
                            strcat(m_presets[periodIndex].m_textureMoon, tokenBuffer);
                            break;
                        case 28:
                            strcat(m_presets[periodIndex].m_textureSky, tokenBuffer);
                            break;
                        case 29:
                            strcat(m_presets[periodIndex].m_textureSea, tokenBuffer);
                            break;
                        default:
                            break;
                    }
                    break;
                }
            }
        }
done:
        m_count = periodIndex + 1;
        CloseHandle(fileHandle);
    }
}
