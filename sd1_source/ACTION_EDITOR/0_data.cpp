// ACTION_EDITOR module static data in reference address order.
#include "ACTION_EDITOR.h"

char *g_commands[13] = {aClose,  aAdd,   aDelete_0, aSetFor, aComplete,   aDestroy, aPlay,
                        aLaunch, aCheck, aAdvance,  aOpen,   aMessageBox, aSet};
ACTION_TYPE g_types[26] = {{aPerson, aS_16},
                           {aGame, aS_49},
                           {aShip, aS_50},
                           {aItem, aSl},
                           {aGoods_1, aSl_0},
                           {aRecord, aS_51},
                           {aQuest, aS_52},
                           {aLocation, aA},
                           {aExpirience, g_fmtL_expirience},
                           {aModule, aS_53},
                           {aCharacteristic, aS_54},
                           {aFile, aS_55},
                           {aRank, g_fmtL_rank},
                           {aDialog, aS_56},
                           {aDlink, aS_57},
                           {aStoryLine, aS_58},
                           {aString, aS_59},
                           {aInterface, aS_60},
                           {aPlayside, aS_61},
                           {aModel, aS_62},
                           {aReputation, g_fmtL_reputation},
                           {aDnode, aS_63},
                           {aState, g_fmtL_state},
                           {aOfficer, aS_64},
                           {aOfficerRank, g_fmtL_officerRank},
                           {aEngineMovie, aS_65}};
ACTION_RESOURCE g_resources[26] = {{aResourceCharac, aMtx},  {aNull, g_maskAll_1},        {aResourceShips, aShp},
                                   {aNull_0, g_maskAll_2},   {aNull_1, g_maskAll_3},      {aResourceDialog_2, aRcd},
                                   {aNull_2, g_maskAll_4},   {aNull_3, g_maskAll_5},      {aNull_4, g_maskAll_6},
                                   {aModules, aDll},         {aNull_5, g_maskAll_7},      {aNull_6, g_maskAll_8},
                                   {aNull_7, g_maskAll_9},   {aResourceDialog_3, aDlg_1}, {aNull_8, g_maskAll_10},
                                   {aResourceQuests_0, aQl}, {aNull_9, g_maskAll_11},     {aModules_0, aDll_0},
                                   {aNull_10, g_maskAll_12}, {aResourceModels, aCff},     {aNull_11, g_maskAll_13},
                                   {aNull_12, g_maskAll_14}, {aNull_13, g_maskAll_15},    {aResourceCharac_0, aMtx_0},
                                   {aNull_14, g_maskAll_16}, {aResourceDesc, aAni}};
