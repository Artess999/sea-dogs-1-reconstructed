// Module data for CORE (extracted from ref .data layout).
#include <windows.h>
#include "log.h"
#include "CORE.h"

// ref 0x10019178
char g_commandClose[6] = "CLOSE";
// ref 0x10019180
char g_commandAdd[4] = "ADD";
// ref 0x10019184
char g_commandDelete[7] = "DELETE";
// ref 0x1001918c
char g_commandSetFor[8] = "SET_FOR";
// ref 0x10019194
char g_commandComplete[9] = "COMPLETE";
// ref 0x100191a0
char g_commandDestroy[8] = "DESTROY";
// ref 0x100191a8
char g_commandPlay[5] = "PLAY";
// ref 0x100191b0
char g_commandLaunch[7] = "LAUNCH";
// ref 0x100191b8
char g_commandCheck[6] = "CHECK";
// ref 0x100191c0
char g_commandAdvance[8] = "ADVANCE";
// ref 0x100191c8
char g_commandOpen[5] = "OPEN";
// ref 0x100191d0
char g_commandMessageBox[12] = "MESSAGE BOX";
// ref 0x100191dc
char g_commandSet[4] = "SET";
// ref 0x100191e0
char g_argPersonName[7] = "Person";
// ref 0x100191e8
char g_argPersonType[2] = "s";
// ref 0x100191ec
char g_argGameName[5] = "Game";
// ref 0x100191f4
char g_argGameType[2] = "s";
// ref 0x100191f8
char g_argShipName[5] = "Ship";
// ref 0x10019200
char g_argShipType[2] = "s";
// ref 0x10019204
char g_argItemName[5] = "Item";
// ref 0x1001920c
char g_argItemType[3] = "sl";
// ref 0x10019210
char g_argGoodsName[6] = "Goods";
// ref 0x10019218
char g_argGoodsType[3] = "sl";
// ref 0x1001921c
char g_argRecordName[7] = "Record";
// ref 0x10019224
char g_argRecordType[2] = "s";
// ref 0x10019228
char g_argQuestName[6] = "Quest";
// ref 0x10019230
char g_argQuestType[2] = "s";
// ref 0x10019234
char g_argLocationName[9] = "Location";
// ref 0x10019240
char g_argLocationType[2] = "a";
// ref 0x10019244
char g_argExperienceName[11] = "Expirience";
// ref 0x10019250
char g_argExperienceType[2] = "l";
// ref 0x10019254
char g_argModuleName[7] = "Module";
// ref 0x1001925c
char g_argModuleType[2] = "s";
// ref 0x10019260
char g_argCharacteristicsName[16] = "Characteristics";
// ref 0x10019270
char g_argCharacteristicsType[2] = "s";
// ref 0x10019274
char g_argFileName[5] = "File";
// ref 0x1001927c
char g_argFileType[2] = "s";
// ref 0x10019280
char g_argRankName[5] = "Rank";
// ref 0x10019288
char g_argRankType[2] = "l";
// ref 0x1001928c
char g_argDialogName[7] = "Dialog";
// ref 0x10019294
char g_argDialogType[2] = "s";
// ref 0x10019298
char g_argDLinkName[6] = "DLink";
// ref 0x100192a0
char g_argDLinkType[2] = "s";
// ref 0x100192a4
char g_argStoryLineName[11] = "Story_line";
// ref 0x100192b0
char g_argStoryLineType[2] = "s";
// ref 0x100192b4
char g_argStringName[7] = "String";
// ref 0x100192bc
char g_argStringType[2] = "s";
// ref 0x100192c0
char g_argInterfaceName[10] = "Interface";
// ref 0x100192cc
char g_argInterfaceType[2] = "s";
// ref 0x100192d0
char g_argPlaysideName[9] = "Playside";
// ref 0x100192dc
char g_argPlaysideType[2] = "s";
// ref 0x100192e0
char g_argModelName[6] = "Model";
// ref 0x100192e8
char g_argModelType[2] = "s";
// ref 0x100192ec
char g_argReputationName[11] = "Reputation";
// ref 0x100192f8
char g_argReputationType[2] = "l";
// ref 0x100192fc
char g_argDNodeName[6] = "DNode";
// ref 0x10019304
char g_argDNodeType[2] = "s";
// ref 0x10019308
char g_argStateName[6] = "State";
// ref 0x10019310
char g_argStateType[2] = "l";
// ref 0x10019314
char g_argOfficerName[8] = "Officer";
// ref 0x1001931c
char g_argOfficerType[2] = "s";
// ref 0x10019320
char g_argOfficerRankName[13] = "Officer_Rank";
// ref 0x10019330
char g_argOfficerRankType[2] = "l";
// ref 0x10019334
char g_argEngineMovieName[13] = "Engine_movie";
// ref 0x10019344
char g_argEngineMovieType[2] = "s";
// ref 0x10019348
char g_argQuantityName[9] = "Quantity";
// ref 0x10019354
char g_argQuantityType[2] = "l";
// ref 0x10019358
char g_argHullHpName[8] = "hull_hp";
// ref 0x10019360
char g_argHullHpType[2] = "l";
// ref 0x10019364
char g_argTeamHpName[8] = "team_hp";
// ref 0x1001936c
char g_argTeamHpType[2] = "l";
// ref 0x10019370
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
// ref 0x10019960
char g_eventLevelUp[9] = "level_up";
// ref 0x1001996c
char g_eventGameSaved[11] = "game_saved";
// ref 0x10019978
char g_eventGamePaused[12] = "game_paused";
// ref 0x10019984
char g_eventGameUnpaused[14] = "game_unpaused";
// ref 0x10019994
char g_eventExpPoints[11] = "exp_points";
// ref 0x100199a0
char g_eventJournal[8] = "journal";
// ref 0x100199a8
char g_eventGotItem[9] = "got_item";
// ref 0x100199b4
char g_eventLostItem[10] = "lost_item";
// ref 0x100199c0
char g_eventGotGold[9] = "got_gold";
// ref 0x100199cc
char g_eventLostGold[10] = "lost_gold";
// ref 0x100199d8
char g_eventGotGoods[10] = "got_goods";
// ref 0x100199e4
char g_eventLostGoods[11] = "lost_goods";
// ref 0x100199f0
char g_eventIslandOpened[14] = "island_opened";
// ref 0x10019a00
char g_eventOfficerJoined[15] = "officer_joined";
// ref 0x10019a10
char g_eventOfficerLeave[14] = "officer_leave";
// ref 0x10019a20
char g_eventJoined[7] = "joined";
// ref 0x10019a28
char g_eventLeave[6] = "leave";
// ref 0x10019a30
char g_eventReputationsUp[15] = "reputations_up";
// ref 0x10019a40
char g_eventReputationsDown[17] = "reputations_down";
// ref 0x10019a54
char g_eventGotShip[9] = "got_ship";
// ref 0x10019a60
char g_eventOpenSea[9] = "open_sea";
// ref 0x10019a6c
char g_eventStreet[7] = "street";
// ref 0x10019a74
char g_eventTavern[7] = "tavern";
// ref 0x10019a7c
char g_eventStore[6] = "store";
// ref 0x10019a84
char g_eventShipyard[9] = "shipyard";
// ref 0x10019a90
char g_eventTownhall[9] = "townhall";
// ref 0x10019a9c
char g_eventFort[5] = "fort";
// ref 0x10019aa4
// ref 0x10019ab4
char g_menuDefault[5] = "menu";
// ref 0x10019abc
char g_menuCinema[7] = "cinema";
// ref 0x10019ac4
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
// ref 0x10019bac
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
char g_tempSaveFilePathSave[24] = "resource\\saves\\temp.dat";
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
char g_tempSaveFilePathLoad[24] = "resource\\saves\\temp.dat";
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
// ref 0x1001a69c
char g_monthJanuary[8] = "January";
// ref 0x1001a6a4
char g_monthFebruary[9] = "February";
// ref 0x1001a6b0
char g_monthMarch[6] = "March";
// ref 0x1001a6b8
char g_monthApril[6] = "April";
// ref 0x1001a6c0
char g_monthMay[4] = "May";
// ref 0x1001a6c4
char g_monthJune[5] = "June";
// ref 0x1001a6cc
char g_monthJuly[5] = "July";
// ref 0x1001a6d4
char g_monthAugust[7] = "August";
// ref 0x1001a6dc
char g_monthSeptember[10] = "September";
// ref 0x1001a6e8
char g_monthOctober[8] = "October";
// ref 0x1001a6f0
char g_monthNovember[9] = "November";
// ref 0x1001a6fc
char g_monthDecember[9] = "December";
// ref 0x1001a708
// ref 0x1001a71c
// ref 0x1001a724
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
char *g_cmdNames[14] = {g_commandClose,    g_commandAdd,
                        g_commandDelete,   g_commandSetFor,
                        g_commandComplete, g_commandDestroy,
                        g_commandPlay,     g_commandLaunch,
                        g_commandCheck,    g_commandAdvance,
                        g_commandOpen,     g_commandMessageBox,
                        g_commandSet,      0};
