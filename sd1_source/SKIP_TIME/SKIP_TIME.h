#ifndef _SKIP_TIME_H_
#define _SKIP_TIME_H_

#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "game_data.h"
#include "engine_config.h"
#include "engine_views.h"
#include "game_views.h"
#include "face.h"
#include "idf_reader.h"
#include "entity.h"
#include "entity_base.h"
#include "game_entity.h"
#include "player_types.h"
#include "message.h"
#include "vapi.h"
#include "api2d.h"
#include "service.h"
#include "sound_api.h"
#include "math_constants.h"

// ---------------------------------------------------------------------------
// Module floating constants in reference .rdata order.
// ---------------------------------------------------------------------------
extern const double g_inv2Pi;
extern const double g_twoPi;
extern const double g_threePiHalf;
extern const double g_piHalf;
extern const double g_seven;

// ---------------------------------------------------------------------------
// Module initialized data in reference .data order.
// ---------------------------------------------------------------------------
extern char *g_months[12];

// Loader strings (ships, cannons, dead shells, nations, dead crew, officers,
// items, skills, islands) and error messages.

extern char g_monthTable[13][32];

// ---------------------------------------------------------------------------
// Data blocks.
// ---------------------------------------------------------------------------

// 0xE0

// 0xAC

// 0x10C

// 0x118

// 0xC4

// 0xCC

// 0x11C

// Ship logic objects use the shared 0xA60 PLAYER layout.

struct SKIP_ENTITY : GAME_ENTITY
{
    byte pad_158[0x44];      // +0x158 .. +0x19B
    float m_forwardSpeed;    // +0x19C
};

struct SKIP_SHIP_LINK
{
    dword id;              // +0x00
    PLAYER *data;          // +0x04
};

#include "world_data.h"

class SKIP_TIME_WORLD_DATA : public WORLD_DATA
{
public:
    PLAYER *primaryShip;               // +0x33884
    SKIP_SHIP_LINK shipLinks[256];     // +0x33888 .. +0x34087
    int shipLinkCount;                 // +0x34088
    int screenWidth;                   // +0x3408C
    int screenHeight;                  // +0x34090
    VAPI *api;                         // +0x34094
    void *extra;                       // +0x34098
    API2D *nodeApi;                    // +0x3409C
    SERVICE *m_renderService;          // +0x340A0
    SOUND_API *m_soundService;         // +0x340A4
    byte unk_340A8[0x14];              // +0x340A8 .. +0x340BB
    RECT spriteRect;                   // +0x340BC .. +0x340CB (sprite size rect)
    dword lastTick;                    // +0x340CC
    dword unk_3432C;                   // +0x340D0
    dword unk_34330;                   // +0x340D4
    float scaleX;                      // +0x340D8
    float scaleY;                      // +0x340DC
    dword unk_3433C;                   // +0x340E0
    byte unk_34340[0x1130];            // +0x340E4 .. +0x35213
    dword tickDelta;                   // +0x35214 (E+0x35470)
    dword tickNow;                     // +0x35218
    int shadeLevel;                    // +0x3521C
    TEXTURED_SPRITE_FACE faces[5];     // +0x35220 .. +0x352BF
    TEXTURED_SPRITE_FACE m_extraFace;  // +0x352C0 .. +0x352DF (0x20-byte face slot)
    float alpha;                       // +0x352E0 (E+0x3553C)
    float fov;                         // +0x352E4 (E+0x35540)
    float baseFov;                     // +0x352E8 (E+0x35544)
    float unk_35548;                   // +0x352EC
    int fadeState;                     // +0x352F0 (E+0x3554C)
    long texture;                      // +0x352F4
    float fadeTimer;                   // +0x352F8 (E+0x35554)
    byte unk_35558[0x10];              // +0x352FC .. +0x3530B
    dword unk_35568;                   // +0x3530C
    float screenWf;                    // +0x35310
    float viewportBottom;              // +0x35314
    float viewportTop;                 // +0x35318
    byte unk_35578[0x10C];             // +0x3531C .. +0x35427
    int width3;                        // +0x35428 (E+0x35684)
    int height3;                       // +0x3542C (E+0x35688)
    dword navigatorId;                 // +0x35430 (E+0x3568C)
    dword navigatorEvent;              // +0x35434 (E+0x35690)
    dword targetId;                    // +0x35438 (E+0x35694)
    dword targetShip;                  // +0x3543C (E+0x35698)
    int autoCloseTimer;                // +0x35440 (E+0x3569C)
    dword selectionArg;                // +0x35444 (E+0x356A0)
    dword selection;                   // +0x35448 (E+0x356A4)
};  // 0x3544C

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

    long m_spriteHandle;         // +0x084
    VAPI *m_api;                 // +0x088
    SERVICE *m_service;          // +0x08C
    ENGINE_CONFIG *m_gameInfo;   // +0x090
    ENGINE_CONFIG m_gameInfo1;   // +0x094 .. +0x177
    ENGINE_CONFIG m_gameInfo2;   // +0x178 .. +0x25B
    SKIP_TIME_WORLD_DATA m_world;  // +0x25C .. +0x356A7
};  // 0x356A8

extern char g_defaultFieldValue[2];
#endif
