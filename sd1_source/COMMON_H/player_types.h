#ifndef _PLAYER_TYPES_H_
#define _PLAYER_TYPES_H_

#include "d_types.h"
#include "entity.h"
#include "game_date.h"
#include "game_codes.h"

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
    char m_name[64];
    int m_type;
    int m_extra;
};

struct PLAYER_PROFILE
{
    char m_title[0x20];
    char m_name[0x20];
    int m_unk_1B8;
    int m_nodeHandle;
    int m_unk_1C0;
    int m_isPlayer;
    int m_nation;
    int m_rankNum;
    int m_experience;
    int m_items[128];
    int m_relation;
    int m_reputation;
    int m_originalNation;
    int m_freeSkillPoints;
    int m_flags;
    char m_model[0x20];
    char m_shipName[0x20];

    union
    {
        char m_dialog[0x40];

        struct
        {
            char m_dialogFile[0x20];
            char m_speech[0x20];
        };
    };

    PLAYER_LOCATION m_location;
};

struct PLAYER_SHIP_SKILLS
{
    union
    {
        int m_unk_000[3];

        struct
        {
            int m_unk_000_head[2];

            union
            {
                dword m_viewState;

                struct
                {
                    byte m_viewState_lo;
                    byte m_viewMode;
                    byte m_unk_4BA;
                    byte m_unk_4BB;
                };
            };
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
    char m_shipName[0x20];
    char m_model[0x20];
    int m_hullMax;
    int m_hullCur;
    float m_hullRatio;
    int m_crewMax;
    int m_minCrew;
    int m_crewCur;
    float m_crewRatio;

    union
    {
        char m_ammoName[0x20];
        dword m_cannonType;
    };

    int m_weaponIndex;
    byte m_pad_558[8];
    int m_goods[128];

    union
    {
        byte m_unk_760[0x60];

        struct
        {
            byte m_unk_760_head[0x20];
            int m_hullDamage[16];
        };
    };

    int m_shipClass;
};

struct PLAYER_BORT
{
    int m_count;
    float m_progress;
};

struct PLAYER_SHIP_EXTRAS
{
    int m_fortCannonCount;
    byte m_unk_7C8[0x24];
};

struct PLAYER_RIG_DATA
{
    dword m_unk_7EC;
    int m_maxRig;
    float m_curRig;
    float m_rigRatio;

    union
    {
        int m_rigDamage[16];
        dword m_targets[16];
    };
};

struct PLAYER_BLOCK
{
    int m_stats[9];
    int m_level;
    int m_flags;
    int m_rest[117];
};

struct PLAYER_TAIL
{
    int m_unk_16C;
    float m_sectorAngle;
    int m_unk_174;
};

struct PLAYER_POINTERS
{
    union
    {
        dword m_unk_08C;
        PLAYER *m_flagship;
    };

    union
    {
        dword *m_pMarqueStates;
        int *m_teamFlags;
        int *m_fortTypes;
        dword *m_abordageResults;
    };

    int m_stateFlags;

    union
    {
        dword m_unk_098;
        PLAYER *m_targetShip;
    };

    union
    {
        dword *m_pWorldTable;
        void *m_scriptList;
    };

    dword m_unk_0A0;
    dword m_unk_0A4;
    dword m_unk_0A8;
};

struct PLAYER_TIME_TAIL
{
    int m_savedDateReached;
    int m_savedParts[6];
};

struct PLAYER_SLOT_BLOCK
{
    int m_slot;

    union
    {
        PLAYER *m_slots[6];
        PLAYER *m_prizeShip;
    };
};

struct PLAYER_SAVE;

class PLAYER : public Entity
{
public:
    PLAYER();

    virtual ~PLAYER()
    {
    }

