#ifndef _CINEMASUN_H_
#define _CINEMASUN_H_

#include <windows.h>
#include "d_types.h"
#include "vec3.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// CinemaSun.dll: weather preset holder and sun/moon sky controller.
// The object is 0x7354 bytes: 25 weather presets (0x468 bytes each),
// a current-preset copy, texture handles and the active flag.
struct CINEMASUN_PRESET
{
    float m_angle;              // +0x00
    long m_fogColor;            // +0x04
    int m_fogMax;               // +0x08
    float m_fogDensity;         // +0x0C
    float m_ambient;            // +0x10
    long m_ambientSpectrum;     // +0x14
    float unk_18;               // +0x18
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
};

// Compact weather state carried by message 0x0E / id 0x13C.
struct CINEMASUN_COMPACT_STATE
{
    float m_angle;              // +0x00
    long m_fogColor;            // +0x04
    int m_fogMax;               // +0x08
    float m_fogDensity;         // +0x0C
    float m_ambient;            // +0x10
    long m_ambientSpectrum;     // +0x14
    float unk_18;               // +0x18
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
    char m_textures[4][0x30];   // +0x68 .. +0x127
};

// The coordinator entity interface reached through VAPI v42/v40.

// The "sea" interface reached through VAPI v42/v40: slot +0x30 sets a
// texture handle.

// The sky entity reached through VAPI v42/v40: texture handle at +0x10.
struct CINEMASUN_SKY
{
    char pad0[0x10];  // +0x00 .. +0x0F
    long m_texture;   // +0x10
};

// Type 0x0E / id 0x13C message: 20-byte prefix then compact weather state.
struct CINEMASUN_MESSAGE_STATE
{
    MESSAGE_HEAD head;              // +0x00 .. +0x0F
    dword reserved;                 // +0x10
    CINEMASUN_COMPACT_STATE state;  // +0x14
};

// Type 0x0E / id 0x58 payload (starts at message->argument, +0x14).
struct CINEMASUN_MESSAGE_SEA
{
    float m_seaSpeed;           // +0x00
    float m_seaAmplitude;       // +0x04
    int m_seaFrequency;         // +0x08
    float m_waterTransparency;  // +0x0C
    float m_seaTile;            // +0x10
    char m_textureSea[0x30];    // +0x14 (only copied when non-empty)
};

class CINEMASUN : public Entity
{
public:
    virtual ~CINEMASUN();
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(dword, dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);

    void Apply();
    void LoadWeatherIni();

    dword m_id;                      // +0x004
    dword unk_08;                    // +0x008
    dword m_flags;                   // +0x00C
    byte m_pad10[0x74];              // +0x010 .. +0x083
    dword m_active;                  // +0x084
    VAPI *m_api;                     // +0x088
    SERVICE *m_renderer;             // +0x08C
    float m_sunX;                    // +0x090
    float m_sunY;                    // +0x094
    float m_sunZ;                    // +0x098
    float m_sunAzimuth;              // +0x09C
    float m_sunElevation;            // +0x0A0
    float m_sunSize;                 // +0x0A4
    CINEMASUN_PRESET m_presets[25];  // +0x0A8 .. +0x6ECF
    CINEMASUN_PRESET m_current;      // +0x6ED0 .. +0x7337
    int m_count;                     // +0x7338
    long m_textureSun;               // +0x733C
    long m_textureMoon;              // +0x7340
    int m_presetIndex;               // +0x7344
    dword unk_7348;                  // +0x7348
    dword m_dayFlag;                 // +0x734C
    dword unk_7350;                  // +0x7350
};

#endif
