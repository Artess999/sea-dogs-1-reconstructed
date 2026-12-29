// Module data for CORE (extracted from ref .data layout).
#include <windows.h>
#include "log.h"
#include "CORE.h"

// ref 0x100191e0
// ref 0x100191e8
// ref 0x100191ec
// ref 0x100191f4
// ref 0x100191f8
// ref 0x10019200
// ref 0x10019204
// ref 0x1001920c
// ref 0x10019210
// ref 0x10019218
// ref 0x1001921c
// ref 0x10019224
// ref 0x10019370
// ref 0x10019370
char g_actionLogTerminalLookup[17] = "message_terminal";
// ref 0x10019384
char g_actionLogTerminalCreate[17] = "message_terminal";
// ref 0x10019398
char g_actionLogArgType[2] = "s";
// ref 0x10019384
// ref 0x10019398
// ref 0x1001939c
// ref 0x100193b8
// ref 0x100193cc
// ref 0x100193e0
// ref 0x100193e8
// ref 0x100193f0
// ref 0x100193fc
// ref 0x10019408
// ref 0x10019414
// ref 0x1001941c
// ref 0x1001942c
// ref 0x10019444
// ref 0x1001945c
// ref 0x10019474
// ref 0x1001947c
// ref 0x10019480
// ref 0x10019488
// ref 0x10019494
// ref 0x100194a0
// ref 0x100194c0
// ref 0x100194d8
// ref 0x100194f0
// ref 0x10019508
// ref 0x10019524
// ref 0x1001954c
// ref 0x10019564
// ref 0x10019578
// ref 0x10019588
// ref 0x10019590
// ref 0x1001959c
// ref 0x100195a8
// ref 0x100195c0
// ref 0x100195dc
// ref 0x100195e4
// ref 0x100195e8
// ref 0x100195ec
// ref 0x1001960c
// ref 0x10019634
// ref 0x10019650
// ref 0x10019654
// ref 0x10019670
// ref 0x10019684
// ref 0x100196a0
// ref 0x100196bc
// ref 0x100196c4
// ref 0x100196e0
// ref 0x100196e4
// ref 0x100196fc
// ref 0x10019704
// ref 0x1001970c
// ref 0x10019710
// ref 0x10019714
// ref 0x10019718
// ref 0x10019730
// ref 0x10019734
// ref 0x10019750
// ref 0x10019754
// ref 0x10019758
// ref 0x1001975c
// ref 0x10019764
// ref 0x10019778
// ref 0x10019790
// ref 0x100197a4
// ref 0x100197c4
// ref 0x100197d4
// ref 0x100197dc
// ref 0x100197e4
// ref 0x100197ec
// ref 0x100197f4
// ref 0x100197fc
// ref 0x10019808
// ref 0x10019814
// ref 0x10019820
// ref 0x10019828
// ref 0x10019830
// ref 0x10019848
// ref 0x10019854
// ref 0x10019878
// ref 0x1001989c
// ref 0x100198b8
// ref 0x100198c4
// ref 0x100198d0
// ref 0x100198e0
// ref 0x10019aa4
// ref 0x10019ab4
char g_menuDefault[5] = "menu";
// ref 0x10019abc
char g_menuCinema[7] = "cinema";
// ref 0x10019ac4
// ref 0x10019ad4
char g_menuEsc[5] = "menu";
// ref 0x10019adc
char g_menuStatus[7] = "status";
// ref 0x10019ad4
// ref 0x10019adc
// ref 0x10019ae4
// ref 0x10019af4
// ref 0x10019afc
char g_quickSaveImagePath[15] = "quick_save.tga";
// ref 0x10019b0c
// ref 0x10019b2c
// ref 0x10019b4c
// ref 0x10019b54
// ref 0x10019b74
char g_menuCinemaPlay[7] = "cinema";
// ref 0x10019b7c
// ref 0x10019b90
// ref 0x10019ba4
char g_menuQuit[5] = "menu";
// ref 0x10019ba4
// ref 0x10019bac
// ref 0x10019bb8
char g_menuReturn[5] = "menu";
// ref 0x10019bb8
// ref 0x10019bc4
char g_subMenuIntro[6] = "intro";
// ref 0x10019bcc
char g_menuCinemaIntro[7] = "cinema";
// ref 0x10019bd8
char g_noCdMessageImagePath[17] = "message_nocd.tga";
// ref 0x10019bec
// ref 0x10019c08
// ref 0x10019c20
// ref 0x10019c3c
// ref 0x10019c54
// ref 0x10019c68
// ref 0x10019c84
// ref 0x10019c8c
// ref 0x10019ca8
// ref 0x10019cb0
// ref 0x10019cd0
// ref 0x10019cd8
// ref 0x10019ce0
// ref 0x10019cec
// ref 0x10019cfc
// ref 0x10019d04
char g_loadingScreenPath[13] = "loading0.tga";
// ref 0x10019d1c
// ref 0x10019d2c
char g_loadingScreenPathMain[13] = "loading0.tga";
// ref 0x10019d3c
// ref 0x10019d44
// ref 0x10019d48
// ref 0x10019d4c
// ref 0x10019d50
// ref 0x10019d58
// ref 0x10019d64
char g_loadingScreenPathSublevel[13] = "loading0.tga";
// ref 0x10019d74
// ref 0x10019d7c
// ref 0x10019d8c
// ref 0x10019d90
// ref 0x10019d94
// ref 0x10019da4
// ref 0x10019dac
// ref 0x10019db0
// ref 0x10019dbc
// ref 0x10019dc8
// ref 0x10019dd0
// ref 0x10019dd4
// ref 0x10019de4
// ref 0x10019df4
// ref 0x10019e0c
// ref 0x10019e14
// ref 0x10019e24
// ref 0x10019e30
// ref 0x10019e58
// ref 0x10019e60
// ref 0x10019e68
// ref 0x10019e78
// ref 0x10019e90
// ref 0x10019ebc
// ref 0x10019ed8
// ref 0x10019ee8
// ref 0x10019ef8
// ref 0x10019f08
// ref 0x10019f1c
// ref 0x10019f2c
// ref 0x10019f3c
// ref 0x10019f4c
// ref 0x10019f5c
// ref 0x10019f64
// ref 0x10019f80
// ref 0x10019f88
char g_subMenuDeath[6] = "death";
// ref 0x10019f90
char g_menuCinemaDeath[7] = "cinema";
// ref 0x10019f98
char g_subMenuDeathShark[12] = "death_shark";
// ref 0x10019fa4
char g_menuCinemaDeathShark[7] = "cinema";
// ref 0x10019fac
char g_subMenuUnderwater[11] = "underwater";
// ref 0x10019fb8
char g_menuCinemaUnderwater[7] = "cinema";
// ref 0x10019fc0
// ref 0x10019fd0
char g_subMenuDeathAlt[6] = "death";
// ref 0x10019fd8
char g_menuCinemaDeathAlt[7] = "cinema";
// ref 0x10019fe0
char g_subMenuDeathSharkAlt[12] = "death_shark";
// ref 0x10019fec
char g_menuCinemaDeathSharkAlt[7] = "cinema";
// ref 0x10019ff4
char g_subMenuUnderwaterAlt[11] = "underwater";
// ref 0x1001a000
char g_menuCinemaUnderwaterAlt[7] = "cinema";
// ref 0x1001a008
// ref 0x1001a018
char g_menuSeaSector[11] = "sea_sector";
// ref 0x1001a024
char g_menuLandSector[12] = "land_sector";
// ref 0x1001a030
char g_menuBoarding[9] = "boarding";
// ref 0x1001a03c
// ref 0x1001a058
// ref 0x1001a078
// ref 0x1001a084
// ref 0x1001a09c
// ref 0x1001a0b4
// ref 0x1001a0cc
// ref 0x1001a0e0
// ref 0x1001a0e8
// ref 0x1001a0f0
// ref 0x1001a0fc
// ref 0x1001a100
// ref 0x1001a108
// ref 0x1001a114
// ref 0x1001a118
// ref 0x1001a120
// ref 0x1001a12c
// ref 0x1001a148
// ref 0x1001a164
// ref 0x1001a168
// ref 0x1001a17c
// ref 0x1001a194
// ref 0x1001a1a8
// ref 0x1001a1c4
// ref 0x1001a1d8
// ref 0x1001a1e4
// ref 0x1001a1ec
// ref 0x1001a1fc
// ref 0x1001a218
// ref 0x1001a230
// ref 0x1001a244
// ref 0x1001a25c
// ref 0x1001a270
// ref 0x1001a288
// ref 0x1001a2a0
// ref 0x1001a2b4
// ref 0x1001a2c8
// ref 0x1001a2e4
// ref 0x1001a2fc
// ref 0x1001a318
// ref 0x1001a330
// ref 0x1001a338
// ref 0x1001a33c
// ref 0x1001a364
// ref 0x1001a368
// ref 0x1001a37c
// ref 0x1001a384
// ref 0x1001a388
// ref 0x1001a39c
// ref 0x1001a3a0
// ref 0x1001a3c0
// ref 0x1001a3d0
// ref 0x1001a3d8
// ref 0x1001a3f4
// ref 0x1001a410
// ref 0x1001a42c
// ref 0x1001a448
// ref 0x1001a464
// ref 0x1001a480
// ref 0x1001a498
// ref 0x1001a4dc
// ref 0x1001a508
// ref 0x1001a514
// ref 0x1001a51c
// ref 0x1001a530
// ref 0x1001a53c
// ref 0x1001a54c
// ref 0x1001a558
// ref 0x1001a568
// ref 0x1001a570
// ref 0x1001a590
// ref 0x1001a598
// ref 0x1001a5b8
// ref 0x1001a5c0
// ref 0x1001a5e0
// ref 0x1001a5e8
// ref 0x1001a604
// ref 0x1001a60c
// ref 0x1001a62c
// ref 0x1001a634
// ref 0x1001a650
// ref 0x1001a708
// ref 0x1001a71c
// ref 0x1001a724
// ref 0x1001a72c
char g_scriptRecordPathFormat[6] = "%s\\%s";
// ref 0x1001a72c
// ref 0x1001a734
// ref 0x1001a73c
// ref 0x1001a744
// ref 0x1001a74c
// ref 0x1001a754
// ref 0x1001a4cc
char g_idfDelims[4] = {10, 13, 32, 9};
// ref 0x1001a4d0
// ref 0x1001a4d8 is the string literal "\\" used by LOCALIZED_PATH::LOCALIZED_PATH.
// ref 0x1001a500
// ref 0x1001a504
char g_iniHashDelimiter[4] = "#";
// ref 0x1001a504
// ref 0x1001a510

