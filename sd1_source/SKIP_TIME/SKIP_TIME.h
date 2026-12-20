#ifndef _SKIP_TIME_H_
#define _SKIP_TIME_H_

#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "game_data.h"
#include "face.h"
#include "idf.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "api2d.h"
#include "service.h"
#include "sound_api.h"

// ---------------------------------------------------------------------------
// Module floating constants in reference .rdata order.
// ---------------------------------------------------------------------------
extern const float g_zeroF;
extern const double g_pi;
extern const double g_inv2Pi;
extern const double g_twoPi;
extern const double g_threePiHalf;
extern const double g_piHalf;
extern const float g_three;
extern const float g_0p2;
extern const float g_0p85;
extern const float g_150;
extern const float g_0p15;
extern const float g_255;
extern const float g_105;
extern const float g_one;
extern const float g_inv1500;
extern const float g_fadeTime;
extern const double g_seven;

// ---------------------------------------------------------------------------
// Module initialized data in reference .data order.
// ---------------------------------------------------------------------------
extern char *g_months[12];
extern char g_month_jan[8];
extern char g_month_feb[9];
extern char g_month_mar[6];
extern char g_month_apr[6];
extern char g_month_may[4];
extern char g_month_jun[5];
extern char g_month_jul[5];
extern char g_month_aug[7];
extern char g_month_sep[10];
extern char g_month_oct[8];
extern char g_month_nov[9];
extern char g_month_dec[9];
extern char g_dateFormat[17];

// Loader strings (ships, cannons, dead shells, nations, dead crew, officers,
// items, skills, islands) and error messages.
extern char g_shipsIdfPath[26];
extern char g_classKey[6];
extern char g_shipClassFormat[3];
extern char g_shipClassKey[6];
extern char g_shipNameFormat[3];
extern char g_shipNameKey[5];
extern char g_shipTypeKey[5];
extern char g_shipCapacityFormat[3];
extern char g_shipCapacityKey[9];
extern char g_shipMaxCrewFormat[3];
extern char g_shipMaxCrewKey[8];
extern char g_shipMinCrewFormat[3];
extern char g_shipMinCrewKey[8];
extern char g_shipLengthFormat[3];
extern char g_shipLengthKey[7];
extern char g_shipSpeedRateFormat[3];
extern char g_shipSpeedRateKey[10];
extern char g_shipTurnRateFormat[3];
extern char g_shipTurnRateKey[9];
extern char g_shipHitPointFormat[3];
extern char g_shipHitPointKey[9];
extern char g_shipDraftFormat[6];
extern char g_shipDraftKey[6];
extern char g_shipDamageMinFormat[3];
extern char g_shipDamageMinKey[10];
extern char g_shipCannonBackFormat[9];
extern char g_shipCannonBackKey[11];
extern char g_shipCannonForwardFormat[3];
extern char g_shipCannonForwardKey[14];
extern char g_shipCannonTotalFormat[3];
extern char g_shipCannonTotalKey[13];
extern char g_shipBuyPriceFormat[3];
extern char g_shipBuyPriceKey[9];
extern char g_shipSellPriceFormat[3];
extern char g_shipSellPriceKey[10];
extern char g_shipWeaponTypeFormat[3];
extern char g_shipWeaponTypeKey[12];
extern char g_shipDeckCannonsFormat[9];
extern char g_shipDeckCannonsKey[12];
extern char g_shipFilenameKey[9];

extern char g_cannonsIdfPath[28];
extern char g_cannonNameKey[5];
extern char g_cannonFilenameLookupKey[9];
extern char g_cannonFireRangeFormat[3];
extern char g_cannonFireRangeKey[10];
extern char g_cannonDamageFormat[3];
extern char g_cannonDamageKey[7];
extern char g_cannonReloadTimeFormat[3];
extern char g_cannonReloadTimeKey[11];
extern char g_cannonWeightFormat[3];
extern char g_cannonWeightKey[7];
extern char g_cannonPriceFormat[3];
extern char g_cannonPriceKey[6];
extern char g_cannonParamsFormat[15];
extern char g_cannonParamsKey[7];
extern char g_cannonFilenameKey[9];

extern char g_shellsIdfPath[27];
extern char g_shellTypesKey[11];
extern char g_shellTypesFormat[3];
extern char g_shellClassKey[6];
extern char g_shellNameFormat[8];
extern char g_shellClassFormat[3];
extern char g_shellHullKey[5];
extern char g_shellHullFormat[3];
extern char g_shellRiggingKey[8];
extern char g_shellRiggingFormat[3];
extern char g_shellCrewKey[5];
extern char g_shellCrewFormat[3];
extern char g_shellWeightKey[7];
extern char g_shellWeightFormat[3];
extern char g_shellBuyKey[4];
extern char g_shellBuyFormat[3];
extern char g_shellSellKey[5];
extern char g_shellSellFormat[3];
extern char g_shellRangeAdjustKey[12];
extern char g_shellFilenameKey[9];

