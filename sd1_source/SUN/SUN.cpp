#include <windows.h>
#include "engine_views.h"
#include "sea_entity.h"
#include "face.h"
#include "cvector.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "player_types.h"
#include "sky/sky.h"
#include "SUN.h"
#include "message_cursor.h"

static dword g_funderTime;
static char g_defaultTexture[] = "";

static inline CVECTOR ColorToVec(long color)
{
    CVECTOR colorVec;
    colorVec.x = (float)((color >> 16) & 0xFF) * 0.0039215689f;
    colorVec.y = (float)((color >> 8) & 0xFF) * 0.0039215689f;
    colorVec.z = (float)(color & 0xFF) * 0.0039215689f;
    return colorVec;
}

__declspec(dllexport) Entity *CreateEntity()
{
    return new SUN;
}

BOOL SUN::Init(void *api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_renderer = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);

    if (!m_renderer)
        return 0;

    m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);

    if (!m_soundService)
        return 0;

    m_coordinator = 0;

    long coordinatorLink = (long)m_api->FindEntityByName("coordinator", "coordinator");

    if (coordinatorLink >= 0)
        m_coordinator = (COORDINATOR *)m_api->GetEntity((dword)coordinatorLink);

    m_visible = 1;
    m_angle = 0.78539819f;
    m_time = 0.0f;
    unk_11BCC = -0.0000005f;
    m_fade = 10.0f;

    LoadWeatherIni();

    m_time = -m_presets[m_presetIndex].m_angle;
    m_counter = 0;
    return 1;
}

