#ifndef _PLAYER_TYPES_H_
#define _PLAYER_TYPES_H_

#include "d_types.h"
#include "entity.h"
#include "game_date.h"
#include "game_codes.h"

__inline void AdvanceDwordCursor(dword *&cursor, unsigned int byteCount)
{
    cursor = &cursor[byteCount / sizeof(dword)];
}

#define PLAYER_CHILD_CAPACITY 8
#define PLAYER_SLOT_CAPACITY 6
#define PLAYER_STATS_COUNT 9
#define PLAYER_HULL_DAMAGE_COUNT 16
#define PLAYER_RIG_DAMAGE_COUNT 16
#define PLAYER_RIG_FLAG_DAMAGE_INITIALIZED 0x1

#define PLAYER_GOODS_CAPACITY 128
#define PLAYER_ITEM_CAPACITY 128
#define PLAYER_GOODS_NAME_CAPACITY 32
#define PLAYER_LOCATION_NAME_CAPACITY 64
#define PLAYER_PROFILE_TITLE_CAPACITY 32
#define PLAYER_PROFILE_NAME_CAPACITY 32
#define PLAYER_PROFILE_MODEL_CAPACITY 32
#define PLAYER_PROFILE_SHIP_NAME_CAPACITY 32
#define PLAYER_PROFILE_DIALOG_FILE_CAPACITY 32
#define PLAYER_PROFILE_SPEECH_CAPACITY 32
#define PLAYER_SHIP_NAME_CAPACITY 32
#define PLAYER_SHIP_MODEL_CAPACITY 32
#define PLAYER_SHIP_AMMO_NAME_CAPACITY 32
#define PLAYER_HEADER_NAME_CAPACITY 32
#define PLAYER_SHOT_HEALTH_CAPACITY 32
#define PLAYER_ISLAND_NAME_CAPACITY 32

#define PLAYER_BORT_COUNT 5
class PLAYER;

enum PLAYER_LOCATION_TYPE
{
    PLAYER_LOCATION_TYPE_VOID = 0,
    PLAYER_LOCATION_TYPE_SHIP = 1,
    PLAYER_LOCATION_TYPE_STREET = 2,
    PLAYER_LOCATION_TYPE_TAVERN = 3,
    PLAYER_LOCATION_TYPE_STORE = 4,
    PLAYER_LOCATION_TYPE_SHIPYARD = 5,
    PLAYER_LOCATION_TYPE_TOWNHALL = 6,
    PLAYER_LOCATION_TYPE_REFLECTION = 7,
    PLAYER_LOCATION_TYPE_FORT = 8
};

struct PLAYER_LOCATION
{
    char m_name[PLAYER_LOCATION_NAME_CAPACITY];
    int m_type;
    int m_extra;
};

struct PLAYER_PROFILE
{
    char m_title[PLAYER_PROFILE_TITLE_CAPACITY];
    char m_name[PLAYER_PROFILE_NAME_CAPACITY];
    int m_unk_1B8;
    int m_nodeHandle;
    int m_unk_1C0;
    int m_isPlayer;
    int m_nation;
    int m_rankNum;
    int m_experience;
    int m_items[PLAYER_ITEM_CAPACITY];
    int m_relation;
    int m_reputation;
    int m_originalNation;
    int m_freeSkillPoints;
    int m_flags;
    char m_model[PLAYER_PROFILE_MODEL_CAPACITY];
    char m_shipName[PLAYER_PROFILE_SHIP_NAME_CAPACITY];
    char m_dialogFile[PLAYER_PROFILE_DIALOG_FILE_CAPACITY];
    char m_speech[PLAYER_PROFILE_SPEECH_CAPACITY];
    PLAYER_LOCATION m_location;
};

struct PLAYER_SHIP_SKILLS
{
    int m_unk_000_head[2];
    union
    {
        dword m_viewState;
        struct
        {
            dword m_mapMode : 8;
            dword m_viewMode : 8;
            dword m_viewStateHigh : 16;
        };
    };
    int m_soldierSkill;
    int m_cannoneerSkill;
    int m_sailorSkill;
    float m_soldierValue;
    float m_cannoneerValue;
    float m_sailorValue;
};

struct PLAYER_SHIP
{
    byte m_unk_4D4[4];
    char m_shipName[PLAYER_SHIP_NAME_CAPACITY];
    char m_model[PLAYER_SHIP_MODEL_CAPACITY];
    int m_hullMax;
    int m_hullCur;
    float m_hullRatio;
    int m_crewMax;
    int m_minCrew;
    int m_crewCur;
    float m_crewRatio;

    union
    {
        char m_ammoName[PLAYER_SHIP_AMMO_NAME_CAPACITY];
        dword m_cannonType;
    };

    int m_weaponIndex;
    byte m_pad_558[8];
    int m_goods[PLAYER_GOODS_CAPACITY];
    byte m_unk_760_head[0x20];
    int m_hullDamage[PLAYER_HULL_DAMAGE_COUNT];
    int m_shipClass;
};

struct PLAYER_BORT
{
    int m_count;
    float m_progress;
};

struct PLAYER_RIG_DATA
{
    dword m_rigFlags;
    int m_maxRig;
    float m_curRig;
    float m_rigRatio;
    int m_rigDamage[PLAYER_RIG_DAMAGE_COUNT];
};

struct PLAYER_BLOCK
{
    int m_stats[PLAYER_STATS_COUNT];
    int m_level;
    int m_flags;
    int m_unk_02C[117];
};

struct PLAYER_TAIL
{
    int m_unk_16C;
    float m_sectorAngle;
    int m_unk_174;
};

