#ifndef _TACTICLOGIC_H_
#define _TACTICLOGIC_H_

#include <windows.h>
#include "d_types.h"
#include "idf.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

#include "tactic_idf.h"

// Time/calendar block embedded at +0xB0 of TACTIC_SHIP. 0x5C bytes.
class TACTIC_SHIP_TIME
{
public:
    TACTIC_SHIP_TIME();

    virtual ~TACTIC_SHIP_TIME()
    {
    }

    dword m_units[6];          // +0x04 .. +0x1B time unit factors
    dword m_calendarState[6];  // +0x1C .. +0x33
    dword unk_34[6];           // +0x34 .. +0x4B
    float unk_4C;              // +0x4C
    dword unk_50;              // +0x50
    dword unk_54;              // +0x54
    dword unk_58;              // +0x58
};

// The 0x338-byte body block at object +0x178.
struct TACTIC_SHIP_BODY
{
    byte pad_178[0x44];          // +0x178 .. +0x1BB
    long m_handle;               // +0x1BC
    dword unk_1C0;               // +0x1C0
    dword m_isLeader;            // +0x1C4
    dword m_teamId;              // +0x1C8 team/side from the result message
    dword m_classRating;         // +0x1CC scoreboard class value
    dword m_experience;          // +0x1D0 scoreboard experience value
    byte pad_1D4[0x338 - 0x5C];  // +0x1D4 .. +0x4AF
};

// The 0x2F0-byte ship state block at object +0x4D4.
struct TACTIC_SHIP_STATE
{
    byte pad_4D4[0x44];         // +0x4D4 .. +0x517
    dword m_hullMax;            // +0x518
    dword m_hullCurrent;        // +0x51C
    byte pad_520[0x14];         // +0x520 .. +0x533
    char m_cannonballs[0x290];  // +0x534 .. +0x7C3
};

// The 0x1C-byte link-state block at object +0xA3C.
struct TACTIC_SHIP_TAIL
{
    dword unk_A3C;       // +0xA3C
    byte pad_A40[0x18];  // +0xA40 .. +0xA57
};

// The 0xA60-byte ship logic object attached to a ship entity at +0x50 and
// also used for the module's static fort-cannon link object.
class TACTIC_SHIP : public Entity
{
public:
    TACTIC_SHIP();

    void SetTables(void *goods, void *items);
    int AddLink(TACTIC_SHIP *other);

    byte pad_004[0x80];         // +0x004 .. +0x083
    dword unk_084;              // +0x084 3000
    dword unk_088;              // +0x088
    byte unk_08C[0x20];         // +0x08C .. +0x0AB
    dword m_flags;              // +0x0AC
    TACTIC_SHIP_TIME m_time;    // +0x0B0 .. +0x10B
    dword unk_10C;              // +0x10C
    dword unk_110[6];           // +0x110 .. +0x127
    dword m_previousOwner;      // +0x128 previous link owner
    TACTIC_SHIP *m_links[8];    // +0x12C .. +0x14B
    byte pad_14C[0x2C];         // +0x14C .. +0x177
    TACTIC_SHIP_BODY m_body;    // +0x178 .. +0x4AF
    byte unk_4B0[0x24];         // +0x4B0 .. +0x4D3
    TACTIC_SHIP_STATE m_state;  // +0x4D4 .. +0x7C3
    byte pad_7C4[0x28];         // +0x7C4 .. +0x7EB
    byte unk_7EC[0x50];         // +0x7EC .. +0x83B
    byte unk_83C[0x200];        // +0x83C .. +0xA3B
    TACTIC_SHIP_TAIL m_tail;    // +0xA3C .. +0xA57
    void *m_goods;              // +0xA58 goods table pointer
    void *m_items;              // +0xA5C items table pointer
};

