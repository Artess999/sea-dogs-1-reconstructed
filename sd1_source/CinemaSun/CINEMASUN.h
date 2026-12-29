#ifndef _CINEMASUN_H_
#define _CINEMASUN_H_

#include <windows.h>
#include "d_types.h"
#include "cvector.h"
#include "weather.h"
#include "entity.h"
#include "entity_base.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

struct CINEMASUN_SKY
{
    char pad0[0x10];
    long m_texture;
};

struct CINEMASUN_MESSAGE_STATE
{
    MESSAGE_HEAD head;
    dword reserved;
    CINEMASUN_COMPACT_STATE state;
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

class CINEMASUN : public Entity, public ENTITY_BASE_FIELDS
{
public:
    virtual ~CINEMASUN();
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(dword, dword, dword);
    virtual long ProcessMessage(LPBYTE pData);

    void Apply();
    void LoadWeatherIni();

    dword m_active;
    VAPI *m_api;
    SERVICE *m_renderer;
    GAME_VECTOR m_sun;
    float m_sunAzimuth;
    float m_sunElevation;
    float m_sunSize;
    WEATHER_PRESET m_presets[25];
    WEATHER_PRESET m_current;
    int m_count;
    long m_textureSun;
    long m_textureMoon;
    int m_presetIndex;
    dword unk_7348;
    dword m_dayFlag;
    dword unk_7350;
};

#endif
