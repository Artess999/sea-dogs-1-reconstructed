#ifndef _BOARDING_H_
#define _BOARDING_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "cvector.h"
#include "face.h"
#include "idf.h"
#include "player_types.h"
#include "log.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"

// ---------------------------------------------------------------------------
// Small engine-side structures used by this module.
// ---------------------------------------------------------------------------

// A text/logging interface returned by API slot 0x30.

// The font/UI control object returned by API slot 0x34. Only the height
// at +0x1314 is read.
struct BRD_FONT_OBJECT
{
    byte unk_0000[0x1314];  // +0x0000 .. +0x1313
    int fontHeight;         // +0x1314
};

struct BRD_POINT
{
    int x;  // +0x00
    int y;  // +0x04
};

// Descriptor passed to API slot 0x110 in CBoarding::InitPlayers.
struct BRD_VIEW_DESC
{
    dword unk_00;        // +0x00 = 5
    dword unk_04;        // +0x04
    dword entityId;      // +0x08 entity id
    dword unk_0C[9];     // +0x0C .. +0x2F
    dword unk_30;        // +0x30 = 0
    dword unk_34;        // +0x34 = 0
    dword screenWidth;   // +0x38 screen width
    dword screenHeight;  // +0x3C screen height
};

// The model/light entity returned by API slot 0x40.
struct BRD_ENTITY
{
    byte unk_000[0x0C];  // +0x000 .. +0x00B
    dword m_flags;       // +0x00C flags
    int m_handle;        // +0x010 handle
    byte unk_014[0xD0];  // +0x014 .. +0x0E3
    float unk_E4;        // +0x0E4 set to 100.0 by the actor hook
    byte unk_E8[0x58];   // +0x0E8 .. +0x13F
    float m_posX;        // +0x140
    float m_posY;        // +0x144 decoration offset
    float m_posZ;        // +0x148
    float m_rotX;        // +0x14C
    float m_rotY;        // +0x150
    float m_rotZ;        // +0x154
};

// The light descriptor filled by CBoarding::CreateLight.
struct BRD_LIGHT
{
    dword unk_00;       // +0x00
    dword unk_04;       // +0x04
    dword flags;        // +0x08
    CVECTOR pos;        // +0x0C .. +0x17
    dword unk_18;       // +0x18
    dword unk_1C;       // +0x1C
    dword unk_20;       // +0x20
    CVECTOR color;      // +0x24 .. +0x2F
    float intensity;    // +0x30
    float attenuation;  // +0x34
};

// The shared two-dimensional rendering service (API slot 0xEC context 2/3).
class BRD_SERVICE
{
public:
    virtual ~BRD_SERVICE();                                        // +0x00
    virtual void PlaySound(void *soundName, dword, dword);         // +0x04
    virtual void unkSlot08();                                      // +0x08
    virtual void unkSlot0C();                                      // +0x0C
    virtual void unkSlot10();                                      // +0x10
    virtual void unkSlot14();                                      // +0x14
    virtual dword LoadTexture(char *textureName);                  // +0x18
    virtual void unkSlot1C();                                      // +0x1C
    virtual void unkSlot20();                                      // +0x20
    virtual void unkSlot24();                                      // +0x24
    virtual void unkSlot28();                                      // +0x28
    virtual void unkSlot2C();                                      // +0x2C
    virtual void DrawFace(void *face, dword texture);              // +0x30
    virtual void unkSlot34();                                      // +0x34
    virtual void unkSlot38();                                      // +0x38
    virtual void unkSlot3C();                                      // +0x3C
    virtual void unkSlot40();                                      // +0x40
    virtual void unkSlot44();                                      // +0x44
    virtual void unkSlot48();                                      // +0x48
    virtual void unkSlot4C();                                      // +0x4C
    virtual int GetAttachCount(dword handle);                      // +0x50
    virtual dword GetAttachItem(void *outDataA, void *outDataB, dword handle, int index);  // +0x54
    virtual void unkSlot58();                                                              // +0x58
    virtual float SetAnimationPosition(dword handle, float position);                      // +0x5C
    virtual void unkSlot60();                                                              // +0x60
    virtual void unkSlot64();                                                              // +0x64
    virtual void unkSlot68();                                                              // +0x68
    virtual void SetRenderState(dword state, dword value);                                 // +0x6C
    virtual void unkSlot70();                                                              // +0x70
    virtual void *GetViewState();                                                          // +0x74
    virtual void ApplyViewState();                                                         // +0x78
    virtual void unkSlot7C();                                                              // +0x7C
    virtual void unkSlot80();                                                              // +0x80
    virtual void unkSlot84();                                                              // +0x84
    virtual void unkSlot88();                                                              // +0x88
    virtual void unkSlot8C();                                                              // +0x8C
    virtual void unkSlot90();                                                              // +0x90
    virtual void unkSlot94();                                                              // +0x94
    virtual int CreateLight();                                                             // +0x98
    virtual void ReleaseLight(int lightId);                                                // +0x9C
    virtual void *GetLight(int lightId);                                                   // +0xA0
};