struct PLAYER_POINTERS
{
    PLAYER *m_flagship;
    dword *m_pMarqueStates;
    int m_stateFlags;
    PLAYER *m_targetShip;
    dword *m_pWorldTable;
    dword m_unk_0A0;
    dword m_unk_0A4;
    dword m_unk_0A8;
};

struct PLAYER_SLOT_BLOCK
{
    int m_slot;
    PLAYER *m_slots[PLAYER_SLOT_CAPACITY];
};

struct PLAYER_RECORD;

class PLAYER : public Entity
{
public:
    PLAYER();

    virtual ~PLAYER()
    {
    }

    int GetStat(int statIndex);
    int UpdateExperience(int delta);
    int CalcLevel(int xp);
    int XpForLevel(int level);
    int TakeGoods(const char *name, int goodsCount);
    void ApplyDamage(int amount, int type);
    int UpdateExperienceFor(int delta, PLAYER *other, int extra);
    void SetNameTables(char (*goodsNames)[PLAYER_GOODS_NAME_CAPACITY], char (*itemNames)[PLAYER_GOODS_NAME_CAPACITY]);
    int GetGoods(const char *name);
    int AddGoods(const char *name, int amount);
    int GetItem(const char *name);
    int AddItem(const char *name, int amount);
    int AddItem(int index, int amount);
    int TakeItem(const char *name, int amount);
    int FindChild(PLAYER *child);
    int AddChild(PLAYER *child);
    int RemoveChild(PLAYER *child);
    PLAYER_RECORD *SaveToBuffer(dword *size);
    int LoadFromBuffer(PLAYER_RECORD *buffer);
    PLAYER_RECORD *SaveRecord(dword *size);
    int LoadRecord(PLAYER_RECORD *buffer);
    int FireSlot(PLAYER *officer);
    int SetChildSlot(PLAYER *other);
    int RemoveChildSlot(PLAYER *other);
    int FindChildSlot(PLAYER *other);
    void PlayerUpdate(int timeValue);
    int GetSkill(int skillIndex);
    int ConsumeItem(const char *name, int itemCount);
    int FindItemIndex(const char *name);
    int GetItemCount(const char *name);
    dword GetItemCount(int index);
    dword GetGoodCount(int index);
    int FindGoodIndex(const char *name);
    dword GetGoodCountByName(const char *name);
    dword GetItemCountByName(const char *name);
    int FindSquadMember(long memberRef);
    int GetGoodsCount(const char *name);
    int AddGoodsCount(const char *name, int delta);
    void SetTables(void *goods, void *items);
    char (*SetTables(char (*goodsTable)[PLAYER_GOODS_NAME_CAPACITY],
                     char (*specialTable)[PLAYER_GOODS_NAME_CAPACITY]))[PLAYER_GOODS_NAME_CAPACITY];
    BOOL SetName(const char *name);
    int AddGood(const char *name, int goodsCount);
    int RemoveGood(const char *name, int goodsCount);
    int AddSpecial(const char *name, int specialCount);
    int FleetRemove(PLAYER *other);
    int FleetAssign(PLAYER *other);
    int AddLink(PLAYER *other);
    void *Serialize(int *size);
    void *SerializeData(int *size);
    int Deserialize(void *serializedData);
    int DeserializeData(void *serializedData);
    int CalcExperience(int level);
    int AddShip(void *shipPtr);
    int RemoveSlot(void *shipPtr);
    int GetSlot(int index);

    int GetNodeHandle() const
    {
        return m_profile.m_nodeHandle;
    }

    void SetNodeHandle(int handle)
    {
        m_profile.m_nodeHandle = handle;
    }

    byte m_unk_004[0x80];
    int m_nextRank;
    int m_levelUpPending;
    PLAYER_POINTERS m_pointers;
    dword m_state;
    GAME_DATE m_date;
    PLAYER *m_parent;
    PLAYER *m_children[PLAYER_CHILD_CAPACITY];

    union
    {
        int m_unk_14C[8];
        char m_shotHealthBits[PLAYER_SHOT_HEALTH_CAPACITY];
        char m_islandName[PLAYER_ISLAND_NAME_CAPACITY];
    };

    PLAYER_TAIL m_tail;
    PLAYER_PROFILE m_profile;
    PLAYER_SHIP_SKILLS m_shipSkills;
    PLAYER_SHIP m_ship;
    PLAYER_BORT m_borts[PLAYER_BORT_COUNT];
    PLAYER_RIG_DATA m_rig;
    PLAYER_BLOCK m_block;
    PLAYER_SLOT_BLOCK m_slotBlock;
    char (*m_goodsNames)[PLAYER_GOODS_NAME_CAPACITY];
    char (*m_itemNames)[PLAYER_GOODS_NAME_CAPACITY];
};

struct PLAYER_RECORD
{
    dword size;
    int state;
    PLAYER *parent;
    PLAYER *children[PLAYER_CHILD_CAPACITY];

    union
    {
        int m_unk_14C[8];
        char m_shotHealthBits[PLAYER_SHOT_HEALTH_CAPACITY];
        char m_islandName[PLAYER_ISLAND_NAME_CAPACITY];
    };

    PLAYER_TAIL m_tail;
    PLAYER_PROFILE profile;
    PLAYER_SHIP_SKILLS shipSkills;
    PLAYER_SHIP ship;
    PLAYER_BORT borts[PLAYER_BORT_COUNT];
    PLAYER_RIG_DATA rig;
    dword date[GAME_DATE_PART_COUNT];
    PLAYER_BLOCK block;
    int slot;
    PLAYER *slots[PLAYER_SLOT_CAPACITY];
};

struct PLAYER_HEADER
{
    PLAYER *pointer;
    char name[PLAYER_HEADER_NAME_CAPACITY];
};

#endif
