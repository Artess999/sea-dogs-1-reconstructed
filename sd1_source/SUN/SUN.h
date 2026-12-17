#ifndef _SUN_H_
#define _SUN_H_

#include <windows.h>
#include <string.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// SUN.dll: sun/moon/sky controller.  The object holds 64 weather presets,
// each 0x46C bytes, and the current time-of-day state used by f4 to drive the
// coordinator, the sky/l_flare events and the sun/moon billboards.

struct SUN_VEC3
{
    float x;                // +0x00
    float y;                // +0x04
    float z;                // +0x08
};

// One weather preset (0x46C bytes).  The texture buffers are at +0x68..+0x467
// and wind_speed closes the record at +0x468.
struct SUN_PRESET
{
    float m_angle;             // +0x00
    long  m_fogColor;          // +0x04
    int   m_fogMax;            // +0x08
    float m_fogDensity;        // +0x0C
    float m_ambient;           // +0x10
    long  m_ambientSpectrum;   // +0x14
    float unk_18;              // +0x18
    long  m_directSpectrum;    // +0x1C
    float m_specular;          // +0x20
    float m_contrast;          // +0x24
    float m_skySpeed;          // +0x28
    int   m_skyFogNear;        // +0x2C
    int   m_skyFogFar;         // +0x30
    long  m_skyColor;          // +0x34
    float m_skyTile;           // +0x38
    long  m_skySpecular;       // +0x3C
    float m_skyBrightArea;     // +0x40
    float m_seaSpeed;          // +0x44
    float m_seaAmplitude;      // +0x48
    int   m_seaFrequency;      // +0x4C
    float m_waterTransparency; // +0x50
    float m_seaTile;           // +0x54
    float m_sunSize;           // +0x58
    float m_moonSize;          // +0x5C
    float m_moonAngle;         // +0x60
    int   m_flags;             // +0x64
    union
    {
        struct
        {
            char m_textureSun[0x100];  // +0x68
            char m_textureMoon[0x100]; // +0x168
            char m_textureSky[0x100];  // +0x268
            char m_textureSea[0x100];  // +0x368
        };
        char m_textures[4][0x100];     // +0x68 .. +0x467
    };
    float m_windSpeed;         // +0x468
};

// One vertex of the three-vertex face SERVICE::v10 draws (0x20 bytes).
struct SUN_FACE
{
    float x;                // +0x00
    float y;                // +0x04
    float z;                // +0x08
    float u;                // +0x0C (not written by SUN)
    dword color;            // +0x10
    dword back;             // +0x14
    float tw;               // +0x18
    float th;               // +0x1C
};

// One dword of the time/speed/flags payload carried by message types 0x0D
// and 0x0E: floats for time and speed, a dword for the flags.
union SUN_MESSAGE_FIELD
{
    float m_float;          // message +0x10 (time), +0x14 (speed)
    dword m_dword;          // message +0x18 (flags)
};

// Type 0x0D / 0x0E message state: the four-dword header then time, speed,
// flags at message +0x10, +0x14, +0x18.
struct SUN_MESSAGE_STATE
{
    MESSAGE_HEAD head;      // +0x00 .. +0x0F
    float m_time;           // +0x10
    float m_speed;          // +0x14
    dword m_flags;          // +0x18
};

// Object returned by the type 0x0E weather event (message +0xE8/+0xEC).
struct SUN_TIME_SOURCE
{
    byte  pad0[0xE8];       // +0x00 .. +0xE7
    dword m_wordE8;         // +0xE8
    int   m_wordEC;         // +0xEC
};

// The coordinator entity interface reached through VAPI v42/v40.
class SUN_COORD
{
public:
    virtual void c00();
    virtual void c01();
    virtual void c02();
    virtual void c03();
    virtual void c04();
    virtual void c05();
    virtual void c06();
    virtual void c07();
    virtual void c08();
    virtual void c09();
    virtual void c10();
    virtual float GetFloat(int index);              // +0x2C
    virtual dword SetFloat(int index, float value); // +0x30
    virtual int GetInt(int index);                  // +0x34
    virtual dword SetInt(int index, dword value);   // +0x38
    virtual dword GetVec3(int index, SUN_VEC3 * out); // +0x3C
    virtual dword SetVec3(int index, const SUN_VEC3 * in); // +0x40
};

// The "sea" interface reached through VAPI v42/v40: slot +0x30 sets a
// texture handle.
class SUN_SEA
{
public:
    virtual void s00();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s10();
    virtual void s11();
    virtual dword s12(dword handle);                // +0x30
};

// The sky entity reached through VAPI v42/v40: texture handle at +0x10.
struct SUN_SKY
{
    byte  pad0[0x10];       // +0x00 .. +0x0F
    long  m_texture;        // +0x10
};

class SUN : public Entity
{
public:
    SUN()
    {
        m_presetIndex = 11;
        m_dayFlag = 0;
        m_count = 0;
        m_lastDay = 1;
        m_speed = 0.0f;
        m_flags = 0xFFFFFFFF;
        memset(m_presets, 0, sizeof(m_presets));
    }

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);

    void LoadWeatherIni();
    void UpdateWeather();

    dword m_04;             // +0x004
    dword m_08;             // +0x008
    dword m_0C;             // +0x00C
    byte  m_pad10[0x74];    // +0x010 .. +0x083

    int   m_presetIndex;    // +0x084
    int   m_dayFlag;        // +0x088
    int   unk_08C;          // +0x08C
    int   m_count;          // +0x090
    int   m_lastDay;        // +0x094

    SUN_PRESET m_presets[64]; // +0x098 .. +0x11B97

    float m_angle;          // +0x11B98
    float m_time;           // +0x11B9C
    float m_speed;          // +0x11BA0
    dword m_flags;          // +0x11BA4
    long  m_textureSun;     // +0x11BA8
    long  m_textureMoon;    // +0x11BAC
    VAPI *m_api;            // +0x11BB0
    SERVICE *m_renderer;    // +0x11BB4
    SERVICE *m_service3;    // +0x11BB8
    SUN_COORD *m_coordinator; // +0x11BBC
    dword m_counter;        // +0x11BC0
    dword unk_11BC4;        // +0x11BC4
    dword unk_11BC8;        // +0x11BC8
    float unk_11BCC;        // +0x11BCC
    float m_sunSize;        // +0x11BD0
    float m_moonSize;       // +0x11BD4
    float m_fade;           // +0x11BD8 10.0 after a time message, cleared by f4
};

#endif
