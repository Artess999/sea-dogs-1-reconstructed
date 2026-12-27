#ifndef _PLAYER_TYPES_H_
#define _PLAYER_TYPES_H_

#include "d_types.h"
#include "entity.h"
#include "game_date.h"

// Player record shared by all modules that see the engine-owned player
// object (0xA60-byte game object). Layout matches the reference field offsets.

struct PLAYER_LOCATION
{
    char m_name[64];
    int m_type;
    int m_extra;
};

struct PLAYER_PROFILE
{
    char m_title[0x20];          // +0x000 (player+0x178)
    char m_name[0x20];           // +0x020 (player+0x198)
    int m_unk_1B8;               // +0x040 (player+0x1B8)
    int m_nodeHandle;            // +0x044 (player+0x1BC)
    int m_unk_1C0;               // +0x048 (player+0x1C0)
    int m_isPlayer;              // +0x04C (player+0x1C4)
    int m_nation;                // +0x050 (player+0x1C8)
    int m_rankNum;               // +0x054 (player+0x1CC) rank number
    int m_experience;            // +0x058 (player+0x1D0) experience points
    int m_items[128];            // +0x05C (player+0x1D4 .. +0x3D3)
    int m_relation;              // +0x25C (player+0x3D4) relations.idf record index
    int m_reputation;            // +0x260 (player+0x3D8) reputation score
    int m_originalNation;        // +0x264 (player+0x3DC)
    int m_freeSkillPoints;       // +0x268 (player+0x3E0) unspent skill points
    int m_flags;                 // +0x26C (player+0x3E4)
    char m_model[0x20];          // +0x270 (player+0x3E8)
    char m_shipName[0x20];       // +0x290 (player+0x408)
    char m_dialog[0x40];         // +0x2B0 (player+0x428)
    PLAYER_LOCATION m_location;  // +0x2F0 (player+0x468)
};

// Ship crew/officer skills block at player+0x4B0 (0x24 bytes).
struct PLAYER_SHIP_SKILLS
{
    int m_unk_000[3];        // +0x000 .. +0x00B (player+0x4B0 .. +0x4BB)
    int m_soldierSkill;      // +0x00C (player+0x4BC)
    int m_cannoneerSkill;    // +0x010 (player+0x4C0)
    int m_sailorSkill;       // +0x014 (player+0x4C4)
    float m_soldierValue;    // +0x018 (player+0x4C8)
    float m_cannoneerValue;  // +0x01C (player+0x4CC)
    float m_sailorValue;     // +0x020 (player+0x4D0)
};

struct PLAYER_SHIP
{
    byte m_unk_4D4[4];      // +0x000 (player+0x4D4 .. +0x4D7)
    char m_shipName[0x20];  // +0x004 (player+0x4D8 .. +0x4F7)
    char m_model[0x20];     // +0x024 (player+0x4F8 .. +0x517)
    int m_hullMax;          // +0x044 (player+0x518)
    int m_hullCur;          // +0x048 (player+0x51C)
    float m_hullRatio;      // +0x04C (player+0x520)
    int m_crewMax;          // +0x050 (player+0x524)
    int m_minCrew;          // +0x054 (player+0x528)
    int m_crewCur;          // +0x058 (player+0x52C)
    float m_crewRatio;      // +0x05C (player+0x530)
    char m_ammoName[0x20];  // +0x060 (player+0x534 .. +0x553)
    int m_weaponIndex;      // +0x080 (player+0x554)
    byte m_pad_558[8];      // +0x084 .. +0x08B (player+0x558 .. +0x55F)
    int m_goods[128];       // +0x08C (player+0x560 .. +0x75F)
    byte m_unk_760[0x60];   // +0x28C (player+0x760 .. +0x7BF)
    int m_shipClass;        // +0x2EC (player+0x7C0)
};

// One broadside slot at player+0x7C4 (5 entries x 8 bytes).
struct PLAYER_BORT
{
    int m_count;       // +0x000 (player+0x7C4) broadside gun count / fort cannon count
    float m_progress;  // +0x004 (player+0x7C8) reload progress 0..1
};

struct PLAYER_SHIP_EXTRAS
{
    int m_fortCannonCount;  // +0x00 (player+0x7C4) cannon count shown for a fort
    byte m_unk_7C8[0x24];   // +0x04 .. +0x27 (player+0x7C8 .. +0x7EB)
};

