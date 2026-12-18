// QUEST_EDITOR module static data in reference address order.
#include "QUEST_EDITOR.h"

extern char * g_commands[13];
dword g_unknownA064 = 0;

extern char aClose[6];
extern char aAdd[4];
extern char aDelete_0[7];
extern char aSetFor[8];
extern char aComplete[9];
extern char aDestroy[8];
extern char aPlay[5];
extern char aLaunch[7];
extern char aCheck[6];
extern char aAdvance[8];
extern char aOpen[5];
extern char aMessageBox[12];
extern char aSet[4];
extern char aPerson[7];
extern char aS_22[2];
extern char aGame[5];
extern char aS_58[2];
extern char aShip[5];
extern char aS_59[2];
extern char aItem[5];
extern char aSl[3];
extern char aGoods_1[6];
extern char aSl_0[3];
extern char aRecord[7];
extern char aS_60[2];
extern char aQuest[6];
extern char aS_61[2];
extern char aLocation[9];
extern char aA_1[2];
extern char aExpirience[11];
extern char g_s_b2e0[2];
extern char aModule[7];
extern char aS_62[2];
extern char aCharacteristic[16];
extern char aS_63[2];
extern char aFile[5];
extern char aS_64[2];
extern char aRank[5];
extern char g_s_b318[2];
extern char aDialog[7];
extern char aS_65[2];
extern char aDlink[6];
extern char aS_66[2];
extern char aStoryLine[11];
extern char aS_67[2];
extern char aString[7];
extern char aS_68[2];
extern char aInterface[10];
extern char aS_69[2];
extern char aPlayside[9];
extern char aS_70[2];
extern char aModel[6];
extern char aS_71[2];
extern char aReputation[11];
extern char g_s_b388[2];
extern char aDnode[6];
extern char aS_72[2];
extern char aState[6];
extern char g_s_b3a0[2];
extern char aOfficer[8];
extern char aS_73[2];
extern char aOfficerRank[13];
extern char g_s_b3c0[2];
extern char aEngineMovie[13];
extern char aS_74[2];
extern char aResourceCharac[20];
extern char aMtx[6];
extern char aNull[5];
extern char g_s_b3fc[4];
extern char aResourceShips[15];
extern char aShp[6];
extern char aNull_0[5];
extern char g_s_b420[4];
extern char aNull_1[5];
extern char g_s_b42c[4];
extern char aResourceDialog_0[25];
extern char aRcd[6];
extern char aNull_2[5];
extern char g_s_b45c[4];
extern char aNull_3[5];
extern char g_s_b468[4];
extern char aNull_4[5];
extern char g_s_b474[4];
extern char aModules[8];
extern char aDll[6];
extern char aNull_5[5];
extern char g_s_b490[4];
extern char aNull_6[5];
extern char g_s_b49c[4];
extern char aNull_7[5];
extern char g_s_b4a8[4];
extern char aResourceDialog_1[17];
extern char aDlg_0[6];
extern char aNull_8[5];
extern char g_s_b4d0[4];
extern char aResourceQuests_2[17];
extern char aQl_1[5];
extern char aNull_9[5];
extern char g_s_b4f8[4];
extern char aModules_0[8];
extern char aDll_0[6];
extern char aNull_10[5];
extern char g_s_b514[4];
extern char aResourceModels[27];
extern char aCff[6];
extern char aNull_11[5];
extern char g_s_b544[4];
extern char aNull_12[5];
extern char g_s_b550[4];
extern char aNull_13[5];
extern char g_s_b55c[4];
extern char aResourceCharac_0[20];
extern char aMtx_0[6];
extern char aNull_14[5];
extern char g_s_b584[4];
extern char aResourceDesc[14];
extern char aAni[6];
extern char aNoCondition[13];
extern char aObtain[7];
extern char aKill[5];
extern char aEscort[7];
extern char aMatch[6];
extern char aNoOfficerRank[16];
extern char aFirstMate[11];
extern char aBoatswain[10];
extern char aMasterPurser[14];
extern char aMasterGunner[14];
extern char aSurgeon[8];
extern char aCarpenter[10];
extern char aDelete[9];
extern char aSave[7];
extern char aNew[6];
extern char aExit[7];
extern char aNone[5];
extern char aQl[5];
extern char aResourceQuests[16];
extern char aResourceQuests_0[16];
extern char aSQl[6];
extern char aQl_0[5];
extern char aResourceQuests_1[16];
extern char aA[4];
extern char aResourceAction[17];
extern char aA_0[4];
extern char aResourceAction_0[17];
extern char aSQl_0[6];
extern char aAddressMaker[14];
extern char g_s_b72c[2];
extern char aWsHmenu[9];
extern char g_s_b73c[2];
extern char aS[2];
extern char aLl[3];
extern char aS_0[9];
extern char aS_1[2];
extern char aS_2[2];
extern char aWsList[8];
extern char g_s_b764[2];
extern char aS_3[2];
extern char aSS[6];
extern char aS_4[2];
extern char aLl_0[3];
extern char aSS_0[6];
extern char aS_5[2];
extern char aS_6[2];
extern char aWsEditstring[14];
extern char g_s_b79c[2];
extern char aS_23[2];
extern char g_s_b7a4[2];
extern char aLl_3[3];
extern char aWsList_0[8];
extern char g_s_b7b4[2];
extern char aS_7[2];
extern char aQuestContentS[18];
extern char aS_8[2];
extern char aLl_1[3];
extern char aQuestNameS[15];
extern char aS_9[2];
extern char aS_10[2];
extern char aBeginS[10];
extern char aS_11[2];
extern char aCompleteS[13];
extern char aS_12[2];
extern char aWriteNewQuest[20];
extern char aS_13[2];
extern char aUpdateSelected[26];
extern char aS_14[2];
extern char aWsList_2[8];
extern char g_s_b854[2];
extern char aS_24[2];
extern char aQuestContentS_0[18];
extern char aS_25[2];
extern char aLl_4[3];
extern char aQuestNameS_0[15];
extern char aS_26[2];
extern char aS_27[2];
extern char aBeginS_0[10];
extern char aS_28[2];
extern char aCompleteS_0[13];
extern char aS_29[2];
extern char aWriteNewQuest_0[20];
extern char aS_30[2];
extern char aUpdateSelected_0[26];
extern char aS_31[2];
extern char aResourceQuests_3[19];
extern char aQl_2[4];
extern char aS_75[2];
extern char aWsList_1[8];
extern char g_s_b910[2];
extern char aS_15[2];
extern char aQuestType_0[11];
extern char aQuestType[11];
extern char aS_16[2];
extern char aLl_2[3];
extern char aS_17[2];
extern char aWsList_3[8];
extern char g_s_b944[2];
extern char aS_32[2];
extern char aObject_0[7];
extern char aObject[7];
extern char aS_33[2];
extern char aLl_5[3];
extern char aS_34[2];
extern char aQuestCondition[22];
extern char aS_35[2];
extern char aNoCommands[12];
extern char aS_18[4];
extern char aS_19[4];
extern char aADOnS[10];
extern char aS_20[6];
extern char aD[4];
extern char aS_21[4];
extern char aWsEditstring_0[14];
extern char g_s_b9c4[2];
extern char aS_36[2];
extern char aQuestWizard_0[13];
extern char aQuestWizard[13];
extern char aS_37[2];
extern char aLl_6[3];
extern char aS_38[2];
extern char aWsList_4[8];
extern char g_s_ba00[2];
extern char aS_39[2];
extern char aItems_0[6];
extern char aItems[6];
extern char aS_40[2];
extern char aLl_7[3];
extern char FileName[26];
extern char String1[5];
extern char aS_41[2];
extern char aWsList_5[8];
extern char g_s_ba50[2];
extern char aS_42[2];
extern char aDialogs_0[8];
extern char aDialogs[8];
extern char aS_43[2];
extern char aLl_8[3];
extern char aDlg[6];
extern char aD_0[4];
extern char aResourceDialog[23];
extern char aS_44[2];
extern char aS_45[2];
extern char aWsList_6[8];
extern char g_s_baa4[2];
extern char aS_46[2];
extern char aGoods_0[6];
extern char aGoods[6];
extern char aS_47[2];
extern char aLl_9[3];
extern char aResourceWorlds_0[26];
extern char aName_0[5];
extern char aS_48[2];
extern char aWsEditstring_1[14];
extern char g_s_bafc[2];
extern char aS_49[2];
extern char g_s_bb04[2];
extern char aLl_10[3];
extern char aWsList_7[8];
extern char g_s_bb14[2];
extern char aS_50[2];
extern char aQuests_0[7];
extern char aQuests[7];
extern char aS_51[2];
extern char aLl_11[3];
extern char aS_52[2];
extern char aQuestReadError_0[17];
extern char aQuestReadError[17];
extern char aS_53[2];
extern char aWsList_8[8];
extern char g_s_bb6c[2];
extern char aS_54[2];
extern char aRanks_0[6];
extern char aRanks[6];
extern char aS_55[2];
extern char aLl_12[3];
extern char aS_56[3];
extern char aS_57[2];
extern char aSS_1[6];
extern char aSS_2[6];
extern char aSS_3[6];
extern char aSS_5[6];
extern char aSS_4[6];
extern char aSS_6[6];
extern char aSS_7[6];
extern char aSS_8[6];

