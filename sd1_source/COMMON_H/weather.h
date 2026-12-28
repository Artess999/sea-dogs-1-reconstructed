#ifndef _WEATHER_H_
#define _WEATHER_H_

#include "d_types.h"

// Shared weather preset state (0x00..0x67).  Used by SUN and CinemaSun.
struct WEATHER_STATE
{
    float m_angle;              // +0x00
    long m_fogColor;            // +0x04
    int m_fogMax;               // +0x08
    float m_fogDensity;         // +0x0C
    float m_ambient;            // +0x10
    long m_ambientSpectrum;     // +0x14
    float m_sunAzimuth;         // +0x18
    long m_directSpectrum;      // +0x1C
    float m_specular;           // +0x20
    float m_contrast;           // +0x24
    float m_skySpeed;           // +0x28
    int m_skyFogNear;           // +0x2C
    int m_skyFogFar;            // +0x30
    long m_skyColor;            // +0x34
    float m_skyTile;            // +0x38
    long m_skySpecular;         // +0x3C
    float m_skyBrightArea;      // +0x40
    float m_seaSpeed;           // +0x44
    float m_seaAmplitude;       // +0x48
    int m_seaFrequency;         // +0x4C
    float m_waterTransparency;  // +0x50
    float m_seaTile;            // +0x54
    float m_sunSize;            // +0x58
    float m_moonSize;           // +0x5C
    float m_moonAngle;          // +0x60
    int m_flags;                // +0x64
};  // size 0x68

// 0x468-byte weather preset with four 0x100-byte texture names.
struct WEATHER_PRESET : WEATHER_STATE
{
    union
    {
        struct
        {
            char m_textureSun[0x100];   // +0x68
            char m_textureMoon[0x100];  // +0x168
            char m_textureSky[0x100];   // +0x268
            char m_textureSea[0x100];   // +0x368
        };

        char m_textures[4][0x100];  // +0x68 .. +0x467
    };
};  // size 0x468

// SUN's preset adds the wind speed at +0x468 (size 0x46C).
struct SUN_PRESET : WEATHER_PRESET
{
    float m_windSpeed;  // +0x468
};  // size 0x46C

// Compact weather state carried by message 0x0E / id 0x13C (size 0x128).
struct CINEMASUN_COMPACT_STATE : WEATHER_STATE
{
    char m_textures[4][0x30];  // +0x68 .. +0x127
};  // size 0x128

#endif
