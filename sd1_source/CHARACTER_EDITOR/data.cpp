// CHARACTER_EDITOR module static data in reference address order.
#include "CHARACTER_EDITOR.h"

extern char g_strDelete[]; extern char g_strSaveCurent[]; extern char g_strExit[];
extern char g_labelName[]; extern char g_labelFileName[]; extern char g_labelNation[]; extern char g_labelRelation[]; extern char g_labelClass[]; extern char g_labelModel3D[]; extern char g_labelCurrentDialog[]; extern char g_labelShip[]; extern char g_labelSpeechSet[]; extern char g_labelAddress[]; extern char g_labelCharacterIs[]; extern char g_labelOfficerRank[]; extern char g_labelSailing[]; extern char g_labelRepair[]; extern char g_labelCommerce[]; extern char g_labelAccuracy[]; extern char g_labelReload[]; extern char g_labelCoordination[]; extern char g_labelCombat[]; extern char g_labelDefence[]; extern char g_labelBoardRange[];
extern char g_rankNoOfficer[]; extern char g_rankFirstMate[]; extern char g_rankBoatswain[]; extern char g_rankMasterPurser[]; extern char g_rankMasterGunner[]; extern char g_rankSurgeon[]; extern char g_rankCarpenter[];
extern char g_january[]; extern char g_february[]; extern char g_march[]; extern char g_april[]; extern char g_may[]; extern char g_june[]; extern char g_july[]; extern char g_august[]; extern char g_september[]; extern char g_october[]; extern char g_november[]; extern char g_december[];

char * g_menuStrings[3] =
{
    g_strDelete, g_strSaveCurent, g_strExit
};
char * g_fieldLabels[21] =
{
    g_labelName, g_labelFileName, g_labelNation, g_labelRelation,
    g_labelClass, g_labelModel3D, g_labelCurrentDialog, g_labelShip,
    g_labelSpeechSet, g_labelAddress, g_labelCharacterIs, g_labelOfficerRank,
    g_labelSailing, g_labelRepair, g_labelCommerce, g_labelAccuracy,
    g_labelReload, g_labelCoordination, g_labelCombat, g_labelDefence,
    g_labelBoardRange
};
byte g_fieldFlags[21] =
{
    0, 0, 1, 1, 0, 1, 1,
    1, 1, 1, 1, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 0
};
char * g_ranks[7] =
{
    g_rankNoOfficer, g_rankFirstMate, g_rankBoatswain, g_rankMasterPurser,
    g_rankMasterGunner, g_rankSurgeon, g_rankCarpenter
};

