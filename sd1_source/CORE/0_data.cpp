// Module data for CORE (extracted from ref .data layout).
#include <windows.h>
#include "log.h"
#include "CORE.h"

// ref 0x10019178
char aClose[6] = "CLOSE";
// ref 0x10019180
char aAdd[4] = "ADD";
// ref 0x10019184
char aDelete[7] = "DELETE";
// ref 0x1001918c
char aSetFor[8] = "SET_FOR";
// ref 0x10019194
char aComplete[9] = "COMPLETE";
// ref 0x100191a0
char aDestroy[8] = "DESTROY";
// ref 0x100191a8
char aPlay[5] = "PLAY";
// ref 0x100191b0
char aLaunch[7] = "LAUNCH";
// ref 0x100191b8
char aCheck[6] = "CHECK";
// ref 0x100191c0
char aAdvance[8] = "ADVANCE";
// ref 0x100191c8
char aOpen[5] = "OPEN";
// ref 0x100191d0
char aMessageBox[12] = "MESSAGE BOX";
// ref 0x100191dc
char aSet[4] = "SET";
// ref 0x100191e0
char aPerson[7] = "Person";
// ref 0x100191e8
char aS_21[2] = "s";
// ref 0x100191ec
char aGame[5] = "Game";
// ref 0x100191f4
char aS_22[2] = "s";
// ref 0x100191f8
char aShip_2[5] = "Ship";
// ref 0x10019200
char aS_23[2] = "s";
// ref 0x10019204
char aItem[5] = "Item";
// ref 0x1001920c
char aSl_0[3] = "sl";
// ref 0x10019210
char aGoods_1[6] = "Goods";
// ref 0x10019218
char aSl_1[3] = "sl";
// ref 0x1001921c
char aRecord[7] = "Record";
// ref 0x10019224
char aS_24[2] = "s";
// ref 0x10019228
char aQuest[6] = "Quest";
// ref 0x10019230
char aS_25[2] = "s";
// ref 0x10019234
char aLocation[9] = "Location";
// ref 0x10019240
char aA[2] = "a";
// ref 0x10019244
char aExpirience[11] = "Expirience";
// ref 0x10019250
char aArgTypeL_0[2] = "l";
// ref 0x10019254
char aModule[7] = "Module";
// ref 0x1001925c
char aS_26[2] = "s";
// ref 0x10019260
char aCharacteristic[16] = "Characteristics";
// ref 0x10019270
char aS_27[2] = "s";
// ref 0x10019274
char aFile[5] = "File";
// ref 0x1001927c
char aS_28[2] = "s";
// ref 0x10019280
char aRank[5] = "Rank";
// ref 0x10019288
char aArgTypeL_1[2] = "l";
// ref 0x1001928c
char aDialog[7] = "Dialog";
// ref 0x10019294
char aS_29[2] = "s";
// ref 0x10019298
char aDlink[6] = "DLink";
// ref 0x100192a0
char aS_30[2] = "s";
// ref 0x100192a4
char aStoryLine[11] = "Story_line";
// ref 0x100192b0
char aS_31[2] = "s";
// ref 0x100192b4
char aString[7] = "String";
// ref 0x100192bc
char aS_32[2] = "s";
// ref 0x100192c0
char aInterface[10] = "Interface";
// ref 0x100192cc
char aS_33[2] = "s";
// ref 0x100192d0
char aPlayside[9] = "Playside";
// ref 0x100192dc
char aS_34[2] = "s";
// ref 0x100192e0
char aModel[6] = "Model";
// ref 0x100192e8
char aS_35[2] = "s";
// ref 0x100192ec
char aReputation[11] = "Reputation";
// ref 0x100192f8
char aArgTypeL_2[2] = "l";
// ref 0x100192fc
char aDnode[6] = "DNode";
// ref 0x10019304
char aS_36[2] = "s";
// ref 0x10019308
char aState[6] = "State";
// ref 0x10019310
char aArgTypeL_3[2] = "l";
// ref 0x10019314
char aOfficer[8] = "Officer";
// ref 0x1001931c
char aS_37[2] = "s";
// ref 0x10019320
char aOfficerRank[13] = "Officer_Rank";
// ref 0x10019330
char aArgTypeL_4[2] = "l";
// ref 0x10019334
char aEngineMovie[13] = "Engine_movie";
// ref 0x10019344
char aS_38[2] = "s";
// ref 0x10019348
char aQuantity[9] = "Quantity";
// ref 0x10019354
char aArgTypeL_5[2] = "l";
// ref 0x10019358
char aHullHp[8] = "hull_hp";
// ref 0x10019360
char aArgTypeL_6[2] = "l";
// ref 0x10019364
char aTeamHp[8] = "team_hp";
// ref 0x1001936c
char aArgTypeL_7[2] = "l";
// ref 0x10019370
char aMessageTermina[17] = "message_terminal";
// ref 0x10019384
char aMessageTermina_0[17] = "message_terminal";
// ref 0x10019398
char aS[2] = "s";
// ref 0x1001939c
char aResourceQuests_1[28] = "RESOURCE\\QUESTS\\english.qst";
// ref 0x100193b8
char aMessageTermina_1[17] = "message_terminal";
// ref 0x100193cc
char aMessageTermina_2[17] = "message_terminal";
// ref 0x100193e0
char aS_4[2] = "s";
// ref 0x100193e8
char aWspopup[8] = "wspopup";
// ref 0x100193f0
char aWspopup2[9] = "wspopup2";
// ref 0x100193fc
char aGorodCff1_0[11] = "gorod_cff1";
// ref 0x10019408
char aGorodCff1[11] = "gorod_cff1";
// ref 0x10019414
char aSs[3] = "ss";
// ref 0x1001941c
char aActionSA[13] = "Action: %s.a";
// ref 0x1001942c
char aResourceAction[22] = "RESOURCE\\ACTIONS\\%s.a";
// ref 0x10019444
char aMissingActionF[24] = "Missing action file: %s";
// ref 0x1001945c
char aInvalidActionF[24] = "Invalid action file: %s";
// ref 0x10019474
char aS_0[2] = "s";
// ref 0x1001947c
char aS_1[2] = "s";
// ref 0x10019480
char aMoney[6] = "money";
// ref 0x10019488
char aItems[6] = "items";
// ref 0x10019494
char aGoods[6] = "goods";
// ref 0x100194a0
char aResourceTextsR[30] = "RESOURCE\\TEXTS\\RECORDS\\%s.rcd";
// ref 0x100194c0
char aMissingRecordF[24] = "Missing record file: %s";
// ref 0x100194d8
char aInvalidRecordF[24] = "Invalid record file: %s";
// ref 0x100194f0
char aApErrorOnFileS[21] = "AP Error on file: %s";
// ref 0x10019508
char aResourceQuests[28] = "RESOURCE\\QUESTS\\english.qst";
// ref 0x10019524
char aMissingPlayerP[38] = "Missing player pointer in module CORE";
// ref 0x1001954c
char aDHullPointsRep[24] = "%d hull points repaired";
// ref 0x10019564
char aDTeamMembers[18] = "+ %d team members";
// ref 0x10019578
char aSquadControl[14] = "squad_control";
// ref 0x10019588
char aMoney_0[6] = "money";
// ref 0x10019590
char aItems_0[6] = "items";
// ref 0x1001959c
char aGoods_0[6] = "goods";
// ref 0x100195a8
char aDExpPointsRemo[22] = "%d exp points removed";
// ref 0x100195c0
char aResourceWorlds[28] = "resource\\worlds\\nations.idf";
// ref 0x100195dc
char String1[5] = "name";
// ref 0x100195e4
char aSl[3] = "sl";
// ref 0x100195e8
char aSs_2[3] = "ss";
// ref 0x100195ec
char aQuestSAssigned[30] = "Quest %s assigned for line %s";
// ref 0x1001960c
char aItemSDTransfer[30] = "Item %s (%d) transfered to %s";
// ref 0x10019634
char aDialogSAssigne[26] = "Dialog %s assigned for %s";
// ref 0x10019650
char aLs[3] = "ls";
// ref 0x10019654
char aSTeleportingTo[28] = "%s teleporting to A%d on %s";
// ref 0x10019670
char aCharactersSCff[18] = "characters\\%s.cff";
// ref 0x10019684
char aModelSAssigned[25] = "Model %s assigned for %s";
// ref 0x100196a0
char aResourceWorlds_0[28] = "resource\\worlds\\nations.idf";
// ref 0x100196bc
char aName_0[5] = "name";
// ref 0x100196c4
char aNationSAssigne[26] = "Nation %s assigned for %s";
// ref 0x100196e0
char aLl[3] = "ll";
// ref 0x100196e4
char aResourceShipsS[22] = "RESOURCE\\SHIPS\\%s.shp";
// ref 0x100196fc
char aCinema_0[7] = "cinema";
// ref 0x10019704
char aCinema[7] = "cinema";
// ref 0x1001970c
char aSs_0[3] = "ss";
// ref 0x10019710
char aSs_1[3] = "ss";
// ref 0x10019714
char aS_2[2] = "s";
// ref 0x10019718
char aStoryLineSOpen[23] = "Story line '%s' opened";
// ref 0x10019730
char aS_3[2] = "s";
// ref 0x10019734
char aStoryLineSAdva[25] = "Story line '%s' advanced";
// ref 0x10019750
char aMap[4] = "map";
// ref 0x10019754
char aMap_0[4] = "map";
// ref 0x10019758
char aSs_3[3] = "ss";
// ref 0x1001975c
char aIslands[8] = "islands";
// ref 0x10019764
char aLocationADOnS[20] = "Location: A%d on %s";
// ref 0x10019778
char aResourceDialog[22] = "resource\\dialogs\\%s.d";
// ref 0x10019790
char aSetDlStateSD[19] = "Set DL State: %s.d";
// ref 0x100197a4
char aNodeLinkStateS[29] = "Node:link(state) - %s:%s(%d)";
// ref 0x100197c4
char aDialogTerminal[16] = "dialog_terminal";
// ref 0x100197d4
char aVoid[5] = "void";
// ref 0x100197dc
char aShip[5] = "ship";
// ref 0x100197e4
char aStreet[7] = "street";
// ref 0x100197ec
char aTavern[7] = "tavern";
// ref 0x100197f4
char aStore[6] = "store";
// ref 0x100197fc
char aShipyard[9] = "shipyard";
// ref 0x10019808
char aTownhall[9] = "townhall";
// ref 0x10019814
char aReflection[11] = "reflection";
// ref 0x10019820
char aFort[5] = "fort";
// ref 0x10019828
char aItems_1[6] = "items";
// ref 0x10019830
char aResourceWorlds_1[23] = "resource\\worlds\\%s.idf";
// ref 0x10019848
char aDescription[12] = "Description";
// ref 0x10019854
char aResourceTextsS[34] = "resource\\texts\\%s\\goods\\%s\\%s.nme";
// ref 0x10019878
char aResourceTextsS_0[34] = "resource\\texts\\%s\\goods\\%s\\%s.nme";
// ref 0x1001989c
char aResourceIniCon[26] = "RESOURCE\\INI\\controls.ini";
// ref 0x100198b8
char aControlD[10] = "control%d";
// ref 0x100198c4
char aControls[9] = "Controls";
// ref 0x100198d0
char aDDDDD[15] = "%d,%d,%d,%d,%d";
// ref 0x100198e0
char aResourceProgra[19] = "resource\\programs\\";
// ref 0x10019960
char aLevelUp[9] = "level_up";
// ref 0x1001996c
char aGameSaved[11] = "game_saved";
// ref 0x10019978
char aGamePaused[12] = "game_paused";
// ref 0x10019984
char aGameUnpaused[14] = "game_unpaused";
// ref 0x10019994
char aExpPoints[11] = "exp_points";
// ref 0x100199a0
char aJournal[8] = "journal";
// ref 0x100199a8
char aGotItem[9] = "got_item";
// ref 0x100199b4
char aLostItem[10] = "lost_item";
// ref 0x100199c0
char aGotGold[9] = "got_gold";
// ref 0x100199cc
char aLostGold[10] = "lost_gold";
// ref 0x100199d8
char aGotGoods[10] = "got_goods";
// ref 0x100199e4
char aLostGoods[11] = "lost_goods";
// ref 0x100199f0
char aIslandOpened[14] = "island_opened";
// ref 0x10019a00
char aOfficerJoined[15] = "officer_joined";
// ref 0x10019a10
char aOfficerLeave[14] = "officer_leave";
// ref 0x10019a20
char aJoined[7] = "joined";
// ref 0x10019a28
char aLeave[6] = "leave";
// ref 0x10019a30
char aReputationsUp[15] = "reputations_up";
// ref 0x10019a40
char aReputationsDow[17] = "reputations_down";
// ref 0x10019a54
char aGotShip[9] = "got_ship";
// ref 0x10019a60
char aOpenSea[9] = "open_sea";
// ref 0x10019a6c
char aStreet_0[7] = "street";
// ref 0x10019a74
char aTavern_0[7] = "tavern";
// ref 0x10019a7c
char aStore_0[6] = "store";
// ref 0x10019a84
char aShipyard_0[9] = "shipyard";
// ref 0x10019a90
char aTownhall_0[9] = "townhall";
// ref 0x10019a9c
char aFort_0[5] = "fort";
// ref 0x10019aa4
char aLoadingDTga[14] = "loading%d.tga";
// ref 0x10019ab4
char aMenu[5] = "menu";
// ref 0x10019abc
char aCinema_1[7] = "cinema";
// ref 0x10019ac4
char aDialogTerminal_1[16] = "dialog_terminal";
// ref 0x10019ad4
char aMenu_0[5] = "menu";
// ref 0x10019adc
char aStatus[7] = "status";
// ref 0x10019ae4
char aDialogTerminal_0[16] = "dialog_terminal";
// ref 0x10019af4
char aEmpty[6] = "empty";
// ref 0x10019afc
char aQuickSaveTga[15] = "quick_save.tga";
// ref 0x10019b0c
char aResourceSavesQ[29] = "resource\\saves\\quicksave.sav";
// ref 0x10019b2c
char aResourceSavesQ_0[29] = "resource\\saves\\quicksave.tga";
// ref 0x10019b4c
char aEmpty_0[6] = "empty";
// ref 0x10019b54
char aResourceSavesQ_1[29] = "resource\\saves\\quicksave.sav";
// ref 0x10019b74
char aCinema_2[7] = "cinema";
// ref 0x10019b7c
char aResourceSavesS[18] = "resource\\saves\\%s";
// ref 0x10019b90
char aResourceSavesS_0[18] = "resource\\saves\\%s";
// ref 0x10019ba4
char aMenu_2[5] = "menu";
// ref 0x10019bac
char aCinema_3[7] = "cinema";
// ref 0x10019bb8
char aMenu_1[5] = "menu";
// ref 0x10019bc4
char aIntro[6] = "intro";
// ref 0x10019bcc
char aCinema_4[7] = "cinema";
// ref 0x10019bd8
char aMessageNocdTga[17] = "message_nocd.tga";
// ref 0x10019bec
char aResourceCharac[26] = "RESOURCE\\CHARACTERS\\*.mtx";
// ref 0x10019c08
char aResourceCharac_0[23] = "RESOURCE\\CHARACTERS\\%s";
// ref 0x10019c20
char aResourceCharac_1[26] = "RESOURCE\\CHARACTERS\\*.mtx";
// ref 0x10019c3c
char aResourceCharac_2[23] = "RESOURCE\\CHARACTERS\\%s";
// ref 0x10019c54
char aResourceShipsS_0[18] = "RESOURCE\\SHIPS\\%s";
// ref 0x10019c68
char aResourceWorlds_2[26] = "resource\\worlds\\goods.idf";
// ref 0x10019c84
char aName_1[5] = "name";
// ref 0x10019c8c
char aResourceWorlds_3[26] = "resource\\worlds\\items.idf";
// ref 0x10019ca8
char aName_2[5] = "name";
// ref 0x10019cb0
char aResourceWorlds_4[30] = "resource\\worlds\\islands_x.idf";
// ref 0x10019cd0
char aNation[7] = "nation";
// ref 0x10019cd8
char aName_3[5] = "name";
// ref 0x10019ce0
char aUnknown[8] = "unknown";
// ref 0x10019cec
char aCinema_5[7] = "cinema";
// ref 0x10019cfc
char aS_5[2] = "s";
// ref 0x10019d04
char aLoading0Tga[13] = "loading0.tga";
// ref 0x10019d1c
char aS_6[2] = "s";
// ref 0x10019d2c
char aLoading0Tga_0[13] = "loading0.tga";
// ref 0x10019d3c
char aShader[7] = "shader";
// ref 0x10019d44
char aLll[4] = "lll";
// ref 0x10019d48
char aS_7[2] = "s";
// ref 0x10019d4c
char aS_8[2] = "s";
// ref 0x10019d50
char aS_9[2] = "s";
// ref 0x10019d58
char aS_10[3] = "%s";
// ref 0x10019d64
char aLoading0Tga_1[13] = "loading0.tga";
// ref 0x10019d74
char aShader_0[7] = "shader";
// ref 0x10019d7c
char aLll_0[4] = "lll";
// ref 0x10019d8c
char aLss[4] = "lss";
// ref 0x10019d90
char aS_11[2] = "s";
// ref 0x10019d94
char aNavigator[10] = "navigator";
// ref 0x10019da4
char aLss_0[4] = "lss";
// ref 0x10019dac
char aS_12[2] = "s";
// ref 0x10019db0
char aCoordinator[12] = "coordinator";
// ref 0x10019dbc
char aPlane[6] = "plane";
// ref 0x10019dc8
char aLss_1[4] = "lss";
// ref 0x10019dd0
char aS_13[2] = "s";
// ref 0x10019dd4
char aDialogTerminal_2[16] = "dialog_terminal";
// ref 0x10019de4
char aDialogTerminal_3[16] = "dialog_terminal";
// ref 0x10019df4
char aResourceDialog_0[23] = "resource\\dialogs\\%s_%s";
// ref 0x10019e0c
char aS_14[2] = "s";
// ref 0x10019e14
char aResourceQuests_0[16] = "resource\\quests";
// ref 0x10019e24
char aCheckOk[9] = "Check Ok";
// ref 0x10019e30
char aStorySAdvanced[37] = "Story %s advanced, current quest %s ";
// ref 0x10019e58
char aSQl[6] = "%s.ql";
// ref 0x10019e60
char aSQl_0[6] = "%s.ql";
// ref 0x10019e68
char aStorySClosed[16] = "Story %s closed";
// ref 0x10019e78
char aSetQuestSForSl[24] = "Set quest %s for sl %s ";
// ref 0x10019e90
char aQuestsChecking[44] = "-------------Quests Checking---------------";
// ref 0x10019ebc
char aStoryLineSQues[25] = "Story line: %s Quest: %s";
// ref 0x10019ed8
char aObtainRank[13] = "OBTAIN Rank:";
// ref 0x10019ee8
char aObtainPerson[15] = "OBTAIN Person:";
// ref 0x10019ef8
char aObtainOfficer[16] = "OBTAIN Officer:";
// ref 0x10019f08
char aObtainReputati[19] = "OBTAIN Reputation:";
// ref 0x10019f1c
char aObtainItem[13] = "OBTAIN Item:";
// ref 0x10019f2c
char aObtainGoods[14] = "OBTAIN Goods:";
// ref 0x10019f3c
char aKillPerson[13] = "KILL Person:";
// ref 0x10019f4c
char aEscortPerson[15] = "ESCORT Person:";
// ref 0x10019f5c
char aMatch[7] = "MATCH:";
// ref 0x10019f64
char aResourceWorlds_5[28] = "resource\\worlds\\nations.idf";
// ref 0x10019f80
char aName_4[5] = "name";
// ref 0x10019f88
char aDeath[6] = "death";
// ref 0x10019f90
char aCinema_6[7] = "cinema";
// ref 0x10019f98
char aDeathShark[12] = "death_shark";
// ref 0x10019fa4
char aCinema_7[7] = "cinema";
// ref 0x10019fac
char aUnderwater[11] = "underwater";
// ref 0x10019fb8
char aCinema_8[7] = "cinema";
// ref 0x10019fc0
char aCameraFollow[14] = "camera_follow";
// ref 0x10019fd0
char aDeath_0[6] = "death";
// ref 0x10019fd8
char aCinema_9[7] = "cinema";
// ref 0x10019fe0
char aDeathShark_0[12] = "death_shark";
// ref 0x10019fec
char aCinema_10[7] = "cinema";
// ref 0x10019ff4
char aUnderwater_0[11] = "underwater";
// ref 0x1001a000
char aCinema_11[7] = "cinema";
// ref 0x1001a008
char aCameraFollow_0[14] = "camera_follow";
// ref 0x1001a018
char aSeaSector[11] = "sea_sector";
// ref 0x1001a024
char aLandSector[12] = "land_sector";
// ref 0x1001a030
char aBoarding[9] = "boarding";
// ref 0x1001a03c
char FileName[28] = "resource\\quests\\english.qst";
// ref 0x1001a058
char aResourceWorlds_6[32] = "resource\\worlds\\story_lines.idf";
// ref 0x1001a078
char aName_5[5] = "name";
// ref 0x1001a084
char aResourceSavesT[24] = "resource\\saves\\temp.dat";
// ref 0x1001a09c
char aResourceQuests_2[22] = "RESOURCE\\QUESTS\\*.qst";
// ref 0x1001a0b4
char aResourceQuests_3[22] = "RESOURCE\\QUESTS\\*.qst";
// ref 0x1001a0cc
char aResourceQuests_4[19] = "RESOURCE\\QUESTS\\%s";
// ref 0x1001a0e0
char aShip_0[5] = "ship";
// ref 0x1001a0e8
char aShip_1[5] = "ship";
// ref 0x1001a0f0
char aCoordinator_0[12] = "coordinator";
// ref 0x1001a0fc
char aMan[4] = "man";
// ref 0x1001a100
char aZombi[6] = "zombi";
// ref 0x1001a108
char aDrunkard[9] = "drunkard";
// ref 0x1001a114
char aMan_0[4] = "man";
// ref 0x1001a118
char aZombi_0[6] = "zombi";
// ref 0x1001a120
char aDrunkard_0[9] = "drunkard";
// ref 0x1001a12c
char aResourceIniMap[26] = "resource\\ini\\mapparam.ini";
// ref 0x1001a148
char aResourceImages[28] = "resource\\images\\map\\map.dat";
// ref 0x1001a164
char aS_15[2] = "s";
// ref 0x1001a168
char aMessageTermina_3[17] = "message_terminal";
// ref 0x1001a17c
char aResourceSavesT_0[24] = "resource\\saves\\temp.dat";
// ref 0x1001a194
char aResourceQuests_5[19] = "RESOURCE\\QUESTS\\%s";
// ref 0x1001a1a8
char aResourceCharac_3[26] = "RESOURCE\\CHARACTERS\\*.mtx";
// ref 0x1001a1c4
char aResourceDialog_7[20] = "RESOURCE\\DIALOGS\\%s";
// ref 0x1001a1d8
char aSDlg[9] = "%s\\*.dlg";
// ref 0x1001a1e4
char aSS_3[6] = "%s\\%s";
// ref 0x1001a1ec
char aDialogTempTmp[16] = "dialog_temp.tmp";
// ref 0x1001a1fc
char aResourceIniDia[25] = "RESOURCE\\INI\\DIALOGS\\*.d";
// ref 0x1001a218
char aResourceIniDia_0[24] = "RESOURCE\\INI\\DIALOGS\\%s";
// ref 0x1001a230
char aResourceDialog_1[20] = "RESOURCE\\DIALOGS\\%s";
// ref 0x1001a244
char aResourceIniDia_1[24] = "RESOURCE\\INI\\DIALOGS\\%s";
// ref 0x1001a25c
char aResourceDialog_2[20] = "RESOURCE\\DIALOGS\\%s";
// ref 0x1001a270
char aResourceDialog_3[21] = "RESOURCE\\DIALOGS\\*.d";
// ref 0x1001a288
char aResourceDialog_4[21] = "RESOURCE\\DIALOGS\\*.d";
// ref 0x1001a2a0
char aResourceDialog_5[20] = "RESOURCE\\DIALOGS\\%s";
// ref 0x1001a2b4
char aResourceDialog_6[20] = "RESOURCE\\DIALOGS\\%s";
// ref 0x1001a2c8
char aResourceCharac_4[26] = "RESOURCE\\CHARACTERS\\*.mtx";
// ref 0x1001a2e4
char aResourceCharac_5[23] = "RESOURCE\\CHARACTERS\\%s";
// ref 0x1001a2fc
char aResourceCharac_6[26] = "RESOURCE\\CHARACTERS\\*.mtx";
// ref 0x1001a318
char aResourceCharac_7[23] = "RESOURCE\\CHARACTERS\\%s";
// ref 0x1001a330
char aVacuum[7] = "Vacuum";
// ref 0x1001a338
char aS_16[3] = "%s";
// ref 0x1001a33c
char aResourceTextsS_1[39] = "resource\\texts\\%s\\goods\\islands\\%s.nme";
// ref 0x1001a364
char aS_17[3] = "%s";
// ref 0x1001a368
char aUnknownLocatio[17] = "Unknown location";
// ref 0x1001a37c
char aSS[7] = "%s, %s";
// ref 0x1001a384
char aS_18[2] = "s";
// ref 0x1001a388
char aMessageTermina_4[17] = "message_terminal";
// ref 0x1001a39c
char aS_19[2] = "s";
// ref 0x1001a3a0
char aMessageTermina_5[17] = "message_terminal";
// ref 0x1001a3c0
char aDialogTerminal_4[16] = "dialog_terminal";
// ref 0x1001a3d0
char aEmpty_1[6] = "empty";
// ref 0x1001a3d8
char aResourceSavesA[28] = "resource\\saves\\autosave.sav";
// ref 0x1001a3f4
char aResourceSavesA_0[28] = "resource\\saves\\autosave.tga";
// ref 0x1001a410
char aEnglishLetterO[25] = "English Letter of Marque";
// ref 0x1001a42c
char aEnglishLetterO_0[25] = "English Letter of Marque";
// ref 0x1001a448
char aSpanishLetterO[25] = "Spanish Letter of Marque";
// ref 0x1001a464
char aSpanishLetterO_0[25] = "Spanish Letter of Marque";
// ref 0x1001a480
char aFrenchLetterOf[24] = "French Letter of Marque";
// ref 0x1001a498
char aFrenchLetterOf_0[24] = "French Letter of Marque";
// ref 0x1001a4dc
char Format[36] = "RESOURCE\\TEXTS\\%s\\INI\\interface.ini";
// ref 0x1001a508
char AppName[5] = "main";
// ref 0x1001a514
char aS_39[5] = "#%s#";
// ref 0x1001a51c
char aS_20[5] = "#%s#";
// ref 0x1001a530
char aDDDD[12] = "%d,%d,%d,%d";
// ref 0x1001a53c
char aDDDDS[15] = "%d,%d,%d,%d,%s";
// ref 0x1001a54c
char aDDDD_0[12] = "%d,%d,%d,%d";
// ref 0x1001a558
char aDDDDS_0[15] = "%d,%d,%d,%d,%s";
// ref 0x1001a568
char aDD[6] = "%d,%d";
// ref 0x1001a570
char aResourceWorlds_7[30] = "resource\\worlds\\islands_x.idf";
// ref 0x1001a590
char aName_6[5] = "name";
// ref 0x1001a598
char aResourceWorlds_8[30] = "resource\\worlds\\islands_x.idf";
// ref 0x1001a5b8
char aName_7[5] = "name";
// ref 0x1001a5c0
char aResourceWorlds_9[30] = "resource\\worlds\\islands_x.idf";
// ref 0x1001a5e0
char aTown[5] = "town";
// ref 0x1001a5e8
char aResourceWorlds_10[26] = "resource\\worlds\\towns.idf";
// ref 0x1001a604
char aName_8[5] = "name";
// ref 0x1001a60c
char aResourceWorlds_11[30] = "resource\\worlds\\islands_x.idf";
// ref 0x1001a62c
char aTown_0[5] = "town";
// ref 0x1001a634
char aResourceWorlds_12[26] = "resource\\worlds\\towns.idf";
// ref 0x1001a650
char aResourceWorlds_13[26] = "resource\\worlds\\towns.idf";
// ref 0x1001a69c
char aJanuary[8] = "January";
// ref 0x1001a6a4
char aFebruary[9] = "February";
// ref 0x1001a6b0
char aMarch[6] = "March";
// ref 0x1001a6b8
char aApril[6] = "April";
// ref 0x1001a6c0
char aMay[4] = "May";
// ref 0x1001a6c4
char aJune[5] = "June";
// ref 0x1001a6cc
char aJuly[5] = "July";
// ref 0x1001a6d4
char aAugust[7] = "August";
// ref 0x1001a6dc
char aSeptember[10] = "September";
// ref 0x1001a6e8
char aOctober[8] = "October";
// ref 0x1001a6f0
char aNovember[9] = "November";
// ref 0x1001a6fc
char aDecember[9] = "December";
// ref 0x1001a708
char aSDDDD[17] = "%s %d, %d, %d.%d";
// ref 0x1001a71c
char aSS_4[6] = "%s\\%s";
// ref 0x1001a724
char aSS_0[6] = "%s\\%s";
// ref 0x1001a72c
char aSS_1[6] = "%s\\%s";
// ref 0x1001a734
char aSS_5[6] = "%s\\%s";
// ref 0x1001a73c
char aSS_6[6] = "%s\\%s";
// ref 0x1001a744
char aSS_7[6] = "%s\\%s";
// ref 0x1001a74c
char aSS_8[6] = "%s\\%s";
// ref 0x1001a754
char aSS_2[6] = "%s\\%s";
// ref 0x1001a4cc
char g_idfDelims[4] = {10, 13, 32, 9};
// ref 0x1001a4d0
char aExitText[5] = "exit";
// ref 0x1001a4d8
char aBackslash[2] = "\\";
// ref 0x1001a500
char aHash1[4] = "#";
// ref 0x1001a504
char aHash2[4] = "#";
// ref 0x1001a510
char aHash3[4] = "#";