extern char g_nationsIdfPath[28];
extern char g_nationNameKey[5];
extern char g_nationFilenameKey[9];
extern char g_nationTextKey[5];
extern char g_nationMusicKey[6];

extern char g_crewIdfPath[25];
extern char g_crewTypesKey[10];
extern char g_crewTypesFormat[3];
extern char g_crewClassKey[6];
extern char g_crewNameFormat[7];
extern char g_crewClassFormat[3];
extern char g_crewBuyKey[4];

extern char g_officersIdfPath[28];
extern char g_officerNameKey[5];
extern char g_officerClassFormat[3];
extern char g_officerClassKey[6];
extern char g_officerShipClassFormat[3];
extern char g_officerShipClassKey[10];
extern char g_officerGradationFormat[3];
extern char g_officerGradationKey[10];
extern char g_officerMinFormat[3];
extern char g_officerMinKey[4];
extern char g_officerMaxFormat[3];
extern char g_officerMaxKey[4];
extern char g_officerSalaryFormat[3];
extern char g_officerSalaryKey[7];
extern char g_officerTextKey[5];
extern char g_officerNoExitsTextKey[14];
extern char g_officerFilenameFormat[3];
extern char g_officerFilenameKey[9];
extern char g_defaultFieldValue[2];

extern char g_itemsIdfPath[26];
extern char g_itemNameKey[5];
extern char g_itemFilenameKey[9];
extern char g_itemFilenameFormat[3];
extern char g_itemDescriptionKey[12];
extern char g_itemDescriptionFormat[3];

extern char g_skillsIdfPath[27];
extern char g_skillNameKey[5];
extern char g_skillFilenameFormat[3];
extern char g_skillFilenameKey[9];
extern char g_skillUpgradePerPointFormat[3];
extern char g_skillUpgradePerPointKey[18];
extern char g_skillMinValueFormat[3];
extern char g_skillMinValueKey[10];
extern char g_skillMaxValueFormat[3];
extern char g_skillMaxValueKey[10];
extern char g_skillTextFormat[3];
extern char g_skillTextKey[5];

extern char g_islandsIdfPath[30];
extern char g_islandNameKey[5];
extern char g_islandClassKey[6];
extern char g_islandMapCellFormat[3];
extern char g_islandMapCellKey[9];
extern char g_islandTypeFormat[9];
extern char g_islandTypeKey[5];
extern char g_islandTradeNameKey[11];
extern char g_islandTownKey[5];
extern char g_islandNationFormat[3];
extern char g_islandNationKey[7];

extern char g_errorShipsIdf[24];
extern char g_errorCannonsIdf[26];
extern char g_errorNationsIdf[26];
extern char g_errorOfficersIdf[27];
extern char g_errorItemsIdf[24];
extern char g_errorSkillsIdf[25];
extern char g_errorIslandsIdf[28];

extern char g_monthTable[13][32];

extern char g_toolbarWhiteTexture[28];
extern char g_navigatorKey[10];
extern char g_navigationEventLl[3];
extern char g_noneStringArg[5];
extern char g_noneString[5];
extern char g_eventTypeString[2];
extern char g_navigationResetLl[3];
extern char g_formationFlag0[2];
extern char g_navigatorLink0[3];
extern char g_formationFlag1[2];
extern char g_navigatorLink1[3];
extern char g_formationFlag2[2];
extern char g_navigatorLink2[3];
extern char g_formationFlag3[2];
extern char g_navigatorLink3[3];
extern char g_formationFlag4[2];
extern char g_navigatorLink4[3];

// ---------------------------------------------------------------------------
// Data blocks.
// ---------------------------------------------------------------------------
struct SKIP_GAME_INFO
{
    byte unk_00[0x14];  // +0x00 .. +0x13
    byte unk_14;        // +0x14 bit 0
    byte unk_15[0x57];  // +0x15 .. +0x6B
    dword unk_6C;       // +0x6C
    byte unk_70[0x30];  // +0x70 .. +0x9F
    dword unk_A0;       // +0xA0
    byte unk_A4[0x40];  // +0xA4 .. +0xE3
};  // 0xE4

struct SKIP_GAME_OBJ
{
    dword unk_00;       // +0x00
    dword m_id;         // +0x04 entity id
    byte unk_08[0x38];  // +0x08 .. +0x3F
    byte m_flags;       // +0x40 bit 2
};