// ---------------------------------------------------------------------------
// Geometry and data records.
// ---------------------------------------------------------------------------
struct BRD_ACTION_ENTRY
{
    dword id;     // +0x00
    float start;  // +0x04
    float end;    // +0x08
    float speed;  // +0x0C
    float power;  // +0x10
};

struct BRD_ACTION_DEF
{
    char *name;   // +0x00
    int id;       // +0x04
    float power;  // +0x08
};

// One field of an IDF record (132 bytes).
class CBOARDING_IDF
{
public:
    CBOARDING_IDF();
    virtual ~CBOARDING_IDF();
    virtual BOOL Open(const char *filename);

    void Close();
    BOOL ReadHeader();
    BOOL LoadIndex();
    BOOL LoadRecord(int index);
    const char *FindField(int record, const char *fieldName);
    const char *NextField(int record, const char *fieldName);
    int FindName(const char *name);

    dword unk_0004;               // +0x0004
    int m_recordCount;            // +0x0008
    dword unk_000C;               // +0x000C
    dword m_fieldCount;           // +0x0010
    IDF_FIELD m_fields[32];       // +0x0014 .. +0x1093
    dword m_cacheEnabled;         // +0x1094
    int m_cacheCount;             // +0x1098
    int m_cacheNext;              // +0x109C
    dword m_cacheIds[32];         // +0x10A0 .. +0x111F
    IDF_CACHE_ENTRY m_cache[32];  // +0x1120 .. +0x2219F
    HANDLE m_hFile;               // +0x221A0
    dword m_currentRecord;        // +0x221A4
    dword unk_221A8;              // +0x221A8
    char m_filename[MAX_PATH];    // +0x221AC .. +0x222AF
    dword *m_offsets;             // +0x222B0
    dword *m_keys;                // +0x222B4
    dword unk_222B8;              // +0x222B8
    int m_lastFieldIndex;         // +0x222BC
};

struct BRD_KEY_ENTRY
{
    dword eventType;  // +0x00
    dword pad[2];  // +0x04 .. +0x0B
    dword primaryKey;    // +0x0C
    dword secondaryKey;  // +0x10
};

// The key table returned by the world dispatch event 0xBD4.
class CBOARDING_KEY_TABLE
{
public:
    int Find(int eventType, int keyCode);

    byte unk_000[0x104];       // +0x000 .. +0x103
    BRD_KEY_ENTRY m_keys[96];  // +0x104 .. +0x883 (20-byte entries)
};

struct BRD_ATTACH_ITEM
{
    byte unk_00[0x20];  // +0x00 .. +0x1F
    dword flags;        // +0x20
    dword tag;          // +0x24
};

struct BRD_VIEW_STATE
{
    dword unk_00;  // +0x00
    byte *unk_04;  // +0x04
    dword unk_08;  // +0x08
    dword unk_0C;  // +0x0C
    dword unk_10;  // +0x10
    dword unk_14;  // +0x14
    dword unk_18;  // +0x18
    dword unk_1C;  // +0x1C
};