// ref 0x10019170
char aTokenDelims[5] = " \t\n\r";
// ref 0x100193e4
char aEventArgInt_SetInterface[2] = "l";
// ref 0x10019418
char aEventArgInt_ActionWindow[2] = "l";
// ref 0x10019478
char aEventArgInt_AddChild[2] = "l";
// ref 0x10019490
char aEventArgInt_AddItem[2] = "l";
// ref 0x1001949c
char aEventArgInt_AddGoods[2] = "l";
// ref 0x10019598
char aEventArgInt_RemoveItem[2] = "l";
// ref 0x100195a4
char aEventArgInt_RemoveGoods[2] = "l";
// ref 0x10019bb4
char aEventArgInt_RefreshMainInterface[2] = "l";
// ref 0x10019bd4
char aEventArgInt_RefreshSubInterface[2] = "l";
// ref 0x10019ce8
char aEventArgInt_LoadInterfaceStart[2] = "l";
// ref 0x10019cf4
char aEventArgInt_ReuseInterface[2] = "l";
// ref 0x10019cf8
char aEventArgInt_ReuseInterfaceReady[2] = "l";
// ref 0x10019d00
char aEventArgInt_LoadInterfaceEnd[2] = "l";
// ref 0x10019d14
char aEventArgInt_CreateInterfaceLayout[2] = "l";
// ref 0x10019d18
char aEventArgInt_InterfaceData[2] = "l";
// ref 0x10019d20
char aEventArgInt_NewInterfaceReady[2] = "l";
// ref 0x10019d24
char aEventArgInt_LoadInterfaceDone[2] = "l";
// ref 0x10019d28
char aEventArgInt_LoadMainStart[2] = "l";
// ref 0x10019d54
char aEventArgInt_MainReady[2] = "l";
// ref 0x10019d5c
char aEventArgInt_LoadMainEnd[2] = "l";
// ref 0x10019d60
char aEventArgInt_LoadSublevelStart[2] = "l";
// ref 0x10019d80
char aEventArgInt_SublevelNode[2] = "l";
// ref 0x10019d84
char aEventArgInt_LoadSublevelEnd[2] = "l";
// ref 0x10019d88
char aEventArgInt_AddCharacter[2] = "l";
// ref 0x10019da0
char aEventArgInt_AddCoreCharacter[2] = "l";
// ref 0x10019da8
char aEventArgFloat_CoreCharacterData[2] = "f";
// ref 0x10019dc4
char aEventArgInt_AddTown[2] = "l";
// ref 0x10019dcc
char aEventArgFloat_TownData[2] = "f";
// ref 0x10019e10
char aEventArgInt_DialogTerminal[2] = "l";
// ref 0x1002f9b0
char Default[16];
char g_emptyProfileDefault[1];