class SKIP_TIME_IDF
{
public:
    SKIP_TIME_IDF();
    virtual ~SKIP_TIME_IDF();
    virtual BOOL Open(const char *filename);

    void Close();
    BOOL LoadIndex();
    BOOL LoadRecord(int index);
    const char *FindField(int record, const char *fieldName);

    dword m_header0;              // +0x0004
    int m_recordCount;            // +0x0008
    dword m_header2;              // +0x000C
    dword m_fieldCount;           // +0x0010
    IDF_FIELD m_fields[32];       // +0x0014 .. +0x1093
    dword m_cacheEnabled;         // +0x1094
    int m_cacheCount;             // +0x1098
    int m_cacheNext;              // +0x109C
    dword m_cacheIds[32];         // +0x10A0 .. +0x111F
    IDF_CACHE_ENTRY m_cache[32];  // +0x1120 .. +0x2219F
    HANDLE m_hFile;               // +0x221A0
    long m_currentRecord;         // +0x221A4
    dword unk_221A8;              // +0x221A8
    char m_filename[MAX_PATH];    // +0x221AC .. +0x222AF
    dword *m_offsets;             // +0x222B0
    dword *m_keys;                // +0x222B4
    dword unk_222B8;              // +0x222B8
    int m_lastFieldIndex;         // +0x222BC
};  // 0x222C0

// 0xE0

// 0xAC

// 0x10C

// 0x118

// 0xC4

// 0xCC

// 0x11C

struct SKIP_NODE_DESC
{
    dword unk_00;  // +0x00
    dword unk_04;  // +0x04
    int width;     // +0x08
    int height;    // +0x0C
};  // 0x10

struct SKIP_NODE
{
    dword kind;       // +0x00
    dword unk_04;     // +0x04
    dword unk_08;     // +0x08
    dword unk_0C;     // +0x0C
    float x;          // +0x10
    dword unk_14[8];  // +0x14 .. +0x33
    int m_alpha2;     // +0x34
    dword unk_38;     // +0x38
    int m_alpha1;     // +0x3C
};  // 0x40

struct SKIP_SHIP_DATA
{
    byte unk_000[0x130];     // +0x000 .. +0x12F
    void *m_group[7];        // +0x130 .. +0x14B
    byte unk_14C[0x70];      // +0x14C .. +0x1BB
    dword m_entityId;        // +0x1BC
    byte unk_1C0[4];         // +0x1C0 .. +0x1C3
    dword m_isPrimary;       // +0x1C4
    byte unk_1C8[0x330];     // +0x1C8 .. +0x4F7
    char m_className[0x24];  // +0x4F8 .. +0x51B
    int unk_51C;             // +0x51C
};

struct SKIP_ENTITY
{
    byte unk_000[0x50];      // +0x000 .. +0x04F
    SKIP_SHIP_DATA *m_ship;  // +0x050
    byte unk_054[0xEC];      // +0x054 .. +0x13F
    float m_x;               // +0x140
    float unk_144;           // +0x144
    float m_z;               // +0x148
    float unk_14C;           // +0x14C
    float m_angle;           // +0x150
    byte unk_154[0x48];      // +0x154 .. +0x19B
    float unk_19C;           // +0x19C
};

struct SKIP_SHIP_LINK
{
    dword id;              // +0x00
    SKIP_SHIP_DATA *data;  // +0x04
};

class SKIP_TIME_WORLD
{
public:
    SKIP_TIME_WORLD();
    ~SKIP_TIME_WORLD();

    inline const char *GetField(int recordIndex, const char *fieldName);

    int FindShipIndex(const char *name);
    int LoadShips();
    int LoadCannons();
    int LoadNations();
    int LoadOfficers();
    int LoadItems();
    int LoadSkills();
    int LoadIslands();
    void LoadAll();

