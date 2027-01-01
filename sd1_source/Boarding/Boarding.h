#ifndef _BOARDING_H_
#define _BOARDING_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "g04_track.h"
#include "camera.h"
#include "layer_data.h"
#include "cvector.h"
#include "face.h"
#include "idf_reader.h"
#include "player_types.h"
#include "log.h"
#include "entity.h"
#include "game_entity.h"
#include "engine_views.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"
#include "ui_globals.h"
#include "ENGINE/ENGINE_SERVER_TYPES.h"
#include "game_codes.h"

#define BOARDING_ATTACK_WEIGHT_COUNT 4
#define BOARDING_BLOCK_WEIGHT_COUNT 4
#define BOARDING_PARRY_WEIGHT_COUNT 4
#define BOARDING_PANEL_FACE_COUNT 4
#define BOARDING_SHADOW_FACE_COUNT 4

#define BOARDING_CREW_TEXT_CAPACITY 16
#define BOARDING_ACTION_NAME_CAPACITY 32

#define BOARDING_ACTION_DEF_COUNT 19
#define BOARDING_HEALTH_FACE_COUNT 4
#define BOARDING_POWER_FACE_COUNT 4
#define BOARDING_ENERGY_FACE_COUNT 4
struct BRD_POINT
{
    int x;
    int y;
};

struct BRD_LIGHT
{
    dword unk_00;
    dword unk_04;
    dword flags;
    CVECTOR pos;
    float unk_18;
    dword unk_1C;
    dword unk_20;
    CVECTOR color;
    float intensity;
    float attenuation;
};

struct BRD_ACTION_ENTRY
{
    int id;
    float start_action;
    float end_action;
    float speed;
    float power;
};

struct BRD_ACTION_DEF
{
    char *name;
    int id;
    float power;
};

enum BRD_EVENT_TYPE
{
    BRD_EVENT_ACTION_START_SELF = 1,
    BRD_EVENT_ACTION_START_OPPONENT = 2,
    BRD_EVENT_ACTION_STOP_SELF = 3,
    BRD_EVENT_ACTION_STOP_OPPONENT = 4,
    BRD_EVENT_HIT = 6,
    BRD_EVENT_ACTION_MARKER = 7
};

enum BRD_ACTION_ID
{
    BRD_ACTION_DEATH_1 = 0x29,
    BRD_ACTION_DEATH_2 = 0x2A,
    BRD_ACTION_PAUSE_1 = 0x3D,
    BRD_ACTION_PAUSE_2 = 0x3E,
    BRD_ACTION_PAUSE_3 = 0x3F,
    BRD_ACTION_HIT_2 = 0x65,
    BRD_ACTION_HIT_1 = 0x66,
    BRD_ACTION_HIT_3 = 0x67,
    BRD_ACTION_HIT_4 = 0x68,
    BRD_ACTION_TURN_RIGHT_ATTACK_1 = 0x69,
    BRD_ACTION_TURN_RIGHT_ATTACK_2 = 0x6A,
    BRD_ACTION_TURN_RIGHT_ATTACK_3 = 0x6B,
    BRD_ACTION_TURN_RIGHT_ATTACK_4 = 0x6C,
    BRD_ACTION_BLOCK_2 = 0x6D,
    BRD_ACTION_BLOCK_1 = 0x6E,
    BRD_ACTION_BLOCK_3 = 0x6F,
    BRD_ACTION_BLOCK_4 = 0x70,
    BRD_ACTION_TO_ATTACK_POS = 0x82
};

class CBOARDING_HOOK
{
public:
    CBOARDING_HOOK(GAME_ENTITY *entity, VAPI *api, SERVICE *service);
    virtual void SetAnimationPosition(float position);
    virtual void SetPosition(float x, float y, float z);
    virtual void SetRotation(float x, float y, float z);
    virtual ~CBOARDING_HOOK();
    void ToggleSwords(char side);

    GAME_ENTITY *m_entity;
    VAPI *m_api;
    SERVICE *m_service;
};

struct BRD_ORBIT
{
    float x;
    float y;
    float z;
    float elevation;
    float yaw;
    float unk_14;
};

class CBOARDING_CAMERA
{
public:
    CBOARDING_CAMERA(BRD_ORBIT *target);
    virtual ~CBOARDING_CAMERA();

    void SetAngles(float elevation, float yaw);
    void AddDelta(float dx, float dy);
    void UpdateOrbit();
    void Update(float delta);

    byte m_locked;
    BRD_ORBIT *m_target;
    float m_sensitivity;
    float m_elevationDelta;
    float m_yawDelta;
};

class CBOARDING_HUD
{
public:
    CBOARDING_HUD();
    virtual void SetHealth(float value);
    virtual void SetPower(float value, int mode);
    virtual void SetAlpha(float alpha);
    virtual ~CBOARDING_HUD();