    int GetStat(int index);
    int UpdateExperience(int delta);
    int CalcLevel(int xp);
    int XpForLevel(int level);
    int TakeGoods(const char *name, int count);
    void ApplyDamage(int amount, int type);
    int UpdateExperienceFor(int delta, PLAYER *other, int extra);
    void SetNameTables(char *goodsNames, char *itemNames);
    int GetGoods(const char *name);
    int AddGoods(const char *name, int amount);
    int GetItem(const char *name);
    int AddItem(const char *name, int amount);
    int AddItem(int index, int amount);
    int TakeItem(const char *name, int amount);
    int FindChild(PLAYER *child);
    int AddChild(PLAYER *child);
    int RemoveChild(PLAYER *child);
    PLAYER_SAVE *SaveToBuffer(dword *size);
    int LoadFromBuffer(PLAYER_SAVE *buffer);
    PLAYER_SAVE *SaveRecord(dword *size);
    int LoadRecord(PLAYER_SAVE *buffer);
    int FireSlot(PLAYER *officer);
    int SetChildSlot(PLAYER *other);
    int RemoveChildSlot(PLAYER *other);
    int FindChildSlot(PLAYER *other);
    void PlayerUpdate(int timeValue);
    int GetSkill(int index);
    int ConsumeItem(const char *name, int count);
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
    char *SetTables(char *goodsTable, char *specialTable);
    BOOL SetName(const char *name);
    int AddGood(const char *name, int count);
    int RemoveGood(const char *name, int count);
    int AddSpecial(const char *name, int count);
    int FleetRemove(PLAYER *other);
    int FleetAssign(PLAYER *other);
    int AddLink(PLAYER *other);
    void *Serialize(int *size);
    void *SerializeData(int *size);
    int Deserialize(void *data);
    int DeserializeData(void *data);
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

    union
    {
        struct
        {
            union
            {
                dword m_unk_08C;
                PLAYER *m_flagship;
            };

            union
            {
                dword *m_pMarqueStates;
                int *m_teamFlags;
                int *m_fortTypes;
                dword *m_abordageResults;
            };

            int m_stateFlags;

            union
            {
                dword m_unk_098;
                PLAYER *m_targetShip;
            };

            union
            {
                dword *m_pWorldTable;
                void *m_scriptList;
            };

            dword m_unk_0A0;
            dword m_unk_0A4;
            dword m_unk_0A8;
        };

        PLAYER_POINTERS m_pointers;
    };

    union
    {
        dword m_state;
        byte m_stateByte;
    };

    GAME_DATE m_date;

    union
    {
        byte m_unk_10C[0x1C];
        PLAYER_TIME_TAIL m_timeTail;
    };

    PLAYER *m_parent;
    PLAYER *m_children[8];

    union
    {
        int m_unk_14C[8];
        char m_shotHealthBits[0x20];
        char m_islandName[0x20];
    };

    union
    {
        int m_unk_16C[3];
        PLAYER_TAIL m_tail;
    };

    PLAYER_PROFILE m_profile;
    PLAYER_SHIP_SKILLS m_shipSkills;
    PLAYER_SHIP m_ship;

    union
    {
        PLAYER_SHIP_EXTRAS m_shipExtras;
        PLAYER_BORT m_borts[5];
        int m_fortCannonCount;
        int m_lastShotIndex;
    };

    PLAYER_RIG_DATA m_rig;
    PLAYER_BLOCK m_block;

    union
    {
        struct
        {
            int m_slot;

            union
            {
                PLAYER *m_slots[6];
                PLAYER *m_prizeShip;
            };
        };

        PLAYER_SLOT_BLOCK m_slotBlock;
    };

    union
    {
        char *m_goodsNames;
        char (*m_goodsTypeNames)[0x20];
    };

    union
    {
        char *m_itemNames;
        char (*m_itemTypeNames)[0x20];
    };
};

struct PLAYER_SAVE
{
    dword size;
    int state;
    PLAYER *parent;
    PLAYER *children[8];

    union
    {
        int m_unk_14C[8];
        char m_shotHealthBits[0x20];
        char m_islandName[0x20];
    };

    union
    {
        int m_unk_16C[3];
        PLAYER_TAIL m_tail;
    };

    PLAYER_PROFILE profile;
    PLAYER_SHIP_SKILLS shipSkills;
    PLAYER_SHIP ship;
    PLAYER_BORT borts[5];
    PLAYER_RIG_DATA rig;
    dword date[6];
    PLAYER_BLOCK block;
    int slot;
    PLAYER *slots[6];
};

struct PLAYER_HEADER
{
    PLAYER *pointer;
    char name[32];
};

#endif