// ref 0x10019050
char *g_cmdNames[13] = {aClose,  aAdd,   aDelete,  aSetFor, aComplete,   aDestroy, aPlay,
                        aLaunch, aCheck, aAdvance, aOpen,   aMessageBox, aSet};
// ref 0x10019088
CORE_ARG_DESC g_argDesc[29] = {
    {aPerson, aS_21},
    {aGame, aS_22},
    {aShip_2, aS_23},
    {aItem, aSl_0},
    {aGoods_1, aSl_1},
    {aRecord, aS_24},
    {aQuest, aS_25},
    {aLocation, aA},
    {aExpirience, aArgTypeL_0},
    {aModule, aS_26},
    {aCharacteristic, aS_27},
    {aFile, aS_28},
    {aRank, aArgTypeL_1},
    {aDialog, aS_29},
    {aDlink, aS_30},
    {aStoryLine, aS_31},
    {aString, aS_32},
    {aInterface, aS_33},
    {aPlayside, aS_34},
    {aModel, aS_35},
    {aReputation, aArgTypeL_2},
    {aDnode, aS_36},
    {aState, aArgTypeL_3},
    {aOfficer, aS_37},
    {aOfficerRank, aArgTypeL_4},
    {aEngineMovie, aS_38},
    {aQuantity, aArgTypeL_5},
    {aHullHp, aArgTypeL_6},
    {aTeamHp, aArgTypeL_7},
};
// ref 0x100198f4
char *g_eventNames[27] = {aLevelUp,        aGameSaved,     aGamePaused,   aGameUnpaused, aExpPoints, aJournal,
                          aGotItem,        aLostItem,      aGotGold,      aLostGold,     aGotGoods,  aLostGoods,
                          aIslandOpened,   aOfficerJoined, aOfficerLeave, aJoined,       aLeave,     aReputationsUp,
                          aReputationsDow, aGotShip,       aOpenSea,      aStreet_0,     aTavern_0,  aStore_0,
                          aShipyard_0,     aTownhall_0,    aFort_0};
