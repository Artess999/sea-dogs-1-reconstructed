#ifndef _TACTICLOGIC_H_
#define _TACTICLOGIC_H_

#include <windows.h>
#include "d_types.h"
#include "idf.h"
#include "entity.h"
#include "entity_base.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "api2d.h"

#include "idf_reader.h"
#include "engine_config.h"
#include "game_views.h"
#include "player_types.h"
#include "game_date.h"
#include "ui_globals.h"
#include "math_constants.h"

// The 0xA60-byte ship logic object and static fort-cannon link object
// use the canonical COMMON_H PLAYER layout.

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

// The exported tactic-logic entity. 0xCE054 bytes.
class TACTICLOGIC : public Entity, public ENTITY_BASE_FIELDS
{
public:
    TACTICLOGIC()
    {
        m_showResult = 0;
        unk_CE01C = -1;
    }

    virtual ~TACTICLOGIC();
    virtual BOOL Init(void *api);
    virtual dword f2(dword delta);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual long ProcessMessage(LPBYTE pData);

    int ShowResult(int index);
    int StartBattle(const char *missingName, char *oceanName);
    int LoadNames();
    int LoadShips();

    VAPI *m_uiApi;                   // +0x084
    API2D *m_service;                // +0x088
    SERVICE *m_overlayService;       // +0x08C
    IDF m_idf;                       // +0x090 .. +0x2234F
    TACTIC_RESULT_MESSAGE m_result;  // +0x22350 .. +0x2289F
    IDF m_extraIdf[5];               // +0x228A0 .. +0xCD65F
    byte pad_CD660[0x14];            // +0xCD660 .. +0xCD673
    dword unk_CD674;                 // +0xCD674
    byte pad_CD678[0x84];            // +0xCD678 .. +0xCD6FB
    PLAYER *m_ship;                  // +0xCD6FC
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
    long m_font;                     // +0xCE034
    int m_playerCount;               // +0xCE038
    int m_enemyCount;                // +0xCE03C
    dword m_resultButton;            // +0xCE040
    byte pad_CE044[0x10];            // +0xCE044 .. +0xCE053
};

// Widget helpers (internal module functions).
void __fastcall SetResultContext(VAPI *api, dword owner);
int __fastcall CreateButtonControl(int id, float x, float y, float w, float h, const char *text, int param);
int __fastcall CreateEditControl(int id, float x, float y, float w, float h, const char *text, int param);
int __fastcall CreateBackgroundControl(int id, float x, float y, float w, float h, int style);

// Floats used by the widget helpers.

// Global state.
extern dword g_resultOwner;
extern PLAYER g_staticShip;
extern char g_goods[128][32];
extern char g_items[128][32];
extern PLAYER *g_allShips[16];
extern char g_buffer[0x100];
extern VAPI *g_toolsApi;
extern dword g_resultShown;
extern dword g_battleStarted;
extern dword g_battleTime;
extern char g_err1[4];
extern char g_err2[16];

// Initialized data block.

extern char *g_months[12];
extern int unk_0B214;
extern long g_fortCannonId;
extern char *g_idfPaths[5];

#endif