    byte Setup(VAPI *api, SERVICE *service, PLAYER *player, float x, float y, byte isLeft);
    void SetPosition(float x, float y);
    void Draw();

    VAPI *m_api;
    SERVICE *m_service;
    PLAYER *m_player;
    long m_texBg;
    long m_texMask;
    long m_font;
    long m_texEnergy;
    TEXTURED_FACE m_panelFaces[BOARDING_PANEL_FACE_COUNT];
    TEXTURED_FACE m_shadowFaces[BOARDING_SHADOW_FACE_COUNT];
    TEXTURED_FACE m_healthFaces[BOARDING_HEALTH_FACE_COUNT];
    TEXTURED_FACE m_powerFaces[BOARDING_POWER_FACE_COUNT];
    TEXTURED_FACE m_energyFaces[BOARDING_ENERGY_FACE_COUNT];
    char m_crewText[BOARDING_CREW_TEXT_CAPACITY];
    RECT_F m_crewRect;
    char m_maxCrewText[BOARDING_CREW_TEXT_CAPACITY];
    RECT_F m_maxCrewRect;
    byte m_isLeft;
    byte pad_2E1[3];
    int m_maxCrew;
    dword unk_2E8;
    float m_alpha;
};

class CActorController
{
public:
    CActorController(CBOARDING_HOOK *hook, PLAYER *player, CBOARDING_HUD *hud);
    virtual ~CActorController();
    virtual void SetOpponent(CActorController *opponent);
    virtual void OnEvent(int type, int id, char eventFlags);
    virtual void Update(float delta);
    virtual void OnKeyDown(int key);
    virtual void OnKeyUp(int key);
    virtual void OnHit(char wasBlocked);

    int FindAction(int id);
    byte StartAction(int id, float delay, float hitFraction, dword flags);
    void SetActionPos(float progress);
    void StopAction();
    int GetCurrentActionId();
    float GetActionDuration();
    float GetActionPos();
    float GetActionTimeToEnd();
    void Advance(float delta);
    void UpdateHud();
    void PlayHook();
    byte LoadActionFile(const char *name);
    void AdjustWeights(float *weights, int index, float factor);
    void ClampWeights(float *weights, float upper, float lower);
    float CalcDamage();

    float GetHealth() const
    {
        return m_health;
    }

    float GetPower() const
    {
        return m_power;
    }

    const char *m_stepSound;
    CBOARDING_HUD *m_hud;
    CActorController *m_opponent;
    CBOARDING_HOOK *m_hook;
    BRD_ACTION_ENTRY *m_actions;
    int m_actionCount;
    int m_currentAction;
    float m_actionPos;
    float m_actionStart;
    float m_actionEnd;
    float m_startDelay;
    float m_hitPos;
    dword m_actionFlags;
    float m_power;
    float m_powerRegen;
    float m_health;
    float m_lastDamage;
    float m_attackSkill;
    float m_damageTakenScale;
    float m_energyLevel;
    float m_invCrew;
    float m_eventPos;
    byte m_stopped;
    byte m_deathStarted;
    byte m_dying;
    byte pad_5F;
    float m_minAttackPower;
    float m_maxAttackPower;
    float m_minBlockPower;
    float m_maxBlockPower;
    PLAYER *m_player;
};

class CBOARDING_PLAYER : public CActorController
{
public:
    CBOARDING_PLAYER(CBOARDING_HOOK *hook, PLAYER *player, CBOARDING_HUD *hud);
    virtual ~CBOARDING_PLAYER();
    virtual void Update(float delta);
    virtual void OnKeyDown(int key);
    virtual void OnKeyUp(int key);

    byte CheckAction(int id);

    byte m_hit2Request;
    byte m_hit1Request;
    byte m_hit3Request;
    byte m_hit4Request;
    byte m_attackModifier;
    byte m_blockLowRequest;
    byte m_blockHighRequest;
    byte m_modifierHeld;
};

class CBOARDING_FIGHTER : public CActorController
{
public:
    CBOARDING_FIGHTER(CBOARDING_HOOK *hook, PLAYER *player, CBOARDING_HUD *hud);
    virtual ~CBOARDING_FIGHTER();
    virtual void SetOpponent(CActorController *opponent);
    virtual void OnEvent(int type, int id, char eventFlags);
    virtual void Update(float delta);
    virtual void OnHit(char wasBlocked);

