#include "tacticlogic.h"

dword g_resultOwner = -1;

char *g_months[GAME_MONTH_COUNT] = {"January", "February", "March",     "April",   "May",      "June",
                                    "July",    "August",   "September", "October", "November", "December"};

int unk_0B214 = 1;
long g_fortCannonId = -1;

char *g_idfPaths[TACTICLOGIC_IDF_PATH_COUNT] = {"resource\\worlds\\ships.idf", "resource\\worlds\\ship_names.idf",
                                                "resource\\worlds\\goods.idf", "resource\\worlds\\items.idf",
                                                "resource\\worlds\\nations.idf"};

VAPI *g_widgetApi;
VAPI *g_api;
byte g_pad_C23C[0x84];
PLAYER g_staticShip;
char g_goods[PLAYER_GOODS_CAPACITY][PLAYER_GOODS_NAME_CAPACITY];
char g_items[PLAYER_GOODS_CAPACITY][PLAYER_GOODS_NAME_CAPACITY];
PLAYER *g_allShips[TACTIC_SHIP_COUNT];
char g_buffer[TACTICLOGIC_UI_TEXT_CAPACITY];
VAPI *g_toolsApi;
byte g_pad_EE64[8];
dword g_resultShown;
dword g_battleStarted;
dword g_battleTime;
byte g_pad_EE78[4];
char g_err1[TACTICLOGIC_ERROR_SHORT_CAPACITY];
char g_err2[TACTICLOGIC_ERROR_TEXT_CAPACITY];
