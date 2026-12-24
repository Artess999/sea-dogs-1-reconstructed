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
char g_actionLogTerminalLookup[17] = "message_terminal";
// ref 0x10019384
char g_actionLogTerminalCreate[17] = "message_terminal";
// ref 0x10019398
char g_actionLogArgType[2] = "s";
// ref 0x1001939c
char g_defaultQuestFileUpperPathAlt[28] = "RESOURCE\\QUESTS\\english.qst";
// ref 0x100193b8
char g_logTerminalLookup[17] = "message_terminal";
// ref 0x100193cc
char g_logTerminalCreate[17] = "message_terminal";
// ref 0x100193e0
char g_logArgType[2] = "s";
// ref 0x100193e8
char g_actionWindowName[8] = "wspopup";
// ref 0x100193f0
char g_actionWindowClassName[9] = "wspopup2";
// ref 0x100193fc
char g_actionLayoutValue[11] = "gorod_cff1";
// ref 0x10019408
char g_actionLayoutName[11] = "gorod_cff1";
// ref 0x10019414
char g_actionRectArgType[3] = "ss";
// ref 0x1001941c
char g_actionLogTitleFormat[13] = "Action: %s.a";
// ref 0x1001942c
char g_actionFilePathFormat[22] = "RESOURCE\\ACTIONS\\%s.a";
// ref 0x10019444
char g_missingActionFileFormat[24] = "Missing action file: %s";
// ref 0x1001945c
char g_invalidActionFileFormat[24] = "Invalid action file: %s";
// ref 0x10019474
char g_addCharacterArgType[2] = "s";
// ref 0x1001947c
char g_removeOfficerArgType[2] = "s";
// ref 0x10019480
char g_goodsMoney[6] = "money";
// ref 0x10019488
char g_goodsItems[6] = "items";
// ref 0x10019494
char g_goodsGoods[6] = "goods";
// ref 0x100194a0
char g_recordFilePathFormat[30] = "RESOURCE\\TEXTS\\RECORDS\\%s.rcd";
// ref 0x100194c0
char g_missingRecordFileFormat[24] = "Missing record file: %s";
// ref 0x100194d8
char g_invalidRecordFileFormat[24] = "Invalid record file: %s";
// ref 0x100194f0
char g_apErrorOnFileFormat[21] = "AP Error on file: %s";
// ref 0x10019508
char g_defaultQuestFilePath[28] = "RESOURCE\\QUESTS\\english.qst";
// ref 0x10019524
char g_missingPlayerMessage[38] = "Missing player pointer in module CORE";
// ref 0x1001954c
char g_hullRepairedFormat[24] = "%d hull points repaired";
// ref 0x10019564
char g_teamMembersAddedFormat[18] = "+ %d team members";
// ref 0x10019578
char g_squadControlWindowName[14] = "squad_control";
// ref 0x10019588
char g_goodsMoneyRemove[6] = "money";
// ref 0x10019590
char g_goodsItemsRemove[6] = "items";
// ref 0x1001959c
char g_goodsGoodsRemove[6] = "goods";
// ref 0x100195a8
char g_expPointsRemovedFormat[22] = "%d exp points removed";
// ref 0x100195c0
char g_nationsIdfPath[28] = "resource\\worlds\\nations.idf";
// ref 0x100195dc
char g_idfNameField[5] = "name";
// ref 0x100195e4
char g_teleportTargetArgType[3] = "sl";
// ref 0x100195e8
char g_storyQuestArgTypes[3] = "ss";
// ref 0x100195ec
char g_questAssignedFormat[30] = "Quest %s assigned for line %s";
// ref 0x1001960c
char g_itemTransferredFormat[30] = "Item %s (%d) transfered to %s";
// ref 0x10019634
char g_dialogAssignedFormat[26] = "Dialog %s assigned for %s";
// ref 0x10019650
char g_teleportArgTypes[3] = "ls";
// ref 0x10019654
char g_teleportingToFormat[28] = "%s teleporting to A%d on %s";
// ref 0x10019670
char g_characterModelPathFormat[18] = "characters\\%s.cff";
// ref 0x10019684
char g_modelAssignedFormat[25] = "Model %s assigned for %s";
// ref 0x100196a0
char g_nationsIdfPathAction[28] = "resource\\worlds\\nations.idf";
// ref 0x100196bc
char g_idfNameFieldNation[5] = "name";
// ref 0x100196c4
char g_nationAssignedFormat[26] = "Nation %s assigned for %s";
// ref 0x100196e0
char g_nationChangeArgTypes[3] = "ll";
// ref 0x100196e4
char g_shipFilePathFormat[22] = "RESOURCE\\SHIPS\\%s.shp";
// ref 0x100196fc
char g_cinemaKeyData[7] = "cinema";
// ref 0x10019704
char g_cinemaKey[7] = "cinema";
// ref 0x1001970c
char g_cinemaArgTypes[3] = "ss";
// ref 0x10019710
char g_storyLineArgTypes[3] = "ss";
// ref 0x10019714
char g_storyLineOpenArgType[2] = "s";
// ref 0x10019718
char g_storyLineOpenedFormat[23] = "Story line '%s' opened";
// ref 0x10019730
char g_storyLineAdvanceArgType[2] = "s";
// ref 0x10019734
char g_storyLineAdvancedFormat[25] = "Story line '%s' advanced";
// ref 0x10019750
char g_mapName[4] = "map";
// ref 0x10019754
char g_mapNameData[4] = "map";
// ref 0x10019758
char g_mapArgTypes[3] = "ss";
// ref 0x1001975c
char g_goodsIslands[8] = "islands";
// ref 0x10019764
char g_locationFormat[20] = "Location: A%d on %s";
// ref 0x10019778
char g_dialogFilePathFormat[22] = "resource\\dialogs\\%s.d";
// ref 0x10019790
char g_setDialogStateLogFormat[19] = "Set DL State: %s.d";
// ref 0x100197a4
char g_nodeLinkStateLogFormat[29] = "Node:link(state) - %s:%s(%d)";
// ref 0x100197c4
char g_dialogTerminalWindowName[16] = "dialog_terminal";
// ref 0x100197d4
char g_locationVoid[5] = "void";
// ref 0x100197dc
char g_locationShip[5] = "ship";
// ref 0x100197e4
char g_locationStreet[7] = "street";
// ref 0x100197ec
char g_locationTavern[7] = "tavern";
// ref 0x100197f4
char g_locationStore[6] = "store";
// ref 0x100197fc
char g_locationShipyard[9] = "shipyard";
// ref 0x10019808
char g_locationTownhall[9] = "townhall";
// ref 0x10019814
char g_locationReflection[11] = "reflection";
// ref 0x10019820
char g_locationFort[5] = "fort";
// ref 0x10019828
char g_goodsItemsLegacy[6] = "items";
// ref 0x10019830
char g_worldIdfPathFormat[23] = "resource\\worlds\\%s.idf";
// ref 0x10019848
char g_idfDescriptionField[12] = "Description";
// ref 0x10019854
char g_goodsTextFormat[34] = "resource\\texts\\%s\\goods\\%s\\%s.nme";
// ref 0x10019878
char g_goodsTextFormatAlt[34] = "resource\\texts\\%s\\goods\\%s\\%s.nme";
// ref 0x1001989c
char g_controlsIniPath[26] = "RESOURCE\\INI\\controls.ini";
// ref 0x100198b8
char g_controlEntryFormat[10] = "control%d";
// ref 0x100198c4
char g_controlsSection[9] = "Controls";
// ref 0x100198d0
char g_controlEntryScanFormat[15] = "%d,%d,%d,%d,%d";
// ref 0x100198e0
char g_programsDirectory[19] = "resource\\programs\\";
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
char g_loadingFramePathFormat[14] = "loading%d.tga";
// ref 0x10019ab4
char g_menuDefault[5] = "menu";
// ref 0x10019abc
char g_menuCinema[7] = "cinema";
// ref 0x10019ac4
char g_dialogTerminalCheckName[16] = "dialog_terminal";
// ref 0x10019ad4
char g_menuEsc[5] = "menu";
// ref 0x10019adc
char g_menuStatus[7] = "status";
// ref 0x10019ae4
char g_dialogTerminalQuickSaveCheckName[16] = "dialog_terminal";
// ref 0x10019af4
char g_emptySlotName[6] = "empty";
// ref 0x10019afc
char g_quickSaveImagePath[15] = "quick_save.tga";
// ref 0x10019b0c
char g_quickSavePath[29] = "resource\\saves\\quicksave.sav";
// ref 0x10019b2c
char g_quickSaveThumbnailPath[29] = "resource\\saves\\quicksave.tga";
// ref 0x10019b4c
char g_loadSlotName[6] = "empty";
// ref 0x10019b54
char g_quickSaveLoadPath[29] = "resource\\saves\\quicksave.sav";
// ref 0x10019b74
char g_menuCinemaPlay[7] = "cinema";
// ref 0x10019b7c
char g_saveLoadPathFormat[18] = "resource\\saves\\%s";
// ref 0x10019b90
char g_saveSavePathFormat[18] = "resource\\saves\\%s";
// ref 0x10019ba4
char g_menuQuit[5] = "menu";
// ref 0x10019bac
char g_menuCinemaCurrent[7] = "cinema";
// ref 0x10019bb8
char g_menuReturn[5] = "menu";
// ref 0x10019bc4
char g_subMenuIntro[6] = "intro";
// ref 0x10019bcc
char g_menuCinemaIntro[7] = "cinema";
// ref 0x10019bd8
char g_noCdMessageImagePath[17] = "message_nocd.tga";
// ref 0x10019bec
char g_characterFilePattern[26] = "RESOURCE\\CHARACTERS\\*.mtx";
// ref 0x10019c08
char g_characterFilePathFormat[23] = "RESOURCE\\CHARACTERS\\%s";
// ref 0x10019c20
char g_characterFilePatternAlt[26] = "RESOURCE\\CHARACTERS\\*.mtx";
// ref 0x10019c3c
char g_characterFilePathFormatAlt[23] = "RESOURCE\\CHARACTERS\\%s";
// ref 0x10019c54
char g_shipModelPathFormat[18] = "RESOURCE\\SHIPS\\%s";
// ref 0x10019c68
char g_goodsIdfPath[26] = "resource\\worlds\\goods.idf";
// ref 0x10019c84
char g_idfNameFieldGoods[5] = "name";
// ref 0x10019c8c
char g_itemsIdfPath[26] = "resource\\worlds\\items.idf";
// ref 0x10019ca8
char g_idfNameFieldItems[5] = "name";
// ref 0x10019cb0
char g_islandsIdfPath[30] = "resource\\worlds\\islands_x.idf";
// ref 0x10019cd0
char g_idfNationField[7] = "nation";
// ref 0x10019cd8
char g_idfNameFieldIslands[5] = "name";
// ref 0x10019ce0
char g_unknownIslandName[8] = "unknown";
// ref 0x10019cec
char g_logicCinema[7] = "cinema";
// ref 0x10019cfc
char g_interfaceSubArgTypeReuse[2] = "s";
// ref 0x10019d04
char g_loadingScreenPath[13] = "loading0.tga";
// ref 0x10019d1c
char g_interfaceSubArgType[2] = "s";
// ref 0x10019d2c
char g_loadingScreenPathMain[13] = "loading0.tga";
// ref 0x10019d3c
char g_shaderWidgetType[7] = "shader";
// ref 0x10019d44
char g_shaderEventArgTypes[4] = "lll";
// ref 0x10019d48
char g_prevLocationArgType[2] = "s";
// ref 0x10019d4c
char g_locationArgType[2] = "s";
// ref 0x10019d50
char g_interfaceDataArgType[2] = "s";
// ref 0x10019d58
char g_locationTextFormat[3] = "%s";
// ref 0x10019d64
char g_loadingScreenPathSublevel[13] = "loading0.tga";
// ref 0x10019d74
char g_sublevelShaderWidgetType[7] = "shader";
// ref 0x10019d7c
char g_sublevelShaderEventArgTypes[4] = "lll";
// ref 0x10019d8c
char g_characterDataArgTypes[4] = "lss";
// ref 0x10019d90
char g_seaWorldDataArgType[2] = "s";
// ref 0x10019d94
char g_navigatorWindowName[10] = "navigator";
// ref 0x10019da4
char g_coreCharacterDataArgTypes[4] = "lss";
// ref 0x10019dac
char g_seaWorldFinalizeArgType[2] = "s";
// ref 0x10019db0
char g_coordinatorWindowName[12] = "coordinator";
// ref 0x10019dbc
char g_planeWindowName[6] = "plane";
// ref 0x10019dc8
char g_townDataArgTypes[4] = "lss";
// ref 0x10019dd0
char g_landWorldFinalizeArgType[2] = "s";
// ref 0x10019dd4
char g_dialogTerminalOpenCheckName[16] = "dialog_terminal";
// ref 0x10019de4
char g_dialogTerminalWindowTitle[16] = "dialog_terminal";
// ref 0x10019df4
char g_dialogCharacterPathFormat[23] = "resource\\dialogs\\%s_%s";
// ref 0x10019e0c
char g_dialogDataArgType[2] = "s";
// ref 0x10019e14
char g_questDirectory[16] = "resource\\quests";
// ref 0x10019e24
char g_checkOkTrace[9] = "Check Ok";
// ref 0x10019e30
char g_storyAdvancedFormat[37] = "Story %s advanced, current quest %s ";
// ref 0x10019e58
char g_questScriptExtensionFormat[6] = "%s.ql";
// ref 0x10019e60
char g_storyFileNameFormat[6] = "%s.ql";
// ref 0x10019e68
char g_storyClosedFormat[16] = "Story %s closed";
// ref 0x10019e78
char g_setStoryQuestFormat[24] = "Set quest %s for sl %s ";
// ref 0x10019e90
char g_questsCheckingTrace[44] = "-------------Quests Checking---------------";
// ref 0x10019ebc
char g_storyLineQuestTrace[25] = "Story line: %s Quest: %s";
// ref 0x10019ed8
char g_traceObtainRank[13] = "OBTAIN Rank:";
// ref 0x10019ee8
char g_traceObtainPerson[15] = "OBTAIN Person:";
// ref 0x10019ef8
char g_traceObtainOfficer[16] = "OBTAIN Officer:";
// ref 0x10019f08
char g_traceObtainReputation[19] = "OBTAIN Reputation:";
// ref 0x10019f1c
char g_traceObtainItem[13] = "OBTAIN Item:";
// ref 0x10019f2c
char g_traceObtainGoods[14] = "OBTAIN Goods:";
// ref 0x10019f3c
char g_traceKillPerson[13] = "KILL Person:";
// ref 0x10019f4c
char g_traceEscortPerson[15] = "ESCORT Person:";
// ref 0x10019f5c
char g_traceMatch[7] = "MATCH:";
// ref 0x10019f64
char g_nationsIdfPathQuest[28] = "resource\\worlds\\nations.idf";
// ref 0x10019f80
char g_idfNameFieldQuest[5] = "name";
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
char g_cameraFollowWindowName[14] = "camera_follow";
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
char g_cameraFollowWindowNameAlt[14] = "camera_follow";
// ref 0x1001a018
char g_menuSeaSector[11] = "sea_sector";
// ref 0x1001a024
char g_menuLandSector[12] = "land_sector";
// ref 0x1001a030
char g_menuBoarding[9] = "boarding";
// ref 0x1001a03c
char g_defaultQuestFilePathDelete[28] = "resource\\quests\\english.qst";
// ref 0x1001a058
char g_storyLinesIdfPath[32] = "resource\\worlds\\story_lines.idf";
// ref 0x1001a078
char g_idfNameFieldStoryLines[5] = "name";
// ref 0x1001a084
char g_tempSaveFilePathSave[24] = "resource\\saves\\temp.dat";
// ref 0x1001a09c
char g_questFilePatternSaveList[22] = "RESOURCE\\QUESTS\\*.qst";
// ref 0x1001a0b4
char g_questFilePatternSave[22] = "RESOURCE\\QUESTS\\*.qst";
// ref 0x1001a0cc
char g_questFileSavePathFormat[19] = "RESOURCE\\QUESTS\\%s";
// ref 0x1001a0e0
char g_shipWindowCheckName[5] = "ship";
// ref 0x1001a0e8
char g_shipWindowDataName[5] = "ship";
// ref 0x1001a0f0
char g_coordinatorWindowNameSave[12] = "coordinator";
// ref 0x1001a0fc
char g_manWindowName[4] = "man";
// ref 0x1001a100
char g_zombieWindowName[6] = "zombi";
// ref 0x1001a108
char g_drunkardWindowName[9] = "drunkard";
// ref 0x1001a114
char g_manWindowDataName[4] = "man";
// ref 0x1001a118
char g_zombieWindowDataName[6] = "zombi";
// ref 0x1001a120
char g_drunkardWindowDataName[9] = "drunkard";
// ref 0x1001a12c
char g_mapParamIniPath[26] = "resource\\ini\\mapparam.ini";
// ref 0x1001a148
char g_mapImageDataPath[28] = "resource\\images\\map\\map.dat";
// ref 0x1001a164
char g_saveGameMessageArgType[2] = "s";
// ref 0x1001a168
char g_saveGameMessageTerminal[17] = "message_terminal";
// ref 0x1001a17c
char g_tempSaveFilePathLoad[24] = "resource\\saves\\temp.dat";
// ref 0x1001a194
char g_questFileLoadPathFormat[19] = "RESOURCE\\QUESTS\\%s";
// ref 0x1001a1a8
char g_characterFilePatternLegacy1[26] = "RESOURCE\\CHARACTERS\\*.mtx";
// ref 0x1001a1c4
char g_dialogFileUpperPathFormat[20] = "RESOURCE\\DIALOGS\\%s";
// ref 0x1001a1d8
char g_dialogFilePatternFormat[9] = "%s\\*.dlg";
// ref 0x1001a1e4
char g_pathJoinFormatAlt3[6] = "%s\\%s";
// ref 0x1001a1ec
char g_dialogTempFilePath[16] = "dialog_temp.tmp";
// ref 0x1001a1fc
char g_dialogIniPattern[25] = "RESOURCE\\INI\\DIALOGS\\*.d";
// ref 0x1001a218
char g_dialogIniPathFormat[24] = "RESOURCE\\INI\\DIALOGS\\%s";
// ref 0x1001a230
char g_dialogCopyPathFormat[20] = "RESOURCE\\DIALOGS\\%s";
// ref 0x1001a244
char g_dialogIniPathFormatAlt[24] = "RESOURCE\\INI\\DIALOGS\\%s";
// ref 0x1001a25c
char g_dialogCopyPathFormatAlt[20] = "RESOURCE\\DIALOGS\\%s";
// ref 0x1001a270
char g_dialogFilePatternUpperAlt1[21] = "RESOURCE\\DIALOGS\\*.d";
// ref 0x1001a288
char g_dialogFilePatternUpperAlt2[21] = "RESOURCE\\DIALOGS\\*.d";
// ref 0x1001a2a0
char g_dialogFileUpperPathFormatAlt1[20] = "RESOURCE\\DIALOGS\\%s";
// ref 0x1001a2b4
char g_dialogFileUpperPathFormatAlt2[20] = "RESOURCE\\DIALOGS\\%s";
// ref 0x1001a2c8
char g_characterFilePatternLegacy2[26] = "RESOURCE\\CHARACTERS\\*.mtx";
// ref 0x1001a2e4
char g_characterFilePathFormatLegacy1[23] = "RESOURCE\\CHARACTERS\\%s";
// ref 0x1001a2fc
char g_characterFilePatternLegacy3[26] = "RESOURCE\\CHARACTERS\\*.mtx";
// ref 0x1001a318
char g_characterFilePathFormatLegacy2[23] = "RESOURCE\\CHARACTERS\\%s";
// ref 0x1001a330
char g_vacuumLocationName[7] = "Vacuum";
// ref 0x1001a338
char g_locationNameFormat[3] = "%s";
// ref 0x1001a33c
char g_islandLocationTextFormat[39] = "resource\\texts\\%s\\goods\\islands\\%s.nme";
// ref 0x1001a364
char g_seaLocationTextFormat[3] = "%s";
// ref 0x1001a368
char g_unknownLocationText[17] = "Unknown location";
// ref 0x1001a37c
char g_locationSuffixFormat[7] = "%s, %s";
// ref 0x1001a384
char g_pauseArgType[2] = "s";
// ref 0x1001a388
char g_pauseTerminal[17] = "message_terminal";
// ref 0x1001a39c
char g_unpauseArgType[2] = "s";
// ref 0x1001a3a0
char g_unpauseTerminal[17] = "message_terminal";
// ref 0x1001a3c0
char g_dialogTerminalAutoSaveCheckName[16] = "dialog_terminal";
// ref 0x1001a3d0
char g_autoSaveSlotName[6] = "empty";
// ref 0x1001a3d8
char g_autoSavePath[28] = "resource\\saves\\autosave.sav";
// ref 0x1001a3f4
char g_autoSaveThumbnailPath[28] = "resource\\saves\\autosave.tga";
// ref 0x1001a410
char g_englishLetterOfMarque[25] = "English Letter of Marque";
// ref 0x1001a42c
char g_englishLetterOfMarqueTake[25] = "English Letter of Marque";
// ref 0x1001a448
char g_spanishLetterOfMarque[25] = "Spanish Letter of Marque";
// ref 0x1001a464
char g_spanishLetterOfMarqueTake[25] = "Spanish Letter of Marque";
// ref 0x1001a480
char g_frenchLetterOfMarque[24] = "French Letter of Marque";
// ref 0x1001a498
char g_frenchLetterOfMarqueTake[24] = "French Letter of Marque";
// ref 0x1001a4dc
char g_interfaceIniPathFormat[36] = "RESOURCE\\TEXTS\\%s\\INI\\interface.ini";
// ref 0x1001a508
char g_interfaceIniSection[5] = "main";
// ref 0x1001a514
char g_localizedKeyFormatAlt[5] = "#%s#";
// ref 0x1001a51c
char g_localizedKeyFormat[5] = "#%s#";
// ref 0x1001a530
char g_rectFormat[12] = "%d,%d,%d,%d";
// ref 0x1001a53c
char g_rectNameFormat[15] = "%d,%d,%d,%d,%s";
// ref 0x1001a54c
char g_rectFormatAlt[12] = "%d,%d,%d,%d";
// ref 0x1001a558
char g_rectNameFormatAlt[15] = "%d,%d,%d,%d,%s";
// ref 0x1001a568
char g_pointFormat[6] = "%d,%d";
// ref 0x1001a570
char g_islandsIdfPathAlt1[30] = "resource\\worlds\\islands_x.idf";
// ref 0x1001a590
char g_idfNameFieldAlt1[5] = "name";
// ref 0x1001a598
char g_islandsIdfPathAlt2[30] = "resource\\worlds\\islands_x.idf";
// ref 0x1001a5b8
char g_idfNameFieldAlt2[5] = "name";
// ref 0x1001a5c0
char g_islandsIdfPathAlt3[30] = "resource\\worlds\\islands_x.idf";
// ref 0x1001a5e0
char g_idfTownName[5] = "town";
// ref 0x1001a5e8
char g_townsIdfPath[26] = "resource\\worlds\\towns.idf";
// ref 0x1001a604
char g_idfNameFieldTowns[5] = "name";
// ref 0x1001a60c
char g_islandsIdfPathAlt4[30] = "resource\\worlds\\islands_x.idf";
// ref 0x1001a62c
char g_idfTownNameAlt[5] = "town";
// ref 0x1001a634
char g_townsIdfPathAlt1[26] = "resource\\worlds\\towns.idf";
// ref 0x1001a650
char g_townsIdfPathAlt2[26] = "resource\\worlds\\towns.idf";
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
char g_dateFormat[17] = "%s %d, %d, %d.%d";
// ref 0x1001a71c
char g_pathJoinFormatAlt4[6] = "%s\\%s";
// ref 0x1001a724
char g_scriptOpenPathFormat[6] = "%s\\%s";
// ref 0x1001a72c
char g_scriptRecordPathFormat[6] = "%s\\%s";
// ref 0x1001a734
char g_pathJoinFormatAlt5[6] = "%s\\%s";
// ref 0x1001a73c
char g_pathJoinFormatAlt6[6] = "%s\\%s";
// ref 0x1001a744
char g_pathJoinFormatAlt7[6] = "%s\\%s";
// ref 0x1001a74c
char g_pathJoinFormatAlt8[6] = "%s\\%s";
// ref 0x1001a754
char g_pathJoinFormatAlt2[6] = "%s\\%s";
// ref 0x1001a4cc
char g_idfDelims[4] = {10, 13, 32, 9};
// ref 0x1001a4d0
char g_exitMenuName[5] = "exit";
// ref 0x1001a4d8 is the string literal "\\" used by CORE_PATH::CORE_PATH.
// ref 0x1001a500
char g_iniHashDelimiter1[4] = "#";
// ref 0x1001a504
char g_iniHashDelimiter2[4] = "#";
// ref 0x1001a510
char g_iniHashDelimiter3[4] = "#";

