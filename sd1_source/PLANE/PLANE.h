#ifndef _PLANE_H_
#define _PLANE_H_

#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "idf_reader.h"
#include "entity.h"
#include "game_entity.h"
#include "ship_entity.h"
#include "player_types.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"
#include "NAVIGATOR/NAVIGATOR.h"

#define PLANE_RECORD_COUNT 48
#define PLANE_CANNON_COUNT 3
#define PLANE_AMMO_COUNT 4
#define PLANE_ORDER_PAYLOAD_COUNT 3
#define PLANE_ORDER_DATA_WORD_COUNT 4

#define PLANE_CANNON_NAME_CAPACITY 64
#define PLANE_AMMO_NAME_CAPACITY 64

#define PLANE_TASK_COUNT 8
#define PLANE_TASK_NAME_CAPACITY 32
#define PLANE_CANNON_DISPLAY_NAME_CAPACITY 32
#define PLANE_AMMO_DISPLAY_NAME_CAPACITY 32
enum PLANE_ORDER_DATA_CODE
{
    PLANE_ORDER_DATA_MOVE = 12
};

enum PLANE_COMMAND_STATE
{
    PLANE_COMMAND_STATE_NONE = -1
};

struct PLANE_ENTITY : GAME_ENTITY
{
    SHIP_STATE m_state;
};

struct PLANE_CANNON
{
    int m_id;
    char m_name[PLANE_CANNON_NAME_CAPACITY];
    int m_reloadTime;
    float m_fireRange;
    int m_damage;
};

struct PLANE_AMMO
{
    int m_id;
    char m_name[PLANE_AMMO_NAME_CAPACITY];
    float m_rangeMod;
    float m_damageMod;
    float m_maxRange;
};

struct PLANE_RECORD
{
    int m_id;
    PLAYER *m_ship;
    dword unk_08;
    dword m_flags;
    int m_issued;
    int m_extCmd;
    int m_extArg;
    dword unk_1C;
    dword unk_20;
    dword unk_24;
    int m_order;
    int m_orderArg;
    dword m_payload[PLANE_ORDER_PAYLOAD_COUNT];
    int m_timer;
    int m_targets[PLANE_RECORD_COUNT];
};

class PLANE : public GAME_ENTITY
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long ProcessMessage(dword, dword, dword);
    virtual long ProcessMessage(LPBYTE pData);

    VAPI *m_api;
    SOUND_API *m_secondaryService;
    SERVICE *m_renderService;
    int m_mode;
    int m_targetCursor;
    PLAYER *m_currentShip;
    dword *m_sideFlags;
    PLANE_CANNON m_cannons[PLANE_CANNON_COUNT];
    PLANE_AMMO m_ammo[PLANE_AMMO_COUNT];
    PLANE_RECORD m_records[PLANE_RECORD_COUNT];
    int m_count;
    NAV_SKY_EVENT m_command;
    dword unk_3490;
    dword unk_3494;
    dword m_active;
    int m_currentId;
    int m_hostileTargetCursor;

    int TickRecords();
    int EvaluateOrders();
    void UpdateAmmoSelection(int index, float distance);
    float GetGroupRatio(int id, int *outSum, int *outTargetersStrength);
    int BuildTargeters(int id, int *out);
    void ChooseShipOrder(int index);
    void AdvanceGroupOrder(int index, int delta);
    int ProcessEngagements();
    void UpdateFleetOrders();
    int UpdateShipEffects();
    void HandleCommand2000(int id, int cmd, dword *commandArg);
    void SetShipOrder(int id, int cmd, dword *commandArg);
    float GetFleetRatio();
    int UpdateTactics();
    int AddShip(int id);
    int IsOwnShip(int id);
    int IsHostile(int idA, int idB);
};

#endif