// The 16-byte callback object used by actors (vtable 0x1000f4f0).
class CBOARDING_HOOK
{
public:
    CBOARDING_HOOK(BRD_ENTITY *entity, VAPI *api, BRD_SERVICE *service);
    virtual void SetAnimationPosition(float position);    // +0x00  (0x10005b20)
    virtual void SetPosition(float x, float y, float z);  // +0x04
    virtual void SetRotation(float x, float y, float z);  // +0x08
    virtual ~CBOARDING_HOOK();                   // +0x0C
    void ToggleSwords(int side);

    BRD_ENTITY *m_entity;    // +0x04
    VAPI *m_api;             // +0x08
    BRD_SERVICE *m_service;  // +0x0C
};

// The orbit/camera helper target stored in the base value block.
struct BRD_ORBIT
{
    float x;       // +0x00
    float y;       // +0x04
    float z;       // +0x08
    float elevation;  // +0x0C
    float yaw;        // +0x10
    float unk_14;     // +0x14
};

union BRD_VALUE_BLOCK
{
    float m_value[6];
    BRD_ORBIT m_orbit;
};

// The mouse/orbit controller at CBoarding+0x190 (vtable 0x1000f4d0).
class CBOARDING_CAMERA
{
public:
    CBOARDING_CAMERA(BRD_ORBIT *target);
    virtual ~CBOARDING_CAMERA();  // +0x00

    void SetAngles(float elevation, float yaw);
    void AddDelta(float dx, float dy);
    void UpdateOrbit();
    void Update(float delta);

    byte m_locked;        // +0x04
    BRD_ORBIT *m_target;  // +0x08
    float m_sensitivity;  // +0x0C
    float m_elevationDelta;  // +0x10
    float m_yawDelta;        // +0x14
};

// The HUD bar/status widget at CBoarding+0x1E4 and +0x4D4.
class CBOARDING_HUD
{
public:
    CBOARDING_HUD();
    virtual void SetHealth(float value);           // +0x00 (0x10006290)
    virtual void SetPower(float value, int mode);  // +0x04 (0x10006440)
    virtual void SetAlpha(float alpha);            // +0x08 (0x10006590)
    virtual ~CBOARDING_HUD();                      // +0x0C

    byte Setup(VAPI *api, BRD_SERVICE *service, PLAYER *player, float x, float y, byte isLeft);
    void SetPosition(float x, float y);
    void Draw();

    VAPI *m_api;                // +0x04
    BRD_SERVICE *m_service;     // +0x08
    PLAYER *m_player;           // +0x0C
    dword m_texBg;              // +0x10
    dword m_texMask;            // +0x14
    dword m_font;               // +0x18
    dword m_texEnergy;          // +0x1C
    TEXTURED_FACE m_panelFaces[4];   // +0x20 .. +0x9F
    TEXTURED_FACE m_shadowFaces[4];  // +0xA0 .. +0x11F
    TEXTURED_FACE m_healthFaces[4];  // +0x120 .. +0x19F
    TEXTURED_FACE m_powerFaces[4];   // +0x1A0 .. +0x21F
    TEXTURED_FACE m_energyFaces[4];  // +0x220 .. +0x29F
    char m_crewText[0x10];           // +0x2A0 .. +0x2AF
    RECT_F m_crewRect;               // +0x2B0 .. +0x2BF
    char m_maxCrewText[0x10];        // +0x2C0 .. +0x2CF
    RECT_F m_maxCrewRect;            // +0x2D0 .. +0x2DF
    byte m_isLeft;                   // +0x2E0
    byte pad_2E1[3];            // +0x2E1 .. +0x2E3
    int m_maxCrew;              // +0x2E4
    dword unk_2E8;              // +0x2E8
    float m_alpha;              // +0x2EC
};

// ---------------------------------------------------------------------------
// Actor classes.
// ---------------------------------------------------------------------------

class CBOARDING_ACTOR
{
public:
    CBOARDING_ACTOR(CBOARDING_HOOK *hook, PLAYER *player, CBOARDING_HUD *hud);
    virtual ~CBOARDING_ACTOR();
    virtual void SetOpponent(CBOARDING_ACTOR *opponent);
    virtual void OnEvent(int type, int id, char flag);
    virtual void Update(float delta);
    virtual void OnKeyDown(int key);
    virtual void OnKeyUp(int key);
    virtual void OnHit(char flag);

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
    void LoadActionFile(const char *name);
    void AdjustWeights(float *weights, int index, float factor);
    void ClampWeights(float *weights, float upper, float lower);
    float CalcDamage();

