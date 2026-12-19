#include <windows.h>
#include "engine_views.h"
#include "vec3.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "CINEMASUN.h"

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

static inline void ColorToVec(long color, VEC3 * out)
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
    (void)lpReserved;
    if (fdwReason == DLL_PROCESS_ATTACH)
        g_hInstance = hinstDLL;
    return TRUE;
}

__declspec(dllexport) Entity * CreateEntity()
{
    return new CINEMASUN;
}

CINEMASUN::~CINEMASUN()
{
}

dword CINEMASUN::Init(void * api)
{
    g_cinemaSun = this;
    m_active = 0;
    m_api = (VAPI *)api;
    m_renderer = (SERVICE *)m_api->v59(m_api->v50(), 2);
    m_0C = 1;
    m_dayFlag = 1;
    m_9C = 0.0f;
    m_A0 = 0.785375f;
    m_A4 = 100.0f;
    m_7350 = 0;
    m_presetIndex = 9;
    LoadWeatherIni();
    return 1;
}

dword CINEMASUN::Realize(dword delta)
{
    (void)delta;
    return 1;
}

dword CINEMASUN::f5(dword a, dword b, dword c)
{
    (void)a;
    (void)b;
    (void)c;
    return 1;
}

dword CINEMASUN::f4(dword a, dword b)
{
    (void)a;
    (void)b;

    if (!m_active)
        return 0;

    m_renderer->v27(0x13, 0x0A);
    m_renderer->v27(0x14, 2);
    m_renderer->v27(0x1B, 1);

    long texture = m_dayFlag ? m_textureSun : m_textureMoon;
    m_renderer->v11(m_90, m_94, m_98, m_A4, (dword)texture,
                    0.0f, 1, 1, 0);

    m_renderer->v27(0x13, 2);
    m_renderer->v27(0x14, 1);
    m_renderer->v27(0x1B, 0);
    return 1;
}