// ref 0x100193e4
// ref 0x10019418
// ref 0x10019478
// ref 0x10019490
// ref 0x1001949c
// ref 0x10019598
// ref 0x100195a4
// ref 0x10019bb4
// ref 0x10019bd4
// ref 0x10019ce8
// ref 0x10019cf4
// ref 0x10019cf8
// ref 0x10019d00
// ref 0x10019d14
// ref 0x10019d18
// ref 0x10019d20
// ref 0x10019d24
// ref 0x10019d28
// ref 0x10019d54
// ref 0x10019d5c
// ref 0x10019d60
// ref 0x10019d80
// ref 0x10019d84
// ref 0x10019d88
// ref 0x10019da0
// ref 0x10019da8
// ref 0x10019dc4
// ref 0x10019dcc
// ref 0x10019e10
char g_emptyProfileDefault[1];

// ref 0x10019050
char *g_cmdNames[14] = {"CLOSE",  "ADD",   "DELETE",  "SET_FOR", "COMPLETE",    "DESTROY", "PLAY",
                        "LAUNCH", "CHECK", "ADVANCE", "OPEN",    "MESSAGE BOX", "SET",     0};
// ref 0x10019088
CORE_ARG_DESC g_argDesc[29] = {
    {"Person", "s"},          {"Game", "s"},     {"Ship", "s"},      {"Item", "sl"},      {"Goods", "sl"},
    {"Record", "s"},          {"Quest", "s"},    {"Location", "a"},  {"Expirience", "l"}, {"Module", "s"},
    {"Characteristics", "s"}, {"File", "s"},     {"Rank", "l"},      {"Dialog", "s"},     {"DLink", "s"},
    {"Story_line", "s"},      {"String", "s"},   {"Interface", "s"}, {"Playside", "s"},   {"Model", "s"},
    {"Reputation", "l"},      {"DNode", "s"},    {"State", "l"},     {"Officer", "s"},    {"Officer_Rank", "l"},
    {"Engine_movie", "s"},    {"Quantity", "l"}, {"hull_hp", "l"},   {"team_hp", "l"},
};
// ref 0x10019170
char g_tokenDelimiters[5] = " \t\n\r";
// ref 0x100198f4
char *g_eventNames[27] = {
    "level_up",         "game_saved",     "game_paused",   "game_unpaused", "exp_points", "journal",
    "got_item",         "lost_item",      "got_gold",      "lost_gold",     "got_goods",  "lost_goods",
    "island_opened",    "officer_joined", "officer_leave", "joined",        "leave",      "reputations_up",
    "reputations_down", "got_ship",       "open_sea",      "street",        "tavern",     "store",
    "shipyard",         "townhall",       "fort"};
