#ifndef _TACTICLOGIC_H_
#define _TACTICLOGIC_H_

#include <windows.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Binary IDF field and cached record layout shared by the records reader.
struct TACTIC_IDF_FIELD
{
    dword unk_00;            // +0x00
    char  name[0x40];        // +0x04 .. +0x43
    char  value[0x40];       // +0x44 .. +0x83
};

struct TACTIC_IDF_CACHE
{
    dword fieldCount;        // +0x00
    TACTIC_IDF_FIELD fields[32]; // +0x04 .. +0x1083
};

// The 0x222C0-byte binary IDF reader, embedded once at +0x90 and five more
// times at +0x228A0 inside TACTICLOGIC.
class TACTIC_IDF
{
public:
    TACTIC_IDF();
    virtual ~TACTIC_IDF();
    virtual BOOL Open(const char * filename);

    void Close();
    BOOL LoadIndex();
    BOOL LoadRecord(int index);
    const char * FindField(int record, const char * fieldName);

    dword m_header0;                  // +0x0004
    int   m_recordCount;              // +0x0008
    dword m_header2;                  // +0x000C
    dword m_fieldCount;               // +0x0010
    TACTIC_IDF_FIELD m_fields[32];    // +0x0014 .. +0x1093
    dword m_cacheEnabled;             // +0x1094
    int   m_cacheCount;               // +0x1098
    int   m_cacheNext;                // +0x109C
    dword m_cacheIds[32];             // +0x10A0 .. +0x111F
    TACTIC_IDF_CACHE m_cache[32];     // +0x1120 .. +0x2219F
    HANDLE m_hFile;                   // +0x221A0
    dword m_currentRecord;            // +0x221A4
    dword unk_221A8;                  // +0x221A8
    char  m_filename[MAX_PATH];       // +0x221AC .. +0x222AF
    dword *m_offsets;                 // +0x222B0
    dword *m_keys;                    // +0x222B4
    dword unk_222B8;                  // +0x222B8
    int   m_lastFieldIndex;           // +0x222BC
};

// Time/calendar block embedded at +0xB0 of TACTIC_SHIP. 0x5C bytes.
class TACTIC_SHIP_TIME
{
public:
    TACTIC_SHIP_TIME();
    virtual ~TACTIC_SHIP_TIME() {}

    dword m_04[6];          // +0x04 .. +0x1B
    dword m_1C[6];          // +0x1C .. +0x33
    dword m_34[6];          // +0x34 .. +0x4B
    float m_4C;             // +0x4C
    dword m_50;             // +0x50
    dword m_54;             // +0x54
    dword m_58;             // +0x58
};

// The 0x338-byte body block at object +0x178.
struct TACTIC_SHIP_BODY
{
    byte  pad00[0x44];      // +0x178 .. +0x1BB
    long  m_handle;         // +0x1BC
    dword m_1C0;            // +0x1C0
    dword m_1C4;            // +0x1C4
    dword m_1C8;            // +0x1C8
    dword m_1CC;            // +0x1CC
    dword m_1D0;            // +0x1D0
    byte  pad5C[0x338 - 0x5C]; // +0x1D4 .. +0x4AF
};

// The 0x2F0-byte ship state block at object +0x4D4.
struct TACTIC_SHIP_STATE
{
    byte  pad00[0x44];      // +0x4D4 .. +0x517
    dword m_518;            // +0x518
    dword m_51C;            // +0x51C
    byte  pad20[0x14];      // +0x520 .. +0x533
    char  m_cannonballs[0x290]; // +0x534 .. +0x7C3
};

// The 0x1C-byte link-state block at object +0xA3C.
struct TACTIC_SHIP_TAIL
{
    dword m_A3C;            // +0xA3C
    byte  pad[0x18];        // +0xA40 .. +0xA57
};

// The 0xA60-byte ship logic object attached to a ship entity at +0x50 and
// also used for the module's static fort-cannon link object.
class TACTIC_SHIP : public Entity
{
public:
    TACTIC_SHIP();

    void SetTables(void * goods, void * items);
    int  AddLink(TACTIC_SHIP * other);