char * g_commands[13] =
{
    aClose,
    aAdd,
    aDelete_0,
    aSetFor,
    aComplete,
    aDestroy,
    aPlay,
    aLaunch,
    aCheck,
    aAdvance,
    aOpen,
    aMessageBox,
    aSet
};
QUEST_TYPE g_types[26] =
{
    { aPerson, aS_22 },
    { aGame, aS_58 },
    { aShip, aS_59 },
    { aItem, aSl },
    { aGoods_1, aSl_0 },
    { aRecord, aS_60 },
    { aQuest, aS_61 },
    { aLocation, aA_1 },
    { aExpirience, g_s_b2e0 },
    { aModule, aS_62 },
    { aCharacteristic, aS_63 },
    { aFile, aS_64 },
    { aRank, g_s_b318 },
    { aDialog, aS_65 },
    { aDlink, aS_66 },
    { aStoryLine, aS_67 },
    { aString, aS_68 },
    { aInterface, aS_69 },
    { aPlayside, aS_70 },
    { aModel, aS_71 },
    { aReputation, g_s_b388 },
    { aDnode, aS_72 },
    { aState, g_s_b3a0 },
    { aOfficer, aS_73 },
    { aOfficerRank, g_s_b3c0 },
    { aEngineMovie, aS_74 }
};
QUEST_RESOURCE g_resources[26] =
{
    { aResourceCharac, aMtx },
    { aNull, g_s_b3fc },
    { aResourceShips, aShp },
    { aNull_0, g_s_b420 },
    { aNull_1, g_s_b42c },
    { aResourceDialog_0, aRcd },
    { aNull_2, g_s_b45c },
    { aNull_3, g_s_b468 },
    { aNull_4, g_s_b474 },
    { aModules, aDll },
    { aNull_5, g_s_b490 },
    { aNull_6, g_s_b49c },
    { aNull_7, g_s_b4a8 },
    { aResourceDialog_1, aDlg_0 },
    { aNull_8, g_s_b4d0 },
    { aResourceQuests_2, aQl_1 },
    { aNull_9, g_s_b4f8 },
    { aModules_0, aDll_0 },
    { aNull_10, g_s_b514 },
    { aResourceModels, aCff },
    { aNull_11, g_s_b544 },
    { aNull_12, g_s_b550 },
    { aNull_13, g_s_b55c },
    { aResourceCharac_0, aMtx_0 },
    { aNull_14, g_s_b584 },
    { aResourceDesc, aAni }
};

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
char aS_22[2] = "s";
char aGame[5] = "Game";
char aS_58[2] = "s";
char aShip[5] = "Ship";
char aS_59[2] = "s";
char aItem[5] = "Item";
char aSl[3] = "sl";
char aGoods_1[6] = "Goods";
char aSl_0[3] = "sl";
char aRecord[7] = "Record";
char aS_60[2] = "s";
char aQuest[6] = "Quest";
char aS_61[2] = "s";
char aLocation[9] = "Location";
char aA_1[2] = "a";
char aExpirience[11] = "Expirience";
char g_s_b2e0[2] = "l";
char aModule[7] = "Module";
char aS_62[2] = "s";
char aCharacteristic[16] = "Characteristics";
char aS_63[2] = "s";
char aFile[5] = "File";
char aS_64[2] = "s";
char aRank[5] = "Rank";
char g_s_b318[2] = "l";
char aDialog[7] = "Dialog";
char aS_65[2] = "s";
char aDlink[6] = "DLink";
char aS_66[2] = "s";
char aStoryLine[11] = "Story line";
char aS_67[2] = "s";
char aString[7] = "String";
char aS_68[2] = "s";
char aInterface[10] = "Interface";
char aS_69[2] = "s";
char aPlayside[9] = "Playside";
char aS_70[2] = "s";
char aModel[6] = "Model";
char aS_71[2] = "s";
char aReputation[11] = "Reputation";
char g_s_b388[2] = "l";
char aDnode[6] = "DNode";
char aS_72[2] = "s";
char aState[6] = "State";
char g_s_b3a0[2] = "l";
char aOfficer[8] = "Officer";
char aS_73[2] = "s";
char aOfficerRank[13] = "Officer Rank";
char g_s_b3c0[2] = "l";
char aEngineMovie[13] = "Engine movie";
char aS_74[2] = "s";
char aResourceCharac[20] = "RESOURCE\\CHARACTERS";
char aMtx[6] = "*.mtx";
char aNull[5] = "null";
char g_s_b3fc[4] = "*.*";
char aResourceShips[15] = "RESOURCE\\SHIPS";
char aShp[6] = "*.shp";
char aNull_0[5] = "null";
char g_s_b420[4] = "*.*";
char aNull_1[5] = "null";
char g_s_b42c[4] = "*.*";
char aResourceDialog_0[25] = "RESOURCE\\DIALOGS\\RECORDS";
char aRcd[6] = "*.rcd";
char aNull_2[5] = "null";
char g_s_b45c[4] = "*.*";
char aNull_3[5] = "null";
char g_s_b468[4] = "*.*";
char aNull_4[5] = "null";
char g_s_b474[4] = "*.*";
char aModules[8] = "MODULES";
char aDll[6] = "*.dll";
char aNull_5[5] = "null";
char g_s_b490[4] = "*.*";
char aNull_6[5] = "null";
char g_s_b49c[4] = "*.*";
char aNull_7[5] = "null";
char g_s_b4a8[4] = "*.*";
char aResourceDialog_1[17] = "RESOURCE\\DIALOGS";
char aDlg_0[6] = "*.dlg";
char aNull_8[5] = "null";
char g_s_b4d0[4] = "*.*";
char aResourceQuests_2[17] = "RESOURCE\\QUESTS\\";
char aQl_1[5] = "*.ql";
char aNull_9[5] = "null";
char g_s_b4f8[4] = "*.*";
char aModules_0[8] = "MODULES";
char aDll_0[6] = "*.dll";
char aNull_10[5] = "null";
char g_s_b514[4] = "*.*";
char aResourceModels[27] = "RESOURCE\\MODELS\\CHARACTERS";
char aCff[6] = "*.cff";
char aNull_11[5] = "null";
char g_s_b544[4] = "*.*";
char aNull_12[5] = "null";
char g_s_b550[4] = "*.*";
char aNull_13[5] = "null";
char g_s_b55c[4] = "*.*";
char aResourceCharac_0[20] = "RESOURCE\\CHARACTERS";
char aMtx_0[6] = "*.mtx";
char aNull_14[5] = "null";
char g_s_b584[4] = "*.*";
char aResourceDesc[14] = "RESOURCE\\DESC";
char aAni[6] = "*.ani";

