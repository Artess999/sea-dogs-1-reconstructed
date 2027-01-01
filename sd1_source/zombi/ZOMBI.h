#ifndef _ZOMBI_H_
#define _ZOMBI_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "d_types.h"
#include "game_date.h"
#include "g04_track.h"
#include "cvector.h"
#include "idf_reader.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "game_codes.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

#define ZOMBI_ACTION_RING_CAPACITY 17

#define ZOMBI_SOUND_SLOT_COUNT 12
#define ZOMBI_SOUND_NAME_CAPACITY 80
#define ZOMBI_ACTION_NAME_CAPACITY 24
#define ZOMBI_MODEL_FILENAME_CAPACITY 60
#define ZOMBI_ACTIONS_PATH_CAPACITY 60

#define ZOMBI_POINT_CAPACITY 100
#define ZOMBI_SABER_GROUP_CAPACITY 2
#define ZOMBI_ACTION_COUNT 39
#define ZOMBI_ACTION_NAME_ROW_COUNT 40
#define ZOMBI_ACTION_NAME_TABLE_CAPACITY 40
union ZOMBI_VALUE
{
    dword dwordValue;
    float floatValue;
};

class ZOMBI_CORE : public GAME_ENTITY
{
public:
    float m_cachedX;
    float m_cachedZ;
    float m_cachedAngle;
    dword m_cachedPathPoint;
    dword unk_168;
};

struct ZOMBI_ACTION
{
    char name[ZOMBI_ACTION_NAME_CAPACITY];
    int start_action;
    int end_action;
    int unk_20;
    int speed;
};

class ZOMBI : public ZOMBI_CORE
{
public:
    ZOMBI();
    virtual ~ZOMBI();

    virtual BOOL Init(void *api);
    virtual dword f2(dword delta);
    virtual long Execute(dword delta);
    virtual long Realize(dword delta, long viewIndex);
    virtual long ProcessMessage(dword msg, dword wParam, dword lParam);
    virtual long ProcessMessage(LPBYTE pData);

    int CheckPathPoint();
    int ScanZombies();
    int ScanMen();
    BOOL IsFacing(int id);
    int AvoidCollisions();
    int SelectPathPoint();
    void UpdateAI(dword delta);
    void SetRingActions(int action1, int action2, int action3, int action4);
    void LoadActions(const char *filename);
    void LoadSounds(const char *name);
    void AddTrajectoryPoint(float x, float z);

    IDF m_idf;
    dword unk_2242C;
    dword unk_22430;
    byte pad_22434[0x1C];

    VAPI *m_api;
    SERVICE *m_meshService;
    dword m_accumulatedTime;
    long m_modelId;
    dword m_modelHandle;
    dword unk_22464;
    dword m_actionEnd;
    dword unk_2246C;
    dword unk_22470;
    float m_frame;
    byte pad_22478[4];
    GAME_ENTITY *m_model;
    byte pad_22480[0x0C];
    dword m_vertexData;
    dword m_triangleData;
    GeometryGroup *m_sab1[ZOMBI_SABER_GROUP_CAPACITY];
    GeometryGroup *m_sab2[ZOMBI_SABER_GROUP_CAPACITY];
    dword m_sab1Count;
    dword m_sab2Count;
    SOUND_API *m_soundService;
    byte pad_224B0[0x0C];
    dword unk_224BC;
    byte pad_224C0[8];
    ZOMBI_ACTION m_actions[ZOMBI_ACTION_COUNT];
    byte pad_22AE0[0x1B8];

    dword m_actionRing[ZOMBI_ACTION_RING_CAPACITY];
    char m_actionRingIndex;
    byte pad_22CDD[7];
    dword unk_22CE4;
    dword unk_22CE8;
    dword unk_22CEC;
    dword m_turnRight;
    dword m_turnLeft;
    dword unk_22CF8;
    dword unk_22CFC;
    dword unk_22D00;
    dword unk_22D04;
    dword unk_22D08;
    dword unk_22D0C;
    dword unk_22D10;
    dword unk_22D14;
    byte pad_22D18[0x0C];
    dword m_collisionTargetId;
    byte pad_22D28[4];
    dword m_actionNotifyTargetId;
    byte pad_22D30[0x10];
    dword m_animationHandle;
    dword unk_22D44;

    union
    {
        dword m_payloadWord;
        float m_payloadFloat;
    };

    float m_moveSpeed;
    byte pad_22D50[4];
    byte unk_22D54;
    byte pad_22D55[0x13];
    dword unk_22D68;
    byte unk_22D6C;
    byte unk_22D6D;
    byte unk_22D6E;
    byte m_canMove;
    byte unk_22D70;
    byte unk_22D71;
    byte unk_22D72;
    byte unk_22D73;
    byte unk_22D74;
    byte pad_22D75[0x0B];
    dword unk_22D80;
    dword m_scriptMode;
    byte pad_22D88[4];
    dword m_screenWidth;
    dword unk_22D90;
    byte pad_22D94[0x78];
    CVECTOR m_hitOut;
    float m_hitScratch;
    dword m_segmentPtr;
    dword m_modelReady;
    byte pad_22E24[0x18];
    dword unk_22E3C;
    dword m_remainingActions;
    dword m_stepTrigger;
    dword m_elapsedTime;
    byte pad_22E4C[0x0C];
    dword unk_22E58;
    dword unk_22E5C;
    char m_modelFileName[ZOMBI_MODEL_FILENAME_CAPACITY];
    CVECTOR m_points[ZOMBI_POINT_CAPACITY];
    CVECTOR m_filtered[ZOMBI_POINT_CAPACITY];
    int m_filteredCount;
    dword m_pointCount;
    dword m_needPathPoint;
    dword m_pathPointIndex;
    float m_targetX;
    float m_targetZ;
    dword m_trackingEntity;
    dword m_hasPointTarget;
    dword m_talking;
    long m_targetEntityId;
    dword m_eventEntityId;
    char m_actionsPath[ZOMBI_ACTIONS_PATH_CAPACITY];
    dword m_actionRequestPending;
    dword m_actionState;
    dword m_attackPending;
    dword pad_23870[2];
    dword m_voiceType;
    dword m_nearbyEntityId;
    dword unk_23880;
    int m_lastPathPointIndex;
    dword pad_23888;
    dword unk_2388C;
    dword m_entityMode;
    dword m_speechHandle;
    char m_soundName[ZOMBI_SOUND_NAME_CAPACITY];
    char m_soundFileName[ZOMBI_SOUND_NAME_CAPACITY];
    char m_sndNames[ZOMBI_SOUND_SLOT_COUNT][ZOMBI_SOUND_NAME_CAPACITY];
    dword m_noIdleSound;
    dword m_collisionTimer;
    dword m_stepRemainder;
    dword m_stepPeriodOffset;
    dword m_avoidDirection;
    float m_moveDirX;
    float m_moveDirZ;
};

float __stdcall CalcDistance(float startX, float startY, float endX, float endY);

extern char *g_months[GAME_MONTH_COUNT];
extern int g_deadOne;

#endif
