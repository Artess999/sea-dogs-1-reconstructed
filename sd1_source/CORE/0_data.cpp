#include <windows.h>
#include "log.h"
#include "CORE.h"

char g_actionLogTerminalLookup[17] = "message_terminal";
char g_actionLogTerminalCreate[17] = "message_terminal";
char g_actionLogArgType[2] = "s";
char g_menuDefault[5] = "menu";
char g_menuCinema[7] = "cinema";
char g_menuEsc[5] = "menu";
char g_menuStatus[7] = "status";
char g_quickSaveImagePath[15] = "quick_save.tga";
char g_menuCinemaPlay[7] = "cinema";
char g_menuQuit[5] = "menu";
char g_menuReturn[5] = "menu";
char g_subMenuIntro[6] = "intro";
char g_menuCinemaIntro[7] = "cinema";
char g_noCdMessageImagePath[17] = "message_nocd.tga";
char g_loadingScreenPath[13] = "loading0.tga";
char g_loadingScreenPathMain[13] = "loading0.tga";
char g_loadingScreenPathSublevel[13] = "loading0.tga";
char g_subMenuDeath[6] = "death";
char g_menuCinemaDeath[7] = "cinema";
char g_subMenuDeathShark[12] = "death_shark";
char g_menuCinemaDeathShark[7] = "cinema";
char g_subMenuUnderwater[11] = "underwater";
char g_menuCinemaUnderwater[7] = "cinema";
char g_subMenuDeathAlt[6] = "death";
char g_menuCinemaDeathAlt[7] = "cinema";
char g_subMenuDeathSharkAlt[12] = "death_shark";
char g_menuCinemaDeathSharkAlt[7] = "cinema";
char g_subMenuUnderwaterAlt[11] = "underwater";
char g_menuCinemaUnderwaterAlt[7] = "cinema";
char g_menuSeaSector[11] = "sea_sector";
char g_menuLandSector[12] = "land_sector";
char g_menuBoarding[9] = "boarding";
char g_scriptRecordPathFormat[6] = "%s\\%s";
char g_idfDelims[4] = {10, 13, 32, 9};
char g_iniHashDelimiter[2] = "#";

char g_emptyProfileDefault[1];

char *g_cmdNames[14] = {"CLOSE",  "ADD",   "DELETE",  "SET_FOR", "COMPLETE",    "DESTROY", "PLAY",
                        "LAUNCH", "CHECK", "ADVANCE", "OPEN",    "MESSAGE BOX", "SET",     0};
CORE_ARG_DESC g_argDesc[29] = {
    {"Person", "s"},          {"Game", "s"},     {"Ship", "s"},      {"Item", "sl"},      {"Goods", "sl"},
    {"Record", "s"},          {"Quest", "s"},    {"Location", "a"},  {"Expirience", "l"}, {"Module", "s"},
    {"Characteristics", "s"}, {"File", "s"},     {"Rank", "l"},      {"Dialog", "s"},     {"DLink", "s"},
    {"Story_line", "s"},      {"String", "s"},   {"Interface", "s"}, {"Playside", "s"},   {"Model", "s"},
    {"Reputation", "l"},      {"DNode", "s"},    {"State", "l"},     {"Officer", "s"},    {"Officer_Rank", "l"},
    {"Engine_movie", "s"},    {"Quantity", "l"}, {"hull_hp", "l"},   {"team_hp", "l"},
};
char g_tokenDelimiters[5] = " \t\n\r";
char *g_eventNames[27] = {
    "level_up",         "game_saved",     "game_paused",   "game_unpaused", "exp_points", "journal",
    "got_item",         "lost_item",      "got_gold",      "lost_gold",     "got_goods",  "lost_goods",
    "island_opened",    "officer_joined", "officer_leave", "joined",        "leave",      "reputations_up",
    "reputations_down", "got_ship",       "open_sea",      "street",        "tavern",     "store",
    "shipyard",         "townhall",       "fort"};
char *g_monthNames[12] = {"January", "February", "March",     "April",   "May",      "June",
                          "July",    "August",   "September", "October", "November", "December"};

const char g_lcoreInitName[24] = "LCORE::Init(void* _API)";
const char g_lcoreExecuteName[32] = "LCORE::Execute(DWORD DeltaTime)";
const char g_lcoreProcessMessageArgsName[60] = "LCORE::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)";
const char g_lcoreProcessMessageName[37] = "LCORE::ProcessMessage(LPBYTE pMData)";
const char g_lcoreLoadInterfaceName[56] = "LCORE::LoadInterface(char * logic_name,char * sub_name)";
const char g_soundName[6] = "sound";
const char g_lcoreLoadMainName[51] = "LCORE::LoadMain(char * logic_name,char * sub_name)";
const char g_lcoreLoadSublevelName[56] = "LCORE::LoadSublevel(char * logic_name,PLAYER * sub_PTR)";
const char g_lcoreLoadCharactersName[24] = "LCORE::LoadCharacters()";
const char g_lcoreAdvanceStoryLineName[39] = "LCORE::AdvanceStoryLine(long sl_index)";

const char g_lcoreSetStoryLineQuestName[63] = "LCORE::SetStoryLineQuest(char * story_name, char * quest_name)";
CORE_CORE_TABLE g_coreTable;
int g_loadingFrame;
int g_lastLoadingTick;
char g_pathLogic[4];
char g_pathSub[4];
char g_defaultSubName[CORE_DEFAULT_SUB_NAME_CAPACITY];
int g_townRecordCount;
CORE_TOWN_RECORD g_townRecords[32];
ENGINE_CAMERA_RECORD g_townWorldBlock;
int g_loadingTextures[3];
SCRIPT_ARG_SLOT g_scriptArgs[16];
char g_eventText[27][128];
dword g_marqueStates[5];
char g_goodsNames[PLAYER_GOODS_CAPACITY][PLAYER_GOODS_NAME_CAPACITY];
char g_itemNames[PLAYER_GOODS_CAPACITY][PLAYER_GOODS_NAME_CAPACITY];
LOG *g_log;
char ExistingFileName[256];
CORE_WORLD_TABLE g_worldTable;
