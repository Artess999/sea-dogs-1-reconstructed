#ifndef _SHIP_ENTITY_H_
#define _SHIP_ENTITY_H_

#include <windows.h>
#include "d_types.h"
#include "cvector.h"
#include "game_entity.h"
#include "idf_reader.h"

#define SHIP_WAVE_SAMPLE_COUNT 20

#define SHIP_TAIL_ITEM_COUNT 32

#define SHIP_GOODS_COUNT 128
#define SHIP_GOODS_NAME_CAPACITY 128
#define SHIP_STATE_ENEMY_NAME_CAPACITY 32
#define SHIP_STATE_ENTITY_NAME_CAPACITY 32
#define SHIP_TEXT_CAPACITY 256
#define SHIP_FORMAT_BUFFER_CAPACITY 516

class PLAYER;
class LOCALIZED_PATH;
class VAPI;
class SERVICE;
class SOUND_API;
class KEY_TABLE;
class COORDINATOR;
struct SHIP_ENTRY;

struct SHIP_STATE
{
    dword m_flags;
    dword m_enemyId;
    float m_forwardDrag;
    float m_secondaryDrag;
    float m_turnDrag;
    float m_mass;
    float m_windForceScale;
    float unk_1C;
    float m_timeAccum;
    CVECTOR m_pos;
    CVECTOR m_ang;
    CVECTOR m_speed;
    CVECTOR m_angSpeed;
    float m_sailState;
    float m_steer;
    float unk_1B4;
    double m_hullRepairFraction;
    double m_plankCredit;
    int m_sailLevel;
    int m_cargoCapacity;
    int unk_1D0;
    CVECTOR m_sinkAngVel;
    CVECTOR m_navTarget;
    dword m_entityId;
    char m_enemyName[SHIP_STATE_ENEMY_NAME_CAPACITY];
    char m_entityName[SHIP_STATE_ENTITY_NAME_CAPACITY];
};

class SHIP_MID : public GAME_ENTITY
{
public:
    virtual void OnWave(float value);
};

class SHIP : public SHIP_MID
{
public:
    SHIP();

    virtual ~SHIP();

    virtual BOOL Init(void *api);
    virtual dword f2(dword delta);
    virtual long Execute(dword delta);
    virtual long Realize(dword delta, long viewIndex);
    virtual long ProcessMessage(dword msg, dword key, dword flags);
    virtual long ProcessMessage(BYTE *pData);
    virtual void OnWave(float value);
    virtual void Move(float ftime);
    virtual void PointMove();
    virtual void WaveMotion(float ftime);
    virtual void Sink(PLAYER *player);

    void ExecutePhysics(float ftime);
    int AdvancedExecute(dword dtime);
    int Update(SHIP_STATE *state, CVECTOR *wind, float dtime);
    int LoadDef();
    void Ship2Ship(PLAYER *player);
    bool CriticalHit(PLAYER *iam, PLAYER *enemy, CVECTOR pnt);
    void HitEffect(float x, float y, float z, char forced);
    void UpdateSails();
    bool IsMode(int mode);

    SHIP_STATE m_state;
    LOCALIZED_PATH *m_path;
    char m_textHoldFull[SHIP_TEXT_CAPACITY];
    char m_textYouGot[SHIP_TEXT_CAPACITY];
    char m_textDestroy[SHIP_TEXT_CAPACITY];
    char m_textExp[SHIP_TEXT_CAPACITY];
    char m_textCritical[SHIP_TEXT_CAPACITY];
    char m_goodsNames[SHIP_GOODS_COUNT][SHIP_GOODS_NAME_CAPACITY];
    float m_stormStrength;
    float m_stormRemaining;
    int m_waypointCount;
    int m_waypointIndex;
    CVECTOR *m_waypoints;
    byte m_requestNavigator;
    byte unk_4749[3];
    float m_waypointElapsed;
    float unk_4750;
    byte m_avoidingEnemy;
    byte unk_4755[3];
    float m_waypointTurnDir;
    dword unk_475C;
    dword unk_4760;
    dword unk_4764;
    long m_damageHandle;
    long m_watertrailHandle;
    long m_smokeHandle;
    long m_alphablenderHandle;
    int m_alphablenderData;
    long m_explosionHandle;
    PLAYER *m_mainPlayer;
    dword unk_4784;
    double m_lastDate;
    dword unk_4790;
    long m_shipMeshHandle;
    CVECTOR m_waveDamping;
    CVECTOR m_waveAngularDamping;
    CVECTOR m_waveDrift;
    float m_collisionState;
    int m_soundHandle;
    long m_sinkSoundHandle;
    long m_rotateSoundHandle;
    dword unk_47CC;
    float m_waveOffset;
    dword unk_47D4;
    SHIP_STATE m_savedState;
    float m_baseSpeedDrag;
    float m_baseSecondaryDrag;
    float m_baseTurnDrag;
    int m_damageTimer;
    dword unk_48C0;
    COORDINATOR *m_coordinator;
    byte m_steerRight;
    byte m_steerLeft;
    byte unk_48CA[2];
    dword m_spawnSettleCounter;
    char m_formatBuffer[SHIP_FORMAT_BUFFER_CAPACITY];
    SHIP_ENTRY *m_entries;
    int m_entryCount;
    int m_cannonId;
    IDF m_idf;
    dword unk_26DA0;
    float m_waveSamples[SHIP_WAVE_SAMPLE_COUNT];
    float m_wakeLeftScore;
    float m_wakeRightScore;
    float m_forwardRayScore;
    VAPI *m_api;
    SERVICE *m_renderService;
    SOUND_API *m_soundService;
    KEY_TABLE *m_controls;
    dword unk_26E10;
    dword unk_26E14;
    dword unk_26E18;
    long m_modelId;
    dword m_tailIds[SHIP_TAIL_ITEM_COUNT];
};

#endif