char aClose[6] = "CLOSE";
char aAdd[4] = "ADD";
char aDelete_0[7] = "DELETE";
char aSetFor[8] = "SET FOR";
char aComplete[9] = "COMPLETE";
char aDestroy[8] = "DESTROY";
char aPlay[5] = "PLAY";
char aLaunch[7] = "LAUNCH";
char aCheck[6] = "CHECK";
char aAdvance[8] = "ADVANCE";
char aOpen[5] = "OPEN";
char aMessageBox[12] = "MESSAGE BOX";
char aSet[4] = "SET";
char aPerson[7] = "Person";
char aS_16[2] = "s";
char aGame[5] = "Game";
char aS_49[2] = "s";
char aShip[5] = "Ship";
char aS_50[2] = "s";
char aItem[5] = "Item";
char aSl[3] = "sl";
char aGoods_1[6] = "Goods";
char aSl_0[3] = "sl";
char aRecord[7] = "Record";
char aS_51[2] = "s";
char aQuest[6] = "Quest";
char aS_52[2] = "s";
char aLocation[9] = "Location";
char aA[2] = "a";
char aExpirience[11] = "Expirience";
char g_fmtL_expirience[2] = "l";
char aModule[7] = "Module";
char aS_53[2] = "s";
char aCharacteristic[16] = "Characteristics";
char aS_54[2] = "s";
char aFile[5] = "File";
char aS_55[2] = "s";
char aRank[5] = "Rank";
char g_fmtL_rank[2] = "l";
char aDialog[7] = "Dialog";
char aS_56[2] = "s";
char aDlink[6] = "DLink";
char aS_57[2] = "s";
char aStoryLine[11] = "Story line";
char aS_58[2] = "s";
char aString[7] = "String";
char aS_59[2] = "s";
char aInterface[10] = "Interface";
char aS_60[2] = "s";
char aPlayside[9] = "Playside";
char aS_61[2] = "s";
char aModel[6] = "Model";
char aS_62[2] = "s";
char aReputation[11] = "Reputation";
char g_fmtL_reputation[2] = "l";
char aDnode[6] = "DNode";
char aS_63[2] = "s";
char aState[6] = "State";
char g_fmtL_state[2] = "l";
char aOfficer[8] = "Officer";
char aS_64[2] = "s";
char aOfficerRank[13] = "Officer Rank";
char g_fmtL_officerRank[2] = "l";
char aEngineMovie[13] = "Engine movie";
char aS_65[2] = "s";
char aResourceCharac[20] = "RESOURCE\\CHARACTERS";
char aMtx[6] = "*.mtx";
char aNull[5] = "null";
char g_maskAll_1[4] = "*.*";
char aResourceShips[15] = "RESOURCE\\SHIPS";
char aShp[6] = "*.shp";
char aNull_0[5] = "null";
char g_maskAll_2[4] = "*.*";
char aNull_1[5] = "null";
char g_maskAll_3[4] = "*.*";
char aResourceDialog_2[25] = "RESOURCE\\DIALOGS\\RECORDS";
char aRcd[6] = "*.rcd";
char aNull_2[5] = "null";
char g_maskAll_4[4] = "*.*";
char aNull_3[5] = "null";
char g_maskAll_5[4] = "*.*";
char aNull_4[5] = "null";
char g_maskAll_6[4] = "*.*";
char aModules[8] = "MODULES";
char aDll[6] = "*.dll";
char aNull_5[5] = "null";
char g_maskAll_7[4] = "*.*";
char aNull_6[5] = "null";
char g_maskAll_8[4] = "*.*";
char aNull_7[5] = "null";
char g_maskAll_9[4] = "*.*";
char aResourceDialog_3[17] = "RESOURCE\\DIALOGS";
char aDlg_1[6] = "*.dlg";
char aNull_8[5] = "null";
char g_maskAll_10[4] = "*.*";
char aResourceQuests_0[17] = "RESOURCE\\QUESTS\\";
char aQl[5] = "*.ql";
char aNull_9[5] = "null";
char g_maskAll_11[4] = "*.*";
char aModules_0[8] = "MODULES";
char aDll_0[6] = "*.dll";
char aNull_10[5] = "null";
char g_maskAll_12[4] = "*.*";
char aResourceModels[27] = "RESOURCE\\MODELS\\CHARACTERS";
char aCff[6] = "*.cff";
char aNull_11[5] = "null";
char g_maskAll_13[4] = "*.*";
char aNull_12[5] = "null";
char g_maskAll_14[4] = "*.*";
char aNull_13[5] = "null";
char g_maskAll_15[4] = "*.*";
char aResourceCharac_0[20] = "RESOURCE\\CHARACTERS";
char aMtx_0[6] = "*.mtx";
char aNull_14[5] = "null";
char g_maskAll_16[4] = "*.*";
char aResourceDesc[14] = "RESOURCE\\DESC";
char aAni[6] = "*.ani";
char *g_menuStrings[4] = {aDelete, aSave, aNew, aExit};
char aDelete[9] = " Delete ";
char aSave[7] = " Save ";
char aNew[6] = " New ";
char aExit[7] = " Exit ";
char aNone[5] = "none";
char aAct[6] = "*.act";
char aResourceAction[17] = "RESOURCE\\ACTIONS";
char aAct_0[6] = "*.act";
char aResourceAction_2[17] = "RESOURCE\\ACTIONS";
char aAddressMaker[14] = "address_maker";
char g_fmtL_062c[2] = "l";
char aWsHmenu[9] = "ws_hmenu";
char g_fmtL_063c[2] = "l";
char aS[2] = "s";
char aLl[3] = "ll";
char aS_0[9] = " [ %s ] ";
char aS_1[2] = "s";
char aS_2[2] = "s";
char aWsList[8] = "ws_list";
char g_fmtL_0664[2] = "l";
char aS_3[2] = "s";
char aS_4[2] = "s";
char aLl_0[3] = "ll";
char aSS[6] = "%s\\%s";
char aS_5[2] = "s";
char aS_6[2] = "s";
char aWsEditstring[14] = "ws_editstring";
char g_fmtL_0694[2] = "l";
char aS_17[2] = "s";
char g_fmtL_069c[2] = "l";
char aLl_3[3] = "ll";
char aResourceAction_1[20] = "RESOURCE\\ACTIONS\\%s";
char aWsList_0[8] = "ws_list";
char g_fmtL_06c0[2] = "l";
char aS_7[2] = "s";
char aActionFileCont_0[20] = "Action File Content";
char aActionFileCont[20] = "Action File Content";
char aS_8[2] = "s";
char aLl_1[3] = "ll";
char aResourceAction_0[20] = "RESOURCE\\ACTIONS\\%s";
char g_fmtS_contentItem[2] = "s";
char aResourceAction_3[20] = "RESOURCE\\ACTIONS\\%s";
char aWsList_1[8] = "ws_list";
char g_fmtL_073c[2] = "l";
char aS_9[2] = "s";
char aCommands_0[9] = "Commands";
char aCommands[9] = "Commands";
char aS_10[2] = "s";
char aLl_2[3] = "ll";
char aS_11[2] = "s";
char aWsList_2[8] = "ws_list";
char g_fmtL_0770[2] = "l";
char aS_18[2] = "s";
char aObject_0[7] = "Object";
char aObject[7] = "Object";
char aS_19[2] = "s";
char aLl_4[3] = "ll";
char aS_20[2] = "s";
char aActionIsReady[16] = "Action is ready";
char aS_21[2] = "s";
char aNoCommands[12] = "No commands";
char aS_12[4] = "%s ";
char aS_13[4] = "%s ";
char aADOnS[10] = "A%d on %s";
char aS_14[6] = "'%s' ";
char aD[4] = "%d ";
char aS_15[4] = "%s ";
char aWsEditstring_0[14] = "ws_editstring";
char g_fmtL_07e8[2] = "l";
char aS_22[2] = "s";
char aActionWizard_0[14] = "Action Wizard";
char aActionWizard[14] = "Action Wizard";
char aS_23[2] = "s";
char aLl_5[3] = "ll";
char aS_24[2] = "s";
char aWsList_3[8] = "ws_list";
char g_fmtL_0824[2] = "l";
char aS_25[2] = "s";
char aStates_0[7] = "States";
char aStates[7] = "States";
char aS_26[2] = "s";
char aLl_6[3] = "ll";
char aNo[3] = "No";
char aNo_0[3] = "No";
char aS_47[2] = "s";
char aYes[4] = "Yes";
char aYes_0[4] = "Yes";
char aS_48[2] = "s";
char aWsList_4[8] = "ws_list";
char g_fmtL_0864[2] = "l";
char aS_27[2] = "s";
char aItems_0[6] = "Items";
char aItems[6] = "Items";
char aS_28[2] = "s";
char aLl_7[3] = "ll";
char aResourceWorlds[26] = "resource\\worlds\\items.idf";
char String1[5] = "name";
char aS_29[2] = "s";
char aWsList_5[8] = "ws_list";
char g_fmtL_08b4[2] = "l";
char aS_30[2] = "s";
char aDialogs_0[8] = "DIALOGS";
char aDialogs[8] = "DIALOGS";
char aS_31[2] = "s";
char aLl_8[3] = "ll";
char aDlg_0[6] = "*.dlg";
char aDlg[6] = "*.dlg";
char aResourceDialog[23] = "RESOURCE\\DIALOGS\\%s\\%s";
char aS_32[2] = "s";
char aS_33[2] = "s";
char aWsList_6[8] = "ws_list";
char g_fmtL_090c[2] = "l";
char aS_34[2] = "s";
char aQuests_0[7] = "QUESTS";
char aQuests[7] = "QUESTS";
char aS_35[2] = "s";
char aLl_9[3] = "ll";
char aResourceQuests[16] = "resource\\quests";
char aS_36[2] = "s";
char aWsList_7[8] = "ws_list";
char g_fmtL_094c[2] = "l";
char aS_37[2] = "s";
char aDialogNodes_0[13] = "DIALOG NODES";
char aDialogNodes[13] = "DIALOG NODES";
char aS_38[2] = "s";
char aLl_10[3] = "ll";
char aResourceDialog_0[23] = "RESOURCE\\DIALOGS\\%s\\%s";
char aS_39[2] = "s";
char aWsList_8[8] = "ws_list";
char g_fmtL_09a8[2] = "l";
char aS_40[2] = "s";
char aDialogLinks_0[13] = "DIALOG LINKS";
char aDialogLinks[13] = "DIALOG LINKS";
char aS_41[2] = "s";
char aLl_11[3] = "ll";
char aResourceDialog_1[23] = "RESOURCE\\DIALOGS\\%s\\%s";
char aS_42[2] = "s";
char aWsList_9[8] = "ws_list";
char g_fmtL_0a04[2] = "l";
char aS_43[2] = "s";
char aGoods_0[6] = "Goods";
char aGoods[6] = "Goods";
char aS_44[2] = "s";
char aLl_12[3] = "ll";
char aResourceWorlds_0[26] = "resource\\worlds\\goods.idf";
char aName_0[5] = "name";
char aS_45[2] = "s";
char aResourceAction_4[20] = "RESOURCE\\ACTIONS\\%s";
char aResourceAction_5[20] = "RESOURCE\\ACTIONS\\%s";
char aWsEditstring_1[14] = "ws_editstring";
char g_fmtL_0a94[2] = "l";
char aS_46[2] = "s";
char g_fmtL_0a9c[2] = "l";
char aLl_13[3] = "ll";
char aSS_3[6] = "%s\\%s";
char aSS_0[6] = "%s\\%s";
char aSS_1[6] = "%s\\%s";
char aSS_4[6] = "%s\\%s";
char aSS_5[6] = "%s\\%s";
char aSS_6[6] = "%s\\%s";
char aSS_7[6] = "%s\\%s";
char aSS_2[6] = "%s\\%s";