// ref 0x100193e4
char g_argTypeSetInterface[2] = "l";
// ref 0x10019418
char g_argTypeActionWindow[2] = "l";
// ref 0x10019478
char g_argTypeAddChild[2] = "l";
// ref 0x10019490
char g_argTypeAddItem[2] = "l";
// ref 0x1001949c
char g_argTypeAddGoods[2] = "l";
// ref 0x10019598
char g_argTypeRemoveItem[2] = "l";
// ref 0x100195a4
char g_argTypeRemoveGoods[2] = "l";
// ref 0x10019bb4
char g_argTypeRefreshMainInterface[2] = "l";
// ref 0x10019bd4
char g_argTypeRefreshSubInterface[2] = "l";
// ref 0x10019ce8
char g_argTypeLoadInterfaceStart[2] = "l";
// ref 0x10019cf4
char g_argTypeReuseInterface[2] = "l";
// ref 0x10019cf8
char g_argTypeReuseInterfaceReady[2] = "l";
// ref 0x10019d00
char g_argTypeLoadInterfaceEnd[2] = "l";
// ref 0x10019d14
char g_argTypeCreateInterfaceLayout[2] = "l";
// ref 0x10019d18
char g_argTypeInterfaceData[2] = "l";
// ref 0x10019d20
char g_argTypeNewInterfaceReady[2] = "l";
// ref 0x10019d24
char g_argTypeLoadInterfaceDone[2] = "l";
// ref 0x10019d28
char g_argTypeLoadMainStart[2] = "l";
// ref 0x10019d54
char g_argTypeMainReady[2] = "l";
// ref 0x10019d5c
char g_argTypeLoadMainEnd[2] = "l";
// ref 0x10019d60
char g_argTypeLoadSublevelStart[2] = "l";
// ref 0x10019d80
char g_argTypeSublevelNode[2] = "l";
// ref 0x10019d84
char g_argTypeLoadSublevelEnd[2] = "l";
// ref 0x10019d88
char g_argTypeAddCharacter[2] = "l";
// ref 0x10019da0
char g_argTypeAddCoreCharacter[2] = "l";
// ref 0x10019da8
char g_argTypeCoreCharacterData[2] = "f";
// ref 0x10019dc4
char g_argTypeAddTown[2] = "l";
// ref 0x10019dcc
char g_argTypeTownData[2] = "f";
// ref 0x10019e10
char g_argTypeDialogTerminal[2] = "l";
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