struct PLAYER_RIG_DATA
{
    dword m_unk_7EC;        // +0x00 (player+0x7EC)
    int m_maxRig;           // +0x04 (player+0x7F0)
    float m_curRig;         // +0x08 (player+0x7F4)
    float m_rigRatio;       // +0x0C (player+0x7F8)
    dword m_rigDamage[16];  // +0x10 .. +0x4F (player+0x7FC .. +0x83B)
};

struct PLAYER_BLOCK
{
    int m_stats[9];   // +0x000 (player+0x83C .. +0x85F)
    int m_level;      // +0x024 (player+0x860)
    int m_flags;      // +0x028 (player+0x864)
    int m_rest[117];  // +0x02C (player+0x868 .. +0xA3B)
};

// Typed view of the +0x16C tail: MAP writes the sector angle at +0x170.
struct PLAYER_TAIL
{
    int m_unk_16C;        // +0x00 (player+0x16C)
    float m_sectorAngle;  // +0x04 (player+0x170)
    int m_unk_174;        // +0x08 (player+0x174)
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

    int GetNodeHandle() const
    {
        return m_profile.m_nodeHandle;
    }

    void SetNodeHandle(int handle)
    {
        m_profile.m_nodeHandle = handle;
    }

    byte m_unk_004[0x80];      // +0x004 .. +0x083
    int m_nextRank;            // +0x084 experience required for next rank
    int m_levelUpPending;      // +0x088
    dword m_unk_08C;           // +0x08C
    dword *m_pMarqueStates;    // +0x090
    int m_stateFlags;          // +0x094
    dword m_unk_098;           // +0x098
    dword *m_pWorldTable;      // +0x09C shared world/island table header (islands_x.idf)
    dword m_unk_0A0;           // +0x0A0
    dword m_unk_0A4;           // +0x0A4
    dword m_unk_0A8;           // +0x0A8
    dword m_state;             // +0x0AC
    GAME_DATE m_date;          // +0x0B0 .. +0x10B
    byte m_unk_10C[0x1C];      // +0x10C .. +0x127
    PLAYER *m_parent;          // +0x128
    PLAYER *m_children[8];     // +0x12C .. +0x14B
    int m_unk_14C[8];          // +0x14C .. +0x16B

    union
    {
        int m_unk_16C[3];    // +0x16C .. +0x177
        PLAYER_TAIL m_tail;  // +0x16C .. +0x177
    };

    PLAYER_PROFILE m_profile;         // +0x178 .. +0x4AF
    PLAYER_SHIP_SKILLS m_shipSkills;  // +0x4B0 .. +0x4D3
    PLAYER_SHIP m_ship;               // +0x4D4 .. +0x7C3

    union
    {
        PLAYER_SHIP_EXTRAS m_shipExtras;  // +0x7C4 .. +0x7EB
        PLAYER_BORT m_borts[5];           // +0x7C4 .. +0x7EB
        int m_fortCannonCount;            // +0x7C4 cannon count shown for a fort
    };

    PLAYER_RIG_DATA m_rig;     // +0x7EC .. +0x83B
    PLAYER_BLOCK m_block;      // +0x83C .. +0xA3B
    int m_slot;                // +0xA3C

    union
    {
        PLAYER *m_slots[6];   // +0xA40 .. +0xA57 fleet slots
        PLAYER *m_prizeShip;  // +0xA40 captured prize ship (slot 0)
    };

    union
    {
        char *m_goodsNames;              // +0xA58 goods name table
        char (*m_goodsTypeNames)[0x20];  // +0xA58 row pointer view
    };

    union
    {
        char *m_itemNames;              // +0xA5C item name table
        char (*m_itemTypeNames)[0x20];  // +0xA5C row pointer view
    };
};

// Serialized player record layout (0x950 bytes) written by CORE save/load.
struct PLAYER_SAVE
{
    dword size;                     // 0
    int state;                      // 1
    PLAYER *parent;                 // 2
    PLAYER *children[8];            // 3
    int unk_14C[8];                 // 11
    int unk_16C[3];                 // 19
    PLAYER_PROFILE profile;         // 22 (206 dwords)
    PLAYER_SHIP_SKILLS shipSkills;  // 228 (9 dwords)
    PLAYER_SHIP ship;               // 237 (188 dwords)
    PLAYER_BORT borts[5];           // 425 (10 dwords)
    PLAYER_RIG_DATA rig;            // 435 (20 dwords)
    dword date[6];                  // 455
    PLAYER_BLOCK block;             // 461 (128 dwords)
    int slot;                       // 589
    PLAYER *slots[6];               // 590
};

struct PLAYER_HEADER
{
    PLAYER *pointer;  // +0x00
    char name[32];    // +0x04
};

#endif
