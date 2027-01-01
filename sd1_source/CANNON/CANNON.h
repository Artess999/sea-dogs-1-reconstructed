#ifndef _CANNON_H_
#define _CANNON_H_

#include <windows.h>
#include "d_types.h"
#include "engine_views.h"
#include "game_data.h"
#include "cvector.h"
#include "idf.h"
#include "entity.h"
#include "game_entity.h"
#include "shot_data.h"
#include "player_types.h"
#include "message.h"
#include "message_cursor.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"
#include "log.h"

#define CANNON_WEAPON_TYPE_COUNT 32
class PLAYER;
class CANNON_ENTITY;
class CANNON_LIGHT;
class CANNON;

#include "world_data.h"
#include "ui_globals.h"

#define CANNON_GUN_COUNT 128

#define CANNON_TARGET_CAPACITY 256
#define CANNON_BORT_COUNT 5
#define CANNON_LIGHT_COUNT 4

#define CANNON_MESSAGE_TEXT_CAPACITY 256
#define CANNON_AMMO_NAME_CAPACITY 32
#define CANNON_AMMO_TYPE_COUNT 4

class CANNON_LIGHT
{
public:
    CANNON_LIGHT();
    virtual ~CANNON_LIGHT();

    void Launch(float x, float y, float z, float vx, float vy, float vz);
    void Update(dword delta);

    float m_posX;
    float m_posY;
    float m_posZ;
    CVECTOR m_velocity;
    long m_handle;
    int m_timer;
    RENDER_NODE *m_node;
    SERVICE *m_service;
    float m_angle;
};

class CANNON_ENTITY
{
public:
    virtual ~CANNON_ENTITY();
    virtual dword Init(void *api);
    virtual dword f2(dword delta);
    virtual dword Execute(dword DeltaTime);
    virtual long Realize(dword DeltaTime, long viewportCode);
    virtual dword ProcessMessage(LPBYTE pMData);
    virtual dword ProcessMessage(dword iMsg, dword wParam, dword lParam);
    virtual dword LoadState(dword state);
    virtual dword CreateState(dword state, dword mode);

    byte pad_004[0x3C];
    byte m_flags;
    byte pad_041[0x0F];
    PLAYER *m_ship;
    byte pad_054[0xB0];
    float m_axisX;
    float m_axisY;
    float m_axisZ;
    byte pad_110[0x10];
    float m_maxY;
    byte pad_124[0x1C];
    float m_posX;
    float m_posY;
    float m_posZ;
    float m_pitch;
    float m_yaw;
    float m_roll;
};

struct CANNON_TARGET_RECORD
{
    int id;
    PLAYER *ship;
    byte pad_008[0x100];
};

struct CANNON_GUN
{
    CVECTOR m_localPosition;
    CVECTOR m_localRotation;
    int unk_18;
    int m_active;
    int m_bort;
    int m_timer;
    int m_firing;
};

struct CANNON_BORT
{
    CVECTOR aim;
    float m_pitch;
    float m_yaw;
    float m_roll;
    int m_reloadTimer;
    int m_gunCount;
    int unk_20;
    float m_targetDistance;
    int m_reloadTime;
    float m_fireRange;
    float m_damage;
    float m_dispersion;
};

struct CANNON_HIT_RECORD
{
    dword m_id;
    void *m_ship;
    dword unk_08;
    dword m_flags;
};

struct CANNON_WEAPON_TYPE
{
    float reloadTime;
    float fireRange;
    float damage;
};

class CANNON : public GAME_ENTITY
{
public:
    virtual ~CANNON()
    {
        UnloadCannons();
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword dtime);
    virtual long ProcessMessage(dword iMsg, dword wParam, dword lParam);
    virtual long ProcessMessage(LPBYTE pMData);

    inline void InitLight(int index)
    {
        SERVICE *renderService = m_renderService;
        m_lights[index].m_service = renderService;
    }

    inline CANNON_ENTITY *GetShipEntity()
    {
        dword shipId = (dword)m_ship->m_profile.m_nodeHandle;
        return (CANNON_ENTITY *)m_api->GetEntity(shipId);
    }

    float CalculateAngleForCannon(int bort, float angle);
    float CalculateAngle(int bort, float angle);
    BOOL CheckAngleX(long bort, float angle_x);
    int GetFirstCannonIdxFromBort(long bort);
    void FireSingleCannon(long idx);
    int AcceptStateChanges();
    void LoadWeaponTypes();
    dword AddCannon(CVECTOR v1, CVECTOR v2, long direction, long wtype, float dispers, float rtime);
    int Add_Object(long id);
    int Del_Object(long id);
    void UnloadCannons();
    int LoadCannon(long idx);
    int isFriend(long id);
    int isEnemy(long id);
    int GetBortFromAngle(float angle);
    int GetBortFromAngleForShip(float angle);
    double GetMaximumDistance();
    float GetMaximumDistance(long bort);
    BOOL isCanFire(long bort, CVECTOR *v_src, CVECTOR *v_dst);
    void CalculateAllSkills();
    void Fire();
    void AddLight(float x, float y, float z, float vx, float vy, float vz, float angle);

    WORLD_DATA m_world;
    CANNON_LIGHT m_lights[CANNON_LIGHT_COUNT];
    VAPI *m_api;
    VAPI_DISPATCH_OBJECT *m_dispatch;
    VAPI_DISPATCH_OBJECT *m_dispatch2;
    SOUND_API *m_soundService;
    SERVICE *m_renderService;
    byte pad_33AB0[0x08];
    PLAYER *m_ship;
    PLAYER *m_flagship;
    char m_message[CANNON_MESSAGE_TEXT_CAPACITY];
    int m_messageTimer;
    long m_soundHandle;
    int unk_33BC8;
    int m_fortId;
    CANNON_WEAPON_TYPE m_weaponTypes[CANNON_WEAPON_TYPE_COUNT];
    CANNON_BORT m_borts[CANNON_BORT_COUNT];
    int m_bortsLoaded;
    int m_initialReloadPending;
    int m_ready;
    CANNON_GUN m_guns[CANNON_GUN_COUNT];
    FORT_CANNON_SHOT *m_fortShots;
    int m_fortShotCount;
    int m_cannonCount;
    char m_lastAmmoName[CANNON_AMMO_NAME_CAPACITY];
    int m_manualAim;
    float m_aimPointX;
    float m_aimPointZ;
    int m_preserveReload;
    byte pad_354B0[0x38];
    float m_fireRangeMod;
    byte pad_354EC[0x0C];
    int m_usingKnippels;
    int m_planeId;
    long m_cameraId;
    long m_targetId;
    int m_navigatorId;
    int m_fortCannonId;
    byte pad_35510[0x08];
    int m_autoFireTimer;
    int m_gunReadyTimer;
    dword *m_teamFlags;
    int m_aimTargetId;
    int m_fireDelayMax;
    float m_accuracyFactor;
    float m_reloadReduction;
    int m_coordinationUpgrade;
    int m_accuracyUpgrade;
    int m_reloadUpgrade;
    int m_reloadMin;
    int m_coordinationMin;
    int m_coordinationMax;
    CANNON_TARGET_RECORD m_targets[CANNON_TARGET_CAPACITY];
    int m_targetCount;
    byte pad_45D50[0x14];
};

#endif
