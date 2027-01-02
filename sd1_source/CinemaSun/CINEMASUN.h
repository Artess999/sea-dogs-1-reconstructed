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

#define CINEMASUN_PRESET_COUNT 25
#define CINEMASUN_KEY_NAME_COUNT 31

#define CINEMASUN_KEY_NAME_CAPACITY 36
struct CINEMASUN_MESSAGE_STATE
{
    MESSAGE_HEAD head;
    dword reserved;
    CINEMASUN_COMPACT_STATE state;
};

class CINEMASUN : public Entity, public ENTITY_BASE_FIELDS
{
public:
    CINEMASUN();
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
    WEATHER_PRESET m_presets[CINEMASUN_PRESET_COUNT];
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