// The 0x550-byte battle description block copied from a 0xBB8 message.
struct TACTIC_RESULT_MESSAGE
{
    dword unk_00[4];             // +0x000 .. +0x00F
    char name[0x100];            // +0x010 .. +0x10F
    dword m_fortTeam;            // +0x110
    byte unk_114[0x1C];          // +0x114 .. +0x12F
    dword m_playerTeam;          // +0x130
    dword m_enemyTeam;           // +0x134
    byte unk_138[8];             // +0x138 .. +0x13F
    dword m_winCondition;        // +0x140
    byte unk_144[0x0C];          // +0x144 .. +0x14F
    char m_shipNamesA[8][0x40];  // +0x150 .. +0x34F
    char m_shipNamesB[8][0x40];  // +0x350 .. +0x54F
};

struct TACTIC_MESSAGE_BB8
{
    MESSAGE_HEAD head;           // +0x00
    dword reserved;              // +0x10
    dword argument;              // +0x14
    TACTIC_RESULT_MESSAGE data;  // +0x18 .. +0x567
};

// Entity view with the +0x50 link slot.
struct TACTIC_ENTITY
{
    byte pad_000[0x50];   // +0x00 .. +0x4F
    TACTIC_SHIP *m_ship;  // +0x50
};

// Object returned by the world interface's v31 slot; only the flag byte at
// +0x14 is consulted.
struct TACTIC_WORLD_INFO
{
    byte unk_00[0x14];  // +0x00 .. +0x13
    byte flags;         // +0x14
};

// Second view of the world interface: slot 0xC4 with three arguments,
// as used by the missing-module error path.
class TACTIC_WORLD3
{
public:
    virtual void e00();
    virtual void e01();
    virtual void e02();
    virtual void e03();
    virtual void e04();
    virtual void e05();
    virtual void e06();
    virtual void e07();
    virtual void e08();
    virtual void e09();
    virtual void e10();
    virtual void e11();
    virtual void e12();
    virtual void e13();
    virtual void e14();
    virtual void e15();
    virtual void e16();
    virtual void e17();
    virtual void e18();
    virtual void e19();
    virtual void e20();
    virtual void e21();
    virtual void e22();
    virtual void e23();
    virtual void e24();
    virtual void e25();
    virtual void e26();
    virtual void e27();
    virtual void e28();
    virtual void e29();
    virtual void e30();
    virtual void e31();
    virtual void e32();
    virtual void e33();
    virtual void e34();
    virtual void e35();
    virtual void e36();
    virtual void e37();
    virtual void e38();
    virtual void e39();
    virtual void e40();
    virtual void e41();
    virtual void e42();
    virtual void e43();
    virtual void e44();
    virtual void e45();
    virtual void e46();
    virtual void e47();
    virtual void e48();
    virtual void e49(dword a, dword b, dword c);
};

// The exported tactic-logic entity. 0xCE054 bytes.
class TACTICLOGIC : public Entity
{
public:
    TACTICLOGIC()
    {
        m_showResult = 0;
        unk_CE01C = (dword)-1;
    }

