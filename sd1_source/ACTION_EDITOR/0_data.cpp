// ACTION_EDITOR module static data in reference address order.
#include "ACTION_EDITOR.h"

char *g_commands[13] = {g_commandClose,   g_commandAdd,        g_commandDelete, g_commandSetFor, g_commandComplete,
                        g_commandDestroy, g_commandPlay,       g_commandLaunch, g_commandCheck,  g_commandAdvance,
                        g_commandOpen,    g_commandMessageBox, g_commandSet};
ACTION_TYPE g_types[26] = {{g_typePersonName, g_typePersonFormat},
                           {g_typeGameName, g_typeGameFormat},
                           {g_typeShipName, g_typeShipFormat},
                           {g_typeItemName, g_typeItemFormat},
                           {g_typeGoodsName, g_typeGoodsFormat},
                           {g_typeRecordName, g_typeRecordFormat},
                           {g_typeQuestName, g_typeQuestFormat},
                           {g_typeLocationName, g_typeLocationFormat},
                           {g_typeExpirienceName, g_typeExpirienceFormat},
                           {g_typeModuleName, g_typeModuleFormat},
                           {g_typeCharacteristicsName, g_typeCharacteristicsFormat},
                           {g_typeFileName, g_typeFileFormat},
                           {g_typeRankName, g_typeRankFormat},
                           {g_typeDialogName, g_typeDialogFormat},
                           {g_typeDLinkName, g_typeDLinkFormat},
                           {g_typeStoryLineName, g_typeStoryLineFormat},
                           {g_typeStringName, g_typeStringFormat},
                           {g_typeInterfaceName, g_typeInterfaceFormat},
                           {g_typePlaysideName, g_typePlaysideFormat},
                           {g_typeModelName, g_typeModelFormat},
                           {g_typeReputationName, g_typeReputationFormat},
                           {g_typeDNodeName, g_typeDNodeFormat},
                           {g_typeStateName, g_typeStateFormat},
                           {g_typeOfficerName, g_typeOfficerFormat},
                           {g_typeOfficerRankName, g_typeOfficerRankFormat},
                           {g_typeEngineMovieName, g_typeEngineMovieFormat}};
ACTION_RESOURCE g_resources[26] = {{g_typePersonDir, g_typePersonFilter},
                                   {g_typeGameDir, g_typeGameFilter},
                                   {g_typeShipDir, g_typeShipFilter},
                                   {g_typeItemDir, g_typeItemFilter},
                                   {g_typeGoodsDir, g_typeGoodsFilter},
                                   {g_typeRecordDir, g_typeRecordFilter},
                                   {g_typeQuestDir, g_typeQuestFilter},
                                   {g_typeLocationDir, g_typeLocationFilter},
                                   {g_typeExpirienceDir, g_typeExpirienceFilter},
                                   {g_typeModuleDir, g_typeModuleFilter},
                                   {g_typeCharacteristicsDir, g_typeCharacteristicsFilter},
                                   {g_typeFileDir, g_typeFileFilter},
                                   {g_typeRankDir, g_typeRankFilter},
                                   {g_typeDialogDir, g_typeDialogFilter},
                                   {g_typeDLinkDir, g_typeDLinkFilter},
                                   {g_typeStoryLineDir, g_typeStoryLineFilter},
                                   {g_typeStringDir, g_typeStringFilter},
                                   {g_typeInterfaceDir, g_typeInterfaceFilter},
                                   {g_typePlaysideDir, g_typePlaysideFilter},
                                   {g_typeModelDir, g_typeModelFilter},
                                   {g_typeReputationDir, g_typeReputationFilter},
                                   {g_typeDNodeDir, g_typeDNodeFilter},
                                   {g_typeStateDir, g_typeStateFilter},
                                   {g_typeOfficerDir, g_typeOfficerFilter},
                                   {g_typeOfficerRankDir, g_typeOfficerRankFilter},
                                   {g_typeEngineMovieDir, g_typeEngineMovieFilter}};