    SKIP_TIME_IDF m_idf;               // +0x00000 .. +0x222BF
    GAME_EDITOR_SHIP ships[64];        // +0x222C0 .. +0x25ABF
    int shipCount;                     // +0x25AC0
    int shipMaxClass;                  // +0x25AC4
    byte unk_25AC8[0x5C];              // +0x25AC8 .. +0x25B23
    dword unk_25B24;                   // +0x25B24
    GAME_EDITOR_CANNON cannons[32];    // +0x25B28 .. +0x270A7
    int cannonCount;                   // +0x270A8
    GAME_EDITOR_NATION nations[5];     // +0x270AC .. +0x275E7
    int nationCount;                   // +0x275E8
    GAME_EDITOR_ISLAND islands[48];    // +0x275EC .. +0x2AB2B
    int islandCount;                   // +0x2AB2C
    byte unk_2AB30[4];                 // +0x2AB30 .. +0x2AB33
    dword unk_2AB34;                   // +0x2AB34
    GAME_EDITOR_OFFICER officers[16];  // +0x2AB38 .. +0x2BCB7
    int officerCount;                  // +0x2BCB8
    GAME_EDITOR_ITEM items[128];       // +0x2BCBC .. +0x31EBB
    int itemCount;                     // +0x31EBC
    GAME_SKILL skills[32];             // +0x31EC0 .. +0x3383F
    int skillCount;                    // +0x33840
    char defaultField[0x40];           // +0x33844 .. +0x33883
    SKIP_SHIP_DATA *primaryShip;       // +0x33884
    SKIP_SHIP_LINK shipLinks[256];     // +0x33888 .. +0x34087
    int shipLinkCount;                 // +0x34088
    int screenWidth;                   // +0x3408C
    int screenHeight;                  // +0x34090
    VAPI *api;                         // +0x34094
    void *extra;                       // +0x34098
    API2D *nodeApi;                    // +0x3409C
    SERVICE *service2;                 // +0x340A0
    SOUND_API *service3;               // +0x340A4
    byte unk_340A8[0x14];              // +0x340A8 .. +0x340BB
    SKIP_NODE_DESC nodeDesc;           // +0x340BC .. +0x340CB
    dword lastTick;                    // +0x340CC
    dword unk_3432C;                   // +0x340D0
    dword unk_34330;                   // +0x340D4
    float scaleX;                      // +0x340D8
    float scaleY;                      // +0x340DC
    dword unk_3433C;                   // +0x340E0
    byte unk_34340[0x1130];            // +0x340E4 .. +0x35213
    dword tickDelta;                   // +0x35214 (E+0x35470)
    dword tickNow;                     // +0x35218
    int shadeLevel;                    // +0x3521C
    TEXTURED_SPRITE_FACE faces[5];     // +0x35220 .. +0x352BF
    byte unk_3551C[0x20];              // +0x352C0 .. +0x352DF
    float alpha;                       // +0x352E0 (E+0x3553C)
    float offset;                      // +0x352E4 (E+0x35540)
    float offsetBase;                  // +0x352E8 (E+0x35544)
    float unk_35548;                   // +0x352EC
    int fadeState;                     // +0x352F0 (E+0x3554C)
    dword texture;                     // +0x352F4
    float fadeTimer;                   // +0x352F8 (E+0x35554)
    byte unk_35558[0x10];              // +0x352FC .. +0x3530B
    dword unk_35568;                   // +0x3530C
    float screenWf;                    // +0x35310
    float alpha1;                      // +0x35314
    float alpha2;                      // +0x35318
    byte unk_35578[0x10C];             // +0x3531C .. +0x35427
    int width3;                        // +0x35428 (E+0x35684)
    int height3;                       // +0x3542C (E+0x35688)
    dword navigatorId;                 // +0x35430 (E+0x3568C)
    dword navigatorEvent;              // +0x35434 (E+0x35690)
    dword targetId;                    // +0x35438 (E+0x35694)
    dword targetShip;                  // +0x3543C (E+0x35698)
    int autoCloseTimer;                // +0x35440 (E+0x3569C)
    dword selectionArg;                // +0x35444 (E+0x356A0)
    dword selection;                   // +0x35448 (E+0x356A4)
};  // 0x3544C

class SKIP_TIME : public Entity
{
public:
    virtual ~SKIP_TIME()
    {
        if (m_handle >= 0)
            m_world.nodeApi->ReleaseSprite((dword)m_handle);
        m_handle = -1;
        m_world.api->GetSetTimeScale(1.0f, 0);
    }

    virtual dword Init(void *api);
    virtual dword Execute(dword);
    virtual dword Realize(dword, dword eventId);
    virtual dword ProcessMessage(dword, dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);

    int AddShip(int shipId);
    int IsOwnShip(int shipId);
    void SelectBehavior8();
    void SelectBehaviorDefault();
    void SelectBehavior7();

    dword m_ownShipId;           // +0x004
    dword unk_08;                // +0x008
    dword unk_0C;                // +0x00C
    byte unk_010[0x74];          // +0x010 .. +0x083
    long m_handle;               // +0x084
    byte unk_088[8];             // +0x088 .. +0x08F
    SKIP_GAME_INFO *m_gameInfo;  // +0x090
    SKIP_GAME_INFO m_gameInfo1;  // +0x094 .. +0x177
    SKIP_GAME_INFO m_gameInfo2;  // +0x178 .. +0x25B
    SKIP_TIME_WORLD m_world;     // +0x25C .. +0x356A7
};  // 0x356A8

#endif