    const char *m_stepSound;      // +0x04
    CBOARDING_HUD *m_hud;         // +0x08
    CBOARDING_ACTOR *m_opponent;  // +0x0C
    CBOARDING_HOOK *m_hook;       // +0x10
    BRD_ACTION_ENTRY *m_actions;  // +0x14
    int m_actionCount;            // +0x18
    int m_currentAction;          // +0x1C
    float m_actionPos;            // +0x20
    float m_actionStart;          // +0x24
    float m_actionEnd;            // +0x28
    float m_startDelay;           // +0x2C
    float m_hitPos;               // +0x30
    dword m_actionFlags;          // +0x34
    float m_power;                // +0x38
    float m_powerRegen;           // +0x3C
    float m_health;               // +0x40
    float m_lastDamage;           // +0x44
    float m_attackSkill;          // +0x48
    float m_damageTakenScale;     // +0x4C
    float m_energyLevel;          // +0x50
    float m_invCrew;              // +0x54
    float m_eventPos;             // +0x58
    byte m_stopped;               // +0x5C
    byte m_deathStarted;          // +0x5D
    byte m_dying;                 // +0x5E
    byte pad_5F;             // +0x5F
    float m_minAttackPower;  // +0x60
    float m_maxAttackPower;  // +0x64
    float m_minBlockPower;   // +0x68
    float m_maxBlockPower;   // +0x6C
    PLAYER *m_player;        // +0x70
};

class CBOARDING_PLAYER : public CBOARDING_ACTOR
{
public:
    CBOARDING_PLAYER(CBOARDING_HOOK *hook, PLAYER *player, CBOARDING_HUD *hud);
    virtual ~CBOARDING_PLAYER();
    virtual void Update(float delta);
    virtual void OnKeyDown(int key);
    virtual void OnKeyUp(int key);

    byte CheckAction(int id);

    byte m_hit2Request;       // +0x74
    byte m_hit1Request;       // +0x75
    byte m_hit3Request;       // +0x76
    byte m_hit4Request;       // +0x77
    byte m_attackModifier;    // +0x78
    byte m_blockLowRequest;   // +0x79
    byte m_blockHighRequest;  // +0x7A
    byte m_modifierHeld;      // +0x7B
};

class CBOARDING_FIGHTER : public CBOARDING_ACTOR
{
public:
    CBOARDING_FIGHTER(CBOARDING_HOOK *hook, PLAYER *player, CBOARDING_HUD *hud);
    virtual ~CBOARDING_FIGHTER();
    virtual void SetOpponent(CBOARDING_ACTOR *opponent);
    virtual void OnEvent(int type, int id, char flag);
    virtual void Update(float delta);
    virtual void OnHit(char flag);

    float m_attackWeights[4];      // +0x74 .. +0x83
    float m_attackCooldownFactor;  // +0x84
    float m_attackWeightMax;       // +0x88
    float m_attackWeightMin;       // +0x8C
    float m_specialChance;         // +0x90
    byte m_followUpAttack;         // +0x94
    byte m_canAct;                 // +0x95
    word pad_96;    // +0x96
    float m_blockWeights[4];        // +0x98 .. +0xA7
    float m_blockWeightMax;         // +0xA8
    float m_blockWeightMin;         // +0xAC
    float m_parryWeights[4];        // +0xB0 .. +0xBF
    float m_parryWeightMax;         // +0xC0
    float m_parryWeightMin;         // +0xC4
    float m_attackPowerThreshold;   // +0xC8
    float m_specialPowerThreshold;  // +0xCC
    float m_attackCooldown;         // +0xD0

    void ChooseAttack(int index);
    void ChooseSpecial(int index);
    void AttackHit(int index);
};

// ---------------------------------------------------------------------------
// Main entity.
// ---------------------------------------------------------------------------

