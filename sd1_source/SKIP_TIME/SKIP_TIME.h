#ifndef _SKIP_TIME_H_
#define _SKIP_TIME_H_

#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "game_data.h"
#include "engine_config.h"
#include "engine_views.h"
#include "face.h"
#include "idf_reader.h"
#include "entity.h"
#include "entity_base.h"
#include "game_entity.h"
#include "ship_entity.h"
#include "player_types.h"
#include "message.h"
#include "vapi.h"
#include "api2d.h"
#include "service.h"
#include "sound_api.h"
#include "math_constants.h"

extern const double g_inv2Pi;
extern const double g_twoPi;
extern const double g_threePiHalf;
extern const double g_piHalf;
extern const double g_seven;

extern char *g_months[GAME_MONTH_COUNT];

extern char g_monthTable[GAME_MONTH_TABLE_ROW_COUNT][GAME_MONTH_NAME_CAPACITY];

struct SKIP_SHIP_LINK
{
    dword id;
    PLAYER *data;
};

#include "world_data.h"

#define SKIP_TIME_SHIP_LINK_CAPACITY 256

#define SKIP_TIME_WORLD_FACE_COUNT 5
#define SKIP_TIME_WORLD_GAP_340A8_BYTES 20
#define SKIP_TIME_WORLD_GAP_34340_BYTES 4400
#define SKIP_TIME_WORLD_GAP_35558_BYTES 16
#define SKIP_TIME_WORLD_GAP_35578_BYTES 268

class SKIP_TIME_WORLD_DATA : public WORLD_DATA
{
public:
    PLAYER *primaryShip;
    SKIP_SHIP_LINK shipLinks[SKIP_TIME_SHIP_LINK_CAPACITY];
    int shipLinkCount;
    int screenWidth;
    int screenHeight;
    VAPI *api;
    void *extra;
    API2D *nodeApi;
    SERVICE *m_renderService;
    SOUND_API *m_soundService;
    byte unk_340A8[SKIP_TIME_WORLD_GAP_340A8_BYTES];
    RECT spriteRect;
    dword lastTick;
    dword unk_3432C;
    dword unk_34330;
    float scaleX;
    float scaleY;
    dword unk_3433C;
    byte unk_34340[SKIP_TIME_WORLD_GAP_34340_BYTES];
    dword tickDelta;
    dword tickNow;
    int shadeLevel;
    TEXTURED_SPRITE_FACE faces[SKIP_TIME_WORLD_FACE_COUNT];
    TEXTURED_SPRITE_FACE m_extraFace;
    float alpha;
    float fov;
    float baseFov;
    float unk_35548;
    int fadeState;
    long texture;
    float fadeTimer;
    byte unk_35558[SKIP_TIME_WORLD_GAP_35558_BYTES];
    dword unk_35568;
    float screenWf;
    float viewportBottom;
    float viewportTop;
    byte unk_35578[SKIP_TIME_WORLD_GAP_35578_BYTES];
    int width3;
    int height3;
    dword navigatorId;
    dword navigatorEvent;
    dword targetId;
    dword targetShip;
    int autoCloseTimer;
    dword selectionArg;
    dword selection;
};

class SKIP_TIME : public Entity, public ENTITY_BASE_FIELDS
{
public:
    virtual ~SKIP_TIME()
    {
        if (m_spriteHandle >= 0)
            m_world.nodeApi->ReleaseSprite((dword)m_spriteHandle);
        m_spriteHandle = -1;
        m_world.api->GetSetTimeScale(1.0f, 0);
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword);
    virtual long Realize(dword, long eventId);
    virtual long ProcessMessage(dword, dword, dword);
    virtual long ProcessMessage(LPBYTE pData);

    int AddShip(int shipId);
    int IsOwnShip(int shipId);
    void SelectBehavior8();
    void SelectBehaviorDefault();
    void SelectBehavior7();

    long m_spriteHandle;
    VAPI *m_api;
    SERVICE *m_service;
    ENGINE_CONFIG *m_gameInfo;
    ENGINE_CONFIG m_gameInfo1;
    ENGINE_CONFIG m_gameInfo2;
    SKIP_TIME_WORLD_DATA m_world;
};

extern char g_defaultFieldValue[];
#endif