long SUN::Realize(dword, long viewIndex)
{

    int presetIndex = m_presetIndex;
    SUN_PRESET *preset = &m_presets[presetIndex];
    int fogMax = FloatToInt(preset->m_fogMax);
    float contrast = preset->m_contrast;
    long fogColor = preset->m_fogColor & 0xFFFFFF;
    float ambient = preset->m_ambient;
    float fogDensity = preset->m_fogDensity;
    CVECTOR colorAmbient = ColorToVec(preset->m_ambientSpectrum);
    float cosAngle = (float)cos(m_angle);
    float specular = preset->m_specular;
    int presetFlags = preset->m_flags;
    CVECTOR colorDirect = ColorToVec(preset->m_directSpectrum);
    float sinAngle = (float)sin(m_angle);
    float moonAngle = preset->m_moonAngle;
    m_dayFlag = (((presetFlags >> 1) & 1) > 0.5f) ? 1 : 0;
    double phase = ((int)((float)(presetFlags & 1) + 0.5f) * moonAngle - m_time + 12.0) * 0.2617993950843811;
    float phaseCos = (float)cos(phase);
    float phaseNegSin = (float)(-sin(phase));
    float phaseY = phaseCos * sinAngle;

    if (phaseY < 0.0f)
        phaseY = 0.0f;

    float phaseZ = phaseCos * cosAngle;
    float scale = contrast / (float)sqrt(phaseZ * phaseZ + phaseY * phaseY + phaseNegSin * phaseNegSin);
    CVECTOR dir;
    dir.x = scale * phaseNegSin;
    dir.y = scale * phaseY;
    dir.z = scale * phaseZ;
    float length = (float)sqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    float invLength = 1.0f / length;
    dir.x = invLength * dir.x;
    dir.y = invLength * dir.y;
    dir.z = invLength * dir.z;

    TEXTURED_VERTEX3 billboardFaces[3];
    char debugText[256];

    if (fabs(-m_fade) > 0.03125)
    {
        if (m_coordinator)
        {
            if (m_flags & 1)
                m_coordinator->SetFloat(2, ambient);
            if (m_flags & 2)
                m_coordinator->SetVec3(0, &colorDirect);
            if (m_flags & 4)
                m_coordinator->SetFloat(3, fogDensity);
            if (m_flags & 8)
                m_coordinator->SetInt(0, fogMax);
            if (m_flags & 0x10)
                m_coordinator->SetVec3(1, &dir);
            if (m_flags & 0x20)
                m_coordinator->SetInt(2, (dword)fogColor);
            if (m_flags & 0x40)
                m_coordinator->SetVec3(2, &colorAmbient);
            if (m_flags & 0x80)
                m_coordinator->SetFloat(4, specular);

            m_coordinator->SetInt(1, m_counter);
            ++m_counter;

            if (m_flags & 0x100)
                m_coordinator->SetFloat(6, preset->m_seaSpeed);
            if (m_flags & 0x200)
                m_coordinator->SetFloat(7, preset->m_seaAmplitude);
            if (m_flags & 0x400)
                m_coordinator->SetFloat(8, preset->m_waterTransparency);
            if (m_flags & 0x800)
                m_coordinator->SetInt(3, (dword)preset->m_seaFrequency);

            m_coordinator->SetInt(4, (dword)preset->m_skyColor);
            m_coordinator->SetInt(5, (dword)preset->m_skySpecular);
            m_coordinator->SetInt(6, TruncToDword(preset->m_skyBrightArea));

            m_coordinator->SetFloat(0, ((float)rand() * 0.0000061037022f + 0.9f) * preset->m_windSpeed);
        }

        long skyHandle = (long)m_api->FindEntityByName("sky", 0);

        if (skyHandle != -1)
        {
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_DATA, skyHandle & 0xFFFF, 0, "ffllllffff",
                                          preset->m_skyTile, preset->m_skySpeed, ((-1 - preset->m_skyFogNear) << 24),
                                          preset->m_skySpecular & 0xFFFFFF, ((-1 - preset->m_skyFogFar) << 24),
                                          preset->m_skyColor & 0xFFFFFF, dir.x, dir.y, dir.z, preset->m_skyBrightArea);
        }

        m_textureSun = m_renderer->LoadTextureResource((dword)preset->m_textureSun);
        m_textureMoon = m_renderer->LoadTextureResource((dword)preset->m_textureMoon);

        SKY *sky = (SKY *)m_api->GetEntity(m_api->FindEntityByName("sky", 0));

        if (sky)
            sky->m_texture = m_renderer->LoadTextureResource((dword)preset->m_textureSky);

        SEA *sea = (SEA *)m_api->GetEntity(m_api->FindEntityByName("sea", 0));

        if (sea)
            sea->SetSaved((dword)m_renderer->LoadTextureResource((dword)preset->m_textureSea));

        m_fade = 0.0f;
    }

    m_api->GetCamera(m_api->GetCameraSlotByIndex(viewIndex));

    double lightPhase = (12.0 - m_time) * 0.2617993950843811;
    float lightCos = (float)cos(lightPhase);
    float lightSin = (float)sin(lightPhase);
    float lightNegSin = -lightSin;
    float lightYS = lightSin * sinAngle;
    float lightYC = lightCos * sinAngle;
    float lightNegSinA = -sinAngle;
    float lightXS = lightSin * cosAngle;
    float lightXC = lightCos * cosAngle;
    m_sunSize = preset->m_sunSize;

    long lflareHandle = (long)m_api->FindEntityByName("l_flare", 0);

    if (lflareHandle != -1)
    {
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_DATA, lflareHandle & 0xFFFF, 0, "lfff", 1,
                                      lightNegSin * 99999.0f, lightYC * 99999.0f, lightXC * 99999.0f);
    }

    m_renderer->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_INVDESTCOLOR);
    m_renderer->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);
    m_renderer->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);

    int sunShade = 128 - (int)(lightYC * -25499744.0f / m_sunSize);

    if (sunShade < 0)
    {
        sunShade = 0;
    }
    else if (sunShade > 255)
    {
        sunShade = 255;
    }

    dword sunColor = sunShade | ((sunShade | (sunShade << 8)) << 8);

    if (sunColor)
    {
        float posSize = m_sunSize;
        billboardFaces[0].tw = 0.0f;
        billboardFaces[0].th = 0.0f;
        billboardFaces[0].color = sunColor;
        billboardFaces[0].back = 0xFF000000;
        billboardFaces[1].tw = 0.0f;
        billboardFaces[1].th = 1.0f;
        billboardFaces[1].color = sunColor;
        billboardFaces[1].back = 0xFF000000;
        billboardFaces[2].tw = 1.0f;
        billboardFaces[2].th = 0.0f;
        billboardFaces[2].color = sunColor;
        billboardFaces[2].back = 0xFF000000;
        billboardFaces[0].x = (-m_sunSize) * lightCos + (lightNegSin * 99999.0f);
        billboardFaces[0].y = (-m_sunSize) * lightYS + posSize * cosAngle + (lightYC * 99999.0f);
        billboardFaces[0].z = (-m_sunSize) * lightXS + posSize * lightNegSinA + (lightXC * 99999.0f);
        float size = m_sunSize;
        billboardFaces[1].x = size * lightCos + (lightNegSin * 99999.0f);
        billboardFaces[1].y = size * lightYS + size * cosAngle + (lightYC * 99999.0f);
        billboardFaces[1].z = size * lightXS + size * lightNegSinA + (lightXC * 99999.0f);
        float negSize2 = -m_sunSize;
        billboardFaces[2].x = negSize2 * lightCos + (lightNegSin * 99999.0f);
        billboardFaces[2].y = negSize2 * lightYS + (-m_sunSize) * cosAngle + (lightYC * 99999.0f);
        billboardFaces[2].z = negSize2 * lightXS + (-m_sunSize) * lightNegSinA + (lightXC * 99999.0f);
        m_renderer->DrawClippedPolygon((dword)m_textureSun, (dword)&billboardFaces[0], 0);

        float positiveSize = m_sunSize;
        billboardFaces[0].tw = 1.0f;
        billboardFaces[0].th = 1.0f;
        billboardFaces[0].color = sunColor;
        billboardFaces[0].back = 0xFF000000;
        billboardFaces[0].x = positiveSize * lightCos + (lightNegSin * 99999.0f);
        billboardFaces[0].y = positiveSize * lightYS + negSize2 * cosAngle + (lightYC * 99999.0f);
        billboardFaces[0].z = positiveSize * lightXS + negSize2 * lightNegSinA + (lightXC * 99999.0f);

        m_renderer->DrawClippedPolygon((dword)m_textureSun, (dword)&billboardFaces[0], 0);
    }

    double moonPhase = (moonAngle - m_time + 12.0) * 0.2617993950843811;
    float moonPhaseCos = (float)cos(moonPhase);
    float moonPhaseSin = (float)sin(moonPhase);
    float moonCosAngle = (float)cos(m_angle);
    float moonSinAngle = (float)sin(m_angle);
    float moonNegSin = -moonSinAngle;
    float moonLat = moonPhaseSin * moonSinAngle;
    float moonY = moonPhaseCos * moonSinAngle;
    float moonLon = moonPhaseSin * moonCosAngle;
    float negPhaseSin = -moonPhaseSin;
    m_moonSize = preset->m_moonSize;
    float size = m_moonSize;

    int moonShade = 128 - (int)(moonY * -25499744.0f / m_moonSize);

    if (moonShade < 0)
    {
        moonShade = 0;
    }
    else if (moonShade > 255)
    {
        moonShade = 255;
    }

    dword moonColor = moonShade | ((moonShade | (moonShade << 8)) << 8);

    if (moonColor)
    {
        float negSize = -m_moonSize;
        float posSize = m_moonSize;
        billboardFaces[0].tw = 0.0f;
        billboardFaces[0].th = 0.0f;
        billboardFaces[0].color = moonColor;
        billboardFaces[0].back = 0xFF000000;
        billboardFaces[1].tw = 0.0f;
        billboardFaces[1].th = 1.0f;
        billboardFaces[1].color = moonColor;
        billboardFaces[1].back = 0xFF000000;
        billboardFaces[2].tw = 1.0f;
        billboardFaces[2].th = 0.0f;
        billboardFaces[2].color = moonColor;
        billboardFaces[2].back = 0xFF000000;
        billboardFaces[0].x = negSize * moonPhaseCos + (negPhaseSin * 99999.0f);
        billboardFaces[0].y = negSize * moonLat + posSize * moonCosAngle + (moonY * 99999.0f);
        billboardFaces[0].z = negSize * moonLon + posSize * moonNegSin + (moonPhaseCos * moonCosAngle * 99999.0f);
        billboardFaces[1].x = size * moonPhaseCos + (negPhaseSin * 99999.0f);
        billboardFaces[1].y = size * moonLat + size * moonCosAngle + (moonY * 99999.0f);
        billboardFaces[1].z = size * moonLon + size * moonNegSin + (moonPhaseCos * moonCosAngle * 99999.0f);
        billboardFaces[2].x = (-m_moonSize) * moonPhaseCos + (negPhaseSin * 99999.0f);
        billboardFaces[2].y = (-m_moonSize) * moonLat + negSize * moonCosAngle + (moonY * 99999.0f);
        billboardFaces[2].z = (-m_moonSize) * moonLon + negSize * moonNegSin + (moonPhaseCos * moonCosAngle * 99999.0f);

        m_renderer->DrawClippedPolygon((dword)m_textureMoon, (dword)&billboardFaces[0], 0);

        float positiveSize = m_moonSize;
        billboardFaces[0].tw = 1.0f;
        billboardFaces[0].th = 1.0f;
        billboardFaces[0].color = moonColor;
        billboardFaces[0].back = 0xFF000000;
        billboardFaces[0].x = positiveSize * moonPhaseCos + (negPhaseSin * 99999.0f);
        billboardFaces[0].y = positiveSize * moonLat + (-m_moonSize) * moonCosAngle + (moonY * 99999.0f);
        billboardFaces[0].z =
            positiveSize * moonLon + (-m_moonSize) * moonNegSin + (moonPhaseCos * moonCosAngle * 99999.0f);

        m_renderer->DrawClippedPolygon((dword)m_textureMoon, (dword)&billboardFaces[0], 0);
    }

    m_renderer->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ONE);
    m_renderer->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ZERO);
    m_renderer->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);

    long day = (long)floor(m_time * -0.041666668f);
    sprintf(debugText, "day:%lu, time:%f", day, -m_time - day * 24.0f);
    return 1;
}