class CBOARDING_BASE : public Entity
{
public:
    CBOARDING_BASE();
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword delta, dword code);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5);

    dword m_id;                // +0x004
    dword unk_08;              // +0x008
    dword m_flags;             // +0x00C
    long m_handle;             // +0x010
    dword unk_14;              // +0x014
    dword unk_18;              // +0x018
    char pad0[0x0C];           // +0x01C .. +0x027
    dword unk_28;              // +0x028
    char pad1[0x08];           // +0x02C .. +0x033
    dword unk_34;              // +0x034
    char pad2[0x08];           // +0x038 .. +0x03F
    dword unk_40;              // +0x040
    char pad3[0x0C];           // +0x044 .. +0x04F
    void *m_realPlayer;        // +0x050
    char pad4[0x30];           // +0x054 .. +0x083
    float m_matrix[16];        // +0x084 .. +0x0C3
    char pad5[0x40];           // +0x0C4 .. +0x103
    dword unk_104[3];          // +0x104 .. +0x10F
    char pad6[0x0C];           // +0x110 .. +0x11B
    dword unk_11C;             // +0x11C
    dword unk_120;             // +0x120
    dword unk_124;             // +0x124
    char pad7[0x18];           // +0x128 .. +0x13F
    BRD_VALUE_BLOCK m_values;  // +0x140 .. +0x157
};

class CBOARDING_ACTOR;

class CBOARDING_IFACE
{
public:
    virtual void OnActorEvent(CBOARDING_ACTOR *actor) = 0;           // +0x00 (0x10004a50)
    virtual void OnActorSide(int side, CBOARDING_ACTOR *actor) = 0;  // +0x04 (0x10004ac0)
    virtual void OnActorHit(CBOARDING_ACTOR *actor) = 0;             // +0x08 (0x10004b20)
    virtual void OnInvoke(void *soundName) = 0;                      // +0x0C (0x10004fc0)
    virtual byte IsFort() = 0;                                       // +0x10 (0x10004fe0)
};

// The player-model record used by LoadDecoration's output array.
struct BRD_PREDEF_MANS_POSITION
{
    float m_leftPos[3];   // +0x00 .. +0x0B
    float m_leftRot[3];   // +0x0C .. +0x17
    float m_rightPos[3];  // +0x18 .. +0x23
    float m_rightRot[3];  // +0x24 .. +0x2F
};

class CBoarding : public CBOARDING_IFACE, public CBOARDING_BASE
{
public:
    CBoarding();
    virtual ~CBoarding();

    // Entity / CBOARDING_BASE overrides.
    virtual dword Init(void *api);
    virtual dword Execute(dword DeltaTime);
    virtual dword Realize(dword DeltaTime, dword viewport_code);
    virtual dword ProcessMessage(dword Msg, dword wParam, dword lParam);
    virtual dword ProcessMessage(LPBYTE data);

    // CBOARDING_IFACE overrides.
    virtual void OnActorEvent(CBOARDING_ACTOR *actor);
    virtual void OnActorSide(int side, CBOARDING_ACTOR *actor);
    virtual void OnActorHit(CBOARDING_ACTOR *actor);
    virtual void OnInvoke(void *soundName);
    virtual byte IsFort();

    // Module methods.
    byte InitPlayers(PLAYER *real, PLAYER *rival);
    byte LoadDecoration(PLAYER *real, PLAYER *rival, BRD_PREDEF_MANS_POSITION *out);
    int LoadMan(PLAYER *player, char *nameOut);
    void LoadActions(char *name, CBOARDING_ACTOR *actor);
    void Release();
    int CreateLight(CVECTOR &pos, CVECTOR &color, long flags, float intensity, float attenuation);
    void EndBoarding();
    void PlayMovie(char *actionName);
    byte HitCheck(float health, float damage, float opponentHealth);

