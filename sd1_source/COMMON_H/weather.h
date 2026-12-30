#ifndef _WEATHER_H_
#define _WEATHER_H_

#include "d_types.h"

struct WEATHER_STATE
{
    float m_angle;
    long m_fogColor;
    int m_fogMax;
    float m_fogDensity;
    float m_ambient;
    long m_ambientSpectrum;
    float m_sunAzimuth;
    long m_directSpectrum;
    float m_specular;
    float m_contrast;
    float m_skySpeed;
    int m_skyFogNear;
    int m_skyFogFar;
    long m_skyColor;
    float m_skyTile;
    long m_skySpecular;
    float m_skyBrightArea;
    float m_seaSpeed;
    float m_seaAmplitude;
    int m_seaFrequency;
    float m_waterTransparency;
    float m_seaTile;
    float m_sunSize;
    float m_moonSize;
    float m_moonAngle;
    int m_flags;
};

struct WEATHER_PRESET : WEATHER_STATE
{
    union
    {
        struct
        {
            char m_textureSun[0x100];
            char m_textureMoon[0x100];
            char m_textureSky[0x100];
            char m_textureSea[0x100];
        };

        char m_textures[4][0x100];
    };
};

struct SUN_PRESET : WEATHER_PRESET
{
    float m_windSpeed;
};

struct CINEMASUN_COMPACT_STATE : WEATHER_STATE
{
    char m_textures[4][0x30];
};

struct CINEMASUN_MESSAGE_SEA
{
    float m_seaSpeed;
    float m_seaAmplitude;
    int m_seaFrequency;
    float m_waterTransparency;
    float m_seaTile;
    char m_textureSea[0x30];
};

#endif
