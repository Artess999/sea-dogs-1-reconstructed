#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "SUN.h"

// BSS data.
static dword g_funderTime;
static char g_defaultTexture[] = "";



static inline void ColorToVec(long color, SUN_VEC3 & out)
{
    out.x = (float)((color >> 16) & 0xFF) * 0.0039215689f;
    out.y = (float)((color >> 8) & 0xFF) * 0.0039215689f;
    out.z = (float)(color & 0xFF) * 0.0039215689f;
}

__declspec(dllexport) Entity * CreateEntity()
{
    return new SUN;
}

dword SUN::Init(void * api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_renderer = (SERVICE *)m_api->v59(m_api->v50(2));

    if (!m_renderer)
        return 0;

    m_service3 = (SERVICE *)m_api->v59(m_api->v50(3));

    if (!m_service3)
        return 0;

    m_coordinator = 0;

    long link = (long)m_api->v42("coordinator", "coordinator");

    if (link >= 0)
        m_coordinator = (SUN_COORD *)m_api->v40((dword)link);

    m_0C = 1;
    m_angle = 0.78539819f;
    m_time = 0.0f;
    unk_11BCC = -0.0000005f;
    m_fade = 10.0f;

    LoadWeatherIni();

    m_time = -m_presets[m_presetIndex].m_angle;
    m_counter = 0;
    return 1;
}