    byte  m_pad04[0x80];    // +0x004 .. +0x083
    dword m_84;             // +0x084 3000
    dword m_88;             // +0x088
    byte  m_8C[0x20];       // +0x08C .. +0x0AB
    dword m_flags;          // +0x0AC
    TACTIC_SHIP_TIME m_time; // +0x0B0 .. +0x10B
    dword m_10C;            // +0x10C
    dword m_110[6];         // +0x110 .. +0x127
    dword m_128;            // +0x128
    TACTIC_SHIP * m_links[8]; // +0x12C .. +0x14B
    byte  m_pad14C[0x2C];   // +0x14C .. +0x177
    TACTIC_SHIP_BODY m_body; // +0x178 .. +0x4AF
    byte  m_4B0[0x24];      // +0x4B0 .. +0x4D3
    TACTIC_SHIP_STATE m_state; // +0x4D4 .. +0x7C3
    byte  m_pad7C4[0x28];   // +0x7C4 .. +0x7EB
    byte  m_7EC[0x50];      // +0x7EC .. +0x83B
    byte  m_83C[0x200];     // +0x83C .. +0xA3B
    TACTIC_SHIP_TAIL m_tail; // +0xA3C .. +0xA57
    void * m_A58;           // +0xA58
    void * m_A5C;           // +0xA5C
};

// The 0x550-byte battle description block copied from a 0xBB8 message.
struct TACTIC_RESULT_MESSAGE
{
    dword unk_00[4];        // +0x000 .. +0x00F
    char  name[0x100];      // +0x010 .. +0x10F
    dword m_110;            // +0x110
    byte  unk_114[0x1C];    // +0x114 .. +0x12F
    dword m_130;            // +0x130
    dword m_134;            // +0x134
    byte  unk_138[8];       // +0x138 .. +0x13F
    dword m_140;            // +0x140
    byte  unk_144[0x0C];    // +0x144 .. +0x14F
    char  m_shipNamesA[8][0x40]; // +0x150 .. +0x34F
    char  m_shipNamesB[8][0x40]; // +0x350 .. +0x54F
};

struct TACTIC_MESSAGE_BB8
{
    MESSAGE_HEAD head;      // +0x00
    dword reserved;         // +0x10
    dword argument;         // +0x14
    TACTIC_RESULT_MESSAGE data; // +0x18 .. +0x567
};

// Entity view with the +0x50 link slot.
struct TACTIC_ENTITY
{
    byte pad00[0x50];       // +0x00 .. +0x4F
    TACTIC_SHIP *m_50;      // +0x50
};

// Object returned by the world interface's v31 slot; only the flag byte at
// +0x14 is consulted.
struct TACTIC_WORLD_INFO
{
    byte unk_00[0x14];      // +0x00 .. +0x13
    byte flags;             // +0x14
};

// View of the world interface with the slot at 0xC4 used by StartBattle.
class TACTIC_WORLD
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27(dword a, dword b);
    virtual void v28();
    virtual void v29();
    virtual void v30(dword a);
    virtual void * v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49(dword a, dword b);
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77(dword a, void * b);
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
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
        m_CE01C = (dword)-1;
    }

    virtual ~TACTICLOGIC();
    virtual dword Init(void * api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword a, dword b, dword c);
    virtual dword ProcessMessage(MESSAGE * message);

    int ShowResult(int index);
    int StartBattle(const char * missingName, char * oceanName);
    int LoadNames();
    int LoadShips();

    dword m_04;                 // +0x004
    byte  m_pad08[4];           // +0x008 .. +0x00B
    dword m_0C;                 // +0x00C
    byte  m_pad10[0x74];        // +0x010 .. +0x083
    TACTIC_WORLD * m_84;        // +0x084
    void * m_88;                // +0x088
    TACTIC_WORLD * m_8C;        // +0x08C
    TACTIC_IDF m_idf;           // +0x090 .. +0x2234F
    TACTIC_RESULT_MESSAGE m_result; // +0x22350 .. +0x2289F
    TACTIC_IDF m_extraIdf[5];   // +0x228A0 .. +0xCD65F
    byte  m_padCD660[0x14];     // +0xCD660 .. +0xCD673
    dword m_CD674;              // +0xCD674
    byte  m_padCD678[0x84];     // +0xCD678 .. +0xCD6FB
    TACTIC_SHIP * m_ship;       // +0xCD6FC
    byte  m_padCD700[0x3FC];    // +0xCD700 .. +0xCDAFB
    char  m_resultText[0x100];  // +0xCDAFC .. +0xCDBFB
    char  m_error1[0x100];      // +0xCDBFC .. +0xCDCFB
    char  m_error2[0x100];      // +0xCDCFC .. +0xCDDFB
    long  m_seaSectorId;        // +0xCDDFC
    char  m_missingName[0x100]; // +0xCDE00 .. +0xCDFFF
    char  m_oceanName[0x100];   // +0xCDF00 .. +0xCDFFF
    dword m_showResult;         // +0xCE000
    byte  m_padCE004[0x18];     // +0xCE004 .. +0xCE01B
    dword m_CE01C;              // +0xCE01C
    dword m_CE020;              // +0xCE020
    int   m_goodsCount;         // +0xCE024
    int   m_itemsCount;         // +0xCE028
    byte  m_padCE02C[8];        // +0xCE02C .. +0xCE033
    dword m_font;               // +0xCE034
    int   m_playerCount;        // +0xCE038
    int   m_enemyCount;         // +0xCE03C
    dword m_resultButton;       // +0xCE040
    byte  m_padCE044[0x10];     // +0xCE044 .. +0xCE053
};