char * g_questTypes[5] =
{
    aNoCondition,
    aObtain,
    aKill,
    aEscort,
    aMatch
};
char * g_ranks[7] =
{
    aNoOfficerRank,
    aFirstMate,
    aBoatswain,
    aMasterPurser,
    aMasterGunner,
    aSurgeon,
    aCarpenter
};
char * g_menuStrings[4] =
{
    aDelete,
    aSave,
    aNew,
    aExit
};

char aNoCondition[13] = "NO CONDITION";
char aObtain[7] = "OBTAIN";
char aKill[5] = "KILL";
char aEscort[7] = "ESCORT";
char aMatch[6] = "MATCH";
char aNoOfficerRank[16] = "NO_OFFICER_RANK";
char aFirstMate[11] = "FIRST_MATE";
char aBoatswain[10] = "BOATSWAIN";
char aMasterPurser[14] = "MASTER_PURSER";
char aMasterGunner[14] = "MASTER_GUNNER";
char aSurgeon[8] = "SURGEON";
char aCarpenter[10] = "CARPENTER";
char aDelete[9] = " Delete ";
char aSave[7] = " Save ";
char aNew[6] = " New ";
char aExit[7] = " Exit ";
char aNone[5] = "none";
char aQl[5] = "*.ql";
char aResourceQuests[16] = "RESOURCE\\QUESTS";
char aResourceQuests_0[16] = "resource\\quests";
char aSQl[6] = "%s.ql";
char aQl_0[5] = "*.ql";
char aResourceQuests_1[16] = "RESOURCE\\QUESTS";
char aA[4] = "*.a";
char aResourceAction[17] = "RESOURCE\\ACTIONS";
char aA_0[4] = "*.a";
char aResourceAction_0[17] = "RESOURCE\\ACTIONS";
char aSQl_0[6] = "%s.ql";
char aAddressMaker[14] = "address_maker";
char g_s_b72c[2] = "l";
char aWsHmenu[9] = "ws_hmenu";
char g_s_b73c[2] = "l";
char aS[2] = "s";
char aLl[3] = "ll";
char aS_0[9] = " [ %s ] ";
char aS_1[2] = "s";
char aS_2[2] = "s";
char aWsList[8] = "ws_list";
char g_s_b764[2] = "l";
char aS_3[2] = "s";
char aSS[6] = "%s\\%s";
char aS_4[2] = "s";
char aLl_0[3] = "ll";
char aSS_0[6] = "%s\\%s";
char aS_5[2] = "s";
char aS_6[2] = "s";
char aWsEditstring[14] = "ws_editstring";
char g_s_b79c[2] = "l";
char aS_23[2] = "s";
char g_s_b7a4[2] = "l";
char aLl_3[3] = "ll";
char aWsList_0[8] = "ws_list";
char g_s_b7b4[2] = "l";
char aS_7[2] = "s";
char aQuestContentS[18] = "Quest Content: %s";
char aS_8[2] = "s";
char aLl_1[3] = "ll";
char aQuestNameS[15] = "Quest Name: %s";
char aS_9[2] = "s";
char aS_10[2] = "s";
char aBeginS[10] = "BEGIN: %s";
char aS_11[2] = "s";
char aCompleteS[13] = "COMPLETE: %s";
char aS_12[2] = "s";
char aWriteNewQuest[20] = "< WRITE NEW QUEST >";
char aS_13[2] = "s";
char aUpdateSelected[26] = "< UPDATE SELECTED QUEST >";
char aS_14[2] = "s";
char aWsList_2[8] = "ws_list";
char g_s_b854[2] = "l";
char aS_24[2] = "s";
char aQuestContentS_0[18] = "Quest Content: %s";
char aS_25[2] = "s";
char aLl_4[3] = "ll";
char aQuestNameS_0[15] = "Quest Name: %s";
char aS_26[2] = "s";
char aS_27[2] = "s";
char aBeginS_0[10] = "BEGIN: %s";
char aS_28[2] = "s";
char aCompleteS_0[13] = "COMPLETE: %s";
char aS_29[2] = "s";
char aWriteNewQuest_0[20] = "< WRITE NEW QUEST >";
char aS_30[2] = "s";
char aUpdateSelected_0[26] = "< UPDATE SELECTED QUEST >";
char aS_31[2] = "s";
char aResourceQuests_3[19] = "RESOURCE\\QUESTS\\%s";
char aQl_2[4] = ".ql";
char aS_75[2] = "s";
char aWsList_1[8] = "ws_list";
char g_s_b910[2] = "l";
char aS_15[2] = "s";
char aQuestType_0[11] = "Quest Type";
char aQuestType[11] = "Quest Type";
char aS_16[2] = "s";
char aLl_2[3] = "ll";
char aS_17[2] = "s";
char aWsList_3[8] = "ws_list";
char g_s_b944[2] = "l";
char aS_32[2] = "s";
char aObject_0[7] = "Object";
char aObject[7] = "Object";
char aS_33[2] = "s";
char aLl_5[3] = "ll";
char aS_34[2] = "s";
char aQuestCondition[22] = "Quest condition ready";
char aS_35[2] = "s";
char aNoCommands[12] = "No commands";
char aS_18[4] = "%s ";
char aS_19[4] = "%s ";
char aADOnS[10] = "A%d on %s";
char aS_20[6] = "'%s' ";
char aD[4] = "%d ";
char aS_21[4] = "%s ";
char aWsEditstring_0[14] = "ws_editstring";
char g_s_b9c4[2] = "l";
char aS_36[2] = "s";
char aQuestWizard_0[13] = "Quest Wizard";
char aQuestWizard[13] = "Quest Wizard";
char aS_37[2] = "s";
char aLl_6[3] = "ll";
char aS_38[2] = "s";
char aWsList_4[8] = "ws_list";
char g_s_ba00[2] = "l";
char aS_39[2] = "s";
char aItems_0[6] = "Items";
char aItems[6] = "Items";
char aS_40[2] = "s";
char aLl_7[3] = "ll";
char FileName[26] = "resource\\worlds\\items.idf";
char String1[5] = "name";
char aS_41[2] = "s";
char aWsList_5[8] = "ws_list";
char g_s_ba50[2] = "l";
char aS_42[2] = "s";
char aDialogs_0[8] = "DIALOGS";
char aDialogs[8] = "DIALOGS";
char aS_43[2] = "s";
char aLl_8[3] = "ll";
char aDlg[6] = "*.dlg";
char aD_0[4] = "*.d";
char aResourceDialog[23] = "RESOURCE\\DIALOGS\\%s_%s";
char aS_44[2] = "s";
char aS_45[2] = "s";
char aWsList_6[8] = "ws_list";
char g_s_baa4[2] = "l";
char aS_46[2] = "s";
char aGoods_0[6] = "Goods";
char aGoods[6] = "Goods";
char aS_47[2] = "s";
char aLl_9[3] = "ll";
char aResourceWorlds_0[26] = "resource\\worlds\\goods.idf";
char aName_0[5] = "name";
char aS_48[2] = "s";
char aWsEditstring_1[14] = "ws_editstring";
char g_s_bafc[2] = "l";
char aS_49[2] = "s";
char g_s_bb04[2] = "l";
char aLl_10[3] = "ll";
char aWsList_7[8] = "ws_list";
char g_s_bb14[2] = "l";
char aS_50[2] = "s";
char aQuests_0[7] = "Quests";
char aQuests[7] = "Quests";
char aS_51[2] = "s";
char aLl_11[3] = "ll";
char aS_52[2] = "s";
char aQuestReadError_0[17] = "quest_read_error";
char aQuestReadError[17] = "quest_read_error";
char aS_53[2] = "s";
char aWsList_8[8] = "ws_list";
char g_s_bb6c[2] = "l";
char aS_54[2] = "s";
char aRanks_0[6] = "Ranks";
char aRanks[6] = "Ranks";
char aS_55[2] = "s";
char aLl_12[3] = "ll";
char aS_56[3] = "%s";
char aS_57[2] = "s";
char aSS_1[6] = "%s\\%s";
char aSS_2[6] = "%s\\%s";
char aSS_3[6] = "%s\\%s";
char aSS_5[6] = "%s\\%s";
char aSS_4[6] = "%s\\%s";
char aSS_6[6] = "%s\\%s";
char aSS_7[6] = "%s\\%s";
char aSS_8[6] = "%s\\%s";

// Zero-initialized module globals.
QUEST_RECORD g_record;
WIDGET_OBJECT * g_widget = 0;
char g_textBuffer[0x104] = "";
QUEST_FILE g_questFile;