dword CINEMASUN::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return -1;

    MESSAGE_HEAD head = message->head;

    switch (head.type)
    {
    case 0x4020:
        {
            MESSAGE_PAYLOAD_WORD * payload =
                (MESSAGE_PAYLOAD_WORD *)&message->reserved;
            int index = (int)payload->word0;
            if (index > 0 && index < m_count)
            {
                m_current = m_presets[index];
                m_presetIndex = index;
                Apply();
                return 1;
            }
        }
        break;

    case 0x0E:
        if (head.id == 0x13C)
        {
            CINEMASUN_MESSAGE_STATE * payload =
                (CINEMASUN_MESSAGE_STATE *)message;
            CINEMASUN_COMPACT_STATE * state = &payload->state;

            memset(&m_current, 0, sizeof(m_current));
            memcpy(&m_current, state, 0x128);
            for (int i = 0; i < 4; ++i)
                memcpy(m_current.m_textures[i], state->m_textures[i], 0x30);

            if (m_current.m_sunSize == 0.0f)
            {
                m_current = m_presets[9];
                m_presetIndex = 9;
                Apply();
                return 1;
            }

            m_A4 = m_current.m_sunSize;
            m_9C = m_current.unk_18;
            m_A0 = m_current.m_angle;
            if (m_A4 < 0.0f)
            {
                m_dayFlag = 0;
                m_A4 = m_A4 * -1.0f;
            }
            Apply();
            return 1;
        }
        else if (head.id == 0x58)
        {
            CINEMASUN_MESSAGE_SEA * payload =
                (CINEMASUN_MESSAGE_SEA *)&message->argument;
            m_current.m_seaAmplitude = payload->m_seaAmplitude;
            m_current.m_seaFrequency = payload->m_seaFrequency;
            m_current.m_waterTransparency = payload->m_waterTransparency;
            m_current.m_seaSpeed = payload->m_seaSpeed;
            m_current.m_seaTile = payload->m_seaTile;
            if (payload->m_textureSea[0])
                memcpy(m_current.m_textureSea, payload->m_textureSea, 0x30);
            Apply();
            return 1;
        }
        break;

    case 0x0D:
        {
            MESSAGE_PAYLOAD_FLOAT * payload =
                (MESSAGE_PAYLOAD_FLOAT *)&message->reserved;
            float value = payload->value;
            for (int i = 0; i < m_count - 1; ++i)
            {
                if (value >= m_presets[i].m_angle &&
                    value < m_presets[i + 1].m_angle)
                {
                    m_presetIndex = i;
                    m_current = m_presets[i];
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
    COORDINATOR_API * coord = (COORDINATOR_API *)m_api->v40(
        m_api->v42(g_coordinatorType, g_coordinatorClass));
    if (!coord)
        return;

    if (!m_current.m_textureSun[0] || !m_current.m_textureMoon[0] ||
        !m_current.m_textureSky[0] || !m_current.m_textureSea[0])
        return;

    VEC3 vec;
    ColorToVec(m_current.m_directSpectrum, &vec);
    coord->SetVec3(0, &vec);

    coord->SetFloat(3, m_current.m_fogDensity);
    coord->SetInt(0, m_current.m_fogMax);
    coord->SetFloat(2, m_current.m_ambient);

    float x = (float)sin(m_9C) * (float)cos(m_A0) * 1000.0f;
    m_90 = x;
    float y = (float)sin(m_A0) * 1000.0f;
    m_94 = y;
    float z = (float)cos(m_9C) * (float)cos(m_A0) * 1000.0f;
    m_98 = z;

    float len = (float)sqrt(x * x + y * y + z * z);
    float inv = 1.0f / len;
    VEC3 dir;
    dir.x = x * inv;
    dir.y = y * inv;
    dir.z = z * inv;
    coord->SetVec3(1, &dir);

    coord->SetInt(2, m_current.m_fogColor);

    ColorToVec(m_current.m_ambientSpectrum, &vec);
    coord->SetVec3(2, &vec);

    coord->SetFloat(4, m_current.m_specular);
    coord->SetInt(1, 0);
    coord->SetFloat(6, m_current.m_seaSpeed);
    coord->SetFloat(7, m_current.m_seaAmplitude);
    coord->SetFloat(8, m_current.m_waterTransparency);
    coord->SetInt(3, m_current.m_seaFrequency);
    coord->SetInt(4, m_current.m_skyColor);
    coord->SetInt(5, m_current.m_skySpecular);
    coord->SetInt(6, (int)m_current.m_skyBrightArea);

    long skyId = (long)m_api->v42(g_sky, 0);
    if (skyId != -1)
    {
        (VAPI_EVENT_OF(m_api))(m_api, 0x0E, skyId & 0xFFFF, 0,
            g_skyFormat,
            m_current.m_skyTile,
            m_current.m_skySpeed,
            ((-1 - m_current.m_skyFogNear) << 24),
            m_current.m_skySpecular,
            ((-1 - m_current.m_skyFogFar) << 24),
            m_current.m_skyColor,
            dir.x, dir.y, dir.z,
            m_current.m_skyBrightArea);
    }

    m_textureSun = (long)m_renderer->v06(m_current.m_textureSun);
    m_textureMoon = (long)m_renderer->v06(m_current.m_textureMoon);

    long skyHandle = (long)m_api->v42(g_skyAgain, 0);
    CINEMASUN_SKY * sky = (CINEMASUN_SKY *)m_api->v40(skyHandle);
    if (sky)
    {
        long handle = (long)m_renderer->v06(m_current.m_textureSky);
        if (handle >= 0)
            sky->m_texture = handle;
    }

    long seaHandle = (long)m_api->v42(g_sea, 0);
    SEA_SURFACE_API * sea = (SEA_SURFACE_API *)m_api->v40(seaHandle);
    if (sea)
    {
        long handle = (long)m_renderer->v06(m_current.m_textureSea);
        if (handle >= 0)
            sea->s12((dword)handle);
    }

    (VAPI_EVENT_OF(m_api))(m_api, 0x0E, seaHandle, 0,
        g_modelFormat,
        m_current.m_seaSpeed,
        m_current.m_seaAmplitude,
        m_current.m_seaTile,
        m_current.m_waterTransparency,
        m_current.m_seaFrequency,
        (long)m_api->v42(g_model, 0),
        m_90, m_94, m_98,
        m_current.m_ambient);

    m_active = 1;
}

void CINEMASUN::LoadWeatherIni()
{
    int period = 0;
    char String1[256];
    char Buffer[32];
    char * EndPtr;
    DWORD NumberOfBytesRead;
    int v33;
    HANDLE hFile;
    char v35;
    char * pLine;

    for (int i = 0; i < 25; ++i)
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

    hFile = CreateFileA(g_weatherIni, GENERIC_READ, FILE_SHARE_READ, NULL,
                        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile != INVALID_HANDLE_VALUE)
    {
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

        int v12;
        int keyIndex;
        char * keyName;
        for (;;)
        {
            v12 = 0;
            memset(String1, 0, sizeof(String1));
            while (1)
            {
                if (!ReadFile(hFile, &String1[v12], 1, &NumberOfBytesRead,
                              NULL) || !NumberOfBytesRead)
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
                    break;
            }
            v33 = keyIndex;
            if (keyIndex >= 31)
                continue;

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
                        while (ReadFile(hFile, &v35, 1, &NumberOfBytesRead,
                                        NULL) &&
                               NumberOfBytesRead == 1 && v35 != '\n')
                            ;
                    }
                    if (pLine[-1] == '\n')
                        pLine[-1] = 0;
                    else if (NumberOfBytesRead == 1)
                        pLine[-1] = 0;

                    switch (v33)
                    {
                    case 0:
                        period = (int)strtoul(String1, &EndPtr, 0);
                        break;
                    case 1:
                        m_presets[period].m_angle =
                            (float)strtoul(String1, &EndPtr, 0) * 24.0f;
                        m_presets[period].m_angle = (float)(m_presets[period].m_angle +
                            strtod(EndPtr + 1, &EndPtr));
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
                    default:
                        break;
                    }
                    break;
                }
            }
        }
done:
        m_count = period + 1;
        CloseHandle(hFile);
    }
}
