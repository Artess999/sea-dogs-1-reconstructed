#include "tacticlogic.h"

// Module initialized data in reference address order.

dword g_resultOwner = -1;

char *g_months[12] = {"January", "February", "March",     "April",   "May",      "June",
                      "July",    "August",   "September", "October", "November", "December"};

int unk_0B214 = 1;
long g_fortCannonId = -1;

char *g_idfPaths[5] = {"resource\\worlds\\ships.idf", "resource\\worlds\\ship_names.idf", "resource\\worlds\\goods.idf",
                       "resource\\worlds\\items.idf", "resource\\worlds\\nations.idf"};

// BSS globals, rounded out to the reference internal layout.
VAPI *g_widgetApi;
VAPI *g_api;
byte g_padC23C[0x84];
PLAYER g_staticShip;
char g_goods[128][32];
char g_items[128][32];
PLAYER *g_allShips[16];
char g_buffer[0x100];
VAPI *g_toolsApi;
byte g_padEE64[8];
dword g_resultShown;
dword g_battleStarted;
dword g_battleTime;
byte g_padEE78[4];
char g_err1[4];
char g_err2[16];
