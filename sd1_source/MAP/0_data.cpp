// Module data for MAP, extracted from the reference image.
#include <windows.h>
#include "api2d.h"
#include "MAP.h"
#include "MAP_data.h"

// ref 0x1001b14c
char g_logCMainMapCtor[21] = "CMainMap::CMainMap()";
// ref 0x1001b164
char g_logSaveAllFiles[30] = "void CMainMap::SaveAllFiles()";
// ref 0x1001b184
char g_logCMainMapDtor[22] = "CMainMap::~CMainMap()";
// ref 0x1001b19c
char g_logLoadFlags[27] = "void CMainMap::LoadFlags()";
// ref 0x1001b1b8
char g_logInit[22] = "void CMainMap::Init()";
// ref 0x1001b1d0
char g_logUpdateIslandsLayer[36] = "void CMainMap::UpdateIslandsLayer()";
// ref 0x1001b1f4
char g_logLoadPatterns[30] = "void CMainMap::LoadPatterns()";
// ref 0x1001b214
char g_logLoadMessages[30] = "void CMainMap::LoadMessages()";
// ref 0x1001b234
char g_logLoadSprites[29] = "void CMainMap::LoadSprites()";
// ref 0x1001b254
char g_logLoadIslands[29] = "void CMainMap::LoadIslands()";
// ref 0x1001b274
char g_logLoadAnchors[29] = "void CMainMap::LoadAnchors()";
// ref 0x1001b294
char g_logShowIslandCell[70] = "BOOL CMainMap::ShowIslandCell(long x, long y, long flag, long sprite)";
// ref 0x1001b2dc
char g_logShowCell[64] = "BOOL CMainMap::ShowCell(long x, long y, long flag, long sprite)";
// ref 0x1001b31c
char g_logStart[23] = "void CMainMap::Start()";
// ref 0x1001b334
char g_logStop[22] = "BOOL CMainMap::Stop()";
// ref 0x1001b34c
char g_logRealize[25] = "BOOL CMainMap::Realize()";
// ref 0x1001b368
char g_logCheckCell[36] = "void CMainMap::CheckCell(long CELL)";
// ref 0x1001b38c
char g_logWaitForTime[44] = "void CMainMap::WaitForTime(DWORD DeltaTime)";
// ref 0x1001b3b8
char g_logStartNewSector[43] = "void CMainMap::StartNewSector(long island)";
// ref 0x1001b3e4
char g_logStartNewSectorNoApi[56] = "CMainMap::StartNewSector(long island); api_core == NULL";
// ref 0x1001b41c
char g_logGetNationFromLayer[95] =
    "long CMainMap::GetNationFromLayer(long layer, long x, long z, long near_island, long *pattern)";
// ref 0x1001b47c
char g_logGetShipTypeByClassRange[74] = "long CMainMap::GetShipType(BOOL merchant, long min_class, long max_class)";
// ref 0x1001b4c8
char g_logGetShipTypeByClass[59] = "long CMainMap::GetShipType(BOOL merchant, long class_code)";
// ref 0x1001b504
char g_logProcessPattern[69] = "long CMainMap::ProcessPattern(long idx, long _nation, long _pattern)";
// ref 0x1001b54c
char g_logCalculateOurEnemyHP[65] = "void CMainMap::CalculateOurEnemyHP(long *our_hp, long *enemy_hp)";
// ref 0x1001b590
char g_logIsEnemy[51] = "BOOL CMainMap::isEnemy(long nation1, long nation2)";
// ref 0x1001b5c4
char g_logGetWar[107] =
    "BOOL CMainMap::GetWar(long exist_layer, long x, long y, long first_nation, long near_island, long *nation)";
// ref 0x1001b630
char g_logMapSailAndEvent[66] = "void CMainMap::MapSailAndEvent(DWORD DeltaTime, float x, float z)";
// ref 0x1001b674
char g_logOpenIslandByName[62] = "void CMainMap::OpenIsland(char *_NewIslandName,BOOL set_ship)";
// ref 0x1001b6b4
char g_logOpenIslandByIndex[45] = "void CMainMap::OpenIsland(long i, long cell)";
// ref 0x1001b6e4
char g_logExecute[40] = "BOOL CMainMap::Execute(DWORD DeltaTime)";
// ref 0x1001b70c
char g_logProcessMessageData[45] = "BOOL CMainMap::ProcessMessage(LPBYTE pMData)";
// ref 0x1001b73c
char g_logGoGoGo[24] = "void CMainMap::GoGoGo()";
// ref 0x1001b754
char g_logProcessMessage[68] = "BOOL CMainMap::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)";
// ref 0x1001b798
char g_logDrawIslands[29] = "void CMainMap::DrawIslands()";
// ref 0x1001b7b8
char g_logDrawAnchors[29] = "void CMainMap::DrawAnchors()";
// ref 0x1001b7d8
char g_logDrawIslandsFlags[34] = "void CMainMap::DrawIslandsFlags()";
// ref 0x1001b7fc
char g_logSetMessages[61] = "void CMainMap::SetMessages(BOOL flag,long message,char *txt)";
// ref 0x1001b83c
char g_logSetReputationMessage[38] = "long CMainMap::SetReputationMessage()";
// ref 0x1001b864
char g_logTryBuntInSea[30] = "void CMainMap::TryBuntInSea()";
// ref 0x1001b884
char g_logTryBunt[25] = "void CMainMap::TryBunt()";
// ref 0x1001b8a0
char g_logProcessButtonYes[34] = "void CMainMap::ProcessButtonYes()";
// ref 0x1001b8c4
char g_logPressExit[27] = "void CMainMap::PressExit()";
// ref 0x1001b8e0
char g_logButtonCallback[54] = "void CMainMap::ButtonCallback(CButton *b, char *Temp)";
// ref 0x1001b918
char g_logEditCallback[50] = "void CMainMap::EditCallback(CEdit *e, char *Temp)";
// ref 0x1001b94c
char g_logEditMessagesCallback[58] = "void CMainMap::EditMessagesCallback(CEdit *e, char *Temp)";
// ref 0x1001b988
char g_logEditAnchorCallback[56] = "void CMainMap::EditAnchorCallback(CEdit *e, char *Temp)";
// ref 0x1001b9c0
char g_logSail2Island[40] = "BOOL CMainMap::Sail2Island(long island)";
// ref 0x1001b9e8
char g_logEditIslandCallback[56] = "void CMainMap::EditIslandCallback(CEdit *e, char *Temp)";
// ref 0x1001ba20
double g_angleThreeHalfPi = 4.7123889803846897;
// ref 0x1001ba28
double g_angleHalfPi = 1.5707963267948966;
// ref 0x1001ba30
double g_anglePi = 3.1415926535897931;
// ref 0x1001ba38
float g_zeroFloat = 0.0f;
// ref 0x1001ba8c
float g_designHalfWidth = 400.0f;
// ref 0x1001ba90
float g_half = 0.5f;
// ref 0x1001ba94
float g_designHalfHeight = 300.0f;
// ref 0x1001ba98
float g_messageHeightScale = 0.00130208337f;
// ref 0x1001ba9c
float g_messageWidthScale = 0.0009765625f;
// ref 0x1001baa0
float g_repairTimeFactor = 1.5f;
// ref 0x1001baa4
float g_oneFloat = 1.0f;
// ref 0x1001baa8
float g_cellGridScale = 0.0166666675f;
// ref 0x1001baac
float g_negCellGridScale = -0.0166666675f;
// ref 0x1001bab0
float g_anchorTimeRate = 192.0f;
// ref 0x1001bab4
float g_anchorTimeStep = 0.0250000004f;
// ref 0x1001bab8
float g_deltaTimeFactor = 0.0500000007f;
// ref 0x1001babc
float g_minEnemyHpRatio = 0.666666687f;
// ref 0x1001bac0
float g_enemyStrongHpRatio = 0.588235259f;
// ref 0x1001bac4
float g_encounterIntervalBase = 2000.0f;
// ref 0x1001bac8
float g_encounterEpsilon = 0.00999999978f;
// ref 0x1001bacc
float g_cellCenterOffset = 0.400000006f;
// ref 0x1001bad0
float g_shipCenterOffset = 20.0f;
// ref 0x1001bad4
float g_sailingTimeRate = 96000.0f;
// ref 0x1001bad8
char g_logMapInit[24] = "MAP::Init(void * __API)";
// ref 0x1001bb14
float g_uiBaseScaleY = 0.00166666671f;
// ref 0x1001bb18
float g_uiBaseScaleX = 0.00124999997f;
// ref 0x1001bb1c
float g_unk_1bb1c = 0.100000001f;
// ref 0x1001bb20
float g_unk_1bb20 = 4.17232506e-08f;
// ref 0x1001bb24
float g_unk_1bb24 = 1.89999998f;
// ref 0x1001bb28
float g_unk_1bb28 = 22.0f;
// ref 0x1001bbac
float g_unk_1bbac = 40.0f;
// ref 0x1001bbb0
float g_screenBaseHeight = 600.0f;
// ref 0x1001bbb4
float g_screenRoundBias = 0.300000012f;
// ref 0x1001bbb8
float g_screenBaseWidth = 800.0f;
// ref 0x1001e040
int g_mapWidth = 240;
// ref 0x1001e044
int g_mapHeight = 240;
// ref 0x1001e048
int g_mapCellWidth = 16;
// ref 0x1001e04c
int g_mapCellHeight = 16;
// ref 0x1001e050
int g_whiteMessagesTexture = -1;
// ref 0x1001e054
int g_mapMessageTexture2 = -1;
// ref 0x1001e058
int g_lastClickTick = 1000;
// ref 0x1001e05c
int g_lastMessageValue = -1;
// ref 0x1001e060
int g_unk_1e060 = 0;
// ref 0x1001e080
char g_monthTable[12][32] = {"January", "February", "March",     "April",   "May",      "June",
                             "July",    "August",   "September", "October", "November", "December"};