// ref 0x1001a66c
char *g_monthNames[12] = {"January", "February", "March",     "April",   "May",      "June",
                          "July",    "August",   "September", "October", "November", "December"};

// Function-name strings logged by the LCORE exception handlers.
// ref 0x1001710c
const char g_lcoreInitName[24] = "LCORE::Init(void* _API)";
// ref 0x10017124
const char g_lcoreExecuteName[32] = "LCORE::Execute(DWORD DeltaTime)";
// ref 0x10017144
const char g_lcoreProcessMessageArgsName[60] = "LCORE::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)";
// ref 0x10017180
const char g_lcoreProcessMessageName[37] = "LCORE::ProcessMessage(LPBYTE pMData)";
// ref 0x100171a8
const char g_lcoreLoadInterfaceName[56] = "LCORE::LoadInterface(char * logic_name,char * sub_name)";
// ref 0x100171e0
const char g_soundName[6] = "sound";
// ref 0x100171e8
const char g_lcoreLoadMainName[51] = "LCORE::LoadMain(char * logic_name,char * sub_name)";
// ref 0x1001721c
const char g_lcoreLoadSublevelName[56] = "LCORE::LoadSublevel(char * logic_name,PLAYER * sub_PTR)";
// ref 0x10017254
const char g_lcoreLoadCharactersName[24] = "LCORE::LoadCharacters()";
// ref 0x1001726c
const char g_lcoreAdvanceStoryLineName[39] = "LCORE::AdvanceStoryLine(long sl_index)";
// ref 0x10017294

const char g_lcoreSetStoryLineQuestName[63] = "LCORE::SetStoryLineQuest(char * story_name, char * quest_name)";
// Module BSS state.
CORE_CORE_TABLE g_coreTable;
int g_loadingFrame;
int g_lastLoadingTick;
char g_pathLogic[4];
char g_pathSub[4];
char g_defaultSubName[64];
int g_townRecordCount;
CORE_TOWN_RECORD g_townRecords[32];
ENGINE_CAMERA_RECORD g_townWorldBlock;
int g_loadingTextures[3];
SCRIPT_ARG_SLOT g_scriptArgs[16];
char g_eventText[27][128];
dword g_marqueStates[5];
char g_goodsNames[128][32];
char g_itemNames[128][32];
LOG *g_log;
char ExistingFileName[256];
CORE_WORLD_TABLE g_worldTable;