    VAPI *m_api;                      // +0x15C
    BRD_SERVICE *m_renderService;     // +0x160
    BRD_SERVICE *m_soundService;      // +0x164
    CBOARDING_KEY_TABLE *m_keyTable;  // +0x168
    int m_screenW;                    // +0x16C
    int m_screenH;                    // +0x170
    dword m_texBlood;                 // +0x174
    int m_modelId;                    // +0x178
    int m_modelLeft;                  // +0x17C
    int m_modelRight;                 // +0x180
    dword m_texShadow1;               // +0x184
    dword m_texShadow2;               // +0x188
    int m_viewId;                     // +0x18C
    CBOARDING_CAMERA m_camera;        // +0x190 .. +0x1A7
    CBOARDING_HOOK *m_hookLeft;       // +0x1A8
    CBOARDING_HOOK *m_hookRight;      // +0x1AC
    CBOARDING_ACTOR *m_actorLeft;     // +0x1B0
    CBOARDING_ACTOR *m_actorRight;    // +0x1B4
    int m_startTimer;                 // +0x1B8
    byte m_started;                   // +0x1BC
    byte pad_1BD[3];                  // +0x1BD .. +0x1BF
    int m_light1;                     // +0x1C0
    int m_light2;                     // +0x1C4
    BRD_LIGHT *m_lightObj;            // +0x1C8
    byte m_battleOn;                  // +0x1CC
    byte pad_1CD[3];                  // +0x1CD .. +0x1CF
    int m_battleTimeLeft;             // +0x1D0
    int m_endKeyDelay;                // +0x1D4
    byte m_cameraDirection;           // +0x1D8
    float m_orbitSpeed;               // +0x1DC
    byte m_playerWon;                 // +0x1E0
    byte m_ended;                     // +0x1E1
    byte pad_1E2[2];                  // +0x1E2 .. +0x1E3
    CBOARDING_HUD m_hudLeft;          // +0x1E4 .. +0x4D3
    CBOARDING_HUD m_hudRight;         // +0x4D4 .. +0x7C3
    PLAYER *m_rival;                  // +0x7C4
    BRD_VIEW_STATE m_viewSave;        // +0x7C8 .. +0x7E7
    byte m_savedViewChar;             // +0x7E8
    byte m_restoreView;               // +0x7E9
    byte pad_7EA[2];                  // +0x7EA .. +0x7EB
    int m_introTimer;                 // +0x7EC
    float m_lightScale;               // +0x7F0
    dword m_texLight;                 // +0x7F4
    int m_lightTimer;                 // +0x7F8
    byte m_fort;                      // +0x7FC
    byte m_movieStarted;              // +0x7FD
    char m_movieAction[0x20];         // +0x7FE .. +0x81D
    char m_endAction[0x20];           // +0x81E .. +0x83D
    char pad_83E[2];                  // +0x83E .. +0x83F
    int m_ratio;                      // +0x840
    dword m_texShader;                // +0x844
    byte m_hitEnabled;                // +0x848
    byte pad_849[3];                  // +0x849 .. +0x84B
    int m_hitTimer;                   // +0x84C
    CBOARDING_ACTOR *m_hitActor;      // +0x850
    float m_totalTime;                // +0x854
};

// ---------------------------------------------------------------------------
// Internal helpers and module data.
// ---------------------------------------------------------------------------

int __stdcall BoardingStrHash(const char *s);
void AdjustWeights(float *weights, int index, float factor);
void ClampWeights(float *weights, float upper, float lower);

extern CBoarding *g_boarding;
extern LOG *g_logObject;
extern byte g_blockKey;
extern byte g_attackKey;