// ref 0x1001962c
char g_dialogExtension[5] = ".dlg";

// ref 0x10019bc0
char g_questListExtension[4] = ".ql";
// ref 0x1001a3b4
char g_cdCheckFileName[12] = "seadogs.dat";

// Function-name strings logged by the LCORE exception handlers.
// ref 0x1001710c
char g_lcoreInitName[24] = "LCORE::Init(void* _API)";
// ref 0x10017124
char g_lcoreExecuteName[32] = "LCORE::Execute(DWORD DeltaTime)";
// ref 0x10017144
char g_lcoreProcessMessageArgsName[60] = "LCORE::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)";
// ref 0x10017180
char g_lcoreProcessMessageName[37] = "LCORE::ProcessMessage(LPBYTE pMData)";
// ref 0x100171a8
char g_lcoreLoadInterfaceName[56] = "LCORE::LoadInterface(char * logic_name,char * sub_name)";
// ref 0x100171e0
char g_soundName[6] = "sound";
// ref 0x100171e8
char g_lcoreLoadMainName[51] = "LCORE::LoadMain(char * logic_name,char * sub_name)";
// ref 0x1001721c
char g_lcoreLoadSublevelName[56] = "LCORE::LoadSublevel(char * logic_name,PLAYER * sub_PTR)";
// ref 0x10017254
char g_lcoreLoadCharactersName[24] = "LCORE::LoadCharacters()";
// ref 0x1001726c
char g_lcoreAdvanceStoryLineName[39] = "LCORE::AdvanceStoryLine(long sl_index)";
// ref 0x10017294
char g_lcoreSetStoryLineQuestName[63] = "LCORE::SetStoryLineQuest(char * story_name, char * quest_name)";

// Module BSS state.
CORE_CORE_TABLE g_coreTable;
int g_loadingFrame;
int g_lastLoadingTick;
char g_pathLogic[4];
char g_pathSub[4];
char g_defaultSubName[64];
int g_townRecordCount;
CORE_TOWN_RECORD g_townRecords[32];
CORE_WORLD_BLOCK g_townWorldBlock;
int g_loadingTextures[3];
SCRIPT_ARG_SLOT g_scriptArgs[16];
char g_eventText[27][128];
dword g_marqueStates[5];
char g_goodsNames[128][32];
char g_itemNames[128][32];
LOG *g_log;
char ExistingFileName[256];
CORE_WORLD_TABLE g_worldTable;