// ref 0x1001e200
int g_firstMovePending = 1;
// ref 0x1001e204
int g_unk_1e204 = 97;
// ref 0x1001e208
char g_errorPath[14] = "c:\\errors.err";
// ref 0x1001e218
char g_unk_1e218[3] = "%s";
// ref 0x1001e21c
char g_mapDataWriteMode[4] = "w+b";
// ref 0x1001e220
char g_mapDataPath[28] = "RESOURCE\\IMAGES\\MAP\\map.dat";
// ref 0x1001e23c
char g_saveAllFilesErrorCaption[6] = "Error";
// ref 0x1001e244
char g_saveAllFilesPixelLockErrorText[21] = "Destructor DST<10000";
// ref 0x1001e25c
char g_mapParamPath[26] = "RESOURCE\\INI\\mapparam.ini";
// ref 0x1001e278
char g_islandActiveListFormat[6] = "%s%d,";
// ref 0x1001e280
char g_islandsSectionKey[8] = "islands";
// ref 0x1001e288
char g_islandsSection[8] = "Islands";
// ref 0x1001e290
char g_pointWriteFormat[10] = "%.2f,%.2f";
// ref 0x1001e29c
char g_pointWriteKey[4] = "pnt";
// ref 0x1001e2a0
char g_commonSectionPointWrite[7] = "Common";
// ref 0x1001e2a8
char g_mapShiftWriteFormat[10] = "%.2f,%.2f";
// ref 0x1001e2b4
char g_mapShiftWriteKey[10] = "map_shift";
// ref 0x1001e2c0
char g_commonSectionShiftWrite[7] = "Common";
// ref 0x1001e2c8
char g_firstStartWriteFormat[3] = "%d";
// ref 0x1001e2cc
char g_firstStartWriteKey[12] = "first_start";
// ref 0x1001e2d8
char g_commonSectionFirstStartWrite[7] = "Common";
// ref 0x1001e2e0
char g_crewAngryWriteFormat[3] = "%d";
// ref 0x1001e2e4
char g_crewAngryWriteKey[25] = "crew_angry_event_message";
// ref 0x1001e300
char g_commonSectionCrewAngryWrite[7] = "Common";
// ref 0x1001e308
char g_spriteKeyFormat[9] = "sprite%d";
// ref 0x1001e314
char g_spritesSectionRead[8] = "Sprites";
// ref 0x1001e31c
char g_unk_1e31c[2] = ",";
// ref 0x1001e320
char g_spriteValueFormat[6] = "%d,%s";
// ref 0x1001e328
char g_spritesSectionWrite[8] = "Sprites";
// ref 0x1001e330
char g_flagTexturePathFormat[20] = "flags\\gerb%d-%d.tga";
// ref 0x1001e344
char g_backgroundKey[11] = "background";
// ref 0x1001e350
char g_mainMapSectionBackground[8] = "MainMap";
// ref 0x1001e358
char g_titleKeyFormat[8] = "title%d";
// ref 0x1001e360
char g_mainMapSectionTitles[8] = "MainMap";
// ref 0x1001e368
char g_frameKey[7] = "ramka0";
// ref 0x1001e370
char g_mainMapSectionFrame[8] = "MainMap";
// ref 0x1001e378
char g_cursorsKey[8] = "cursors";
// ref 0x1001e380
char g_mainMapSectionCursors[8] = "MainMap";
// ref 0x1001e388
char g_cursorTextureFormat[9] = "%s%d.tga";
// ref 0x1001e394
char g_anchorTextureFile[10] = "yakor.tga";
// ref 0x1001e3a0
char g_mapCloseTextureFile[14] = "map_close.tga";
// ref 0x1001e3b0
char g_texturePrefixFormat[6] = "%s%s\\";
// ref 0x1001e3b8
char g_mapOpenTextureFile[13] = "map_open.tga";
// ref 0x1001e3c8
char g_mapRectKey[9] = "map_rect";
// ref 0x1001e3d4
char g_mainMapSectionMapRect[8] = "MainMap";
// ref 0x1001e3dc
char g_mapPosKey[8] = "map_pos";
// ref 0x1001e3e4
char g_mainMapSectionMapPos[8] = "MainMap";
// ref 0x1001e3ec
char g_maskBlackTextureFile[15] = "mask_black.tga";
// ref 0x1001e3fc
char g_maskBlackIslandTextureFile[22] = "mask_black_island.tga";
// ref 0x1001e414
char g_mapCellSizeFormat[6] = "%d,%d";
// ref 0x1001e41c
char g_mapCellSizeKey[7] = "D_CELL";
// ref 0x1001e424
char g_mainMapSectionCellSize[8] = "MainMap";
// ref 0x1001e42c
char g_shipTextureFile[9] = "ship.tga";
// ref 0x1001e438
char g_islandUpKey[12] = "lb_IslandUp";
// ref 0x1001e444
char g_mainMapSectionIslandUp[8] = "MainMap";
// ref 0x1001e44c
char g_islandDownKey[14] = "lb_IslandDown";
// ref 0x1001e45c
char g_mainMapSectionIslandDown[8] = "MainMap";
// ref 0x1001e464
char g_exitButtonKey[8] = "lb_Exit";
// ref 0x1001e46c
char g_mainMapSectionExit[8] = "MainMap";
// ref 0x1001e474
char g_menuButtonKey[8] = "lb_Menu";
// ref 0x1001e47c
char g_mainMapSectionMenu[8] = "MainMap";
// ref 0x1001e484
char g_navigationsButtonKey[15] = "lb_Navigations";
// ref 0x1001e494
char g_mainMapSectionNavigations[8] = "MainMap";
// ref 0x1001e49c
char g_setAnchorButtonKey[13] = "lb_SetAnchor";
// ref 0x1001e4ac
char g_mainMapSectionSetAnchor[8] = "MainMap";
// ref 0x1001e4b4
char g_editDescKey[9] = "EditDesc";
// ref 0x1001e4c0
char g_mainMapSectionEditDesc[8] = "MainMap";
// ref 0x1001e4c8
char g_editTimeKey[9] = "EditTime";
// ref 0x1001e4d4
char g_mainMapSectionEditTime[8] = "MainMap";
// ref 0x1001e4dc
char g_editIslandKey[11] = "EditIsland";
// ref 0x1001e4e8
char g_mainMapSectionEditIsland[8] = "MainMap";
// ref 0x1001e4f0
char g_editAnchorKey[11] = "EditAnchor";
// ref 0x1001e4fc
char g_mainMapSectionEditAnchor[8] = "MainMap";
// ref 0x1001e504
char g_scrollIslandsKey[15] = "scroll_islands";
// ref 0x1001e514
char g_mainMapSectionScrollIslands[8] = "MainMap";
// ref 0x1001e51c
char g_editMessagesKey[13] = "EditMessages";
// ref 0x1001e52c
char g_mainMapSectionEditMessages[8] = "MainMap";
// ref 0x1001e534
char g_okButtonKey[6] = "lb_Ok";
// ref 0x1001e53c
char g_mainMapSectionOk[8] = "MainMap";
// ref 0x1001e544
char g_yesButtonKey[7] = "lb_Yes";
// ref 0x1001e54c
char g_mainMapSectionYes[8] = "MainMap";
// ref 0x1001e554
char g_noButtonKey[6] = "lb_No";
// ref 0x1001e55c
char g_mainMapSectionNo[8] = "MainMap";
// ref 0x1001e564
char g_yes1ButtonKey[8] = "lb_Yes1";
// ref 0x1001e56c
char g_mainMapSectionYes1[8] = "MainMap";
// ref 0x1001e574
char g_no1ButtonKey[7] = "lb_No1";
// ref 0x1001e57c
char g_mainMapSectionNo1[8] = "MainMap";
// ref 0x1001e584
char g_continueButtonKey[12] = "lb_Continue";
// ref 0x1001e590
char g_mainMapSectionContinue[8] = "MainMap";
// ref 0x1001e598
char g_sail2IslandButtonKey[15] = "lb_Sail2Island";
// ref 0x1001e5a8
char g_mainMapSectionSail2Island[8] = "MainMap";
// ref 0x1001e5b0
char g_armadaLabelTemplate[14] = "#t_MapArmada#";
// ref 0x1001e5c0
char g_fleetLabelTemplate[13] = "#t_MapFleet#";
// ref 0x1001e5d0
char g_whiteMessagesTextureFile[19] = "white_messages.tga";
// ref 0x1001e5e4
char g_messageSpriteKey[19] = "map_message_sprite";
// ref 0x1001e5f8
char g_mainMapSectionMessageSprite[8] = "MainMap";
// ref 0x1001e600
char g_mapDataReadMode[3] = "rb";
// ref 0x1001e604
char g_mapDataReadPath[28] = "RESOURCE\\IMAGES\\MAP\\map.dat";
// ref 0x1001e620
char g_mapInitErrorCaption[6] = "Error";
// ref 0x1001e628
char g_mapOpenLockErrorText[58] = "Init (DWORD*)_API_2D->SpriteLock(map_open) return < 10000";
// ref 0x1001e664
char g_repairHullStartedKey[14] = "t_HullStarted";
// ref 0x1001e674
char g_repairRigStartedKey[13] = "t_RigStarted";
// ref 0x1001e684
char g_repairCannotPlanksKey[19] = "t_CantRepairPlanks";
// ref 0x1001e698
char g_repairCannotSailclothKey[22] = "t_CantRepairSailcloth";
// ref 0x1001e6b0
char g_repairCannotDamagesKey[20] = "t_CantRepairDamages";
// ref 0x1001e6c4
char g_repairCannotSkillKey[18] = "t_CantRepairSkill";
// ref 0x1001e6d8
char g_mapParamPathPatterns[26] = "RESOURCE\\INI\\mapparam.ini";
// ref 0x1001e6f4
char g_patternKeyFormat[10] = "pattern%d";
// ref 0x1001e700
char g_mapPatternsSection[12] = "MapPatterns";
// ref 0x1001e70c
char g_patternInfoFormat[18] = "%d,%d,%d,%d,%d,%d";
// ref 0x1001e720
char g_nationPatternSectionFormat[10] = "Pattern%s";
// ref 0x1001e72c
char g_patternRowKeyFormat[6] = "map%d";
// ref 0x1001e734
char g_patternRowDelim[2] = ",";
// ref 0x1001e738
char g_patternCellFormat[3] = "%d";
// ref 0x1001e73c
char g_patternSizeFormat[6] = "%d,%d";
// ref 0x1001e744
char g_patternSizeKey[5] = "dxdy";
// ref 0x1001e74c
char g_patternIslandSizeSection[14] = "PatternIsland";
// ref 0x1001e75c
char g_patternIslandRowKeyFormat[6] = "map%d";
// ref 0x1001e764
char g_patternIslandSection[14] = "PatternIsland";
// ref 0x1001e774
char g_patternIslandDelim[2] = ",";
// ref 0x1001e778
char g_patternIslandCellFormat[3] = "%d";
// ref 0x1001e77c
char g_mapParamPathMessages[26] = "RESOURCE\\INI\\mapparam.ini";
// ref 0x1001e798
char g_firstStartLoadFormat[3] = "%d";
// ref 0x1001e79c
char g_firstStartLoadKey[12] = "first_start";
// ref 0x1001e7a8
char g_commonSectionFirstStartLoad[7] = "Common";
// ref 0x1001e7b0
char g_messageCountFormat[3] = "%d";
// ref 0x1001e7b4
char g_numMessagesKey[12] = "nummessages";
// ref 0x1001e7c0
char g_messagesSectionRead[9] = "Messages";
// ref 0x1001e7cc
char g_messageKeyFormat[10] = "message%d";
// ref 0x1001e7d8
char g_messagesSectionGet[9] = "Messages";
// ref 0x1001e7e4
char g_messageNumberFormat[3] = "%d";
// ref 0x1001e7e8
char g_messageNumberDelim[2] = ",";
// ref 0x1001e7ec
char g_monthsTemplateKey[9] = "#months#";
// ref 0x1001e7f8
char g_monthDelim[2] = ",";
// ref 0x1001e7fc
char g_mapParamPathSprites[26] = "RESOURCE\\INI\\mapparam.ini";
// ref 0x1001e818
char g_pointLoadFormat[6] = "%f,%f";
// ref 0x1001e820
char g_pointLoadKey[4] = "pnt";
// ref 0x1001e824
char g_commonSectionPointLoad[7] = "Common";
// ref 0x1001e82c
char g_mapShiftLoadFormat[6] = "%f,%f";
// ref 0x1001e834
char g_mapShiftLoadKey[10] = "map_shift";
// ref 0x1001e840
char g_commonSectionShiftLoad[7] = "Common";
// ref 0x1001e848
char g_crewAngryLoadFormat[3] = "%d";
// ref 0x1001e84c
char g_crewAngryLoadKey[25] = "crew_angry_event_message";
// ref 0x1001e868
char g_commonSectionCrewAngryLoad[7] = "Common";
// ref 0x1001e870
char g_mapParamPathIslands[26] = "RESOURCE\\INI\\mapparam.ini";
// ref 0x1001e88c
char g_mapIslandsIdfPath[30] = "RESOURCE\\WORLDS\\islands_x.idf";
// ref 0x1001e8ac
char g_islandsListKey[8] = "islands";
// ref 0x1001e8b4
char g_islandsSectionLoad[8] = "Islands";
// ref 0x1001e8bc
char g_islandNameFieldKey[5] = "name";
// ref 0x1001e8c4
char g_islandActiveFormat[3] = "%d";
// ref 0x1001e8c8
char g_islandListDelim[2] = ",";
// ref 0x1001e8cc
char g_islandMapCellParseFormat[9] = "%d,%d,%d";
// ref 0x1001e8d8
char g_islandMapCellParseKey[9] = "map_cell";
// ref 0x1001e8e4
char g_islandClassFieldKey[6] = "class";
// ref 0x1001e8ec
char g_islandTownFieldKey[5] = "town";
// ref 0x1001e8f4
char g_islandNationLoadFormat[3] = "%d";
// ref 0x1001e8f8
char g_islandNationFieldKey[7] = "nation";
// ref 0x1001e900
char g_islandTextFilePathFormat[39] = "RESOURCE\\TEXTS\\%s\\GOODS\\ISLANDS\\%s.txt";
// ref 0x1001e928
char g_islandNameFilePathFormat[39] = "RESOURCE\\TEXTS\\%s\\GOODS\\ISLANDS\\%s.nme";
// ref 0x1001e950
char g_mapParamPathAnchors[26] = "RESOURCE\\INI\\mapparam.ini";
// ref 0x1001e96c
char g_anchorCountFormat[3] = "%d";
// ref 0x1001e970
char g_numAnchorsKey[11] = "numanchors";
// ref 0x1001e97c
char g_anchorsSectionRead[8] = "Anchors";
// ref 0x1001e984
char g_anchorKeyFormat[9] = "anchor%d";
// ref 0x1001e990
char g_anchorsSectionGet[8] = "Anchors";
// ref 0x1001e998
char g_anchorIslandFormat[3] = "%d";
// ref 0x1001e99c
char g_anchorQuoteSearch[2] = "\"";
// ref 0x1001e9a0
char g_anchorQuoteDelim[2] = "\"";
// ref 0x1001e9a4
char g_showIslandCellSpriteErrorCaption[6] = "Error";
// ref 0x1001e9ac
char g_showIslandCellSpriteLockErrorText[66] = "ShowIslandCell (DWORD*)_API_2D->SpriteLock(sprite) return < 10000";
// ref 0x1001e9f0
char g_showIslandCellMapErrorCaption[6] = "Error";
// ref 0x1001e9f8
char g_showIslandCellMapLockErrorText[68] = "ShowIslandCell (DWORD*)_API_2D->SpriteLock(map_open) return < 10000";
// ref 0x1001ea3c
char g_showCellSpriteErrorCaption[6] = "Error";
// ref 0x1001ea44
char g_showCellSpriteLockErrorText[60] = "ShowCell (DWORD*)_API_2D->SpriteLock(sprite) return < 10000";
// ref 0x1001ea80
char g_showCellMapErrorCaption[6] = "Error";
// ref 0x1001ea88
char g_showCellMapLockErrorText[62] = "ShowCell (DWORD*)_API_2D->SpriteLock(map_open) return < 10000";
// ref 0x1001eac8
char g_initialIslandAvilia[7] = "avilia";
// ref 0x1001ead0
char g_initialIslandBelflor[8] = "Belflor";
// ref 0x1001ead8
char g_initialIslandHighrock[9] = "Highrock";
// ref 0x1001eae4
char g_mapScriptName[4] = "Map";
// ref 0x1001eae8
char g_mapScriptNameUnused[4] = "Map";
// ref 0x1001eaec
char g_startScriptName[4] = "sll";
// ref 0x1001eaf0
char g_itemPlanks[7] = "Planks";
// ref 0x1001eaf8
char g_itemSailcloth[10] = "Sailcloth";
// ref 0x1001eb04
char g_repairLineFormat[4] = "%s\x0a";
// ref 0x1001eb08
char g_repairLineFormatUnused[4] = "%s\x0a";
// ref 0x1001eb0c
char g_sailRepairLineFormat[4] = "%s\x0a";
// ref 0x1001eb10
char g_sailRepairMissingLineFormat[4] = "%s\x0a";
// ref 0x1001eb14
char g_logStartNewSectorNoApiUnused[56] = "CMainMap::StartNewSector(long island); api_core == NULL";
// ref 0x1001eb4c
char g_sectorEventTag1[2] = "s";
// ref 0x1001eb50
char g_sectorEventTag2[2] = "s";
// ref 0x1001eb54
char g_sectorEventTag3[2] = "s";
// ref 0x1001eb58
char g_armadaNationTemplate[8] = "#map%s#";
// ref 0x1001eb60
char g_fleetNationTemplate[8] = "#map%s#";
// ref 0x1001eb68
char g_soundMapAttackHostile1[10] = "mapattack";
// ref 0x1001eb74
char g_soundMapAttackStrongNation[10] = "mapattack";
// ref 0x1001eb80
char g_soundMapEnemyStrongNation[9] = "mapenemy";
// ref 0x1001eb8c
char g_soundMapShipMerchant[8] = "mapship";
// ref 0x1001eb94
char g_soundMapAttackHostile2[10] = "mapattack";
// ref 0x1001eba0
char g_soundMapShipNoRelation[8] = "mapship";
// ref 0x1001eba8
char g_soundMapAttackStrongOther[10] = "mapattack";
// ref 0x1001ebb4
char g_soundMapEnemyStrongOther[9] = "mapenemy";
// ref 0x1001ebc0
char g_warMessageTemplate[16] = "#MapMessageWAR#";
// ref 0x1001ebd0
char g_warMessageNation1Template[8] = "#map%s#";
// ref 0x1001ebd8
char g_warMessageNation2Template[8] = "#map%s#";
// ref 0x1001ebe0
char g_shipMessageNationTemplate[9] = "#map%s1#";
// ref 0x1001ebec
char g_shipMessageTemplate[18] = "#MapMessageShips#";
// ref 0x1001ec00
char g_shipCountTemplate[14] = "#mapships_%d#";
// ref 0x1001ec10
char g_patternIdTemplate[12] = "#pattern%d#";
// ref 0x1001ec1c
char g_attackMessageTemplate[19] = "#MapMessageAttack#";
// ref 0x1001ec30
char g_attackCountTemplate[11] = "#attack%d#";
// ref 0x1001ec3c
char g_attackMessageNationTemplate[8] = "#map%s#";
// ref 0x1001ec44
char g_islandMessageNationTemplate[8] = "#map%s#";
// ref 0x1001ec4c
char g_islandNoNationTemplate[25] = "#MapparamIslandNoNation#";
// ref 0x1001ec68
char g_soundMapIsland[10] = "mapisland";
// ref 0x1001ec74
char g_intAndStringFormat[6] = "%d %s";
// ref 0x1001ec7c
char g_periodPm[3] = "pm";
// ref 0x1001ec80
char g_periodAm[3] = "am";
// ref 0x1001ec84
char g_timeFormatSingleDigitMinute[16] = "%d %s\x0a%d:0%d %s";
// ref 0x1001ec94
char g_periodPmUnused[3] = "pm";
// ref 0x1001ec98
char g_periodAmUnused[3] = "am";
// ref 0x1001ec9c
char g_timeFormatDoubleDigitMinute[15] = "%d %s\x0a%d:%d %s";
// ref 0x1001ecac
char g_soundMapWeek[8] = "mapweek";
// ref 0x1001ecb4
char g_islandListMeasureChars[7] = "WICKED";
// ref 0x1001ecbc
char g_islandListTextFormat[3] = "%s";
// ref 0x1001ecc0
char g_anchorListMeasureChars[7] = "WICKED";
// ref 0x1001ecc8
char g_anchorListTextFormat[3] = "%s";
// ref 0x1001eccc
char g_yes1DefaultTitle[6] = "click";
// ref 0x1001ecd4
char g_no1DefaultTitle[6] = "click";
// ref 0x1001ecdc
char g_yesDefaultTitle[6] = "click";
// ref 0x1001ece4
char g_noDefaultTitle[6] = "click";
// ref 0x1001ecec
char g_soundMapEvent2[10] = "mapevent2";
// ref 0x1001ecf8
char g_payYesTitle[8] = "pay_yes";
// ref 0x1001ed00
char g_payNoTitle[7] = "pay_no";
// ref 0x1001ed08
char g_buntEventString[7] = "BuntR1";
// ref 0x1001ed10
char g_buntEventTag[2] = "s";
// ref 0x1001ed14
char g_eventTagYes[2] = "s";
// ref 0x1001ed18
char g_editTextFormat[3] = "%s";
// ref 0x1001ed1c
char g_editMessagesTextFormat[3] = "%s";
// ref 0x1001ed20
char g_soundAnchor[6] = "yakor";
// ref 0x1001ed50
char g_paxExtensionUnused[5] = ".PAX";
// ref 0x1001ed58
char g_buttonSuffixes[4][20] = {"-nor", "-hi", "-down", "-dis"};
// ref 0x1001eda8
int g_unk_1eda8[2] = {-1, -1};
// ref 0x1001eea0
char g_mapIniPath[21] = "RESOURCE\\INI\\map.ini";
// ref 0x1001eeb8
char g_mapIniNotFoundMessage[30] = "ERROR: Not found INI\\map.ini\x0a";
// ref 0x1001eed8
char g_pathKey[5] = "PATH";
// ref 0x1001eee0
char g_commonSectionPath[7] = "Common";
// ref 0x1001eee8
char g_cursorKey[7] = "cursor";
// ref 0x1001eef0
char g_commonSectionCursor[7] = "Common";
// ref 0x1001eef8
char g_shadowTextureFile[14] = "trans_137.tga";
// ref 0x1001ef08
char g_highlightTextureFile[14] = "white_137.tga";
// ref 0x1001ef18
char g_scrollUpKey[10] = "scroll_up";
// ref 0x1001ef24
char g_commonSectionScrollUp[7] = "Common";
// ref 0x1001ef2c
char g_scrollUpNormalSuffix[9] = "-nor.tga";
// ref 0x1001ef38
char g_scrollUpHighlightSuffix[8] = "-hi.tga";
// ref 0x1001ef40
char g_scrollUpPressedSuffix[10] = "-down.tga";
// ref 0x1001ef4c
char g_scrollDownKey[12] = "scroll_down";
// ref 0x1001ef58
char g_commonSectionScrollDown[7] = "Common";
// ref 0x1001ef60
char g_scrollDownNormalSuffix[9] = "-nor.tga";
// ref 0x1001ef6c
char g_scrollDownHighlightSuffix[8] = "-hi.tga";
// ref 0x1001ef74
char g_scrollDownPressedSuffix[10] = "-down.tga";
// ref 0x1001ef80
char g_scrollThumbKeyFormat[16] = "scroll_polzun%d";
// ref 0x1001ef90
char g_commonSectionScrollThumb[7] = "Common";
// ref 0x1001ef98
char g_faceTextureFormat[17] = "FACES\\face%d.tga";
// ref 0x1001efac
char g_nationColorKeyFormat[9] = "Color_%s";
// ref 0x1001efb8
char g_commonSectionNationColor[7] = "Common";
// ref 0x1001efc0
char g_frameTextureFormatUnused[16] = "frames\\%s%d.tga";
// ref 0x1001efd0
char g_decorFrameTextureFormatUnused[22] = "frames\\decor\\%s%d.tga";
// ref 0x1001efe8
char g_rectFormatUnused1[12] = "%d,%d,%d,%d";
// ref 0x1001eff4
char g_layoutRectFormat[15] = "%d,%d,%d,%d,%d";
// ref 0x1001f004
char g_mapMessageName[4] = "map";
// ref 0x1001f008
char g_layoutXOffsetToken[4] = "xo:";
// ref 0x1001f00c
char g_layoutXoDelim[2] = ",";
// ref 0x1001f010
char g_layoutXOffsetFormat[3] = "%d";
// ref 0x1001f014
char g_layoutYOffsetToken[4] = "yo:";
// ref 0x1001f018
char g_layoutYoDelim[2] = ",";
// ref 0x1001f01c
char g_layoutYOffsetFormat[3] = "%d";
// ref 0x1001f020
char g_layoutLeftToken[4] = "xl:";
// ref 0x1001f024
char g_layoutXlDelim[2] = ",";
// ref 0x1001f028
char g_layoutLeftFormat[3] = "%d";
// ref 0x1001f02c
char g_layoutTopToken[4] = "yl:";
// ref 0x1001f030
char g_layoutYlDelim[2] = ",";
// ref 0x1001f034
char g_layoutTopFormat[3] = "%d";
// ref 0x1001f038
char g_layoutRightToken[4] = "xr:";
// ref 0x1001f03c
char g_layoutXrDelim[2] = ",";
// ref 0x1001f040
char g_layoutRightFormat[3] = "%d";
// ref 0x1001f044
char g_layoutBottomToken[4] = "yr:";
// ref 0x1001f048
char g_layoutYrDelim[2] = ",";
// ref 0x1001f04c
char g_layoutBottomFormat[3] = "%d";
// ref 0x1001f050
char g_formatFontToken[7] = "font:\"";
// ref 0x1001f058
char g_formatFontDelim[2] = ",";
// ref 0x1001f05c
char g_formatFontSizeFormat[6] = "%d,%d";
// ref 0x1001f064
char g_formatFileToken[7] = "file:\"";
// ref 0x1001f06c
char g_formatFileQuote[2] = "\"";
// ref 0x1001f070
char g_formatRgbToken[6] = "rgb:\"";
// ref 0x1001f078
char g_formatColorFormat[9] = "%d,%d,%d";
// ref 0x1001f084
char g_formatTextToken[6] = "txt:\"";
// ref 0x1001f08c
char g_formatTxtQuote[2] = "\"";
// ref 0x1001f090
char g_formatRunToken[6] = "run:\"";
// ref 0x1001f098
char g_formatRunQuote[2] = "\"";
// ref 0x1001f09c
char g_formatRgbFontToken[10] = "rgbfont:\"";
// ref 0x1001f0a8
char g_formatRgbFontColorFormat[9] = "%d,%d,%d";
// ref 0x1001f0b4
char g_textFontToken[7] = "font:\"";
// ref 0x1001f0bc
char g_textFontDelim[2] = ",";
// ref 0x1001f0c0
char g_textFontSizeFormat[6] = "%d,%d";
// ref 0x1001f0c8
char g_textTypeToken[6] = "type:";
// ref 0x1001f0d0
char g_textTypeDelim[2] = ",";
// ref 0x1001f0d4
char g_textTypeFormat[3] = "%d";
// ref 0x1001f0d8
char g_textShadowToken[8] = "shadow:";
// ref 0x1001f0e0
char g_textShadowDelim[2] = ",";
// ref 0x1001f0e4
char g_textShadowFormat[3] = "%d";
// ref 0x1001f0e8
char g_textDxToken[4] = "dx:";
// ref 0x1001f0ec
char g_textDxQuote[2] = "\"";
// ref 0x1001f0f0
char g_textDxFormat[3] = "%d";
// ref 0x1001f0f4
char g_textDyToken[4] = "dy:";
// ref 0x1001f0f8
char g_textDyQuote[2] = "\"";
// ref 0x1001f0fc
char g_textDyFormat[3] = "%d";
// ref 0x1001f100
char g_textRgbToken[6] = "rgb:\"";
// ref 0x1001f108
char g_textColorFormat[9] = "%d,%d,%d";
// ref 0x1001f114
char g_textRgb1Token[7] = "rgb1:\"";
// ref 0x1001f11c
char g_textColor2Format[9] = "%d,%d,%d";
// ref 0x1001f128
char g_unusedFontToken[7] = "font:\"";
// ref 0x1001f134
char g_unusedFontSizeFormat[6] = "%d,%d";
// ref 0x1001f13c
char g_unusedTextToken[6] = "txt:\"";
// ref 0x1001f148
char g_unusedDxToken[4] = "dx:";
// ref 0x1001f150
char g_unusedDxFormat[3] = "%d";
// ref 0x1001f154
char g_unusedDyToken[4] = "dy:";
// ref 0x1001f15c
char g_unusedDyFormat[3] = "%d";
// ref 0x1001f160
char g_unusedXOffsetToken[4] = "xo:";
// ref 0x1001f164
char g_unusedYOffsetToken[4] = "yo:";
// ref 0x1001f168
char g_unusedLeftToken[4] = "xl:";
// ref 0x1001f16c
char g_unusedTopToken[4] = "yl:";
// ref 0x1001f170
char g_unusedRightToken[4] = "xr:";
// ref 0x1001f174
char g_unusedBottomToken[4] = "yr:";
// ref 0x1001f178
char g_unusedRgbToken[6] = "rgb:\"";
// ref 0x1001f180
char g_unusedColorFormat[9] = "%d,%d,%d";
// ref 0x1001f18c
char g_unusedRgbFontToken[10] = "rgbfont:\"";
// ref 0x1001f198
char g_unusedRgbFontColorFormat[9] = "%d,%d,%d";
// ref 0x1001f1a4
char g_unusedFormatInt1[3] = "%d";
// ref 0x1001f1a8
char g_unusedFormatInt2[3] = "%d";
// ref 0x1001f1ac
char g_buttonFontToken[7] = "font:\"";
// ref 0x1001f1b4
char g_buttonFontDelim[2] = ",";
// ref 0x1001f1b8
char g_buttonFontSizeFormat[6] = "%d,%d";
// ref 0x1001f1c0
char g_buttonFileToken[7] = "file:\"";
// ref 0x1001f1c8
char g_buttonFileQuote[2] = "\"";
// ref 0x1001f1cc
char g_buttonTextureFormat[9] = "%s%s.tga";
// ref 0x1001f1d8
char g_buttonTypeToken[6] = "type:";
// ref 0x1001f1e0
char g_buttonTypeDelim[2] = ",";
// ref 0x1001f1e4
char g_buttonTypeFormat[3] = "%d";
// ref 0x1001f1e8
char g_buttonCaption2Token[7] = "txt1:\"";
// ref 0x1001f1f0
char g_buttonCaption2Quote[2] = "\"";
// ref 0x1001f1f4
char g_buttonCaptionToken[6] = "txt:\"";
// ref 0x1001f1fc
char g_buttonCaptionQuote[2] = "\"";
// ref 0x1001f200
char g_buttonWideCaptionFormat[5] = "A%sA";
// ref 0x1001f208
char g_buttonNarrowCaptionFormat[3] = "%s";
// ref 0x1001f20c
char g_buttonDxToken[4] = "dx:";
// ref 0x1001f210
char g_buttonDxFormat[3] = "%d";
// ref 0x1001f214
char g_buttonDyToken[4] = "dy:";
// ref 0x1001f218
char g_buttonDyFormat[3] = "%d";
// ref 0x1001f21c
char g_buttonRunToken[6] = "run:\"";
// ref 0x1001f224
char g_buttonRunQuote[2] = "\"";
// ref 0x1001f228
char g_buttonNormalColorToken[7] = "rgbn:\"";
// ref 0x1001f230
char g_buttonNormalColorFormat[9] = "%d,%d,%d";
// ref 0x1001f23c
char g_buttonActiveColorToken[7] = "rgba:\"";
// ref 0x1001f244
char g_buttonActiveColorFormat[9] = "%d,%d,%d";
// ref 0x1001f250
char g_buttonDisabledColorToken[7] = "rgbd:\"";
// ref 0x1001f258
char g_buttonDisabledColorFormat[9] = "%d,%d,%d";
// ref 0x1001f264
char g_buttonInactiveColorToken[7] = "rgbi:\"";
// ref 0x1001f26c
char g_buttonInactiveColorFormat[9] = "%d,%d,%d";
// ref 0x1001f278
char g_buttonRgbFontToken[10] = "rgbfont:\"";
// ref 0x1001f284
char g_buttonRgbFontColorFormat[9] = "%d,%d,%d";
// ref 0x1001f290
char g_stringFormatUnused1[3] = "%s";
// ref 0x1001f294
char g_stringFormatUnused2[3] = "%s";
// ref 0x1001f298
char g_textBoxLayoutFormat[24] = "%d,%d,%d,%d,%d,%d,%d,%d";
// ref 0x1001f2b0
char *g_monthNames[12] = {g_month_jan, g_month_feb, g_month_mar, g_month_apr, g_month_may, g_month_jun,
                          g_month_jul, g_month_aug, g_month_sep, g_month_oct, g_month_nov, g_month_dec};
