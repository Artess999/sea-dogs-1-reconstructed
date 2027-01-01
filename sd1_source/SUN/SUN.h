#ifndef _SUN_H_
#define _SUN_H_

#include <windows.h>
#include <string.h>
#include "d_types.h"
#include "engine_views.h"
#include "coordinator.h"
#include "cvector.h"
#include "entity.h"
#include "message.h"
#include "weather.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

#define SUN_KEY_NAME_COUNT 31

#define SUN_PRESET_COUNT 64

#define SUN_KEY_NAME_CAPACITY 36
union SUN_MESSAGE_FIELD
{
    float m_float;
    dword m_dword;
};

class SUN : public Entity
{
public:
    SUN()
    {
        m_presetIndex = 11;
        m_dayFlag = 0;
        m_count = 0;
        m_cycleDays = 1;
        m_speed = 0.0f;
        m_flags = -1;
        memset(m_presets, 0, sizeof(m_presets));
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long viewIndex);
    virtual long ProcessMessage(LPBYTE pData);

    void LoadWeatherIni();
    void UpdateWeather();

    dword m_id;
    dword m_serviceId;
    dword m_visible;
    byte pad_010[0x74];

    int m_presetIndex;
    int m_dayFlag;
    int unk_08C;
    int m_count;
    int m_cycleDays;

    SUN_PRESET m_presets[SUN_PRESET_COUNT];

    float m_angle;
    float m_time;
    float m_speed;
    dword m_flags;
    long m_textureSun;
    long m_textureMoon;
    VAPI *m_api;
    SERVICE *m_renderer;
    SOUND_API *m_soundService;
    COORDINATOR *m_coordinator;
    dword m_counter;
    dword unk_11BC4;
    dword unk_11BC8;
    float unk_11BCC;
    float m_sunSize;
    float m_moonSize;
    float m_fade;
};

#endif