char g_commandClose[6] = "CLOSE";
char g_commandAdd[4] = "ADD";
char g_commandDelete[7] = "DELETE";
char g_commandSetFor[8] = "SET FOR";
char g_commandComplete[9] = "COMPLETE";
char g_commandDestroy[8] = "DESTROY";
char g_commandPlay[5] = "PLAY";
char g_commandLaunch[7] = "LAUNCH";
char g_commandCheck[6] = "CHECK";
char g_commandAdvance[8] = "ADVANCE";
char g_commandOpen[5] = "OPEN";
char g_commandMessageBox[12] = "MESSAGE BOX";
char g_commandSet[4] = "SET";
char g_typePersonName[7] = "Person";
char g_typePersonFormat[2] = "s";
char g_typeGameName[5] = "Game";
char g_typeGameFormat[2] = "s";
char g_typeShipName[5] = "Ship";
char g_typeShipFormat[2] = "s";
char g_typeItemName[5] = "Item";
char g_typeItemFormat[3] = "sl";
char g_typeGoodsName[6] = "Goods";
char g_typeGoodsFormat[3] = "sl";
char g_typeRecordName[7] = "Record";
char g_typeRecordFormat[2] = "s";
char g_typeQuestName[6] = "Quest";
char g_typeQuestFormat[2] = "s";
char g_typeLocationName[9] = "Location";
char g_typeLocationFormat[2] = "a";
char g_typeExpirienceName[11] = "Expirience";
char g_typeExpirienceFormat[2] = "l";
char g_typeModuleName[7] = "Module";
char g_typeModuleFormat[2] = "s";
char g_typeCharacteristicsName[16] = "Characteristics";
char g_typeCharacteristicsFormat[2] = "s";
char g_typeFileName[5] = "File";
char g_typeFileFormat[2] = "s";
char g_typeRankName[5] = "Rank";
char g_typeRankFormat[2] = "l";
char g_typeDialogName[7] = "Dialog";
char g_typeDialogFormat[2] = "s";
char g_typeDLinkName[6] = "DLink";
char g_typeDLinkFormat[2] = "s";
char g_typeStoryLineName[11] = "Story line";
char g_typeStoryLineFormat[2] = "s";
char g_typeStringName[7] = "String";
char g_typeStringFormat[2] = "s";
char g_typeInterfaceName[10] = "Interface";
char g_typeInterfaceFormat[2] = "s";
char g_typePlaysideName[9] = "Playside";
char g_typePlaysideFormat[2] = "s";
char g_typeModelName[6] = "Model";
char g_typeModelFormat[2] = "s";
char g_typeReputationName[11] = "Reputation";
char g_typeReputationFormat[2] = "l";
char g_typeDNodeName[6] = "DNode";
char g_typeDNodeFormat[2] = "s";
char g_typeStateName[6] = "State";
char g_typeStateFormat[2] = "l";
char g_typeOfficerName[8] = "Officer";
char g_typeOfficerFormat[2] = "s";
char g_typeOfficerRankName[13] = "Officer Rank";
char g_typeOfficerRankFormat[2] = "l";
char g_typeEngineMovieName[13] = "Engine movie";
char g_typeEngineMovieFormat[2] = "s";
char g_typePersonDir[20] = "RESOURCE\\CHARACTERS";
char g_typePersonFilter[6] = "*.mtx";
char g_typeGameDir[5] = "null";
char g_typeGameFilter[4] = "*.*";
char g_typeShipDir[15] = "RESOURCE\\SHIPS";
char g_typeShipFilter[6] = "*.shp";
char g_typeItemDir[5] = "null";
char g_typeItemFilter[4] = "*.*";
char g_typeGoodsDir[5] = "null";
char g_typeGoodsFilter[4] = "*.*";
char g_typeRecordDir[25] = "RESOURCE\\DIALOGS\\RECORDS";
char g_typeRecordFilter[6] = "*.rcd";
char g_typeQuestDir[5] = "null";
char g_typeQuestFilter[4] = "*.*";
char g_typeLocationDir[5] = "null";
char g_typeLocationFilter[4] = "*.*";
char g_typeExpirienceDir[5] = "null";
char g_typeExpirienceFilter[4] = "*.*";
char g_typeModuleDir[8] = "MODULES";
char g_typeModuleFilter[6] = "*.dll";
char g_typeCharacteristicsDir[5] = "null";
char g_typeCharacteristicsFilter[4] = "*.*";
char g_typeFileDir[5] = "null";
char g_typeFileFilter[4] = "*.*";
char g_typeRankDir[5] = "null";
char g_typeRankFilter[4] = "*.*";
char g_typeDialogDir[17] = "RESOURCE\\DIALOGS";
char g_typeDialogFilter[6] = "*.dlg";
char g_typeDLinkDir[5] = "null";
char g_typeDLinkFilter[4] = "*.*";
char g_typeStoryLineDir[17] = "RESOURCE\\QUESTS\\";
char g_typeStoryLineFilter[5] = "*.ql";
char g_typeStringDir[5] = "null";
char g_typeStringFilter[4] = "*.*";
char g_typeInterfaceDir[8] = "MODULES";
char g_typeInterfaceFilter[6] = "*.dll";
char g_typePlaysideDir[5] = "null";
char g_typePlaysideFilter[4] = "*.*";
char g_typeModelDir[27] = "RESOURCE\\MODELS\\CHARACTERS";
char g_typeModelFilter[6] = "*.cff";
char g_typeReputationDir[5] = "null";
char g_typeReputationFilter[4] = "*.*";
char g_typeDNodeDir[5] = "null";
char g_typeDNodeFilter[4] = "*.*";
char g_typeStateDir[5] = "null";
char g_typeStateFilter[4] = "*.*";
char g_typeOfficerDir[20] = "RESOURCE\\CHARACTERS";
char g_typeOfficerFilter[6] = "*.mtx";
char g_typeOfficerRankDir[5] = "null";
char g_typeOfficerRankFilter[4] = "*.*";
char g_typeEngineMovieDir[14] = "RESOURCE\\DESC";
char g_typeEngineMovieFilter[6] = "*.ani";
char *g_menuStrings[4] = {g_menuDeleteLabel, g_menuSaveLabel, g_menuNewLabel, g_menuExitLabel};
char g_menuDeleteLabel[9] = " Delete ";
char g_menuSaveLabel[7] = " Save ";
char g_menuNewLabel[6] = " New ";
char g_menuExitLabel[7] = " Exit ";
char g_defaultActionName[5] = "none";
char g_actionFilterInitial[6] = "*.act";
char g_actionDirInitial[17] = "RESOURCE\\ACTIONS";
char g_actionFilterReload[6] = "*.act";
char g_actionDirReload[17] = "RESOURCE\\ACTIONS";
char g_addressMakerType[14] = "address_maker";
char g_addressMakerEventFormat[2] = "l";
char g_menuWidgetType[9] = "ws_hmenu";
char g_menuFlagsFormat[2] = "l";
char g_menuRectFormat[2] = "s";
char g_menuCallbackFormat[3] = "ll";
char g_statusFormat[9] = " [ %s ] ";
char g_statusStringFormat[2] = "s";
char g_menuStringFormat[2] = "s";
char g_actionListWidgetType[8] = "ws_list";
char g_actionListFlagsFormat[2] = "l";
char g_actionListRectFormat[2] = "s";
char g_actionListDirFormat[2] = "s";
char g_actionListCallbackFormat[3] = "ll";
char g_searchPathFormat[6] = "%s\\%s";
char g_actionListItemFormat[2] = "s";
char g_actionListItemNextFormat[2] = "s";
char g_nameEditWidgetType[14] = "ws_editstring";
char g_nameEditFlagsFormat[2] = "l";
char g_nameEditRectFormat[2] = "s";
char g_nameEditEnabledFormat[2] = "l";
char g_nameEditCallbackFormat[3] = "ll";
char g_actionPathFormatCreate[20] = "RESOURCE\\ACTIONS\\%s";
char g_contentListWidgetType[8] = "ws_list";
char g_contentListFlagsFormat[2] = "l";
char g_contentListRectFormat[2] = "s";
char g_contentListLabelArg[20] = "Action File Content";
char g_contentListLabel[20] = "Action File Content";
char g_contentListLabelFormat[2] = "s";
char g_contentListCallbackFormat[3] = "ll";
char g_actionPathFormatRead[20] = "RESOURCE\\ACTIONS\\%s";
char g_contentItemFormat[2] = "s";
char g_actionPathFormatLoad[20] = "RESOURCE\\ACTIONS\\%s";
char g_commandsListWidgetType[8] = "ws_list";
char g_commandsListFlagsFormat[2] = "l";
char g_commandsListRectFormat[2] = "s";
char g_commandsListTitleArg[9] = "Commands";
char g_commandsListTitle[9] = "Commands";
char g_commandsListTitleFormat[2] = "s";
char g_commandsListCallbackFormat[3] = "ll";
char g_commandsListItemFormat[2] = "s";
char g_objectsListWidgetType[8] = "ws_list";
char g_objectsListFlagsFormat[2] = "l";
char g_objectsListRectFormat[2] = "s";
char g_objectsListTitleArg[7] = "Object";
char g_objectsListTitle[7] = "Object";
char g_objectsListTitleFormat[2] = "s";
char g_objectsListCallbackFormat[3] = "ll";
char g_objectsListItemFormat[2] = "s";
char g_actionReadyText[16] = "Action is ready";
char g_objectsReadyItemFormat[2] = "s";
char g_noCommandsText[12] = "No commands";
char g_commandNameFormat[4] = "%s ";
char g_actionTypeNameFormat[4] = "%s ";
char g_areaTextFormat[10] = "A%d on %s";
char g_quotedStringFormat[6] = "'%s' ";
char g_integerFormat[4] = "%d ";
char g_nextActionTypeFormat[4] = "%s ";
char g_wizardEditWidgetType[14] = "ws_editstring";
char g_wizardEditFlagsFormat[2] = "l";
char g_wizardEditRectFormat[2] = "s";
char g_wizardTitleArg[14] = "Action Wizard";
char g_wizardTitle[14] = "Action Wizard";
char g_wizardTitleFormat[2] = "s";
char g_wizardCallbackFormat[3] = "ll";
char g_wizardTextFormat[2] = "s";
char g_statesListWidgetType[8] = "ws_list";
char g_statesListFlagsFormat[2] = "l";
char g_statesListRectFormat[2] = "s";
char g_statesListTitleArg[7] = "States";
char g_statesListTitle[7] = "States";
char g_statesListTitleFormat[2] = "s";
char g_statesListCallbackFormat[3] = "ll";
char g_statesNoLabelArg[3] = "No";
char g_statesNoLabel[3] = "No";
char g_statesNoItemFormat[2] = "s";
char g_statesYesLabelArg[4] = "Yes";
char g_statesYesLabel[4] = "Yes";
char g_statesYesItemFormat[2] = "s";
char g_itemsListWidgetType[8] = "ws_list";
char g_itemsListFlagsFormat[2] = "l";
char g_itemsListRectFormat[2] = "s";
char g_itemsListTitleArg[6] = "Items";
char g_itemsListTitle[6] = "Items";
char g_itemsListTitleFormat[2] = "s";
char g_itemsListCallbackFormat[3] = "ll";
char g_itemsIdfPath[26] = "resource\\worlds\\items.idf";
char g_itemNameKey[5] = "name";
char g_itemsListItemFormat[2] = "s";
char g_dialogsListWidgetType[8] = "ws_list";
char g_dialogsListFlagsFormat[2] = "l";
char g_dialogsListRectFormat[2] = "s";
char g_dialogsListTitleArg[8] = "DIALOGS";
char g_dialogsListTitle[8] = "DIALOGS";
char g_dialogsListTitleFormat[2] = "s";
char g_dialogsListCallbackFormat[3] = "ll";
char g_dialogFilter[6] = "*.dlg";
char g_dialogFilterArg[6] = "*.dlg";
char g_dialogPathFormat[23] = "RESOURCE\\DIALOGS\\%s\\%s";
char g_dialogsListItemFormat[2] = "s";
char g_dialogsListItemNextFormat[2] = "s";
char g_questsListWidgetType[8] = "ws_list";
char g_questsListFlagsFormat[2] = "l";
char g_questsListRectFormat[2] = "s";
char g_questsListTitleArg[7] = "QUESTS";
char g_questsListTitle[7] = "QUESTS";
char g_questsListTitleFormat[2] = "s";
char g_questsListCallbackFormat[3] = "ll";
char g_questsDir[16] = "resource\\quests";
char g_questsListItemFormat[2] = "s";
char g_dialogNodesListWidgetType[8] = "ws_list";
char g_dialogNodesListFlagsFormat[2] = "l";
char g_dialogNodesListRectFormat[2] = "s";
char g_dialogNodesListTitleArg[13] = "DIALOG NODES";
char g_dialogNodesListTitle[13] = "DIALOG NODES";
char g_dialogNodesListTitleFormat[2] = "s";
char g_dialogNodesListCallbackFormat[3] = "ll";
char g_dialogNodesPathFormat[23] = "RESOURCE\\DIALOGS\\%s\\%s";
char g_dialogNodesListItemFormat[2] = "s";
char g_dialogLinksListWidgetType[8] = "ws_list";
char g_dialogLinksListFlagsFormat[2] = "l";
char g_dialogLinksListRectFormat[2] = "s";
char g_dialogLinksListTitleArg[13] = "DIALOG LINKS";
char g_dialogLinksListTitle[13] = "DIALOG LINKS";
char g_dialogLinksListTitleFormat[2] = "s";
char g_dialogLinksListCallbackFormat[3] = "ll";
char g_dialogLinksPathFormat[23] = "RESOURCE\\DIALOGS\\%s\\%s";
char g_dialogLinksListItemFormat[2] = "s";
char g_goodsListWidgetType[8] = "ws_list";
char g_goodsListFlagsFormat[2] = "l";
char g_goodsListRectFormat[2] = "s";
char g_goodsListTitleArg[6] = "Goods";
char g_goodsListTitle[6] = "Goods";
char g_goodsListTitleFormat[2] = "s";
char g_goodsListCallbackFormat[3] = "ll";
char g_goodsIdfPath[26] = "resource\\worlds\\goods.idf";
char g_goodsNameKey[5] = "name";
char g_goodsListItemFormat[2] = "s";
char g_actionPathFormatSave[20] = "RESOURCE\\ACTIONS\\%s";
char g_actionPathFormatDelete[20] = "RESOURCE\\ACTIONS\\%s";
char g_fieldEditWidgetType[14] = "ws_editstring";
char g_fieldEditFlagsFormat[2] = "l";
char g_fieldEditRectFormat[2] = "s";
char g_fieldEditEnabledFormat[2] = "l";
char g_fieldEditCallbackFormat[3] = "ll";
char g_pathJoinFormatUnused1[6] = "%s\\%s";
char g_questPathFormatOpen[6] = "%s\\%s";
char g_questPathFormatHeader[6] = "%s\\%s";
char g_pathJoinFormatUnused2[6] = "%s\\%s";
char g_pathJoinFormatUnused3[6] = "%s\\%s";
char g_pathJoinFormatUnused4[6] = "%s\\%s";
char g_pathJoinFormatUnused5[6] = "%s\\%s";
char g_questPathFormatLoad[6] = "%s\\%s";