// Module data block.
extern BRD_ACTION_DEF g_actionDefs[19];
extern char g_strToAttackPos[];
extern char g_strHit2[];
extern char g_strHit1[];
extern char g_strHit3[];
extern char g_strHit4[];
extern char g_strBlock2[];
extern char g_strBlock1[];
extern char g_strBlock3[];
extern char g_strBlock4[];
extern char g_strTurnRightAttack[];
extern char g_strTurnRightAttack_2[];
extern char g_strTurnRightAttack_3[];
extern char g_strTurnRightAttack_4[];
extern char g_strPause1[];
extern char g_strPause2[];
extern char g_strPause3[];
extern char g_strDeath1[];
extern char g_strDeath2[];
extern char g_strPain[];
extern char g_strBlock[];
extern char g_strFinch[];
extern char g_strBfall[];
extern char g_strDeath[];
extern char g_strResourceWorldsCharactersDir[];
extern char g_strBIdfSuffix[];
extern char g_strResourceWorldsCharactersBrdAnimIdf[];
extern char g_strAt[];
extern char g_strBoardLog[];
extern char g_strNotFoundActionFormat[];
extern char g_strStartAction[];
extern char g_strEndAction[];
extern char g_strSpeed[];
extern char g_strPower[];
extern char g_strAt_2[];
extern char g_strBoardLog_2[];
extern char g_strErrorActionFormat[];
extern char g_strShadow[];
extern char g_strL[];
extern char g_strShadow_2[];
extern char g_strL_2[];
extern char g_strBlood[];
extern char g_strMakeLight[];
extern char g_strL_3[];
extern char g_strEngland[];
extern char g_strFortBeginEnglishActionRecordKey[];
extern char g_strFortEndEnglishActionRecordKey[];
extern char g_strPirate[];
extern char g_strFortBeginPirateActionRecordKey[];
extern char g_strFortEndPirateActionRecordKey[];
extern char g_strFrance[];
extern char g_strFortBeginFrenchActionRecordKey[];
extern char g_strFortEndFrenchActionRecordKey[];
extern char g_strSpain[];
extern char g_strFortBeginSpanishActionRecordKey[];
extern char g_strFortEndSpanishActionRecordKey[];
extern char g_strError[];
extern char g_strResourceWorldsFortBrdIdf[];
extern char g_strToAll[];
extern char g_strBeginEnglishActionRecordKey[];
extern char g_strEndEnglishActionRecordKey[];
extern char g_strBeginPirateActionRecordKey[];
extern char g_strEndPirateActionRecordKey[];
extern char g_strBeginFrenchActionRecordKey[];
extern char g_strEndFrenchActionRecordKey[];
extern char g_strBeginSpanishActionRecordKey[];
extern char g_strEndSpanishActionRecordKey[];
extern char g_strKayutaCff[];
extern char g_strModel[];
extern char g_strLs[];
extern char g_strResourceWorldsBrdMovesIdf[];
extern char g_strClass[];
extern char g_strClass_2[];
extern char g_strModelMan[];
extern char g_strResourceWorldsCharactersBrdMansIdf[];
extern char g_strEnglishRecordKey[];
extern char g_strEnglishModelField[];
extern char g_strFrenchRecordKey[];
extern char g_strFrenchModelField[];
extern char g_strSpanishRecordKey[];
extern char g_strSpanishModelField[];
extern char g_strPirateRecordKey[];
extern char g_strPirateModelField[];
extern char g_strOtherRecordKey[];
extern char g_strOtherModelField[];
extern char g_strOtherModelNextField[];
extern char g_strEnglishFallbackRecordKey[];
extern char g_strPirateFallbackRecordKey[];
extern char g_strFrenchFallbackRecordKey[];
extern char g_strSpanishFallbackRecordKey[];
extern char g_strModelTemplate[];
extern char g_strModels[];
extern char g_strFormatInt[];
extern char g_strCffSuffix[];
extern char g_strLsModel[];
extern char g_strSwout[];
extern char g_strSwin[];
extern char g_strShader[];
extern char g_strLll[];
extern char g_strLll_2[];
extern char g_strUnderscore[];
extern char g_strS[];
extern char g_strUnderscore_2[];
extern char g_strS_2[];
extern char g_strRansack[];
extern char g_strLl[];
extern char g_strSs[];
extern char g_strLl_2[];
extern char g_strRansack_2[];
extern char g_strLl_3[];
extern char g_strSs_2[];
extern char g_strLl_4[];
extern char g_strS_3[];
extern char g_strBoardingBrdLeftTf[];
extern char g_strBoardingBrdRightTf[];
extern char g_strBoardingBrdMaskTf[];
extern char g_strBoardingEngybrTf[];
extern char g_strFontsFont10hTff[];
extern char g_strFontsFont10hTf[];
extern char g_strFormatInt_2[];
extern char g_strFormatInt_3[];
extern char g_strStoneStepLeft[];
extern char g_strWoodStepLeft[];
extern char g_strStoneStepRight[];
extern char g_strWoodStepRight[];

#endif
