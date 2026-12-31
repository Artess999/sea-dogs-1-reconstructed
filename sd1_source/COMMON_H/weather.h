#ifndef _WEATHER_H_
#define _WEATHER_H_

#include "d_types.h"

#define WEATHER_TEXTURE_COUNT 4
#define WEATHER_TEXTURE_PATH_CAPACITY 0x100
#define WEATHER_COMPACT_TEXTURE_CAPACITY 0x30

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
            char m_textureSun[WEATHER_TEXTURE_PATH_CAPACITY];
            char m_textureMoon[WEATHER_TEXTURE_PATH_CAPACITY];
            char m_textureSky[WEATHER_TEXTURE_PATH_CAPACITY];
            char m_textureSea[WEATHER_TEXTURE_PATH_CAPACITY];
        };

        char m_textures[WEATHER_TEXTURE_COUNT][WEATHER_TEXTURE_PATH_CAPACITY];
    };
};

struct SUN_PRESET : WEATHER_PRESET
{
    float m_windSpeed;
};

struct CINEMASUN_COMPACT_STATE : WEATHER_STATE
{
    char m_textures[WEATHER_TEXTURE_COUNT][WEATHER_COMPACT_TEXTURE_CAPACITY];
};

struct CINEMASUN_MESSAGE_SEA
{
    float m_seaSpeed;
    float m_seaAmplitude;
    int m_seaFrequency;
    float m_waterTransparency;
    float m_seaTile;
    char m_textureSea[WEATHER_COMPACT_TEXTURE_CAPACITY];
};

#endif