long SUN::Execute(dword delta)
{
    float timeStep;

    if (m_coordinator && (m_coordinator->GetInt(11) & 1) && GetTickCount() > g_funderTime)
    {
        g_funderTime = (dword)(15000 * rand()) / 0x7FFF + GetTickCount() + 10000;
        m_soundService->PlaySoundByName("funder", 0, 0);
    }

    timeStep = delta * m_speed;
    timeStep = timeStep * 0.001f;
    timeStep = timeStep * 0.00027777778f;
    m_time = m_time - timeStep;
    return 1;
}

void SUN::LoadWeatherIni()
{
    int periodIndex = 0;
    char inputBuffer[256];
    char indexBuffer[31];
    char *endPtr;
    DWORD bytesRead;
    int keyIndex;
    HANDLE fileHandle;
    char trailingChar;
    char *lineCursor;
    int lineIndex;

    for (int presetIndex = 0; presetIndex < (int)(SUN_PRESET_COUNT); ++presetIndex)
    {
        for (int textureIndex = 0; textureIndex < WEATHER_TEXTURE_COUNT; ++textureIndex)
            strcpy(m_presets[presetIndex].m_textures[textureIndex], g_defaultTexture);
    }

    char keyNames[SUN_KEY_NAME_COUNT][SUN_KEY_NAME_CAPACITY] = {"__THE__NEXT__TIME__PERIOD__",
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
    if (fileHandle == INVALID_HANDLE_VALUE)
        return;

    keyIndex = 0;
    ReadFile(fileHandle, indexBuffer, sizeof(indexBuffer[0]), &bytesRead, NULL);
    if (indexBuffer[0] != '\n')
    {
        char *cursor = indexBuffer;
        do
        {
            ++cursor;
            ++keyIndex;
            ReadFile(fileHandle, cursor, sizeof(*cursor), &bytesRead, NULL);
        } while (*cursor != '\n');
    }
    indexBuffer[keyIndex - 1] = 0;
    m_presetIndex = (int)strtoul(indexBuffer, &endPtr, 0);

    int keyLength;
    for (;;)
    {
        lineCursor = inputBuffer - 1;
        keyLength = 0;
        memset(inputBuffer, 0, sizeof(inputBuffer));
        while (1)
        {
            if (!ReadFile(fileHandle, &inputBuffer[keyLength], sizeof(inputBuffer[0]), &bytesRead, NULL) || !bytesRead)
                goto done;
            char inputChar = inputBuffer[keyLength++];
            if (inputChar == ' ' || inputChar == '\t')
                break;
        }
        inputBuffer[keyLength - 1] = 0;
        SetFilePointer(fileHandle, -1, NULL, FILE_CURRENT);

        keyIndex = 0;
        while (lstrcmpiA(inputBuffer, keyNames[keyIndex]) != 0)
        {
            ++keyIndex;
            if (keyIndex >= SUN_KEY_NAME_COUNT)
                break;
        }
        if (keyIndex >= SUN_KEY_NAME_COUNT)
            continue;

        while (1)
        {
            if (!ReadFile(fileHandle, inputBuffer, sizeof(inputBuffer[0]), &bytesRead, NULL) || !bytesRead)
                goto done;
            if (inputBuffer[0] != '\t' && inputBuffer[0] != ' ')
                break;
        }
        SetFilePointer(fileHandle, -1, NULL, FILE_CURRENT);

        lineIndex = 0;
        while (1)
        {
            if (!ReadFile(fileHandle, &lineCursor[lineIndex + 1], sizeof(lineCursor[0]), &bytesRead, NULL))
                goto done;
            char lineChar = lineCursor[++lineIndex];
            if (lineChar == '\n' || lineChar == ' ' || lineChar == '\t' || bytesRead != 1)
            {
                if (lineCursor[lineIndex] != '\n')
                {
                    while (1)
                    {
                        if (ReadFile(fileHandle, &trailingChar, sizeof(trailingChar), &bytesRead, NULL) != 1)
                            break;
                        if (bytesRead != 1 || trailingChar == '\n')
                            break;
                    }
                }
                if (lineCursor[lineIndex] == '\n')
                    lineCursor[lineIndex - 1] = 0;
                else if (bytesRead == 1)
                    lineCursor[lineIndex] = 0;

                switch (keyIndex)
                {
                    case 0:
                        periodIndex = (int)strtoul(inputBuffer, &endPtr, 0);
                        m_presets[periodIndex].m_windSpeed = 1.0f;
                        break;
                    case 1:
                        m_presets[periodIndex].m_angle = (float)strtoul(inputBuffer, &endPtr, 0) * 24.0f;
                        m_presets[periodIndex].m_angle =
                            (float)(strtod(endPtr + 1, &endPtr) + m_presets[periodIndex].m_angle);
                        break;
                    case 2:
                        m_presets[periodIndex].m_fogColor = (long)strtoul(inputBuffer, &endPtr, 0) << 16;
                        m_presets[periodIndex].m_fogColor |= (long)strtoul(endPtr + 1, &endPtr, 0) << 8;
                        m_presets[periodIndex].m_fogColor |= (long)strtoul(endPtr + 1, &endPtr, 0);
                        break;
                    case 3:
                        m_presets[periodIndex].m_fogMax = (int)strtoul(inputBuffer, &endPtr, 0);
                        break;
                    case 4:
                        m_presets[periodIndex].m_fogDensity = (float)strtod(inputBuffer, &endPtr);
                        break;
                    case 5:
                        m_presets[periodIndex].m_ambient = (float)strtod(inputBuffer, &endPtr);
                        break;
                    case 6:
                        m_presets[periodIndex].m_ambientSpectrum = (long)strtoul(inputBuffer, &endPtr, 0) << 16;
                        m_presets[periodIndex].m_ambientSpectrum |= (long)strtoul(endPtr + 1, &endPtr, 0) << 8;
                        m_presets[periodIndex].m_ambientSpectrum |= (long)strtoul(endPtr + 1, &endPtr, 0);
                        break;
                    case 7:
                        m_presets[periodIndex].m_skyBrightArea = (float)strtod(inputBuffer, &endPtr);
                        break;
                    case 8:
                        m_presets[periodIndex].m_directSpectrum = (long)strtoul(inputBuffer, &endPtr, 0) << 16;
                        m_presets[periodIndex].m_directSpectrum |= (long)strtoul(endPtr + 1, &endPtr, 0) << 8;
                        m_presets[periodIndex].m_directSpectrum |= (long)strtoul(endPtr + 1, &endPtr, 0);
                        break;
                    case 9:
                        m_presets[periodIndex].m_specular = (float)strtod(inputBuffer, &endPtr);
                        break;
                    case 10:
                        m_presets[periodIndex].m_contrast = (float)strtod(inputBuffer, &endPtr);
                        break;
                    case 11:
                        m_presets[periodIndex].m_skySpeed = (float)strtod(inputBuffer, &endPtr);
                        break;
                    case 12:
                        m_presets[periodIndex].m_skyFogNear = (int)strtoul(inputBuffer, &endPtr, 0);
                        break;
                    case 13:
                        m_presets[periodIndex].m_skySpecular = (long)strtoul(inputBuffer, &endPtr, 0) << 16;
                        m_presets[periodIndex].m_skySpecular |= (long)strtoul(endPtr + 1, &endPtr, 0) << 8;
                        m_presets[periodIndex].m_skySpecular |= (long)strtoul(endPtr + 1, &endPtr, 0);
                        break;
                    case 14:
                        m_presets[periodIndex].m_skyFogFar = (int)strtoul(inputBuffer, &endPtr, 0);
                        break;
                    case 15:
                        m_presets[periodIndex].m_skyColor = (long)strtoul(inputBuffer, &endPtr, 0) << 16;
                        m_presets[periodIndex].m_skyColor |= (long)strtoul(endPtr + 1, &endPtr, 0) << 8;
                        m_presets[periodIndex].m_skyColor |= (long)strtoul(endPtr + 1, &endPtr, 0);
                        break;
                    case 16:
                        m_presets[periodIndex].m_skyTile = (float)strtod(inputBuffer, &endPtr);
                        break;
                    case 17:
                        m_presets[periodIndex].m_seaSpeed = (float)strtod(inputBuffer, &endPtr);
                        break;
                    case 18:
                        m_presets[periodIndex].m_seaAmplitude = (float)strtod(inputBuffer, &endPtr);
                        break;
                    case 19:
                        m_presets[periodIndex].m_seaFrequency = (int)strtoul(inputBuffer, &endPtr, 0);
                        break;
                    case 20:
                        m_presets[periodIndex].m_waterTransparency = (float)strtod(inputBuffer, &endPtr);
                        break;
                    case 21:
                        m_presets[periodIndex].m_seaTile = (float)strtod(inputBuffer, &endPtr);
                        break;
                    case 22:
                        m_presets[periodIndex].m_sunSize = (float)strtod(inputBuffer, &endPtr);
                        break;
                    case 23:
                        m_presets[periodIndex].m_moonSize = (float)strtod(inputBuffer, &endPtr);
                        break;
                    case 24:
                        m_presets[periodIndex].m_moonAngle = (float)strtod(inputBuffer, &endPtr);
                        break;
                    case 25:
                        m_presets[periodIndex].m_flags = (int)strtoul(inputBuffer, &endPtr, 0);
                        break;
                    case 26:
                        strcat(m_presets[periodIndex].m_textureSun, inputBuffer);
                        break;
                    case 27:
                        strcat(m_presets[periodIndex].m_textureMoon, inputBuffer);
                        break;
                    case 28:
                        strcat(m_presets[periodIndex].m_textureSky, inputBuffer);
                        break;
                    case 29:
                        strcat(m_presets[periodIndex].m_textureSea, inputBuffer);
                        break;
                    case 30:
                        m_presets[periodIndex].m_windSpeed = (float)strtod(inputBuffer, &endPtr);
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

void SUN::UpdateWeather()
{
    if ((long)m_api->FindEntityByName("sea_sector", 0) > 0)
    {
        if (m_coordinator)
        {
            int flags = m_coordinator->GetInt(11);

            if (m_presets[m_presetIndex].m_seaAmplitude > 0.0006f)
            {
                flags &= ~2;

                if (!(rand() & 1) && m_presets[m_presetIndex].m_seaAmplitude < 0.001f)
                {
                    flags &= ~9;
                }
                else
                {
                    flags |= 1;

                    if ((rand() & 7) != 0 || m_presets[m_presetIndex].m_seaAmplitude >= 0.001f)
                        flags |= 8;
                }
            }
            else
            {
                flags = (flags & ~9) | 2;
            }

            m_coordinator->SetInt(11, (dword)flags);
        }
    }
}

long SUN::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD messageHead = ((MESSAGE_CURSOR *)pData)->head;

    switch (messageHead.type)
    {
        case MSG_ENGINE_SET_DATA:
        {
            SUN_MESSAGE_FIELD *messageFields = (SUN_MESSAGE_FIELD *)&((MESSAGE_CURSOR *)pData)->payload.word.firstWord;
            m_fade = 10.0f;
            m_time = -messageFields[0].m_float;
            ++messageFields;
            m_speed = messageFields[0].m_float;
            m_flags = messageFields[1].m_dword;

            VAPI *iface = (VAPI *)m_api->GetCoreInterface(-1);
            PLAYER *player;

            if (iface)
                player = (PLAYER *)(VAPI_SEND_MESSAGE_OF(iface))(iface, MSG_CORE_GET_PLAYER, 5, 0, 0);
            else
                player = (PLAYER *)pData;

            if (player != 0)
                m_time = -(player->m_date.m_time.GetMinute() * 0.016666668f + player->m_date.m_time.GetHour());

            m_cycleDays = (int)ceil(m_presets[m_count - 1].m_angle * 0.041666668f);

            while (-m_time >= m_cycleDays * 24.0f)
            {
                double oldTime = m_time;
                float newTime = m_time + m_cycleDays * 24.0f;
                m_time = newTime;

                if (newTime == oldTime)
                    break;
            }

            int presetIndex = 0;
            int lastIndex = m_count - 1;
            float currentTime = -m_time;

            if (lastIndex > 0)
            {
                SUN_PRESET *preset = &m_presets[1];

                while (1)
                {
                    if (currentTime >= preset[-1].m_angle && currentTime < preset->m_angle)
                        break;

                    ++presetIndex;
                    ++preset;

                    if (presetIndex >= lastIndex)
                    {
                        m_presetIndex = lastIndex;
                        UpdateWeather();
                        return 1;
                    }
                }

                lastIndex = presetIndex;
            }

            m_presetIndex = lastIndex;
            UpdateWeather();
            return 1;
        }

        case MSG_ENGINE_SET_PARAMETER:
        {
            SUN_MESSAGE_FIELD *messageFields = (SUN_MESSAGE_FIELD *)&((MESSAGE_CURSOR *)pData)->payload.word.firstWord;
            m_fade = 10.0f;
            m_time = -messageFields[0].m_float;
            ++messageFields;
            m_speed = messageFields[0].m_float;
            m_flags = messageFields[1].m_dword;

            m_cycleDays = (int)ceil(m_presets[m_count - 1].m_angle * 0.041666668f);

            if (-m_time >= m_cycleDays * 24.0f)
            {
                do
                {
                    m_time = m_time + m_cycleDays * 24.0f;
                } while (-m_time >= m_cycleDays * 24.0f);
            }

            int presetIndex = 0;
            int lastIndex = m_count - 1;
            float currentTime = -m_time;

            if (lastIndex > 0)
            {
                SUN_PRESET *preset = &m_presets[1];

                while (1)
                {
                    if (currentTime >= preset[-1].m_angle && currentTime < preset->m_angle)
                        break;

                    ++presetIndex;
                    ++preset;

                    if (presetIndex >= lastIndex)
                    {
                        m_presetIndex = lastIndex;
                        return 1;
                    }
                }

                lastIndex = presetIndex;
            }

            m_presetIndex = lastIndex;
            return 1;
        }

        default:
            break;
    }

    return 1;
}