// ref 0x1001f2e0
char g_month_jan[8] = "January";
// ref 0x1001f2e8
char g_month_feb[9] = "February";
// ref 0x1001f2f4
char g_month_mar[6] = "March";
// ref 0x1001f2fc
char g_month_apr[6] = "April";
// ref 0x1001f304
char g_month_may[4] = "May";
// ref 0x1001f308
char g_month_jun[5] = "June";
// ref 0x1001f310
char g_month_jul[5] = "July";
// ref 0x1001f318
char g_month_aug[7] = "August";
// ref 0x1001f320
char g_month_sep[10] = "September";
// ref 0x1001f32c
char g_month_oct[8] = "October";
// ref 0x1001f334
char g_month_nov[9] = "November";
// ref 0x1001f340
char g_month_dec[9] = "December";
// ref 0x1001f34c
char g_dateFormat[17] = "%s %d, %d, %d.%d";
// ref 0x1001f360
char g_shipsIdfPath[26] = "RESOURCE\\WORLDS\\ships.idf";
// ref 0x1001f37c
char g_classKey[6] = "class";
// ref 0x1001f384
char g_shipClassFormat[3] = "%d";
// ref 0x1001f388
char g_shipClassKey[6] = "class";
// ref 0x1001f390
char g_shipNameFormat[3] = "%d";
// ref 0x1001f394
char g_shipNameKey[5] = "name";
// ref 0x1001f39c
char g_shipTypeKey[5] = "type";
// ref 0x1001f3a4
char g_shipCapacityFormat[3] = "%d";
// ref 0x1001f3a8
char g_shipCapacityKey[9] = "capacity";
// ref 0x1001f3b4
char g_shipMaxCrewFormat[3] = "%d";
// ref 0x1001f3b8
char g_shipMaxCrewKey[8] = "maxcrew";
// ref 0x1001f3c0
char g_shipMinCrewFormat[3] = "%d";
// ref 0x1001f3c4
char g_shipMinCrewKey[8] = "mincrew";
// ref 0x1001f3cc
char g_shipLengthFormat[3] = "%d";
// ref 0x1001f3d0
char g_shipLengthKey[7] = "length";
// ref 0x1001f3d8
char g_speedRateFormat[3] = "%f";
// ref 0x1001f3dc
char g_shipSpeedRateKey[10] = "speedrate";
// ref 0x1001f3e8
char g_turnRateFormat[3] = "%f";
// ref 0x1001f3ec
char g_shipTurnRateKey[9] = "turnrate";
// ref 0x1001f3f8
char g_shipHitPointFormat[3] = "%d";
// ref 0x1001f3fc
char g_shipHitPointKey[9] = "hitpoint";
// ref 0x1001f408
char g_shipDraftFormat[6] = "%d,%d";
// ref 0x1001f410
char g_shipDraftKey[6] = "draft";
// ref 0x1001f418
char g_shipDamageMinFormat[3] = "%d";
// ref 0x1001f41c
char g_shipDamageMinKey[10] = "damagemin";
// ref 0x1001f428
char g_shipCannonBackFormat[9] = "%d,%d,%d";
// ref 0x1001f434
char g_shipCannonBackKey[11] = "cannonback";
// ref 0x1001f440
char g_shipCannonForwardFormat[3] = "%d";
// ref 0x1001f444
char g_shipCannonForwardKey[14] = "cannonforward";
// ref 0x1001f454
char g_shipCannonTotalFormat[3] = "%d";
// ref 0x1001f458
char g_shipCannonTotalKey[13] = "cannonstotal";
// ref 0x1001f468
char g_shipBuyPriceFormat[3] = "%d";
// ref 0x1001f46c
char g_shipBuyPriceKey[9] = "buyprice";
// ref 0x1001f478
char g_shipSellPriceFormat[3] = "%d";
// ref 0x1001f47c
char g_shipSellPriceKey[10] = "sellprice";
// ref 0x1001f488
char g_shipWeaponTypeFormat[3] = "%d";
// ref 0x1001f48c
char g_shipWeaponTypeKey[12] = "weapon_type";
// ref 0x1001f498
char g_shipDeckCannonsFormat[9] = "%d,%d,%d";
// ref 0x1001f4a4
char g_shipDeckCannonsKey[12] = "deckcannons";
// ref 0x1001f4b0
char g_shipFilenameKey[9] = "filename";
// ref 0x1001f4bc
char g_cannonsIdfPath[28] = "RESOURCE\\WORLDS\\cannons.idf";
// ref 0x1001f4d8
char g_cannonNameKey[5] = "name";
// ref 0x1001f4e0
char g_cannonFilenameLookupKey[9] = "filename";
// ref 0x1001f4ec
char g_cannonFireRangeFormat[3] = "%d";
// ref 0x1001f4f0
char g_cannonFireRangeKey[10] = "firerange";
// ref 0x1001f4fc
char g_cannonDamageFormat[3] = "%f";
// ref 0x1001f500
char g_cannonDamageKey[7] = "damage";
// ref 0x1001f508
char g_cannonReloadTimeFormat[3] = "%d";
// ref 0x1001f50c
char g_cannonReloadTimeKey[11] = "reloadtime";
// ref 0x1001f518
char g_cannonWeightFormat[3] = "%d";
// ref 0x1001f51c
char g_cannonWeightKey[7] = "weight";
// ref 0x1001f524
char g_cannonPriceFormat[3] = "%d";
// ref 0x1001f528
char g_cannonPriceKey[6] = "price";
// ref 0x1001f530
char g_cannonParamsFormat[15] = "%d,%d,%d,%d,%d";
// ref 0x1001f540
char g_cannonParamsKey[7] = "params";
// ref 0x1001f548
char g_cannonFilenameKey[9] = "filename";
// ref 0x1001f554
char g_shellsIdfPath[27] = "RESOURCE\\WORLDS\\shells.idf";
// ref 0x1001f570
char g_shellTypesKey[11] = "shelltypes";
// ref 0x1001f57c
char g_shellTypesFormat[3] = "%d";
// ref 0x1001f580
char g_shellClassKey[6] = "class";
// ref 0x1001f588
char g_shellNameFormat[8] = "shell%d";
// ref 0x1001f590
char g_shellClassFormat[3] = "%d";
// ref 0x1001f594
char g_shellHullKey[5] = "hull";
// ref 0x1001f59c
char g_shellHullFormat[3] = "%d";
// ref 0x1001f5a0
char g_shellRiggingKey[8] = "rigging";
// ref 0x1001f5a8
char g_shellRiggingFormat[3] = "%d";
// ref 0x1001f5ac
char g_shellCrewKey[5] = "crew";
// ref 0x1001f5b4
char g_shellCrewFormat[3] = "%d";
// ref 0x1001f5b8
char g_shellWeightKey[7] = "weight";
// ref 0x1001f5c0
char g_shellWeightFormat[3] = "%d";
// ref 0x1001f5c4
char g_shellBuyKey[4] = "buy";
// ref 0x1001f5c8
char g_shellBuyFormat[3] = "%d";
// ref 0x1001f5cc
char g_shellSellKey[5] = "sell";
// ref 0x1001f5d4
char g_shellSellFormat[3] = "%d";
// ref 0x1001f5d8
char g_shellRangeAdjustKey[12] = "rangeadjust";
// ref 0x1001f5e4
char g_shellFilenameKey[9] = "filename";
// ref 0x1001f5f0
char g_nationsIdfPath[28] = "RESOURCE\\WORLDS\\nations.idf";
// ref 0x1001f60c
char g_nationNameKey[5] = "name";
// ref 0x1001f614
char g_nationFilenameKey[9] = "filename";
// ref 0x1001f620
char g_nationTextKey[5] = "text";
// ref 0x1001f628
char g_nationMusicKey[6] = "music";
// ref 0x1001f630
char g_crewIdfPath[25] = "RESOURCE\\WORLDS\\crew.idf";
// ref 0x1001f64c
char g_crewTypesKey[10] = "crewtypes";
// ref 0x1001f658
char g_crewTypesFormat[3] = "%d";
// ref 0x1001f65c
char g_crewClassKey[6] = "class";
// ref 0x1001f664
char g_crewNameFormat[7] = "crew%d";
// ref 0x1001f66c
char g_crewClassFormat[3] = "%d";
// ref 0x1001f670
char g_crewBuyKey[4] = "buy";
// ref 0x1001f674
char g_officersIdfPath[28] = "RESOURCE\\WORLDS\\officer.idf";
// ref 0x1001f690
char g_officerNameKey[5] = "name";
// ref 0x1001f698
char g_officerClassFormat[3] = "%d";
// ref 0x1001f69c
char g_officerClassKey[6] = "class";
// ref 0x1001f6a4
char g_officerShipClassFormat[3] = "%d";
// ref 0x1001f6a8
char g_officerShipClassKey[10] = "shipclass";
// ref 0x1001f6b4
char g_officerGradationFormat[3] = "%d";
// ref 0x1001f6b8
char g_officerGradationKey[10] = "gradation";
// ref 0x1001f6c4
char g_officerMinFormat[3] = "%d";
// ref 0x1001f6c8
char g_officerMinKey[4] = "min";
// ref 0x1001f6cc
char g_officerMaxFormat[3] = "%d";
// ref 0x1001f6d0
char g_officerMaxKey[4] = "max";
// ref 0x1001f6d4
char g_officerSalaryFormat[3] = "%d";
// ref 0x1001f6d8
char g_officerSalaryKey[7] = "Salary";
// ref 0x1001f6e0
char g_officerTextKey[5] = "text";
// ref 0x1001f6e8
char g_officerNoExitsTextKey[14] = "no_exits_text";
// ref 0x1001f6f8
char g_officerFilenameFormat[3] = "%s";
// ref 0x1001f6fc
char g_officerFilenameKey[9] = "filename";
// ref 0x1001f708
char g_defaultFieldValue[2] = "0";
// ref 0x1001f70c
char g_itemsIdfPath[26] = "RESOURCE\\WORLDS\\items.idf";
// ref 0x1001f728
char g_itemNameKey[5] = "name";
// ref 0x1001f730
char g_itemFilenameKey[9] = "filename";
// ref 0x1001f73c
char g_itemFilenameFormat[3] = "%s";
// ref 0x1001f740
char g_itemDescriptionKey[12] = "description";
// ref 0x1001f74c
char g_itemDescriptionFormat[3] = "%s";
// ref 0x1001f750
char g_skillsIdfPath[27] = "RESOURCE\\WORLDS\\skills.idf";
// ref 0x1001f76c
char g_skillNameKey[5] = "name";
// ref 0x1001f774
char g_skillFilenameFormat[3] = "%s";
// ref 0x1001f778
char g_skillFilenameKey[9] = "filename";
// ref 0x1001f784
char g_skillUpgradePerPointFormat[3] = "%d";
// ref 0x1001f788
char g_skillUpgradePerPointKey[18] = "upgrade_per_point";
// ref 0x1001f79c
char g_skillMinValueFormat[3] = "%d";
// ref 0x1001f7a0
char g_skillMinValueKey[10] = "min_value";
// ref 0x1001f7ac
char g_skillMaxValueFormat[3] = "%d";
// ref 0x1001f7b0
char g_skillMaxValueKey[10] = "max_value";
// ref 0x1001f7bc
char g_skillTextFormat[3] = "%s";
// ref 0x1001f7c0
char g_skillTextKey[5] = "text";
// ref 0x1001f7c8
char g_islandsIdfPath[30] = "RESOURCE\\WORLDS\\islands_x.idf";
// ref 0x1001f7e8
char g_islandNameKey[5] = "name";
// ref 0x1001f7f0
char g_islandClassKey[6] = "class";
// ref 0x1001f7f8
char g_islandMapCellFormat[3] = "%d";
// ref 0x1001f7fc
char g_islandMapCellKey[9] = "map_cell";
// ref 0x1001f808
char g_islandTypeFormat[9] = "%d,%d,%d";
// ref 0x1001f814
char g_islandTypeKey[5] = "type";
// ref 0x1001f81c
char g_islandTradeNameKey[11] = "trade_name";
// ref 0x1001f828
char g_islandTownKey[5] = "town";
// ref 0x1001f830
char g_islandNationFormat[3] = "%d";
// ref 0x1001f834
char g_islandNationKey[7] = "nation";
// ref 0x1001f83c
char g_errorShipsIdf[24] = "ERROR: Check ships.idf\x0a";
// ref 0x1001f854
char g_errorCannonsIdf[26] = "ERROR: Check cannons.idf\x0a";
// ref 0x1001f870
char g_errorNationsIdf[26] = "ERROR: Check Nations.idf\x0a";
// ref 0x1001f88c
char g_errorOfficersIdf[27] = "ERROR: Check officers.idf\x0a";
// ref 0x1001f8a8
char g_errorItemsIdf[24] = "ERROR: Check items.idf\x0a";
// ref 0x1001f8c0
char g_errorSkillsIdf[25] = "ERROR: Check skills.idf\x0a";
// ref 0x1001f8dc
char g_errorIslandsIdf[28] = "ERROR: Check islands_x.idf\x0a";
// ref 0x1001f8f8
char g_buttonDefaultTitle[6] = "click";
// ref 0x1001f900
char g_lineHeightSampleText[5] = "ABCD";
// ref 0x1001f908
char g_wordBreakChars[17] = ".,;:\"'()^%$!?<>&";
// ref 0x1001f91c
char g_integerTextFormat[3] = "%d";
// ref 0x1001f920 is the string literal "\\" used by MAP_PATH::MAP_PATH.
// ref 0x1001f924
char g_interfaceIniPathFormat[36] = "RESOURCE\\TEXTS\\%s\\INI\\interface.ini";
// ref 0x1001f948
char g_templateStartToken[2] = "#";
// ref 0x1001f94c
char g_templateDelimiter[2] = "#";
// ref 0x1001f950
char g_interfaceIniSection[5] = "main";
// ref 0x1001f958
char g_templateEndToken[2] = "#";
// ref 0x1001f95c
char g_localizedKeyFormatUnused[5] = "#%s#";
// ref 0x1001f964
char g_localizedKeyFormat[5] = "#%s#";
// ref 0x1001f96c
char g_appTokenStart[2] = "@";
// ref 0x1001f970
char g_appDelimiter[2] = "@";
// ref 0x1001f974
char g_appTokenEnd[2] = "@";
// ref 0x1001f978
char g_rectKeyFormat[12] = "%d,%d,%d,%d";
// ref 0x1001f984
char g_rectStringFormatUnused1[15] = "%d,%d,%d,%d,%s";
// ref 0x1001f994
char g_rectFormatUnused2[12] = "%d,%d,%d,%d";
// ref 0x1001f9a0
char g_rectStringFormatUnused2[15] = "%d,%d,%d,%d,%s";
// ref 0x1001f9b0
char g_pointKeyFormat[6] = "%d,%d";
// ref 0x1001f9b8
char g_fontInitErrorMessage[39] = "ERROR: Newfont - API || API2D == NULL\x0a";
// ref 0x1001f9e0
char g_iniResourceDir[14] = "RESOURCE\\INI\\";
// ref 0x1001f9f0
char g_fontsIniFilename[10] = "fonts.ini";
// ref 0x1001f9fc
char g_fontConfigFormat[12] = "%f,%d,%d,%s";
// ref 0x1001fa08
char g_boldFontName[8] = "seadogs";
// ref 0x1001fa10
int g_bgSurface = -1;
// ref 0x1001fa14
int g_bgOffsetX = 3000;
// ref 0x1001fa18
int g_bgOffsetY = 3000;
// ref 0x1001fa1c
float g_scaleX = 1.0f;
// ref 0x1001fa20
float g_scaleY = 1.0f;
// ref 0x1001fa24
int g_currentSurface = -1;
// ref 0x1001fa28
int g_unk_1fa28 = 0x20000;
// ref 0x1001fa2c
int g_unk_1fa2c = 0;
// ref 0x1001fa30
int g_unk_1fa30 = 0;
// ref 0x1001fa34
int g_unk_1fa34 = 0;
// ref 0x1001fa38
int g_unk_1fa38 = 0x10;
// ref 0x1001fa3c
char g_readModeUnused[2] = "r";
// ref 0x1001fa3c
char g_readMode[2] = "r";
// ref 0x1001fa40
char g_imageNameDelimiter[4] = ",";
// ref 0x1001fa44
char g_imageVariantNameFormat[5] = "%s%s";
// ref 0x1001fa4c
char g_imageVariantNameFormatUnused[5] = "%s%s";
// ref 0x1001fa54
char g_readBinaryMode[3] = "rb";
// ref 0x1001fa58
char g_writeBinaryModeUnused[4] = "w+b";