// ref 0x1001a66c
char *g_monthNames[12] = {aJanuary, aFebruary, aMarch,     aApril,   aMay,      aJune,
                          aJuly,    aAugust,   aSeptember, aOctober, aNovember, aDecember};

// ref 0x1001962c
char aDlgText[5] = ".dlg";

// ref 0x10019bc0
char aQl[4] = ".ql";
// ref 0x1001a3b4
char aSeadogsDat[12] = "seadogs.dat";

// Function-name strings logged by the LCORE exception handlers.
// ref 0x1001710c
char aLcoreInitVoidA[24] = "LCORE::Init(void* _API)";
// ref 0x10017124
char aLcoreExecuteDw[32] = "LCORE::Execute(DWORD DeltaTime)";
// ref 0x10017144
char aLcoreProcessme[60] = "LCORE::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)";
// ref 0x10017180
char aLcoreProcessme_0[37] = "LCORE::ProcessMessage(LPBYTE pMData)";
// ref 0x100171a8
char aLcoreLoadinter[56] = "LCORE::LoadInterface(char * logic_name,char * sub_name)";
// ref 0x100171e0
char aSound[6] = "sound";
// ref 0x100171e8
char aLcoreLoadmainC[51] = "LCORE::LoadMain(char * logic_name,char * sub_name)";
// ref 0x1001721c
char aLcoreLoadsuble[56] = "LCORE::LoadSublevel(char * logic_name,PLAYER * sub_PTR)";
// ref 0x10017254
char aLcoreLoadchara[24] = "LCORE::LoadCharacters()";
// ref 0x1001726c
char aLcoreAdvancest[39] = "LCORE::AdvanceStoryLine(long sl_index)";
// ref 0x10017294
char aLcoreSetstoryl[63] = "LCORE::SetStoryLineQuest(char * story_name, char * quest_name)";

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
char NewFileName[260];
CORE_NATION_TABLE g_nationTable;