dword SUN::f4(dword a, dword b)
{
    (void)a;

    int index = m_presetIndex;
    SUN_PRESET * cur = &m_presets[index];

    long fogColor = cur->m_fogColor & 0xFFFFFF;
    int fogMax = (int)(float)cur->m_fogMax;
    float contrast = cur->m_contrast;
    float ambient = cur->m_ambient;
    float fogDensity = cur->m_fogDensity;
    SUN_VEC3 colorAmbient;
    ColorToVec(cur->m_ambientSpectrum, colorAmbient);
    float specular = cur->m_specular;
    SUN_VEC3 colorDirect;
    ColorToVec(cur->m_directSpectrum, colorDirect);
    int presetFlags = cur->m_flags;
    float moonAngle = cur->m_moonAngle;

    m_dayFlag = (((presetFlags >> 1) & 1) > 0.5f) ? 1 : 0;

    float cosAngle = (float)cos(m_angle);
    float sinAngle = (float)sin(m_angle);

    double phase = ((int)((float)(presetFlags & 1) + 0.5f) *
                    moonAngle - m_time + 12.0) *
                   0.2617993950843811;
    float phaseCos = (float)cos(phase);
    float phaseNegSin = (float)(-sin(phase));
    float v14 = phaseCos * sinAngle;

    if (v14 < 0.0f)
        v14 = 0.0f;

    float v15 = phaseCos * cosAngle;
    float scale = contrast / (float)sqrt(v15 * v15 + v14 * v14 +
                                        phaseNegSin * phaseNegSin);
    float dx = scale * phaseNegSin;
    float dy = scale * v14;
    float dz = scale * v15;
    float len = (float)sqrt(dx * dx + dy * dy + dz * dz);
    float inv = 1.0f / len;
    SUN_VEC3 dir;
    dir.x = inv * dx;
    dir.y = inv * dy;
    dir.z = inv * dz;

    SUN_FACE face[3];
    char Buffer[256];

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
                m_coordinator->SetFloat(6, cur->m_seaSpeed);
            if (m_flags & 0x200)
                m_coordinator->SetFloat(7, cur->m_seaAmplitude);
            if (m_flags & 0x400)
                m_coordinator->SetFloat(8, cur->m_waterTransparency);
            if (m_flags & 0x800)
                m_coordinator->SetInt(3, (dword)cur->m_seaFrequency);

            m_coordinator->SetInt(4, (dword)cur->m_skyColor);
            m_coordinator->SetInt(5, (dword)cur->m_skySpecular);
            m_coordinator->SetInt(6, (dword)(int)cur->m_skyBrightArea);

            float wind = ((float)rand() * 0.0000061037022f + 0.9f) *
                         cur->m_windSpeed;
            m_coordinator->SetFloat(0, wind);
        }

        long skyHandle = (long)m_api->v42("sky", 0);

        if (skyHandle != -1)
        {
            (VAPI_EVENT_OF(m_api))(m_api, 0x0E, skyHandle & 0xFFFF, 0,
                "ffllllffff",
                cur->m_skyTile,
                cur->m_skySpeed,
                ((-1 - cur->m_skyFogNear) << 24),
                cur->m_skySpecular & 0xFFFFFF,
                ((-1 - cur->m_skyFogFar) << 24),
                cur->m_skyColor & 0xFFFFFF,
                dir.x, dir.y, dir.z,
                cur->m_skyBrightArea);
        }

        m_textureSun = m_renderer->v06(cur->m_textureSun);
        m_textureMoon = m_renderer->v06(cur->m_textureMoon);

        SUN_SKY * sky = (SUN_SKY *)m_api->v40(
            m_api->v42("sky", 0));

        if (sky)
            sky->m_texture = m_renderer->v06(cur->m_textureSky);

        SUN_SEA * sea = (SUN_SEA *)m_api->v40(
            m_api->v42("sea", 0));

        if (sea)
            sea->s12((dword)m_renderer->v06(cur->m_textureSea));

        m_fade = 0.0f;
    }

    m_api->v75(m_api->v73(b));

    double lightPhase = (12.0 - m_time) * 0.2617993950843811;
    float lightCos = (float)cos(lightPhase);
    float lightSin = (float)sin(lightPhase);
    float lightNegSin = -lightSin;
    float lightYS = lightSin * sinAngle;
    float lightYC = lightCos * sinAngle;
    float lightXS = lightSin * cosAngle;
    float lightNegSinA = -sinAngle;
    float lightXC = lightCos * cosAngle;

    m_sunSize = cur->m_sunSize;

    long lflareHandle = (long)m_api->v42("l_flare", 0);

    if (lflareHandle != -1)
    {
        (VAPI_EVENT_OF(m_api))(m_api, 0x0E, lflareHandle & 0xFFFF, 0,
            "lfff",
            1,
            lightNegSin * 99999.0f,
            lightYC * 99999.0f,
            lightXC * 99999.0f);
    }

    m_renderer->v27(0x13, 0x0A);
    m_renderer->v27(0x14, 2);
    m_renderer->v27(0x1B, 1);

    int shade = 128 - (int)(lightYC * -25499744.0f / m_sunSize);

    if (shade >= 0)
    {
        if (shade > 255)
            shade = 255;
    }
    else
    {
        shade = 0;
    }

    dword sunColor = shade | ((shade | (shade << 8)) << 8);

    if (sunColor)
    {
        float negSize = -m_sunSize;
        float posSize = m_sunSize;
        float offsetX = lightNegSin * 99999.0f;
        float offsetY = lightYC * 99999.0f;
        float offsetZ = lightXC * 99999.0f;

        face[0].color = sunColor;
        face[0].back = 0xFF000000;
        face[0].tw = 0.0f;
        face[0].th = 0.0f;
        face[1].color = sunColor;
        face[1].back = 0xFF000000;
        face[1].tw = 0.0f;
        face[1].th = 1.0f;
        face[2].color = sunColor;
        face[2].back = 0xFF000000;
        face[2].tw = 1.0f;
        face[2].th = 0.0f;

        face[0].x = negSize * lightCos + offsetX;
        face[0].y = posSize * cosAngle + negSize * lightYS + offsetY;
        face[0].z = posSize * lightNegSinA + negSize * lightXS + offsetZ;

        float size = m_sunSize;
        face[1].x = size * lightCos + offsetX;
        face[1].y = size * cosAngle + size * lightYS + offsetY;
        face[1].z = size * lightNegSinA + size * lightXS + offsetZ;

        face[2].x = negSize * lightCos + offsetX;
        face[2].y = negSize * cosAngle + negSize * lightYS + offsetY;
        face[2].z = negSize * lightNegSinA + negSize * lightXS + offsetZ;

        m_renderer->v10((dword)m_textureSun, &face[0], 0);

        float size2 = m_sunSize;
        face[0].color = sunColor;
        face[0].back = 0xFF000000;
        face[0].tw = 1.0f;
        face[0].th = 1.0f;
        face[0].x = size2 * lightCos + offsetX;
        face[0].y = -size2 * cosAngle + size2 * lightYS + offsetY;
        face[0].z = -size2 * lightNegSinA + size2 * lightXS + offsetZ;

        m_renderer->v10((dword)m_textureSun, &face[0], 0);
    }

    double moonPhase = (moonAngle - m_time + 12.0) * 0.2617993950843811;
    float moonPhaseCos = (float)cos(moonPhase);
    float moonPhaseSin = (float)sin(moonPhase);
    float moonCosAngle = (float)cos(m_angle);
    float moonSinAngle = (float)sin(m_angle);
    float moonLat = moonPhaseSin * moonSinAngle;
    float moonY = moonPhaseCos * moonSinAngle;
    float moonLon = moonPhaseSin * moonCosAngle;
    float moonNegSin = -moonSinAngle;

    m_moonSize = cur->m_moonSize;

    int moonShade = 128 - (int)(moonY * -25499744.0f / cur->m_moonSize);

    if (moonShade >= 0)
    {
        if (moonShade > 255)
            moonShade = 255;
    }
    else
    {
        moonShade = 0;
    }

    dword moonColor = moonShade | ((moonShade | (moonShade << 8)) << 8);

    if (moonColor)
    {
        float negSize = -cur->m_moonSize;
        float posSize = cur->m_moonSize;
        float negPhaseSin = -moonPhaseSin;
        float offsetX = negPhaseSin * 99999.0f;
        float offsetY = moonY * 99999.0f;
        float offsetZ = moonPhaseCos * moonCosAngle * 99999.0f;

        face[0].color = moonColor;
        face[0].back = 0xFF000000;
        face[0].tw = 0.0f;
        face[0].th = 0.0f;
        face[1].color = moonColor;
        face[1].back = 0xFF000000;
        face[1].tw = 0.0f;
        face[1].th = 1.0f;
        face[2].color = moonColor;
        face[2].back = 0xFF000000;
        face[2].tw = 1.0f;
        face[2].th = 0.0f;

        face[0].x = negSize * moonPhaseCos + offsetX;
        face[0].y = posSize * moonCosAngle + negSize * moonLat + offsetY;
        face[0].z = posSize * moonNegSin + negSize * moonLon + offsetZ;

        float size = m_moonSize;
        face[1].x = size * moonPhaseCos + offsetX;
        face[1].y = size * moonCosAngle + size * moonLat + offsetY;
        face[1].z = size * moonNegSin + size * moonLon + offsetZ;

        float negSize2 = -m_moonSize;
        face[2].x = negSize2 * moonPhaseCos + offsetX;
        face[2].y = negSize2 * moonCosAngle + negSize2 * moonLat + offsetY;
        face[2].z = negSize2 * moonNegSin + negSize2 * moonLon + offsetZ;

        m_renderer->v10((dword)m_textureMoon, &face[0], 0);

        float size2 = m_moonSize;
        face[0].tw = 1.0f;
        face[0].th = 1.0f;
        face[0].color = moonColor;
        face[0].back = 0xFF000000;
        face[0].x = size2 * moonPhaseCos + offsetX;
        face[0].y = -size2 * moonCosAngle + size2 * moonLat + offsetY;
        face[0].z = -size2 * moonNegSin + size2 * moonLon + offsetZ;

        m_renderer->v10((dword)m_textureMoon, &face[0], 0);
    }

    m_renderer->v27(0x13, 2);
    m_renderer->v27(0x14, 1);
    m_renderer->v27(0x1B, 0);

    long day = (long)floor(m_time * -0.041666668f);
    sprintf(Buffer, "day:%lu, time:%f", day, -m_time - day * 24.0f);
    return 1;
}

