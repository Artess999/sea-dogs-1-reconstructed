#ifndef _SHIP_ENTITY_H_
#define _SHIP_ENTITY_H_

#include <windows.h>
#include "d_types.h"
#include "cvector.h"
#include "game_entity.h"
#include "idf_reader.h"

class PLAYER;
class LOCALIZED_PATH;
class VAPI;
class SERVICE;
class SOUND_API;
class KEY_TABLE;
class COORDINATOR;
struct SHIP_ENTRY;

// ---------------------------------------------------------------------------
// SHIP_STATE is the 0xD8-byte physics/state block at SHIP +0x158.
// ---------------------------------------------------------------------------
struct SHIP_STATE
{
    dword m_flags;                // +0x00 (SHIP+0x158)
    dword m_enemyId;              // +0x04 (SHIP+0x15C)
    float m_forwardDrag;          // +0x08 (0.01f) forward resistance
    float m_secondaryDrag;        // +0x0C (0.04f) secondary resistance derived from forward drag
    float m_turnDrag;             // +0x10 (0.2f) lateral/turn resistance
    float m_mass;                 // +0x14 (0.5f) inertia divisor (sqrt of hull volume)
    float m_windForceScale;       // +0x18 (0.002f) wind force coefficient
    float unk_1C;                 // +0x1C (0.07075f)
    float m_timeAccum;            // +0x20 (SHIP+0x178)
    CVECTOR m_pos;                // +0x24 (SHIP+0x17C)
    CVECTOR m_ang;                // +0x30 (SHIP+0x188)
    CVECTOR m_speed;              // +0x3C (SHIP+0x194)
    CVECTOR m_angSpeed;           // +0x48 (SHIP+0x1A0)
    float m_sailState;            // +0x54 (SHIP+0x1AC)
    float m_steer;                // +0x58 (SHIP+0x1B0) steering input [-1..1]
    float unk_1B4;                // +0x5C
    double m_hullRepairFraction;  // +0x60 (SHIP+0x1B8) fractional hull repair accumulator
    double m_plankCredit;         // +0x68 (SHIP+0x1C0) leftover planks converted to hull repair
    int m_sailLevel;              // +0x70 (SHIP+0x1C8)
    int m_cargoCapacity;          // +0x74 (SHIP+0x1CC)
    int unk_1D0;                  // +0x78 (SHIP+0x1D0)
    CVECTOR m_sinkAngVel;         // +0x7C .. +0x87 (SHIP+0x1D4)
    CVECTOR m_navTarget;          // +0x88 .. +0x93
    dword m_entityId;             // +0x94 (SHIP+0x1EC)
    char m_enemyName[0x20];       // +0x98 (SHIP+0x1F0)
    char m_entityName[0x20];      // +0xB8 (SHIP+0x210)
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
    void HitEffect(float x, float y, float z, char flag);
    void UpdateSails();
    bool IsMode(int mode);

    SHIP_STATE m_state;            // +0x158 .. +0x22F
    LOCALIZED_PATH *m_path;        // +0x230
    char m_textHoldFull[0x100];    // +0x234 .. +0x333
    char m_textYouGot[0x100];      // +0x334 .. +0x433
    char m_textDestroy[0x100];     // +0x434 .. +0x533
    char m_textExp[0x100];         // +0x534 .. +0x633
    char m_textCritical[0x100];    // +0x634 .. +0x733
    char m_goodsNames[128][128];   // +0x734 .. +0x4733
    float m_stormStrength;         // +0x4734 storm angular perturbation strength
    float m_stormRemaining;        // +0x4738 storm duration remaining (seconds)
    int m_waypointCount;           // +0x473C
    int m_waypointIndex;           // +0x4740
    void *m_waypoints;             // +0x4744 CVECTOR waypoint array
    byte m_requestNavigator;       // +0x4748 request navigator route on next Move
    byte unk_4749[3];              // +0x4749 .. +0x474B
    float m_waypointElapsed;       // +0x474C
    float unk_4750;                // +0x4750 set to 1.0 by Init
    byte m_avoidingEnemy;          // +0x4754
    byte unk_4755[3];              // +0x4755 .. +0x4757
    float m_waypointTurnDir;       // +0x4758 -1/0/1 waypoint turn direction
    dword unk_475C;                // +0x475C
    dword unk_4760;                // +0x4760
    dword unk_4764;                // +0x4764
    int m_damageHandle;            // +0x4768
    int m_watertrailHandle;        // +0x476C
    int m_smokeHandle;             // +0x4770
    int m_alphablenderHandle;      // +0x4774
    int m_alphablenderData;        // +0x4778 event data returned by alphablender
    int m_explosionHandle;         // +0x477C
    PLAYER *m_mainPlayer;          // +0x4780
    dword unk_4784;                // +0x4784
    double m_lastDate;             // +0x4788
    dword unk_4790;                // +0x4790
    dword m_shipMeshHandle;        // +0x4794 main hull mesh handle
    CVECTOR m_waveDamping;         // +0x4798
    CVECTOR m_waveAngularDamping;  // +0x47A4
    CVECTOR m_waveDrift;           // +0x47B0
    float unk_47BC;                // +0x47BC set by collisions
    int unk_47C0;                  // +0x47C0 sound handle released by m_soundService s03
    int m_sinkSoundHandle;         // +0x47C4
    int m_rotateSoundHandle;       // +0x47C8
    dword unk_47CC;                // +0x47CC
    float m_waveOffset;            // +0x47D0
    dword unk_47D4;                // +0x47D4
    SHIP_STATE m_savedState;       // +0x47D8 .. +0x48AF
    float m_baseSpeedDrag;         // +0x48B0
    float m_baseSecondaryDrag;     // +0x48B4
    float m_baseTurnDrag;          // +0x48B8
    int m_damageTimer;             // +0x48BC
    dword unk_48C0;                // +0x48C0
    COORDINATOR *m_coordinator;    // +0x48C4
    byte m_steerRight;             // +0x48C8 steer input +1 while held
    byte m_steerLeft;              // +0x48C9 steer input -1 while held
    byte unk_48CA[2];              // +0x48CA .. +0x48CB
    dword m_spawnSettleCounter;    // +0x48CC counts initial WaveMotion settling passes
    char m_formatBuffer[0x204];    // +0x48D0 .. +0x4AD3
    SHIP_ENTRY *m_entries;         // +0x4AD4
    int m_entryCount;              // +0x4AD8
    int m_cannonId;                // +0x4ADC
    IDF m_idf;                     // +0x4AE0 .. +0x26D9F
    dword unk_26DA0;               // +0x26DA0
    float m_waveSamples[20];       // +0x26DA4 .. +0x26DF3
    float m_wakeLeftScore;         // +0x26DF4
    float m_wakeRightScore;        // +0x26DF8
    float m_forwardRayScore;       // +0x26DFC
    VAPI *m_api;                   // +0x26E00
    SERVICE *m_renderService;      // +0x26E04
    SOUND_API *m_soundService;     // +0x26E08
    KEY_TABLE *m_controls;         // +0x26E0C
    dword unk_26E10;               // +0x26E10
    dword unk_26E14;               // +0x26E14
    dword unk_26E18;               // +0x26E18
    int m_modelId;                 // +0x26E1C
    dword m_tailIds[32];           // +0x26E20 .. +0x26E9F
};

#endif