char g_strDelete[9] = " Delete ";
char g_strSaveCurent[14] = " Save_curent ";
char g_strExit[7] = " Exit ";
char g_labelName[6] = "name:";
char g_labelFileName[11] = "file name:";
char g_labelNation[8] = "nation:";
char g_labelRelation[10] = "relation:";
char g_labelClass[7] = "class:";
char g_labelModel3D[10] = "3D model:";
char g_labelCurrentDialog[16] = "current dialog:";
char g_labelShip[6] = "ship:";
char g_labelSpeechSet[12] = "speech set:";
char g_labelAddress[9] = "address:";
char g_labelCharacterIs[14] = "character is:";
char g_labelOfficerRank[14] = "officer rank:";
char g_labelSailing[9] = "Sailing:";
char g_labelRepair[8] = "Repair:";
char g_labelCommerce[10] = "Commerce:";
char g_labelAccuracy[10] = "Accuracy:";
char g_labelReload[8] = "Reload:";
char g_labelCoordination[14] = "Coordination:";
char g_labelCombat[8] = "Combat:";
char g_labelDefence[9] = "Defence:";
char g_labelBoardRange[13] = "Board Range:";
char g_rankNoOfficer[16] = "NO_OFFICER_RANK";
char g_rankFirstMate[11] = "FIRST_MATE";
char g_rankBoatswain[10] = "BOATSWAIN";
char g_rankMasterPurser[14] = "MASTER_PURSER";
char g_rankMasterGunner[14] = "MASTER_GUNNER";
char g_rankSurgeon[8] = "SURGEON";
char g_rankCarpenter[10] = "CARPENTER";
char g_strNone[5] = "none";
char g_filterDialogExt[4] = "*.d";
char g_titleDialogs[8] = "dialogs";
char g_filterCff[6] = "*.cff";
char g_groupCharacters[18] = "MODELS\\CHARACTERS";
char g_filterShp[6] = "*.shp";
char g_titleShips[6] = "Ships";
char g_filterAll[4] = "*.*";
char g_titleSpeech[7] = "Speech";
char g_strAddressMaker[14] = "address_maker";
char g_fmtL_addressEvent[2] = "l";
char g_fmtCharacters[14] = "CHARACTERS\\%s";
char g_wsHmenu[9] = "ws_hmenu";
char g_fmtL_menuList[2] = "l";
char g_fmtS_menuRect[2] = "s";
char g_fmtLL_menu[3] = "ll";
char g_formatMenuTitle[9] = " [ %s ] ";
char g_fmtS_menuTitle[2] = "s";
char g_fmtS_menuItem[2] = "s";
char g_wsList_characters[8] = "ws_list";
char g_fmtL_listFlags[2] = "l";
char g_fmtS_listRect[2] = "s";
char g_titleCharactersData[16] = "Characters list";
char g_titleCharactersLen[16] = "Characters list";
char g_fmtS_listTitle[2] = "s";
char g_fmtLL_list[3] = "ll";
char g_patternCharactersMtx[26] = "RESOURCE\\CHARACTERS\\*.mtx";
char g_fmtS_listItemAdd[2] = "s";
char g_fmtS_listItemNext[2] = "s";
char g_wsBackground[14] = "ws_background";
char g_fmtL_bg[2] = "l";
char g_fmtS_bgRect[2] = "s";
char g_fmtString[3] = "%s";
char g_strModel[6] = "model";
char g_wsEditstringLabel[14] = "ws_editstring";
char g_fmtL_label[2] = "l";
char g_fmtS_labelRect[2] = "s";
char g_fmtS_labelText[2] = "s";
char g_fmtL_labelFlags[2] = "l";
char g_wsEditstringValue[14] = "ws_editstring";
char g_fmtL_value[2] = "l";
char g_fmtS_valueRect[2] = "s";
char g_formatAddress[19] = "A:%d on island: %s";
char g_fmtS_valueText[2] = "s";
char g_fmtS_valueMenu[2] = "s";
char g_fmtL_valueFlags[2] = "l";
char g_wsButton[10] = "ws_button";
char g_fmtL_button[2] = "l";
char g_fmtS_buttonRect[2] = "s";
char g_strSetData[4] = "Set";
char g_strSetLen[4] = "Set";
char g_fmtS_buttonText[2] = "s";
char g_fmtLL_button[3] = "ll";
char g_wsList_resource[8] = "ws_list";
char g_fmtL_res[2] = "l";
char g_fmtS_resRect[2] = "s";
char g_fmtS_resTitle[2] = "s";
char g_fmtLL_res[3] = "ll";
char g_formatResourcePath[15] = "RESOURCE\\%s\\%s";
char g_fmtS_resItem[2] = "s";
char g_fmtS_resNext[2] = "s";
char g_wsList_dialogs[8] = "ws_list";
char g_fmtL_dlg[2] = "l";
char g_fmtS_dlgRect[2] = "s";
char g_fmtS_dlgTitle[2] = "s";
char g_fmtLL_dlg[3] = "ll";
char g_patternDialog[24] = "RESOURCE\\DIALOGS\\%s_*.d";
char g_fmtSlgFirst[5] = "%slg";
char g_fmtS_dlgItem1[2] = "s";
char g_fmtSlgNext[5] = "%slg";
char g_fmtS_dlgItem2[2] = "s";
char g_wsList_nations[8] = "ws_list";
char g_fmtL_nations[2] = "l";
char g_fmtS_nationsRect[2] = "s";
char g_titleNationsData[8] = "Nations";
char g_titleNationsLen[8] = "Nations";
char g_fmtS_nationsTitle[2] = "s";
char g_fmtLL_nations[3] = "ll";
char g_pathNationsShow[28] = "resource\\worlds\\nations.idf";
char g_fieldNameNationsShow[5] = "name";
char g_fmtS_nationsItem[2] = "s";
char g_wsList_relations[8] = "ws_list";
char g_fmtL_relations[2] = "l";
char g_fmtS_relationsRect[2] = "s";
char g_titleRelationsData[10] = "Relations";
char g_titleRelationsLen[10] = "Relations";
char g_fmtS_relationsTitle[2] = "s";
char g_fmtLL_relations[3] = "ll";
char g_pathRelationsShow[30] = "resource\\worlds\\relations.idf";
char g_fieldNameRelationsShow[5] = "name";
char g_fmtS_relationsItem[2] = "s";
char g_pathNationsSave[28] = "resource\\worlds\\nations.idf";
char g_nameSaveNation[5] = "name";
char g_pathRelationsSave[30] = "resource\\worlds\\relations.idf";
char g_nameSaveRelation[5] = "name";
char g_strNpcSave[4] = "NPC";
char g_strUndeadNpcSave[11] = "Undead NPC";
char g_formatSaveCharacter[27] = "resource\\characters\\%s.mtx";
char g_formatLoadCharacter[27] = "resource\\characters\\%s.mtx";
char g_pathNationsLoad[28] = "resource\\worlds\\nations.idf";
char g_nameLoadNation[5] = "name";
char g_pathRelationsLoad[30] = "resource\\worlds\\relations.idf";
char g_nameLoadRelation[5] = "name";
char g_intFormatClass[3] = "%d";
char g_intFormatSkill[3] = "%d";
char g_formatAddressLoad[19] = "A:%d on island: %s";
char g_strUndeadNpcLoad[11] = "Undead NPC";
char g_strNpcLoad[4] = "NPC";
char g_strRealPlayerLoad[12] = "Real Palyer";
char g_wsList_types[8] = "ws_list";
char g_fmtL_types[2] = "l";
char g_fmtS_typesRect[2] = "s";
char g_titleTypesData[6] = "Types";
char g_titleTypesLen[6] = "Types";
char g_fmtS_typesTitle[2] = "s";
char g_fmtLL_types[3] = "ll";
char g_strNpcType[4] = "NPC";
char g_fmtStrNpc[3] = "%s";
char g_fmtS_typeItem1[2] = "s";
char g_strRealPlayerType[12] = "Real player";
char g_fmtStrRealPlayer[3] = "%s";
char g_fmtS_typeItem2[2] = "s";
char g_strUndeadType[11] = "Undead NPC";
char g_fmtStrUndead[3] = "%s";
char g_fmtS_typeItem3[2] = "s";
char g_wsList_ranks[8] = "ws_list";
char g_fmtL_ranks[2] = "l";
char g_fmtS_ranksRect[2] = "s";
char g_titleRanksData[6] = "Ranks";
char g_titleRanksLen[6] = "Ranks";
char g_fmtS_ranksTitle[2] = "s";
char g_fmtLL_ranks[3] = "ll";
char g_fmtStrRank[3] = "%s";
char g_fmtS_rankItem[2] = "s";
char * g_months[12] =
{
    g_january, g_february, g_march, g_april,
    g_may, g_june, g_july, g_august,
    g_september, g_october, g_november, g_december
};
char g_january[8] = "January";
char g_february[9] = "February";
char g_march[6] = "March";
char g_april[6] = "April";
char g_may[4] = "May";
char g_june[5] = "June";
char g_july[5] = "July";
char g_august[7] = "August";
char g_september[10] = "September";
char g_october[8] = "October";
char g_november[9] = "November";
char g_december[9] = "December";
char g_dateFormat[17] = "%s %d, %d, %d.%d";

char g_textBuffer[0x104];
CHARACTER_DATA g_characterData;
