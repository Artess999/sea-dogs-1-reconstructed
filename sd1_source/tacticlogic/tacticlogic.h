#ifndef _TACTICLOGIC_H_
#define _TACTICLOGIC_H_

#include <windows.h>
#include "d_types.h"
#include "idf.h"
#include "entity.h"
#include "entity_base.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "api2d.h"

#include "idf_reader.h"
#include "engine_config.h"
#include "player_types.h"
#include "game_date.h"
#include "ui_globals.h"
#include "math_constants.h"

#define TACTIC_SHIP_COUNT_PER_SIDE 8
#define TACTIC_SHIP_COUNT 16
#define TACTIC_SHIP_NAME_CAPACITY 64
#define TACTIC_RESULT_NAME_CAPACITY 256
#define TACTICLOGIC_UI_TEXT_CAPACITY 256

#define TACTICLOGIC_EXTRA_IDF_COUNT 5
#define TACTICLOGIC_IDF_PATH_COUNT 5
#define TACTICLOGIC_MESSAGE_COUNT 5
#define TACTICLOGIC_MESSAGE_CAPACITY 64

#define TACTICLOGIC_ERROR_SHORT_CAPACITY 4
#define TACTICLOGIC_ERROR_TEXT_CAPACITY 16
struct TACTIC_RESULT_MESSAGE
{
    dword unk_00[4];
    char name[TACTIC_RESULT_NAME_CAPACITY];
    dword m_fortTeam;
    byte unk_114[0x1C];
    dword m_playerTeam;
    dword m_enemyTeam;
    byte unk_138[8];
    dword m_winCondition;
    byte unk_144[0x0C];
    char m_shipNamesA[TACTIC_SHIP_COUNT_PER_SIDE][TACTIC_SHIP_NAME_CAPACITY];
    char m_shipNamesB[TACTIC_SHIP_COUNT_PER_SIDE][TACTIC_SHIP_NAME_CAPACITY];
};

struct TACTIC_START_TASK_MESSAGE
{
    MESSAGE_HEAD head;
    dword reserved;
    dword argument;
    TACTIC_RESULT_MESSAGE data;
};

class TACTICLOGIC : public Entity, public ENTITY_BASE_FIELDS
{
public:
    TACTICLOGIC()
    {
        m_overlayService = 0;
        m_worldStateHandle = 0;
        m_playerContext = 0;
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

    VAPI *m_uiApi;
    API2D *m_service;
    SERVICE *m_overlayService;
    IDF m_idf;
    TACTIC_RESULT_MESSAGE m_result;
    IDF m_extraIdf[TACTICLOGIC_EXTRA_IDF_COUNT];
    byte pad_CD660[0x14];
    dword m_worldStateHandle;
    byte pad_CD678[0x84];
    PLAYER *m_ship;
    byte pad_CD700[0x3FC];
    char m_resultText[TACTICLOGIC_UI_TEXT_CAPACITY];
    char m_error1[TACTICLOGIC_UI_TEXT_CAPACITY];
    char m_error2[TACTICLOGIC_UI_TEXT_CAPACITY];
    long m_seaSectorId;
    char m_missingName[TACTICLOGIC_UI_TEXT_CAPACITY];
    char m_oceanName[TACTICLOGIC_UI_TEXT_CAPACITY];
    dword m_showResult;
    byte pad_CE004[0x18];
    dword unk_CE01C;
    dword m_playerContext;
    int m_goodsCount;
    int m_itemsCount;
    byte pad_CE02C[8];
    long m_font;
    int m_playerCount;
    int m_enemyCount;
    dword m_resultButton;
    byte pad_CE044[0x10];
};

void __fastcall SetResultContext(VAPI *api, dword owner);
int __fastcall CreateButtonControl(int id, float x, float y, float width, float height, const char *text, int flags);
int __fastcall CreateEditControl(int id, float x, float y, float width, float height, const char *text, int flags);
int __fastcall CreateBackgroundControl(int id, float x, float y, float width, float height, int style);

extern dword g_resultOwner;
extern PLAYER g_staticShip;
extern char g_goods[PLAYER_GOODS_CAPACITY][PLAYER_GOODS_NAME_CAPACITY];
extern char g_items[PLAYER_GOODS_CAPACITY][PLAYER_GOODS_NAME_CAPACITY];
extern PLAYER *g_allShips[TACTIC_SHIP_COUNT];
extern char g_buffer[TACTICLOGIC_UI_TEXT_CAPACITY];
extern VAPI *g_toolsApi;
extern dword g_resultShown;
extern dword g_battleStarted;
extern dword g_battleTime;
extern char g_err1[TACTICLOGIC_ERROR_SHORT_CAPACITY];
extern char g_err2[TACTICLOGIC_ERROR_TEXT_CAPACITY];

extern char *g_months[GAME_MONTH_COUNT];
extern int unk_0B214;
extern long g_fortCannonId;
extern char *g_idfPaths[TACTICLOGIC_IDF_PATH_COUNT];

#endif