    virtual ~TACTICLOGIC();
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword delta);
    virtual dword f4(dword, dword);
    virtual dword f5(dword msg, dword wparam, dword lparam);
    virtual dword ProcessMessage(MESSAGE *message);

    int ShowResult(int index);
    int StartBattle(const char *missingName, char *oceanName);
    int LoadNames();
    int LoadShips();

    dword m_id;                      // +0x004
    byte pad_008[4];                 // +0x008 .. +0x00B
    dword m_flags;                   // +0x00C
    byte pad_010[0x74];              // +0x010 .. +0x083
    VAPI *m_uiApi;                   // +0x084
    void *m_service;                 // +0x088
    VAPI *m_overlayApi;              // +0x08C
    TACTIC_IDF m_idf;                // +0x090 .. +0x2234F
    TACTIC_RESULT_MESSAGE m_result;  // +0x22350 .. +0x2289F
    TACTIC_IDF m_extraIdf[5];        // +0x228A0 .. +0xCD65F
    byte pad_CD660[0x14];            // +0xCD660 .. +0xCD673
    dword unk_CD674;                 // +0xCD674
    byte pad_CD678[0x84];            // +0xCD678 .. +0xCD6FB
    TACTIC_SHIP *m_ship;             // +0xCD6FC
    byte pad_CD700[0x3FC];           // +0xCD700 .. +0xCDAFB
    char m_resultText[0x100];        // +0xCDAFC .. +0xCDBFB
    char m_error1[0x100];            // +0xCDBFC .. +0xCDCFB
    char m_error2[0x100];            // +0xCDCFC .. +0xCDDFB
    long m_seaSectorId;              // +0xCDDFC
    char m_missingName[0x100];       // +0xCDE00 .. +0xCDFFF
    char m_oceanName[0x100];         // +0xCDF00 .. +0xCDFFF
    dword m_showResult;              // +0xCE000
    byte pad_CE004[0x18];            // +0xCE004 .. +0xCE01B
    dword unk_CE01C;                 // +0xCE01C
    dword unk_CE020;                 // +0xCE020
    int m_goodsCount;                // +0xCE024
    int m_itemsCount;                // +0xCE028
    byte pad_CE02C[8];               // +0xCE02C .. +0xCE033
    dword m_font;                    // +0xCE034
    int m_playerCount;               // +0xCE038
    int m_enemyCount;                // +0xCE03C
    dword m_resultButton;            // +0xCE040
    byte pad_CE044[0x10];            // +0xCE044 .. +0xCE053
};

// Widget helpers (internal module functions).
void __fastcall SetResultContext(VAPI *api, dword owner);
int __fastcall CreateButtonControl(int id, const char *text, float x, float y, float w, float h, int param);
int __fastcall CreateEditControl(int id, const char *text, float x, float y, float w, float h, int param);
int __fastcall CreateBackgroundControl(int id, int style, float x, float y, float w, float h);

// Floats used by the widget helpers.
extern const float g_inv800;
extern const float g_inv600;

// Global state.
extern VAPI *g_widgetApi;
extern VAPI *g_api;
extern dword g_resultOwner;
extern TACTIC_SHIP g_staticShip;
extern char g_goods[128][32];
extern char g_items[128][32];
extern TACTIC_SHIP *g_allShips[16];
extern char g_buffer[0x100];
extern VAPI *g_toolsApi;
extern dword g_resultShown;
extern dword g_battleStarted;
extern dword g_battleTime;
extern char g_err1[4];
extern char g_err2[16];

// Initialized data block.
extern char g_vradioClass[10];
extern char g_vradioFormatLL[3];
extern char g_vradioFormatL[2];
extern char g_vradioFormatS[2];
extern char g_buttonClass[10];
extern char g_buttonFormatLL[3];
extern char g_buttonFormatL[2];
extern char g_buttonFormatS[2];
extern char g_buttonTextFormatS[2];
extern char g_vcheckClass[10];
extern char g_vcheckFormatLL[3];
extern char g_vcheckFormatL[2];
extern char g_vcheckFormatS[2];
extern char g_editClass[14];
extern char g_editFormatLL[3];
extern char g_editFormatL[2];
extern char g_editFormatS[2];
extern char g_editTextFormatS[2];
extern char g_progressClass[12];
extern char g_progressFormatLL[3];
extern char g_progressFormatL[2];
extern char g_progressFormatS[2];
extern char g_unusedFormatLL[3];
extern char g_backgroundClass[14];
extern char g_backgroundFormatLL[3];
extern char g_backgroundFormatL[2];
extern char g_backgroundFormatS[2];
extern char g_spinClass[8];
extern char g_spinFormatLL[3];
extern char g_spinFormatL[2];
extern char g_spinFormatS[2];
extern char g_spinFormatLLL[4];
extern char g_vmenuClass[9];
extern char g_vmenuFormatLL[3];
extern char g_vmenuFormatL[2];
extern char g_vmenuFormatS[2];
extern char g_hmenuClass[9];
extern char g_hmenuFormatLL[3];
extern char g_hmenuFormatL[2];
extern char g_hmenuFormatS[2];
extern char g_sliderClass[10];
extern char g_sliderFormatLL[3];
extern char g_sliderFormatS[2];
extern char g_sliderFormatLLL[4];
extern char g_sliderFormatL[2];
extern char g_listClass[8];
extern char g_listFormatL[2];
extern char g_listFormatS[2];
extern char g_listTextFormatS[2];
extern char g_listFormatLL[3];

