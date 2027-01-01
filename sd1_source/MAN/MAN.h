#ifndef _MAN_H_
#define _MAN_H_

#include "engine_config.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "d_types.h"
#include "game_date.h"
#include "g04_track.h"
#include "idf_reader.h"
#include "entity.h"
#include "game_entity.h"
#include "engine_views.h"
#include "message.h"
#include "game_codes.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

#define MAN_ACTION_RING_CAPACITY 17

#define MAN_SOUND_SLOT_COUNT 12
#define MAN_SOUND_NAME_CAPACITY 80
#define MAN_ACTION_NAME_CAPACITY 24
#define MAN_MODEL_FILENAME_CAPACITY 80
#define MAN_ACTIONS_PATH_CAPACITY 52

#define MAN_PROBE_POSITION_COUNT 21
#define MAN_SABER_GROUP_CAPACITY 2
#define MAN_ACTION_COUNT 39
#define MAN_HIT_OUT_COMPONENT_COUNT 3
#define MAN_ACTION_NAME_ROW_COUNT 40
#define MAN_ACTION_NAME_TABLE_CAPACITY 40
enum MAN_CONTROL_GROUP
{
    MAN_CONTROL_GROUP_MAN = 1
};

enum MAN_CONTROL_SLOT
{
    MAN_CONTROL_SLOT_FORWARD = 24,
    MAN_CONTROL_SLOT_BACK = 25,
    MAN_CONTROL_SLOT_RUN = 26,
    MAN_CONTROL_SLOT_ACTION = 27,
    MAN_CONTROL_SLOT_TURN_LEFT = 38,
    MAN_CONTROL_SLOT_TURN_RIGHT = 39
};

class MAN_CORE : public GAME_ENTITY
{
public:
    float m_cachedX;
    float m_cachedZ;
    float m_cachedAngle;
    dword unk_164;
    ENGINE_CONFIG *m_gameInfo;
    dword unk_16C;
};

struct MAN_ACTION
{
    char name[MAN_ACTION_NAME_CAPACITY];
    int start_action;
    int end_action;
    int unk_20;
    int speed;
};

union MAN_VALUE
{
    dword dwordValue;
    float floatValue;
};

class MAN : public MAN_CORE
{
public:
    MAN();

    virtual ~MAN()
    {
    }

    virtual BOOL Init(void *api);
    virtual dword f2(dword delta);
    virtual long Execute(dword delta);
    virtual long ProcessMessage(dword msg, dword wParam, dword lParam);
    virtual long ProcessMessage(LPBYTE pData);

    void Update(int delta);
    void CheckCollision();
    void LoadActions(const char *filename);
    void LoadSnd(const char *name);

    IDF m_idf;

    dword unk_22430;
    dword unk_22434;
    byte pad_22438[0x24];
    VAPI *m_api;
    SERVICE *m_meshService;
    dword m_accumulatedTime;
    long m_modelId;
    dword m_modelHandle;
    dword unk_22470;
    dword m_actionId;
    dword m_actionEnd;
    dword unk_2247C;
    dword unk_22480;
    dword unk_22484;
    GAME_ENTITY *m_model;
    byte pad_2248C[0x10];
    dword m_vertexData;
    dword m_triangleData;
    GeometryGroup *m_sab1[MAN_SABER_GROUP_CAPACITY];
    GeometryGroup *m_sab2[MAN_SABER_GROUP_CAPACITY];
    float m_lookDeltaX;
    float m_mouseX;
    float m_cursorX;
    float m_lookDeltaY;
    float m_mouseY;
    float m_cursorY;
    SOUND_API *m_soundService;
    byte pad_224D0[0x0C];
    dword unk_224DC;
    byte pad_224E0[8];
    MAN_ACTION m_actions[MAN_ACTION_COUNT];
    byte pad_22B00[0xC8];
    dword m_actionRing[MAN_ACTION_RING_CAPACITY];
    char m_actionRingIndex;
    byte pad_22C0D[7];
    dword unk_22C14;
    dword unk_22C18;
    dword unk_22C1C;
    dword m_turnRight;
    dword m_turnLeft;
    dword unk_22C28;
    dword unk_22C2C;
    dword unk_22C30;
    dword unk_22C34;
    dword unk_22C38;
    dword unk_22C3C;
    dword unk_22C40;
    dword unk_22C44;
    byte pad_22C48[0x0C];
    dword m_collisionTargetId;
    dword unk_22C58;
    dword m_actionNotifyTargetId;
    byte pad_22C60[0x10];
    dword m_animationHandle;
    dword m_visible;
    MAN_VALUE m_payloadValue;
    float m_moveSpeed;
    dword m_toolbarId;
    char unk_22C84;
    byte pad_22C85[3];
    dword m_actionEventParam;
    byte pad_22C8C[0x0C];
    dword unk_22C98;
    byte unk_22C9C;
    char m_actionEventFlag;
    byte unk_22C9E;
    byte m_walkForward;
    byte unk_22CA0;
    byte m_walkBack;
    byte unk_22CA2;
    byte unk_22CA3;
    byte unk_22CA4;
    byte pad_22CA5[0x0B];
    dword unk_22CB0;
    dword m_scriptMode;
    dword m_runEnabled;
    dword m_stepRemainder;
    dword unk_22CC0;
    dword m_screenWidth;
    dword m_screenHeight;
    float m_probePositions[MAN_PROBE_POSITION_COUNT];
    byte pad_22D20[0x30];
    float m_hitOut[MAN_HIT_OUT_COMPONENT_COUNT];
    float m_hitScratch;
    GeometryGroup *m_currentSegment;
    dword m_modelReady;
    byte pad_22D68[0x18];
    dword unk_22D80;
    dword unk_22D84;
    dword m_remainingActions;
    dword m_updateTime;
    byte pad_22D90[0x0C];
    dword unk_22D9C;
    dword unk_22DA0;
    char m_soundFileName[MAN_SOUND_NAME_CAPACITY];
    char m_modelFileName[MAN_MODEL_FILENAME_CAPACITY];
    dword m_sab1Count;
    dword m_sab2Count;
    dword m_forwardKeyDown;
    dword m_stepPeriod;
    float unk_22E54;
    float unk_22E58;
    dword unk_22E5C[8];
    dword m_avoidTurnLeft;
    dword m_avoidTurnRight;
    dword m_blockedByZombie;
    byte pad_22E88[4];
    dword m_zombieInFront;
    float m_angleOffset;
    dword m_controlsLocked;
    dword m_scriptedRotation;
    char m_actionsPath[MAN_ACTIONS_PATH_CAPACITY];
    dword m_rotateLeftKey;
    dword m_rotateRightKey;
    byte pad_22ED8[8];
    dword m_autoTurnLeft;
    dword m_isFakel2;
    float m_rotationStartAngle;
    dword m_rotationTarget;
    float m_rotationStep;
    float unk_22EF4;
    float unk_22EF8;
    dword m_stepDelay;
    dword m_walkBackLatched;
    dword m_idleTime;
    byte pad_22F08[0x14];
    char m_soundName[MAN_SOUND_NAME_CAPACITY];
    char m_sndNames[MAN_SOUND_SLOT_COUNT][MAN_SOUND_NAME_CAPACITY];
    dword m_collisionBlocked;
    float m_lastLookDelta;
    KEY_TABLE *m_controls;
    VAPI *m_extra;
};

extern int g_deadControlCount;
extern char *g_months[GAME_MONTH_COUNT];

#endif