// ref 0x10019088
CORE_ARG_DESC g_argDesc[29] = {
    {g_argPersonName, g_argPersonType},
    {g_argGameName, g_argGameType},
    {g_argShipName, g_argShipType},
    {g_argItemName, g_argItemType},
    {g_argGoodsName, g_argGoodsType},
    {g_argRecordName, g_argRecordType},
    {g_argQuestName, g_argQuestType},
    {g_argLocationName, g_argLocationType},
    {g_argExperienceName, g_argExperienceType},
    {g_argModuleName, g_argModuleType},
    {g_argCharacteristicsName, g_argCharacteristicsType},
    {g_argFileName, g_argFileType},
    {g_argRankName, g_argRankType},
    {g_argDialogName, g_argDialogType},
    {g_argDLinkName, g_argDLinkType},
    {g_argStoryLineName, g_argStoryLineType},
    {g_argStringName, g_argStringType},
    {g_argInterfaceName, g_argInterfaceType},
    {g_argPlaysideName, g_argPlaysideType},
    {g_argModelName, g_argModelType},
    {g_argReputationName, g_argReputationType},
    {g_argDNodeName, g_argDNodeType},
    {g_argStateName, g_argStateType},
    {g_argOfficerName, g_argOfficerType},
    {g_argOfficerRankName, g_argOfficerRankType},
    {g_argEngineMovieName, g_argEngineMovieType},
    {g_argQuantityName, g_argQuantityType},
    {g_argHullHpName, g_argHullHpType},
    {g_argTeamHpName, g_argTeamHpType},
};
// ref 0x10019170
char g_tokenDelimiters[5] = " \t\n\r";
// ref 0x100198f4
char *g_eventNames[27] = {
    g_eventLevelUp,  g_eventGameSaved, g_eventGamePaused,    g_eventGameUnpaused,    g_eventExpPoints,
    g_eventJournal,  g_eventGotItem,   g_eventLostItem,      g_eventGotGold,         g_eventLostGold,
    g_eventGotGoods, g_eventLostGoods, g_eventIslandOpened,  g_eventOfficerJoined,   g_eventOfficerLeave,
    g_eventJoined,   g_eventLeave,     g_eventReputationsUp, g_eventReputationsDown, g_eventGotShip,
    g_eventOpenSea,  g_eventStreet,    g_eventTavern,        g_eventStore,           g_eventShipyard,
    g_eventTownhall, g_eventFort};
// ref 0x1001a66c
char *g_monthNames[12] = {g_monthJanuary,   g_monthFebruary, g_monthMarch,    g_monthApril,
                          g_monthMay,       g_monthJune,     g_monthJuly,     g_monthAugust,
                          g_monthSeptember, g_monthOctober,  g_monthNovember, g_monthDecember};

// Function-name strings logged by the LCORE exception handlers.
// ref 0x1001710c
// ref 0x10017124
// ref 0x10017144
// ref 0x10017180
// ref 0x100171a8
// ref 0x100171e0
// ref 0x100171e8
// ref 0x1001721c
// ref 0x10017254
// ref 0x1001726c
// ref 0x10017294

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