dword SUN::Realize(dword delta)
{
    dword delay;
    float step;

    if (m_coordinator && (m_coordinator->GetInt(11) & 1) &&
        GetTickCount() > g_funderTime)
    {
        delay = (dword)(15000 * rand()) / 0x7FFF;
        g_funderTime = delay + GetTickCount() + 10000;
        m_service3->v01("funder", 0, 0);
    }

    step = delta * m_speed;
    step = step * 0.001f;
    step = step * 0.00027777778f;
    m_time = m_time - step;
    return 1;
}

void SUN::LoadWeatherIni()
{
    int period = 0;
    char String1[256];
    char Buffer[31];
    char * EndPtr;
    DWORD NumberOfBytesRead;
    int v33;
    HANDLE hFile;
    char v35;
    char * pLine;

    for (int i = 0; i < 64; ++i)
    {
        for (int j = 0; j < 4; ++j)
            strcpy(m_presets[i].m_textures[j], g_defaultTexture);
    }

    char keyNames[31][36] =
    {
        "__THE__NEXT__TIME__PERIOD__",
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
        "wind_speed"
    };

    hFile = CreateFileA("RESOURCE\\weather.ini", GENERIC_READ, FILE_SHARE_READ,
                        NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return;

    v33 = 0;
    ReadFile(hFile, Buffer, 1, &NumberOfBytesRead, NULL);
    if (Buffer[0] != '\n')
    {
        char * p = Buffer;
        do
        {
            ++p;
            ++v33;
            ReadFile(hFile, p, 1, &NumberOfBytesRead, NULL);
        } while (*p != '\n');
    }
    Buffer[v33 - 1] = 0;
    m_presetIndex = (int)strtoul(Buffer, &EndPtr, 0);

    int v12;
    int keyIndex;
    char * keyName;
    for (;;)
    {
        v12 = 0;
        memset(String1, 0, sizeof(String1));
        while (1)
        {
            if (!ReadFile(hFile, &String1[v12], 1, &NumberOfBytesRead, NULL) ||
                !NumberOfBytesRead)
                goto done;
            char c = String1[v12++];
            if (c == ' ' || c == '\t')
                break;
        }
        String1[v12 - 1] = 0;
        SetFilePointer(hFile, -1, NULL, FILE_CURRENT);

        keyIndex = 0;
        keyName = keyNames[0];
        while (lstrcmpiA(String1, keyName) != 0)
        {
            ++keyIndex;
            keyName += 36;
            if (keyIndex >= 31)
            {
                v33 = keyIndex;
                goto next_key;
            }
        }
        v33 = keyIndex;

        while (1)
        {
            if (!ReadFile(hFile, String1, 1, &NumberOfBytesRead, NULL) ||
                !NumberOfBytesRead)
                goto done;
            if (String1[0] != '\t' && String1[0] != ' ')
                break;
        }
        SetFilePointer(hFile, -1, NULL, FILE_CURRENT);

        pLine = String1;
        while (1)
        {
            if (!ReadFile(hFile, pLine, 1, &NumberOfBytesRead, NULL))
                goto done;
            char ch = *pLine;
            ++pLine;
            if (ch == '\n' || ch == ' ' || ch == '\t' ||
                NumberOfBytesRead != 1)
            {
                if (pLine[-1] != '\n')
                {
                    while (ReadFile(hFile, &v35, 1, &NumberOfBytesRead, NULL) &&
                           NumberOfBytesRead == 1 && v35 != '\n')
                        ;
                }
                if (pLine[-1] == '\n')
                    pLine[-2] = 0;
                else if (NumberOfBytesRead == 1)
                    pLine[-1] = 0;

                switch (v33)
                {
                case 0:
                    period = (int)strtoul(String1, &EndPtr, 0);
                    m_presets[period].m_windSpeed = 1.0f;
                    break;
                case 1:
                    m_presets[period].m_angle =
                        (float)strtoul(String1, &EndPtr, 0) * 24.0f;
                    m_presets[period].m_angle =
                        (float)(strtod(EndPtr + 1, &EndPtr) +
                                m_presets[period].m_angle);
                    break;
                case 2:
                    m_presets[period].m_fogColor =
                        (dword)strtoul(String1, &EndPtr, 0) << 16;
                    m_presets[period].m_fogColor |=
                        (dword)strtoul(EndPtr + 1, &EndPtr, 0) << 8;
                    m_presets[period].m_fogColor |=
                        (dword)strtoul(EndPtr + 1, &EndPtr, 0);
                    break;
                case 3:
                    m_presets[period].m_fogMax =
                        (int)strtoul(String1, &EndPtr, 0);
                    break;
                case 4:
                    m_presets[period].m_fogDensity =
                        (float)strtod(String1, &EndPtr);
                    break;
                case 5:
                    m_presets[period].m_ambient =
                        (float)strtod(String1, &EndPtr);
                    break;
                case 6:
                    m_presets[period].m_ambientSpectrum =
                        (dword)strtoul(String1, &EndPtr, 0) << 16;
                    m_presets[period].m_ambientSpectrum |=
                        (dword)strtoul(EndPtr + 1, &EndPtr, 0) << 8;
                    m_presets[period].m_ambientSpectrum |=
                        (dword)strtoul(EndPtr + 1, &EndPtr, 0);
                    break;
                case 7:
                    m_presets[period].m_skyBrightArea =
                        (float)strtod(String1, &EndPtr);
                    break;
                case 8:
                    m_presets[period].m_directSpectrum =
                        (dword)strtoul(String1, &EndPtr, 0) << 16;
                    m_presets[period].m_directSpectrum |=
                        (dword)strtoul(EndPtr + 1, &EndPtr, 0) << 8;
                    m_presets[period].m_directSpectrum |=
                        (dword)strtoul(EndPtr + 1, &EndPtr, 0);
                    break;
                case 9:
                    m_presets[period].m_specular =
                        (float)strtod(String1, &EndPtr);
                    break;
                case 10:
                    m_presets[period].m_contrast =
                        (float)strtod(String1, &EndPtr);
                    break;
                case 11:
                    m_presets[period].m_skySpeed =
                        (float)strtod(String1, &EndPtr);
                    break;
                case 12:
                    m_presets[period].m_skyFogNear =
                        (int)strtoul(String1, &EndPtr, 0);
                    break;
                case 13:
                    m_presets[period].m_skySpecular =
                        (dword)strtoul(String1, &EndPtr, 0) << 16;
                    m_presets[period].m_skySpecular |=
                        (dword)strtoul(EndPtr + 1, &EndPtr, 0) << 8;
                    m_presets[period].m_skySpecular |=
                        (dword)strtoul(EndPtr + 1, &EndPtr, 0);
                    break;
                case 14:
                    m_presets[period].m_skyFogFar =
                        (int)strtoul(String1, &EndPtr, 0);
                    break;
                case 15:
                    m_presets[period].m_skyColor =
                        (dword)strtoul(String1, &EndPtr, 0) << 16;
                    m_presets[period].m_skyColor |=
                        (dword)strtoul(EndPtr + 1, &EndPtr, 0) << 8;
                    m_presets[period].m_skyColor |=
                        (dword)strtoul(EndPtr + 1, &EndPtr, 0);
                    break;
                case 16:
                    m_presets[period].m_skyTile =
                        (float)strtod(String1, &EndPtr);
                    break;
                case 17:
                    m_presets[period].m_seaSpeed =
                        (float)strtod(String1, &EndPtr);
                    break;
                case 18:
                    m_presets[period].m_seaAmplitude =
                        (float)strtod(String1, &EndPtr);
                    break;
                case 19:
                    m_presets[period].m_seaFrequency =
                        (int)strtoul(String1, &EndPtr, 0);
                    break;
                case 20:
                    m_presets[period].m_waterTransparency =
                        (float)strtod(String1, &EndPtr);
                    break;
                case 21:
                    m_presets[period].m_seaTile =
                        (float)strtod(String1, &EndPtr);
                    break;
                case 22:
                    m_presets[period].m_sunSize =
                        (float)strtod(String1, &EndPtr);
                    break;
                case 23:
                    m_presets[period].m_moonSize =
                        (float)strtod(String1, &EndPtr);
                    break;
                case 24:
                    m_presets[period].m_moonAngle =
                        (float)strtod(String1, &EndPtr);
                    break;
                case 25:
                    m_presets[period].m_flags =
                        (int)strtoul(String1, &EndPtr, 0);
                    break;
                case 26:
                    strcat(m_presets[period].m_textureSun, String1);
                    break;
                case 27:
                    strcat(m_presets[period].m_textureMoon, String1);
                    break;
                case 28:
                    strcat(m_presets[period].m_textureSky, String1);
                    break;
                case 29:
                    strcat(m_presets[period].m_textureSea, String1);
                    break;
                case 30:
                    m_presets[period].m_windSpeed =
                        (float)strtod(String1, &EndPtr);
                    break;
                default:
                    break;
                }
                break;
            }
        }
next_key:
        ;
    }
done:
    m_count = period + 1;
    CloseHandle(hFile);
}

void SUN::UpdateWeather()
{
    if ((long)m_api->v42("sea_sector", 0) > 0)
    {
        if (m_coordinator)
        {
            int flags = m_coordinator->GetInt(11);

            if (m_presets[m_presetIndex].m_seaAmplitude > 0.0006f)
            {
                flags &= ~2;

                if (!(rand() & 1) &&
                    m_presets[m_presetIndex].m_seaAmplitude < 0.001f)
                {
                    flags &= ~9;
                    m_coordinator->SetInt(11, (dword)flags);
                    return;
                }

                flags |= 1;

                if ((rand() & 7) != 0 ||
                    m_presets[m_presetIndex].m_seaAmplitude >= 0.001f)
                {
                    flags |= 8;
                    m_coordinator->SetInt(11, (dword)flags);
                    return;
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

dword SUN::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;

    switch (head.type)
    {
    case 14:
        {
            SUN_MESSAGE_STATE * state = (SUN_MESSAGE_STATE *)message;
            m_fade = 10.0f;
            m_time = -state->m_time;
            m_speed = state->m_speed;
            m_flags = state->m_flags;

            SUN_TIME_SOURCE * source = (SUN_TIME_SOURCE *)message;
            VAPI_DISPATCH_OBJECT * iface =
                (VAPI_DISPATCH_OBJECT *)m_api->v60((void *)-1);

            if (iface != 0)
                source = (SUN_TIME_SOURCE *)(VAPI_EVENT_OF(iface))(iface,
                                                                   0xBC5, 5,
                                                                   0, 0);

            if (source)
                m_time = -(source->m_wordE8 * 0.016666668f +
                           source->m_wordEC);

            int day = (int)ceil(m_presets[m_count - 1].m_angle *
                                0.041666668f);
            m_lastDay = day;
            float dayLength = day * 24.0f;

            if (-m_time >= dayLength)
            {
                float oldTime;

                do
                {
                    oldTime = m_time;
                    m_time = m_time + dayLength;

                    if (m_time == oldTime)
                        break;
                } while (-m_time >= dayLength);
            }

            int index = 0;
            int last = m_count - 1;
            float time = -m_time;

            if (last > 0)
            {
                SUN_PRESET * p = &m_presets[1];

                while (time < p[-1].m_angle || time >= p->m_angle)
                {
                    ++index;
                    ++p;

                    if (index >= last)
                    {
                        m_presetIndex = last;
                        UpdateWeather();
                        return 1;
                    }
                }

                last = index;
            }

            m_presetIndex = last;
            UpdateWeather();
            return 1;
        }

    case 13:
        {
            SUN_MESSAGE_STATE * state = (SUN_MESSAGE_STATE *)message;
            m_fade = 10.0f;
            m_time = -state->m_time;
            m_speed = state->m_speed;
            m_flags = state->m_flags;

            int day = (int)ceil(m_presets[m_count - 1].m_angle *
                                0.041666668f);
            m_lastDay = day;
            float dayLength = day * 24.0f;

            if (-m_time >= dayLength)
            {
                do
                {
                    m_time = m_time + dayLength;
                } while (-m_time >= dayLength);
            }

            int index = 0;
            int last = m_count - 1;
            float time = -m_time;

            if (last > 0)
            {
                SUN_PRESET * p = &m_presets[1];

                while (time < p[-1].m_angle || time >= p->m_angle)
                {
                    ++index;
                    ++p;

                    if (index >= last)
                    {
                        m_presetIndex = last;
                        return 1;
                    }
                }

                last = index;
            }

            m_presetIndex = last;
            return 1;
        }

    default:
        break;
    }

    return 1;
}