extern char *g_months[12];
extern char g_january[8];
extern char g_february[9];
extern char g_march[6];
extern char g_april[6];
extern char g_may[4];
extern char g_june[5];
extern char g_july[5];
extern char g_august[7];
extern char g_september[10];
extern char g_october[8];
extern char g_november[9];
extern char g_december[9];
extern char g_dateFormat[17];
extern int unk_0B214;
extern long g_fortCannonId;
extern char *g_idfPaths[5];
extern char g_idfShips[26];
extern char g_idfShipNames[31];
extern char g_idfGoods[26];
extern char g_idfItems[26];
extern char g_idfNations[28];
extern char g_fontWork[21];
extern char g_fontRed[18];
extern char g_msgWinAll[57];
extern char g_msgWinFort[56];
extern char g_msgWinShips[57];
extern char g_msgWinBoard[51];
extern char g_msgLose[26];
extern char g_cameraFollow[14];
extern char g_resultTable[23];
extern char g_shipsSunk[11];
extern char g_shipsLost[11];
extern char g_damageInflicted[17];
extern char g_experienceGained[18];
extern char g_classObtained[15];
extern char g_timeFormat[44];
extern char g_we[3];
extern char g_enemy[6];
extern char g_resultIntFormat1[3];
extern char g_resultIntFormat2[3];
extern char g_resultIntFormat3[3];
extern char g_resultIntFormat4[3];
extern char g_resultIntFormat5[3];
extern char g_resultIntFormat6[3];
extern char g_resultPairFormat1[7];
extern char g_resultIntFormat7[3];
extern char g_resultPairFormat2[7];
extern char g_resultIntFormat8[3];
extern char g_close[6];
extern char g_toolsTactic[13];
extern char g_toolsTacticFormatL[2];
extern char g_toolsTactic2[13];
extern char g_toolsTactic2FormatL[2];
extern char g_ocean[6];
extern char g_loading[11];
extern char g_loadingFormatS[2];
extern char g_seaSector[11];
extern char g_missingModule[19];
extern char g_missingModuleFormatS[2];
extern char g_seaSectorEventFormatL[2];
extern char g_oceanNameFormatS[2];
extern char g_seaSectorEventFormatL2[2];
extern char g_fortCannon[12];
extern char g_fortCannonFormatL[2];
extern char g_goodsIdf[26];
extern char g_nameField1[5];
extern char g_itemsIdf[26];
extern char g_nameField2[5];
extern char g_fantomFormat[10];
extern char g_cannonballsDead1[12];
extern char g_grapes[7];
extern char g_knippels[9];
extern char g_bombs[6];
extern char g_money[6];
extern char g_filename[9];
extern char g_battleship[11];
extern char g_pink[5];
extern char g_nameDead[5];
extern char g_shipNamesError[24];
extern char g_filename2[9];
extern char g_hitpoint[9];
extern char g_mincrew[8];
extern char g_maxcrew[8];
extern char g_cannonballsDead2[12];
extern char g_resourceShips1[18];
extern char g_mode1[4];
extern char g_cannonballs1[12];
extern char g_playerShipSpawnFormatLLF[4];
extern char g_resourceShips2[18];
extern char g_mode2[4];
extern char g_cannonballs2[12];
extern char g_enemyShipSpawnFormatLLF[4];
extern char g_resultFormatS[2];

#endif