// Widget helpers (internal module functions).
void __fastcall SetResultContext(VAPI * api, dword owner);
int __fastcall CreateButtonControl(int id, const char * text,
                                   float x, float y, float w, float h,
                                   int param);
int __fastcall CreateEditControl(int id, const char * text,
                                 float x, float y, float w, float h,
                                 int param);
int __fastcall CreateBackgroundControl(int id, int style,
                                       float x, float y, float w, float h);

// Floats used by the widget helpers.
extern const float g_inv800;
extern const float g_inv600;

// Global state.
extern VAPI * g_widgetApi;
extern VAPI * g_api;
extern dword g_resultOwner;
extern TACTIC_SHIP g_staticShip;
extern char g_goods[128][32];
extern char g_items[128][32];
extern TACTIC_SHIP * g_allShips[16];
extern char g_buffer[0x100];
extern VAPI * g_toolsApi;
extern dword g_resultShown;
extern dword g_battleStarted;
extern dword g_battleTime;
extern char g_err1[4];
extern char g_err2[16];

// Initialized data block.
extern char g_wsVradio[10];
extern char g_ll_vradio[3];
extern char g_l_vradio[2];
extern char g_s_vradio[2];
extern char g_wsButton[10];
extern char g_ll_button[3];
extern char g_l_button[2];
extern char g_s_button[2];
extern char g_s_button2[2];
extern char g_wsVcheck[10];
extern char g_ll_vcheck[3];
extern char g_l_vcheck[2];
extern char g_s_vcheck[2];
extern char g_wsEditstring[14];
extern char g_ll_edit[3];
extern char g_l_edit[2];
extern char g_s_edit[2];
extern char g_s_edit2[2];
extern char g_wsProgress[12];
extern char g_ll_progress[3];
extern char g_l_progress[2];
extern char g_s_progress[2];
extern char g_ll_bg0[3];
extern char g_wsBackground[14];
extern char g_ll_bg[3];
extern char g_l_bg[2];
extern char g_s_bg[2];
extern char g_wsSpin[8];
extern char g_ll_spin[3];
extern char g_l_spin[2];
extern char g_s_spin[2];
extern char g_lll_spin[4];
extern char g_wsVmenu[9];
extern char g_ll_vmenu[3];
extern char g_l_vmenu[2];
extern char g_s_vmenu[2];
extern char g_wsHmenu[9];
extern char g_ll_hmenu[3];
extern char g_l_hmenu[2];
extern char g_s_hmenu[2];
extern char g_wsSlider[10];
extern char g_ll_slider[3];
extern char g_s_slider[2];
extern char g_lll_slider[4];
extern char g_l_slider[2];
extern char g_wsList[8];
extern char g_l_list[2];
extern char g_s_list[2];
extern char g_s_list2[2];
extern char g_ll_list[3];

extern char * g_months[12];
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
extern int g_deadB214;
extern long g_fortCannonId;
extern char * g_idfPaths[5];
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
extern char g_fmtD1[3];
extern char g_fmtD2[3];
extern char g_fmtD3[3];
extern char g_fmtD4[3];
extern char g_fmtD5[3];
extern char g_fmtD6[3];
extern char g_fmtDD1[7];
extern char g_fmtD7[3];
extern char g_fmtDD2[7];
extern char g_fmtD8[3];
extern char g_close[6];
extern char g_toolsTactic[13];
extern char g_fmt_l1[2];
extern char g_toolsTactic2[13];
extern char g_fmt_l2[2];
extern char g_ocean[6];
extern char g_loading[11];
extern char g_fmt_s1[2];
extern char g_seaSector[11];
extern char g_missingModule[19];
extern char g_fmt_s2[2];
extern char g_fmt_l3[2];
extern char g_fmt_s3[2];
extern char g_fmt_l4[2];
extern char g_fortCannon[12];
extern char g_fmt_l5[2];
extern char g_goodsIdf[26];
extern char g_nameField1[5];
extern char g_itemsIdf[26];
extern char g_nameField2[5];
extern char g_fantomFmt[10];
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
extern char g_llf1[4];
extern char g_resourceShips2[18];
extern char g_mode2[4];
extern char g_cannonballs2[12];
extern char g_llf2[4];
extern char g_fmt_s4[2];

#endif