    float m_attackWeights[BOARDING_ATTACK_WEIGHT_COUNT];
    float m_attackCooldownFactor;
    float m_attackWeightMax;
    float m_attackWeightMin;
    float m_specialChance;
    byte m_followUpAttack;
    byte m_canAct;
    word pad_96;
    float m_blockWeights[BOARDING_BLOCK_WEIGHT_COUNT];
    float m_blockWeightMax;
    float m_blockWeightMin;
    float m_parryWeights[BOARDING_PARRY_WEIGHT_COUNT];
    float m_parryWeightMax;
    float m_parryWeightMin;
    float m_attackPowerThreshold;
    float m_specialPowerThreshold;
    float m_attackCooldown;

    void ChooseAttack(int index);
    void ChooseSpecial(int index);
    void AttackHit(int index);
};

class CActorController;

class CBOARDING_IFACE
{
public:
    virtual void OnActorEvent(CActorController *actor) = 0;
    virtual void OnActorSide(char side, CActorController *actor) = 0;
    virtual void OnActorHit(CActorController *actor) = 0;
    virtual void OnInvoke(void *soundName) = 0;
    virtual byte IsFort() = 0;
};

struct BRD_PREDEF_MANS_POSITION
{
    GAME_VECTOR m_leftPos;
    GAME_VECTOR m_leftRot;
    GAME_VECTOR m_rightPos;
    GAME_VECTOR m_rightRot;
};

class CBoarding : public CBOARDING_IFACE, public GAME_ENTITY
{
public:
    CBoarding();
    virtual ~CBoarding();

    virtual BOOL Init(void *_api);
    virtual long Execute(dword DeltaTime);
    virtual long Realize(dword DeltaTime, long viewport_code);
    virtual long ProcessMessage(dword Msg, dword wParam, dword lParam);
    virtual long ProcessMessage(LPBYTE data);

    virtual void OnActorEvent(CActorController *actor);
    virtual void OnActorSide(char side, CActorController *actor);
    virtual void OnActorHit(CActorController *actor);
    virtual void OnInvoke(void *soundName);
    virtual byte IsFort();

    byte Init(PLAYER *RealPlayer, PLAYER *RivalPlayer);
    byte LoadDecoration(PLAYER *RealPlayer, PLAYER *RivalPlayer, BRD_PREDEF_MANS_POSITION *pdef);
    int LoadMan(PLAYER *player, char *name);
    void LoadActions(char *name, CActorController *ac);
    void Release();
    int CreateLight(const CVECTOR &pos, const CVECTOR &spect, long flags, float intensity, float attenuation);
    void EndBoarding();
    void PlayMovie(char *actionName);
    byte HitCheck(float attackSkill, float damage, float actorHealth);

    VAPI *m_api;
    SERVICE *m_renderService;
    SOUND_API *m_soundService;
    KEY_TABLE *m_keyTable;
    int m_screenW;
    int m_screenH;
    long m_texBlood;
    long m_modelId;
    int m_modelLeft;
    int m_modelRight;
    long m_texShadow1;
    long m_texShadow2;
    long m_viewId;
    CBOARDING_CAMERA m_camera;
    CBOARDING_HOOK *m_hookLeft;
    CBOARDING_HOOK *m_hookRight;
    CActorController *m_actorLeft;
    CActorController *m_actorRight;
    int m_startTimer;
    byte m_started;
    byte pad_1BD[3];
    int m_light1;
    int m_light2;
    BRD_LIGHT *m_lightObj;
    byte m_battleOn;
    byte pad_1CD[3];
    int m_battleTimeLeft;
    int m_endKeyDelay;
    byte m_cameraDirection;
    float m_orbitSpeed;
    byte m_playerWon;
    byte m_ended;
    byte pad_1E2[2];
    CBOARDING_HUD m_hudLeft;
    CBOARDING_HUD m_hudRight;
    PLAYER *m_rival;
    LAYER_DATA m_viewSave;
    byte m_savedViewChar;
    byte m_restoreView;
    byte pad_7EA[2];
    int m_introTimer;
    float m_lightScale;
    long m_texLight;
    int m_lightTimer;
    byte m_fort;
    byte m_movieStarted;
    char m_movieAction[BOARDING_ACTION_NAME_CAPACITY];
    char m_endAction[BOARDING_ACTION_NAME_CAPACITY];
    char pad_83E[2];
    int m_ratio;
    long m_texShader;
    byte m_hitEnabled;
    byte pad_849[3];
    int m_hitTimer;
    CActorController *m_hitActor;
    float m_totalTime;
};

int __stdcall BoardingStrHash(const char *text);
void AdjustWeights(float *weights, int index, float factor);
void ClampWeights(float *weights, float upper, float lower);

extern CBoarding *g_boarding;
extern byte g_blockKey;
extern byte g_attackKey;

extern BRD_ACTION_DEF g_actionDefs[BOARDING_ACTION_DEF_COUNT];

#endif
