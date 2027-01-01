#include <windows.h>
#include "log.h"
#include "CORE.h"

char g_actionLogTerminalLookup[] = "message_terminal";
char g_actionLogTerminalCreate[] = "message_terminal";
char g_actionLogArgType[] = "s";
char g_menuDefault[] = "menu";
char g_menuCinema[] = "cinema";
char g_menuEsc[] = "menu";
char g_menuStatus[] = "status";
char g_quickSaveImagePath[] = "quick_save.tga";
char g_menuCinemaPlay[] = "cinema";
char g_menuQuit[] = "menu";
char g_menuReturn[] = "menu";
char g_subMenuIntro[] = "intro";
char g_menuCinemaIntro[] = "cinema";
char g_noCdMessageImagePath[] = "message_nocd.tga";
char g_loadingScreenPath[] = "loading0.tga";
char g_loadingScreenPathMain[] = "loading0.tga";
char g_loadingScreenPathSublevel[] = "loading0.tga";
char g_subMenuDeath[] = "death";
char g_menuCinemaDeath[] = "cinema";
char g_subMenuDeathShark[] = "death_shark";
char g_menuCinemaDeathShark[] = "cinema";
char g_subMenuUnderwater[] = "underwater";
char g_menuCinemaUnderwater[] = "cinema";
char g_subMenuDeathAlt[] = "death";
char g_menuCinemaDeathAlt[] = "cinema";
char g_subMenuDeathSharkAlt[] = "death_shark";
char g_menuCinemaDeathSharkAlt[] = "cinema";
char g_subMenuUnderwaterAlt[] = "underwater";
char g_menuCinemaUnderwaterAlt[] = "cinema";
char g_menuSeaSector[] = "sea_sector";
char g_menuLandSector[] = "land_sector";
char g_menuBoarding[] = "boarding";
char g_scriptRecordPathFormat[] = "%s\\%s";
char g_idfDelims[CORE_TOKEN_IDF_DELIMITER_COUNT] = {10, 13, 32, 9};
char g_iniHashDelimiter[] = "#";

char g_emptyProfileDefault[CORE_EMPTY_PROFILE_DEFAULT_CAPACITY];

char *g_cmdNames[CORE_ACTION_COMMAND_NAME_COUNT] = {"CLOSE",   "ADD",         "DELETE", "SET_FOR", "COMPLETE",
                                                    "DESTROY", "PLAY",        "LAUNCH", "CHECK",   "ADVANCE",
                                                    "OPEN",    "MESSAGE BOX", "SET",    0};
CORE_ARG_DESC g_argDesc[CORE_ACTION_ARG_COUNT] = {
    {"Person", "s"},          {"Game", "s"},     {"Ship", "s"},      {"Item", "sl"},      {"Goods", "sl"},
    {"Record", "s"},          {"Quest", "s"},    {"Location", "a"},  {"Expirience", "l"}, {"Module", "s"},
    {"Characteristics", "s"}, {"File", "s"},     {"Rank", "l"},      {"Dialog", "s"},     {"DLink", "s"},
    {"Story_line", "s"},      {"String", "s"},   {"Interface", "s"}, {"Playside", "s"},   {"Model", "s"},
    {"Reputation", "l"},      {"DNode", "s"},    {"State", "l"},     {"Officer", "s"},    {"Officer_Rank", "l"},
    {"Engine_movie", "s"},    {"Quantity", "l"}, {"hull_hp", "l"},   {"team_hp", "l"},
};
char g_tokenDelimiters[] = " \t\n\r";
char *g_eventNames[CORE_EVENT_NAME_COUNT] = {
    "level_up",         "game_saved",     "game_paused",   "game_unpaused", "exp_points", "journal",
    "got_item",         "lost_item",      "got_gold",      "lost_gold",     "got_goods",  "lost_goods",
    "island_opened",    "officer_joined", "officer_leave", "joined",        "leave",      "reputations_up",
    "reputations_down", "got_ship",       "open_sea",      "street",        "tavern",     "store",
    "shipyard",         "townhall",       "fort"};
char *g_monthNames[GAME_MONTH_COUNT] = {"January", "February", "March",     "April",   "May",      "June",
                                        "July",    "August",   "September", "October", "November", "December"};

const char g_lcoreInitName[] = "LCORE::Init(void* _API)";
const char g_lcoreExecuteName[] = "LCORE::Execute(DWORD DeltaTime)";
const char g_lcoreProcessMessageArgsName[] = "LCORE::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)";
const char g_lcoreProcessMessageName[] = "LCORE::ProcessMessage(LPBYTE pMData)";
const char g_lcoreLoadInterfaceName[] = "LCORE::LoadInterface(char * logic_name,char * sub_name)";
const char g_soundName[] = "sound";
const char g_lcoreLoadMainName[] = "LCORE::LoadMain(char * logic_name,char * sub_name)";
const char g_lcoreLoadSublevelName[] = "LCORE::LoadSublevel(char * logic_name,PLAYER * sub_PTR)";
const char g_lcoreLoadCharactersName[] = "LCORE::LoadCharacters()";
const char g_lcoreAdvanceStoryLineName[] = "LCORE::AdvanceStoryLine(long sl_index)";

const char g_lcoreSetStoryLineQuestName[] = "LCORE::SetStoryLineQuest(char * story_name, char * quest_name)";
CORE_CORE_TABLE g_coreTable;
int g_loadingFrame;
int g_lastLoadingTick;
char g_pathLogic[CORE_PATH_PART_CAPACITY];
char g_pathSub[CORE_PATH_PART_CAPACITY];
char g_defaultSubName[CORE_DEFAULT_SUB_NAME_CAPACITY];
int g_townRecordCount;
CORE_TOWN_RECORD g_townRecords[CORE_TOWN_RECORD_COUNT];
ENGINE_CAMERA_RECORD g_townWorldBlock;
int g_loadingTextures[CORE_LOADING_TEXTURE_COUNT];
SCRIPT_ARG_SLOT g_scriptArgs[CORE_SCRIPT_ARG_COUNT];
char g_eventText[CORE_EVENT_TEXT_COUNT][CORE_EVENT_TEXT_CAPACITY];
dword g_marqueStates[NATION_COUNT];
char g_goodsNames[PLAYER_GOODS_CAPACITY][PLAYER_GOODS_NAME_CAPACITY];
char g_itemNames[PLAYER_GOODS_CAPACITY][PLAYER_GOODS_NAME_CAPACITY];
LOG *g_log;
char ExistingFileName[CORE_EXISTING_FILE_NAME_CAPACITY];
CORE_WORLD_TABLE g_worldTable;
