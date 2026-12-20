// Module data for MAP, extracted from the reference image.
#include <windows.h>
#include "api2d.h"
#include "MAP.h"
#include "MAP_data.h"

// ref 0x1001b14c
char aCmainmapCmainm[21] = "CMainMap::CMainMap()";
// ref 0x1001b164
char aVoidCmainmapSa[30] = "void CMainMap::SaveAllFiles()";
// ref 0x1001b184
char aCmainmapCmainm_0[22] = "CMainMap::~CMainMap()";
// ref 0x1001b19c
char aVoidCmainmapLo[27] = "void CMainMap::LoadFlags()";
// ref 0x1001b1b8
char aVoidCmainmapIn[22] = "void CMainMap::Init()";
// ref 0x1001b1d0
char aVoidCmainmapUp[36] = "void CMainMap::UpdateIslandsLayer()";
// ref 0x1001b1f4
char aVoidCmainmapLo_0[30] = "void CMainMap::LoadPatterns()";
// ref 0x1001b214
char aVoidCmainmapLo_1[30] = "void CMainMap::LoadMessages()";
// ref 0x1001b234
char aVoidCmainmapLo_2[29] = "void CMainMap::LoadSprites()";
// ref 0x1001b254
char aVoidCmainmapLo_3[29] = "void CMainMap::LoadIslands()";
// ref 0x1001b274
char aVoidCmainmapLo_4[29] = "void CMainMap::LoadAnchors()";
// ref 0x1001b294
char aBoolCmainmapSh[70] = "BOOL CMainMap::ShowIslandCell(long x, long y, long flag, long sprite)";
// ref 0x1001b2dc
char aBoolCmainmapSh_0[64] = "BOOL CMainMap::ShowCell(long x, long y, long flag, long sprite)";
// ref 0x1001b31c
char aVoidCmainmapSt_0[23] = "void CMainMap::Start()";
// ref 0x1001b334
char aBoolCmainmapSt[22] = "BOOL CMainMap::Stop()";
// ref 0x1001b34c
char aBoolCmainmapRe[25] = "BOOL CMainMap::Realize()";
// ref 0x1001b368
char aVoidCmainmapCh[36] = "void CMainMap::CheckCell(long CELL)";
// ref 0x1001b38c
char aVoidCmainmapWa[44] = "void CMainMap::WaitForTime(DWORD DeltaTime)";
// ref 0x1001b3b8
char aVoidCmainmapSt[43] = "void CMainMap::StartNewSector(long island)";
// ref 0x1001b3e4
char aCmainmapStartn_0[56] = "CMainMap::StartNewSector(long island); api_core == NULL";
// ref 0x1001b41c
char aLongCmainmapGe[95] =
    "long CMainMap::GetNationFromLayer(long layer, long x, long z, long near_island, long *pattern)";
// ref 0x1001b47c
char aLongCmainmapGe_0[74] = "long CMainMap::GetShipType(BOOL merchant, long min_class, long max_class)";
// ref 0x1001b4c8
char aLongCmainmapGe_1[59] = "long CMainMap::GetShipType(BOOL merchant, long class_code)";
// ref 0x1001b504
char aLongCmainmapPr[69] = "long CMainMap::ProcessPattern(long idx, long _nation, long _pattern)";
// ref 0x1001b54c
char aVoidCmainmapCa[65] = "void CMainMap::CalculateOurEnemyHP(long *our_hp, long *enemy_hp)";
// ref 0x1001b590
char aBoolCmainmapIs[51] = "BOOL CMainMap::isEnemy(long nation1, long nation2)";
// ref 0x1001b5c4
char aBoolCmainmapGe[107] =
    "BOOL CMainMap::GetWar(long exist_layer, long x, long y, long first_nation, long near_island, long *nation)";
// ref 0x1001b630
char aVoidCmainmapMa[66] = "void CMainMap::MapSailAndEvent(DWORD DeltaTime, float x, float z)";
// ref 0x1001b674
char aVoidCmainmapOp[62] = "void CMainMap::OpenIsland(char *_NewIslandName,BOOL set_ship)";
// ref 0x1001b6b4
char aVoidCmainmapOp_0[45] = "void CMainMap::OpenIsland(long i, long cell)";
// ref 0x1001b6e4
char aBoolCmainmapEx[40] = "BOOL CMainMap::Execute(DWORD DeltaTime)";
// ref 0x1001b70c
char aBoolCmainmapPr[45] = "BOOL CMainMap::ProcessMessage(LPBYTE pMData)";
// ref 0x1001b73c
char aVoidCmainmapGo[24] = "void CMainMap::GoGoGo()";
// ref 0x1001b754
char aBoolCmainmapPr_0[68] = "BOOL CMainMap::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)";
// ref 0x1001b798
char aVoidCmainmapDr[29] = "void CMainMap::DrawIslands()";
// ref 0x1001b7b8
char aVoidCmainmapDr_0[29] = "void CMainMap::DrawAnchors()";
// ref 0x1001b7d8
char aVoidCmainmapDr_1[34] = "void CMainMap::DrawIslandsFlags()";
// ref 0x1001b7fc
char aVoidCmainmapSe[61] = "void CMainMap::SetMessages(BOOL flag,long message,char *txt)";
// ref 0x1001b83c
char aLongCmainmapSe[38] = "long CMainMap::SetReputationMessage()";
// ref 0x1001b864
char aVoidCmainmapTr[30] = "void CMainMap::TryBuntInSea()";
// ref 0x1001b884
char aVoidCmainmapTr_0[25] = "void CMainMap::TryBunt()";
// ref 0x1001b8a0
char aVoidCmainmapPr[34] = "void CMainMap::ProcessButtonYes()";
// ref 0x1001b8c4
char aVoidCmainmapPr_0[27] = "void CMainMap::PressExit()";
// ref 0x1001b8e0
char aVoidCmainmapBu[54] = "void CMainMap::ButtonCallback(CButton *b, char *Temp)";
// ref 0x1001b918
char aVoidCmainmapEd[50] = "void CMainMap::EditCallback(CEdit *e, char *Temp)";
// ref 0x1001b94c
char aVoidCmainmapEd_0[58] = "void CMainMap::EditMessagesCallback(CEdit *e, char *Temp)";
// ref 0x1001b988
char aVoidCmainmapEd_1[56] = "void CMainMap::EditAnchorCallback(CEdit *e, char *Temp)";
// ref 0x1001b9c0
char aBoolCmainmapSa[40] = "BOOL CMainMap::Sail2Island(long island)";
// ref 0x1001b9e8
char aVoidCmainmapEd_2[56] = "void CMainMap::EditIslandCallback(CEdit *e, char *Temp)";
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
char aMapInitVoidApi[24] = "MAP::Init(void * __API)";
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
char Mode[4] = "w+b";
// ref 0x1001e220
char FileName[28] = "RESOURCE\\IMAGES\\MAP\\map.dat";
// ref 0x1001e23c
char Caption[6] = "Error";
// ref 0x1001e244
char Text[21] = "Destructor DST<10000";
// ref 0x1001e25c
char aResourceIniMap[26] = "RESOURCE\\INI\\mapparam.ini";
// ref 0x1001e278
char Format[6] = "%s%d,";
// ref 0x1001e280
char KeyName[8] = "islands";
// ref 0x1001e288
char aIslands_0[8] = "Islands";
// ref 0x1001e290
char a2f2f[10] = "%.2f,%.2f";
// ref 0x1001e29c
char aPnt[4] = "pnt";
// ref 0x1001e2a0
char aCommon[7] = "Common";
// ref 0x1001e2a8
char a2f2f_0[10] = "%.2f,%.2f";
// ref 0x1001e2b4
char aMapShift[10] = "map_shift";
// ref 0x1001e2c0
char aCommon_0[7] = "Common";
// ref 0x1001e2c8
char aD[3] = "%d";
// ref 0x1001e2cc
char aFirstStart[12] = "first_start";
// ref 0x1001e2d8
char aCommon_1[7] = "Common";
// ref 0x1001e2e0
char aD_0[3] = "%d";
// ref 0x1001e2e4
char aCrewAngryEvent[25] = "crew_angry_event_message";
// ref 0x1001e300
char aCommon_2[7] = "Common";
// ref 0x1001e308
char aSpriteD[9] = "sprite%d";
// ref 0x1001e314
char aSprites[8] = "Sprites";
// ref 0x1001e31c
char g_unk_1e31c[2] = ",";
// ref 0x1001e320
char aDS[6] = "%d,%s";
// ref 0x1001e328
char aSprites_0[8] = "Sprites";
// ref 0x1001e330
char aFlagsGerbDDTga[20] = "flags\\gerb%d-%d.tga";
// ref 0x1001e344
char aBackground[11] = "background";
// ref 0x1001e350
char aMainmap[8] = "MainMap";
// ref 0x1001e358
char aTitleD[8] = "title%d";
// ref 0x1001e360
char aMainmap_0[8] = "MainMap";
// ref 0x1001e368
char aRamka0[7] = "ramka0";
// ref 0x1001e370
char aMainmap_1[8] = "MainMap";
// ref 0x1001e378
char aCursors[8] = "cursors";
// ref 0x1001e380
char aMainmap_2[8] = "MainMap";
// ref 0x1001e388
char aSDTga[9] = "%s%d.tga";
// ref 0x1001e394
char aYakorTga[10] = "yakor.tga";
// ref 0x1001e3a0
char aMapCloseTga[14] = "map_close.tga";
// ref 0x1001e3b0
char aSS[6] = "%s%s\\";
// ref 0x1001e3b8
char aMapOpenTga[13] = "map_open.tga";
// ref 0x1001e3c8
char aMapRect[9] = "map_rect";
// ref 0x1001e3d4
char aMainmap_3[8] = "MainMap";
// ref 0x1001e3dc
char aMapPos[8] = "map_pos";
// ref 0x1001e3e4
char aMainmap_4[8] = "MainMap";
// ref 0x1001e3ec
char aMaskBlackTga[15] = "mask_black.tga";
// ref 0x1001e3fc
char aMaskBlackIslan[22] = "mask_black_island.tga";
// ref 0x1001e414
char aDD[6] = "%d,%d";
// ref 0x1001e41c
char aDCell[7] = "D_CELL";
// ref 0x1001e424
char aMainmap_5[8] = "MainMap";
// ref 0x1001e42c
char aShipTga[9] = "ship.tga";
// ref 0x1001e438
char aLbIslandup[12] = "lb_IslandUp";
// ref 0x1001e444
char aMainmap_6[8] = "MainMap";
// ref 0x1001e44c
char aLbIslanddown[14] = "lb_IslandDown";
// ref 0x1001e45c
char aMainmap_7[8] = "MainMap";
// ref 0x1001e464
char aLbExit[8] = "lb_Exit";
// ref 0x1001e46c
char aMainmap_8[8] = "MainMap";
// ref 0x1001e474
char aLbMenu[8] = "lb_Menu";
// ref 0x1001e47c
char aMainmap_9[8] = "MainMap";
// ref 0x1001e484
char aLbNavigations[15] = "lb_Navigations";
// ref 0x1001e494
char aMainmap_10[8] = "MainMap";
// ref 0x1001e49c
char aLbSetanchor[13] = "lb_SetAnchor";
// ref 0x1001e4ac
char aMainmap_11[8] = "MainMap";
// ref 0x1001e4b4
char aEditdesc[9] = "EditDesc";
// ref 0x1001e4c0
char aMainmap_12[8] = "MainMap";
// ref 0x1001e4c8
char aEdittime[9] = "EditTime";
// ref 0x1001e4d4
char aMainmap_13[8] = "MainMap";
// ref 0x1001e4dc
char aEditisland[11] = "EditIsland";
// ref 0x1001e4e8
char aMainmap_14[8] = "MainMap";
// ref 0x1001e4f0
char aEditanchor[11] = "EditAnchor";
// ref 0x1001e4fc
char aMainmap_15[8] = "MainMap";
// ref 0x1001e504
char aScrollIslands[15] = "scroll_islands";
// ref 0x1001e514
char aMainmap_16[8] = "MainMap";
// ref 0x1001e51c
char aEditmessages[13] = "EditMessages";
// ref 0x1001e52c
char aMainmap_17[8] = "MainMap";
// ref 0x1001e534
char aLbOk[6] = "lb_Ok";
// ref 0x1001e53c
char aMainmap_18[8] = "MainMap";
// ref 0x1001e544
char aLbYes[7] = "lb_Yes";
// ref 0x1001e54c
char aMainmap_19[8] = "MainMap";
// ref 0x1001e554
char aLbNo[6] = "lb_No";
// ref 0x1001e55c
char aMainmap_20[8] = "MainMap";
// ref 0x1001e564
char aLbYes1[8] = "lb_Yes1";
// ref 0x1001e56c
char aMainmap_21[8] = "MainMap";
// ref 0x1001e574
char aLbNo1[7] = "lb_No1";
// ref 0x1001e57c
char aMainmap_22[8] = "MainMap";
// ref 0x1001e584
char aLbContinue[12] = "lb_Continue";
// ref 0x1001e590
char aMainmap_23[8] = "MainMap";
// ref 0x1001e598
char aLbSail2island[15] = "lb_Sail2Island";
// ref 0x1001e5a8
char aMainmap_24[8] = "MainMap";
// ref 0x1001e5b0
char aTMaparmada[14] = "#t_MapArmada#";
// ref 0x1001e5c0
char aTMapfleet[13] = "#t_MapFleet#";
// ref 0x1001e5d0
char aWhiteMessagesT[19] = "white_messages.tga";
// ref 0x1001e5e4
char aMapMessageSpri[19] = "map_message_sprite";
// ref 0x1001e5f8
char aMainmap_25[8] = "MainMap";
// ref 0x1001e600
char aRb[3] = "rb";
// ref 0x1001e604
char aResourceImages_0[28] = "RESOURCE\\IMAGES\\MAP\\map.dat";
// ref 0x1001e620
char aError_0[6] = "Error";
// ref 0x1001e628
char aInitDwordApi2d[58] = "Init (DWORD*)_API_2D->SpriteLock(map_open) return < 10000";
// ref 0x1001e664
char aTHullstarted[14] = "t_HullStarted";
// ref 0x1001e674
char aTRigstarted[13] = "t_RigStarted";
// ref 0x1001e684
char aTCantrepairpla[19] = "t_CantRepairPlanks";
// ref 0x1001e698
char aTCantrepairsai[22] = "t_CantRepairSailcloth";
// ref 0x1001e6b0
char aTCantrepairdam[20] = "t_CantRepairDamages";
// ref 0x1001e6c4
char aTCantrepairski[18] = "t_CantRepairSkill";
// ref 0x1001e6d8
char aResourceIniMap_0[26] = "RESOURCE\\INI\\mapparam.ini";
// ref 0x1001e6f4
char aPatternD[10] = "pattern%d";
// ref 0x1001e700
char aMappatterns[12] = "MapPatterns";
// ref 0x1001e70c
char aDDDDDD[18] = "%d,%d,%d,%d,%d,%d";
// ref 0x1001e720
char aPatternS[10] = "Pattern%s";
// ref 0x1001e72c
char aMapD[6] = "map%d";
// ref 0x1001e734
char g_patternRowDelim[2] = ",";
// ref 0x1001e738
char aD_1[3] = "%d";
// ref 0x1001e73c
char aDD_0[6] = "%d,%d";
// ref 0x1001e744
char aDxdy[5] = "dxdy";
// ref 0x1001e74c
char aPatternisland[14] = "PatternIsland";
// ref 0x1001e75c
char aMapD_0[6] = "map%d";
// ref 0x1001e764
char aPatternisland_0[14] = "PatternIsland";
// ref 0x1001e774
char g_patternIslandDelim[2] = ",";
// ref 0x1001e778
char aD_2[3] = "%d";
// ref 0x1001e77c
char aResourceIniMap_1[26] = "RESOURCE\\INI\\mapparam.ini";
// ref 0x1001e798
char aD_3[3] = "%d";
// ref 0x1001e79c
char aFirstStart_0[12] = "first_start";
// ref 0x1001e7a8
char aCommon_3[7] = "Common";
// ref 0x1001e7b0
char aD_4[3] = "%d";
// ref 0x1001e7b4
char aNummessages[12] = "nummessages";
// ref 0x1001e7c0
char aMessages[9] = "Messages";
// ref 0x1001e7cc
char aMessageD[10] = "message%d";
// ref 0x1001e7d8
char aMessages_0[9] = "Messages";
// ref 0x1001e7e4
char aD_5[3] = "%d";
// ref 0x1001e7e8
char g_messageNumberDelim[2] = ",";
// ref 0x1001e7ec
char aMonths[9] = "#months#";
// ref 0x1001e7f8
char g_monthDelim[2] = ",";
// ref 0x1001e7fc
char aResourceIniMap_2[26] = "RESOURCE\\INI\\mapparam.ini";
// ref 0x1001e818
char aFF[6] = "%f,%f";
// ref 0x1001e820
char aPnt_0[4] = "pnt";
// ref 0x1001e824
char aCommon_4[7] = "Common";
// ref 0x1001e82c
char aFF_0[6] = "%f,%f";
// ref 0x1001e834
char aMapShift_0[10] = "map_shift";
// ref 0x1001e840
char aCommon_5[7] = "Common";
// ref 0x1001e848
char aD_6[3] = "%d";
// ref 0x1001e84c
char aCrewAngryEvent_0[25] = "crew_angry_event_message";
// ref 0x1001e868
char aCommon_6[7] = "Common";
// ref 0x1001e870
char aResourceIniMap_3[26] = "RESOURCE\\INI\\mapparam.ini";
// ref 0x1001e88c
char aResourceWorlds[30] = "RESOURCE\\WORLDS\\islands_x.idf";
// ref 0x1001e8ac
char aIslands_1[8] = "islands";
// ref 0x1001e8b4
char aIslands_2[8] = "Islands";
// ref 0x1001e8bc
char String1[5] = "name";
// ref 0x1001e8c4
char aD_7[3] = "%d";
// ref 0x1001e8c8
char g_islandListDelim[2] = ",";
// ref 0x1001e8cc
char aDDD[9] = "%d,%d,%d";
// ref 0x1001e8d8
char aMapCell[9] = "map_cell";
// ref 0x1001e8e4
char aClass[6] = "class";
// ref 0x1001e8ec
char aTown[5] = "town";
// ref 0x1001e8f4
char aD_8[3] = "%d";
// ref 0x1001e8f8
char aNation[7] = "nation";
// ref 0x1001e900
char aResourceTextsS[39] = "RESOURCE\\TEXTS\\%s\\GOODS\\ISLANDS\\%s.txt";
// ref 0x1001e928
char aResourceTextsS_0[39] = "RESOURCE\\TEXTS\\%s\\GOODS\\ISLANDS\\%s.nme";
// ref 0x1001e950
char aResourceIniMap_4[26] = "RESOURCE\\INI\\mapparam.ini";
// ref 0x1001e96c
char aD_9[3] = "%d";
// ref 0x1001e970
char aNumanchors[11] = "numanchors";
// ref 0x1001e97c
char aAnchors[8] = "Anchors";
// ref 0x1001e984
char aAnchorD[9] = "anchor%d";
// ref 0x1001e990
char aAnchors_0[8] = "Anchors";
// ref 0x1001e998
char aD_10[3] = "%d";
// ref 0x1001e99c
char g_anchorQuoteSearch[2] = "\"";
// ref 0x1001e9a0
char g_anchorQuoteDelim[2] = "\"";
// ref 0x1001e9a4
char aError_1[6] = "Error";
// ref 0x1001e9ac
char aShowislandcell[66] = "ShowIslandCell (DWORD*)_API_2D->SpriteLock(sprite) return < 10000";
// ref 0x1001e9f0
char aError_2[6] = "Error";
// ref 0x1001e9f8
char aShowislandcell_0[68] = "ShowIslandCell (DWORD*)_API_2D->SpriteLock(map_open) return < 10000";
// ref 0x1001ea3c
char aError_3[6] = "Error";
// ref 0x1001ea44
char aShowcellDwordA[60] = "ShowCell (DWORD*)_API_2D->SpriteLock(sprite) return < 10000";
// ref 0x1001ea80
char aError_4[6] = "Error";
// ref 0x1001ea88
char aShowcellDwordA_0[62] = "ShowCell (DWORD*)_API_2D->SpriteLock(map_open) return < 10000";
// ref 0x1001eac8
char aAvilia[7] = "avilia";
// ref 0x1001ead0
char aBelflor[8] = "Belflor";
// ref 0x1001ead8
char aHighrock[9] = "Highrock";
// ref 0x1001eae4
char aMap[4] = "Map";
// ref 0x1001eae8
char aMap_0[4] = "Map";
// ref 0x1001eaec
char aSll[4] = "sll";
// ref 0x1001eaf0
char aPlanks[7] = "Planks";
// ref 0x1001eaf8
char aSailcloth[10] = "Sailcloth";
// ref 0x1001eb04
char aS[4] = "%s\x0a";
// ref 0x1001eb08
char aS_0[4] = "%s\x0a";
// ref 0x1001eb0c
char aS_1[4] = "%s\x0a";
// ref 0x1001eb10
char aS_2[4] = "%s\x0a";
// ref 0x1001eb14
char aCmainmapStartn[56] = "CMainMap::StartNewSector(long island); api_core == NULL";
// ref 0x1001eb4c
char aS_3[2] = "s";
// ref 0x1001eb50
char aS_4[2] = "s";
// ref 0x1001eb54
char aS_5[2] = "s";
// ref 0x1001eb58
char aMapS[8] = "#map%s#";
// ref 0x1001eb60
char aMapS_0[8] = "#map%s#";
// ref 0x1001eb68
char aMapattack[10] = "mapattack";
// ref 0x1001eb74
char aMapattack_0[10] = "mapattack";
// ref 0x1001eb80
char aMapenemy[9] = "mapenemy";
// ref 0x1001eb8c
char aMapship[8] = "mapship";
// ref 0x1001eb94
char aMapattack_1[10] = "mapattack";
// ref 0x1001eba0
char aMapship_0[8] = "mapship";
// ref 0x1001eba8
char aMapattack_2[10] = "mapattack";
// ref 0x1001ebb4
char aMapenemy_0[9] = "mapenemy";
// ref 0x1001ebc0
char aMapmessagewar[16] = "#MapMessageWAR#";
// ref 0x1001ebd0
char aMapS_1[8] = "#map%s#";
// ref 0x1001ebd8
char aMapS_2[8] = "#map%s#";
// ref 0x1001ebe0
char aMapS1[9] = "#map%s1#";
// ref 0x1001ebec
char aMapmessageship[18] = "#MapMessageShips#";
// ref 0x1001ec00
char aMapshipsD[14] = "#mapships_%d#";
// ref 0x1001ec10
char aPatternD_0[12] = "#pattern%d#";
// ref 0x1001ec1c
char aMapmessageatta[19] = "#MapMessageAttack#";
// ref 0x1001ec30
char aAttackD[11] = "#attack%d#";
// ref 0x1001ec3c
char aMapS_3[8] = "#map%s#";
// ref 0x1001ec44
char aMapS_4[8] = "#map%s#";
// ref 0x1001ec4c
char aMapparamisland[25] = "#MapparamIslandNoNation#";
// ref 0x1001ec68
char aMapisland[10] = "mapisland";
// ref 0x1001ec74
char aDS_0[6] = "%d %s";
// ref 0x1001ec7c
char aPm[3] = "pm";
// ref 0x1001ec80
char aAm[3] = "am";
// ref 0x1001ec84
char aDSD0DS[16] = "%d %s\x0a%d:0%d %s";
// ref 0x1001ec94
char aPm_0[3] = "pm";
// ref 0x1001ec98
char aAm_0[3] = "am";
// ref 0x1001ec9c
char aDSDDS[15] = "%d %s\x0a%d:%d %s";
// ref 0x1001ecac
char aMapweek[8] = "mapweek";
// ref 0x1001ecb4
char aWicked[7] = "WICKED";
// ref 0x1001ecbc
char aS_6[3] = "%s";
// ref 0x1001ecc0
char aWicked_0[7] = "WICKED";
// ref 0x1001ecc8
char aS_7[3] = "%s";
// ref 0x1001eccc
char aClick[6] = "click";
// ref 0x1001ecd4
char aClick_0[6] = "click";
// ref 0x1001ecdc
char aClick_1[6] = "click";
// ref 0x1001ece4
char aClick_2[6] = "click";
// ref 0x1001ecec
char aMapevent2[10] = "mapevent2";
// ref 0x1001ecf8
char aPayYes[8] = "pay_yes";
// ref 0x1001ed00
char aPayNo[7] = "pay_no";
// ref 0x1001ed08
char aBuntr1[7] = "BuntR1";
// ref 0x1001ed10
char aS_8[2] = "s";
// ref 0x1001ed14
char aS_9[2] = "s";
// ref 0x1001ed18
char aS_10[3] = "%s";
// ref 0x1001ed1c
char aS_11[3] = "%s";
// ref 0x1001ed20
char aYakor[6] = "yakor";
// ref 0x1001ed50
char aPax[5] = ".PAX";
// ref 0x1001ed58
char g_buttonSuffixes[4][20] = {"-nor", "-hi", "-down", "-dis"};
// ref 0x1001eda8
int g_unk_1eda8[2] = {-1, -1};
// ref 0x1001eea0
char aResourceIniMap_5[21] = "RESOURCE\\INI\\map.ini";
// ref 0x1001eeb8
char aErrorNotFoundI[30] = "ERROR: Not found INI\\map.ini\x0a";
// ref 0x1001eed8
char aPath[5] = "PATH";
// ref 0x1001eee0
char aCommon_7[7] = "Common";
// ref 0x1001eee8
char aCursor[7] = "cursor";
// ref 0x1001eef0
char aCommon_8[7] = "Common";
// ref 0x1001eef8
char aTrans137Tga[14] = "trans_137.tga";
// ref 0x1001ef08
char aWhite137Tga[14] = "white_137.tga";
// ref 0x1001ef18
char aScrollUp[10] = "scroll_up";
// ref 0x1001ef24
char aCommon_9[7] = "Common";
// ref 0x1001ef2c
char aNorTga[9] = "-nor.tga";
// ref 0x1001ef38
char aHiTga[8] = "-hi.tga";
// ref 0x1001ef40
char aDownTga[10] = "-down.tga";
// ref 0x1001ef4c
char aScrollDown[12] = "scroll_down";
// ref 0x1001ef58
char aCommon_10[7] = "Common";
// ref 0x1001ef60
char aNorTga_0[9] = "-nor.tga";
// ref 0x1001ef6c
char aHiTga_0[8] = "-hi.tga";
// ref 0x1001ef74
char aDownTga_0[10] = "-down.tga";
// ref 0x1001ef80
char aScrollPolzunD[16] = "scroll_polzun%d";
// ref 0x1001ef90
char aCommon_11[7] = "Common";
// ref 0x1001ef98
char aFacesFaceDTga[17] = "FACES\\face%d.tga";
// ref 0x1001efac
char aColorS[9] = "Color_%s";
// ref 0x1001efb8
char aCommon_12[7] = "Common";
// ref 0x1001efc0
char aFramesSDTga[16] = "frames\\%s%d.tga";
// ref 0x1001efd0
char aFramesDecorSDT[22] = "frames\\decor\\%s%d.tga";
// ref 0x1001efe8
char aDDDD_0[12] = "%d,%d,%d,%d";
// ref 0x1001eff4
char aDDDDD[15] = "%d,%d,%d,%d,%d";
// ref 0x1001f004
char aMap_1[4] = "map";
// ref 0x1001f008
char aXo[4] = "xo:";
// ref 0x1001f00c
char g_layoutXoDelim[2] = ",";
// ref 0x1001f010
char aD_46[3] = "%d";
// ref 0x1001f014
char aYo[4] = "yo:";
// ref 0x1001f018
char g_layoutYoDelim[2] = ",";
// ref 0x1001f01c
char aD_47[3] = "%d";
// ref 0x1001f020
char aXl[4] = "xl:";
// ref 0x1001f024
char g_layoutXlDelim[2] = ",";
// ref 0x1001f028
char aD_48[3] = "%d";
// ref 0x1001f02c
char aYl[4] = "yl:";
// ref 0x1001f030
char g_layoutYlDelim[2] = ",";
// ref 0x1001f034
char aD_49[3] = "%d";
// ref 0x1001f038
char aXr[4] = "xr:";
// ref 0x1001f03c
char g_layoutXrDelim[2] = ",";
// ref 0x1001f040
char aD_50[3] = "%d";
// ref 0x1001f044
char aYr[4] = "yr:";
// ref 0x1001f048
char g_layoutYrDelim[2] = ",";
// ref 0x1001f04c
char aD_51[3] = "%d";
// ref 0x1001f050
char aFont[7] = "font:\"";
// ref 0x1001f058
char g_formatFontDelim[2] = ",";
// ref 0x1001f05c
char aDD_1[6] = "%d,%d";
// ref 0x1001f064
char aFile[7] = "file:\"";
// ref 0x1001f06c
char g_formatFileQuote[2] = "\"";
// ref 0x1001f070
char aRgb[6] = "rgb:\"";
// ref 0x1001f078
char aDDD_0[9] = "%d,%d,%d";
// ref 0x1001f084
char aTxt[6] = "txt:\"";
// ref 0x1001f08c
char g_formatTxtQuote[2] = "\"";
// ref 0x1001f090
char aRun[6] = "run:\"";
// ref 0x1001f098
char g_formatRunQuote[2] = "\"";
// ref 0x1001f09c
char aRgbfont[10] = "rgbfont:\"";
// ref 0x1001f0a8
char aDDD_1[9] = "%d,%d,%d";
// ref 0x1001f0b4
char aFont_0[7] = "font:\"";
// ref 0x1001f0bc
char g_textFontDelim[2] = ",";
// ref 0x1001f0c0
char aDD_2[6] = "%d,%d";
// ref 0x1001f0c8
char aType[6] = "type:";
// ref 0x1001f0d0
char g_textTypeDelim[2] = ",";
// ref 0x1001f0d4
char aD_11[3] = "%d";
// ref 0x1001f0d8
char aShadow[8] = "shadow:";
// ref 0x1001f0e0
char g_textShadowDelim[2] = ",";
// ref 0x1001f0e4
char aD_12[3] = "%d";
// ref 0x1001f0e8
char aDx[4] = "dx:";
// ref 0x1001f0ec
char g_textDxQuote[2] = "\"";
// ref 0x1001f0f0
char aD_13[3] = "%d";
// ref 0x1001f0f4
char aDy[4] = "dy:";
// ref 0x1001f0f8
char g_textDyQuote[2] = "\"";
// ref 0x1001f0fc
char aD_14[3] = "%d";
// ref 0x1001f100
char aRgb_0[6] = "rgb:\"";
// ref 0x1001f108
char aDDD_2[9] = "%d,%d,%d";
// ref 0x1001f114
char aRgb1[7] = "rgb1:\"";
// ref 0x1001f11c
char aDDD_3[9] = "%d,%d,%d";
// ref 0x1001f128
char aFont_2[7] = "font:\"";
// ref 0x1001f134
char aDD_6[6] = "%d,%d";
// ref 0x1001f13c
char aTxt_1[6] = "txt:\"";
// ref 0x1001f148
char aDx_1[4] = "dx:";
// ref 0x1001f150
char aD_52[3] = "%d";
// ref 0x1001f154
char aDy_1[4] = "dy:";
// ref 0x1001f15c
char aD_53[3] = "%d";
// ref 0x1001f160
char aXo_0[4] = "xo:";
// ref 0x1001f164
char aYo_0[4] = "yo:";
// ref 0x1001f168
char aXl_0[4] = "xl:";
// ref 0x1001f16c
char aYl_0[4] = "yl:";
// ref 0x1001f170
char aXr_0[4] = "xr:";
// ref 0x1001f174
char aYr_0[4] = "yr:";
// ref 0x1001f178
char aRgb_1[6] = "rgb:\"";
// ref 0x1001f180
char aDDD_12[9] = "%d,%d,%d";
// ref 0x1001f18c
char aRgbfont_1[10] = "rgbfont:\"";
// ref 0x1001f198
char aDDD_13[9] = "%d,%d,%d";
// ref 0x1001f1a4
char aD_54[3] = "%d";
// ref 0x1001f1a8
char aD_55[3] = "%d";
// ref 0x1001f1ac
char aFont_1[7] = "font:\"";
// ref 0x1001f1b4
char g_buttonFontDelim[2] = ",";
// ref 0x1001f1b8
char aDD_3[6] = "%d,%d";
// ref 0x1001f1c0
char aFile_0[7] = "file:\"";
// ref 0x1001f1c8
char g_buttonFileQuote[2] = "\"";
// ref 0x1001f1cc
char aSSTga[9] = "%s%s.tga";
// ref 0x1001f1d8
char aType_0[6] = "type:";
// ref 0x1001f1e0
char g_buttonTypeDelim[2] = ",";
// ref 0x1001f1e4
char aD_15[3] = "%d";
// ref 0x1001f1e8
char aTxt1[7] = "txt1:\"";
// ref 0x1001f1f0
char g_buttonCaption2Quote[2] = "\"";
// ref 0x1001f1f4
char aTxt_0[6] = "txt:\"";
// ref 0x1001f1fc
char g_buttonCaptionQuote[2] = "\"";
// ref 0x1001f200
char aASa[5] = "A%sA";
// ref 0x1001f208
char aS_12[3] = "%s";
// ref 0x1001f20c
char aDx_0[4] = "dx:";
// ref 0x1001f210
char aD_16[3] = "%d";
// ref 0x1001f214
char aDy_0[4] = "dy:";
// ref 0x1001f218
char aD_17[3] = "%d";
// ref 0x1001f21c
char aRun_0[6] = "run:\"";
// ref 0x1001f224
char g_buttonRunQuote[2] = "\"";
// ref 0x1001f228
char aRgbn[7] = "rgbn:\"";
// ref 0x1001f230
char aDDD_4[9] = "%d,%d,%d";
// ref 0x1001f23c
char aRgba[7] = "rgba:\"";
// ref 0x1001f244
char aDDD_5[9] = "%d,%d,%d";
// ref 0x1001f250
char aRgbd[7] = "rgbd:\"";
// ref 0x1001f258
char aDDD_6[9] = "%d,%d,%d";
// ref 0x1001f264
char aRgbi[7] = "rgbi:\"";
// ref 0x1001f26c
char aDDD_7[9] = "%d,%d,%d";
// ref 0x1001f278
char aRgbfont_0[10] = "rgbfont:\"";
// ref 0x1001f284
char aDDD_8[9] = "%d,%d,%d";
// ref 0x1001f290
char aS_19[3] = "%s";
// ref 0x1001f294
char aS_20[3] = "%s";
// ref 0x1001f298
char aDDDDDDDD[24] = "%d,%d,%d,%d,%d,%d,%d,%d";
// ref 0x1001f2b0
char *g_monthNames[12] = {aJanuary, aFebruary, aMarch,     aApril,   aMay,      aJune,
                          aJuly,    aAugust,   aSeptember, aOctober, aNovember, aDecember};
// ref 0x1001f2e0
char aJanuary[8] = "January";
// ref 0x1001f2e8
char aFebruary[9] = "February";
// ref 0x1001f2f4
char aMarch[6] = "March";
// ref 0x1001f2fc
char aApril[6] = "April";
// ref 0x1001f304
char aMay[4] = "May";
// ref 0x1001f308
char aJune[5] = "June";
// ref 0x1001f310
char aJuly[5] = "July";
// ref 0x1001f318
char aAugust[7] = "August";
// ref 0x1001f320
char aSeptember[10] = "September";
// ref 0x1001f32c
char aOctober[8] = "October";
// ref 0x1001f334
char aNovember[9] = "November";
// ref 0x1001f340
char aDecember[9] = "December";
// ref 0x1001f34c
char aSDDDD[17] = "%s %d, %d, %d.%d";
// ref 0x1001f360
char aResourceWorlds_0[26] = "RESOURCE\\WORLDS\\ships.idf";
// ref 0x1001f37c
char aClass_0[6] = "class";
// ref 0x1001f384
char aD_18[3] = "%d";
// ref 0x1001f388
char aClass_1[6] = "class";
// ref 0x1001f390
char aD_19[3] = "%d";
// ref 0x1001f394
char aName_0[5] = "name";
// ref 0x1001f39c
char aType_1[5] = "type";
// ref 0x1001f3a4
char aD_20[3] = "%d";
// ref 0x1001f3a8
char aCapacity[9] = "capacity";
// ref 0x1001f3b4
char aD_21[3] = "%d";
// ref 0x1001f3b8
char aMaxcrew[8] = "maxcrew";
// ref 0x1001f3c0
char aD_22[3] = "%d";
// ref 0x1001f3c4
char aMincrew[8] = "mincrew";
// ref 0x1001f3cc
char aD_23[3] = "%d";
// ref 0x1001f3d0
char aLength[7] = "length";
// ref 0x1001f3d8
char g_speedRateFormat[3] = "%f";
// ref 0x1001f3dc
char aSpeedrate[10] = "speedrate";
// ref 0x1001f3e8
char g_turnRateFormat[3] = "%f";
// ref 0x1001f3ec
char aTurnrate[9] = "turnrate";
// ref 0x1001f3f8
char aD_24[3] = "%d";
// ref 0x1001f3fc
char aHitpoint[9] = "hitpoint";
// ref 0x1001f408
char aDD_4[6] = "%d,%d";
// ref 0x1001f410
char aDraft[6] = "draft";
// ref 0x1001f418
char aD_25[3] = "%d";
// ref 0x1001f41c
char aDamagemin[10] = "damagemin";
// ref 0x1001f428
char aDDD_9[9] = "%d,%d,%d";
// ref 0x1001f434
char aCannonback[11] = "cannonback";
// ref 0x1001f440
char aD_26[3] = "%d";
// ref 0x1001f444
char aCannonforward[14] = "cannonforward";
// ref 0x1001f454
char aD_27[3] = "%d";
// ref 0x1001f458
char aCannonstotal[13] = "cannonstotal";
// ref 0x1001f468
char aD_28[3] = "%d";
// ref 0x1001f46c
char aBuyprice[9] = "buyprice";
// ref 0x1001f478
char aD_29[3] = "%d";
// ref 0x1001f47c
char aSellprice[10] = "sellprice";
// ref 0x1001f488
char aD_30[3] = "%d";
// ref 0x1001f48c
char aWeaponType[12] = "weapon_type";
// ref 0x1001f498
char aDDD_10[9] = "%d,%d,%d";
// ref 0x1001f4a4
char aDeckcannons[12] = "deckcannons";
// ref 0x1001f4b0
char aFilename[9] = "filename";
// ref 0x1001f4bc
char aResourceWorlds_1[28] = "RESOURCE\\WORLDS\\cannons.idf";
// ref 0x1001f4d8
char aName_1[5] = "name";
// ref 0x1001f4e0
char aFilename_0[9] = "filename";
// ref 0x1001f4ec
char aD_31[3] = "%d";
// ref 0x1001f4f0
char aFirerange[10] = "firerange";
// ref 0x1001f4fc
char g_cannonDamageFormat[3] = "%f";
// ref 0x1001f500
char aDamage[7] = "damage";
// ref 0x1001f508
char aD_32[3] = "%d";
// ref 0x1001f50c
char aReloadtime[11] = "reloadtime";
// ref 0x1001f518
char aD_33[3] = "%d";
// ref 0x1001f51c
char aWeight[7] = "weight";
// ref 0x1001f524
char aD_34[3] = "%d";
// ref 0x1001f528
char aPrice[6] = "price";
// ref 0x1001f530
char aDDDDD_0[15] = "%d,%d,%d,%d,%d";
// ref 0x1001f540
char aParams[7] = "params";
// ref 0x1001f548
char aFilename_1[9] = "filename";
// ref 0x1001f554
char aResourceWorlds_7[27] = "RESOURCE\\WORLDS\\shells.idf";
// ref 0x1001f570
char aShelltypes[11] = "shelltypes";
// ref 0x1001f57c
char aD_56[3] = "%d";
// ref 0x1001f580
char aClass_4[6] = "class";
// ref 0x1001f588
char aShellD[8] = "shell%d";
// ref 0x1001f590
char aD_57[3] = "%d";
// ref 0x1001f594
char aHull[5] = "hull";
// ref 0x1001f59c
char aD_58[3] = "%d";
// ref 0x1001f5a0
char aRigging[8] = "rigging";
// ref 0x1001f5a8
char aD_59[3] = "%d";
// ref 0x1001f5ac
char aCrew[5] = "crew";
// ref 0x1001f5b4
char aD_60[3] = "%d";
// ref 0x1001f5b8
char aWeight_0[7] = "weight";
// ref 0x1001f5c0
char aD_61[3] = "%d";
// ref 0x1001f5c4
char aBuy[4] = "buy";
// ref 0x1001f5c8
char aD_62[3] = "%d";
// ref 0x1001f5cc
char aSell[5] = "sell";
// ref 0x1001f5d4
char aD_63[3] = "%d";
// ref 0x1001f5d8
char aRangeadjust[12] = "rangeadjust";
// ref 0x1001f5e4
char aFilename_6[9] = "filename";
// ref 0x1001f5f0
char aResourceWorlds_2[28] = "RESOURCE\\WORLDS\\nations.idf";
// ref 0x1001f60c
char aName_2[5] = "name";
// ref 0x1001f614
char aFilename_2[9] = "filename";
// ref 0x1001f620
char aText[5] = "text";
// ref 0x1001f628
char aMusic[6] = "music";
// ref 0x1001f630
char aResourceWorlds_8[25] = "RESOURCE\\WORLDS\\crew.idf";
// ref 0x1001f64c
char aCrewtypes[10] = "crewtypes";
// ref 0x1001f658
char aD_64[3] = "%d";
// ref 0x1001f65c
char aClass_5[6] = "class";
// ref 0x1001f664
char aCrewD[7] = "crew%d";
// ref 0x1001f66c
char aD_65[3] = "%d";
// ref 0x1001f670
char aBuy_0[4] = "buy";
// ref 0x1001f674
char aResourceWorlds_3[28] = "RESOURCE\\WORLDS\\officer.idf";
// ref 0x1001f690
char aName_3[5] = "name";
// ref 0x1001f698
char aD_35[3] = "%d";
// ref 0x1001f69c
char aClass_2[6] = "class";
// ref 0x1001f6a4
char aD_36[3] = "%d";
// ref 0x1001f6a8
char aShipclass[10] = "shipclass";
// ref 0x1001f6b4
char aD_37[3] = "%d";
// ref 0x1001f6b8
char aGradation[10] = "gradation";
// ref 0x1001f6c4
char aD_38[3] = "%d";
// ref 0x1001f6c8
char aMin[4] = "min";
// ref 0x1001f6cc
char aD_44[3] = "%d";
// ref 0x1001f6d0
char aMax[4] = "max";
// ref 0x1001f6d4
char aD_45[3] = "%d";
// ref 0x1001f6d8
char aSalary[7] = "Salary";
// ref 0x1001f6e0
char aText_0[5] = "text";
// ref 0x1001f6e8
char aNoExitsText[14] = "no_exits_text";
// ref 0x1001f6f8
char aS_13[3] = "%s";
// ref 0x1001f6fc
char aFilename_3[9] = "filename";
// ref 0x1001f708
char a0[2] = "0";
// ref 0x1001f70c
char aResourceWorlds_4[26] = "RESOURCE\\WORLDS\\items.idf";
// ref 0x1001f728
char aName_4[5] = "name";
// ref 0x1001f730
char aFilename_4[9] = "filename";
// ref 0x1001f73c
char aS_14[3] = "%s";
// ref 0x1001f740
char aDescription[12] = "description";
// ref 0x1001f74c
char aS_15[3] = "%s";
// ref 0x1001f750
char aResourceWorlds_5[27] = "RESOURCE\\WORLDS\\skills.idf";
// ref 0x1001f76c
char aName_5[5] = "name";
// ref 0x1001f774
char aS_16[3] = "%s";
// ref 0x1001f778
char aFilename_5[9] = "filename";
// ref 0x1001f784
char aD_39[3] = "%d";
// ref 0x1001f788
char aUpgradePerPoin[18] = "upgrade_per_point";
// ref 0x1001f79c
char aD_40[3] = "%d";
// ref 0x1001f7a0
char aMinValue[10] = "min_value";
// ref 0x1001f7ac
char aD_41[3] = "%d";
// ref 0x1001f7b0
char aMaxValue[10] = "max_value";
// ref 0x1001f7bc
char aS_17[3] = "%s";
// ref 0x1001f7c0
char aText_1[5] = "text";
// ref 0x1001f7c8
char aResourceWorlds_6[30] = "RESOURCE\\WORLDS\\islands_x.idf";
// ref 0x1001f7e8
char aName_6[5] = "name";
// ref 0x1001f7f0
char aClass_3[6] = "class";
// ref 0x1001f7f8
char aD_42[3] = "%d";
// ref 0x1001f7fc
char aMapCell_0[9] = "map_cell";
// ref 0x1001f808
char aDDD_11[9] = "%d,%d,%d";
// ref 0x1001f814
char aType_2[5] = "type";
// ref 0x1001f81c
char aTradeName[11] = "trade_name";
// ref 0x1001f828
char aTown_0[5] = "town";
// ref 0x1001f830
char aD_43[3] = "%d";
// ref 0x1001f834
char aNation_0[7] = "nation";
// ref 0x1001f83c
char OutputString[24] = "ERROR: Check ships.idf\x0a";
// ref 0x1001f854
char aErrorCheckCann[26] = "ERROR: Check cannons.idf\x0a";
// ref 0x1001f870
char aErrorCheckNati[26] = "ERROR: Check Nations.idf\x0a";
// ref 0x1001f88c
char aErrorCheckOffi[27] = "ERROR: Check officers.idf\x0a";
// ref 0x1001f8a8
char aErrorCheckItem[24] = "ERROR: Check items.idf\x0a";
// ref 0x1001f8c0
char aErrorCheckSkil[25] = "ERROR: Check skills.idf\x0a";
// ref 0x1001f8dc
char aErrorCheckIsla[28] = "ERROR: Check islands_x.idf\x0a";
// ref 0x1001f8f8
char aClick_3[6] = "click";
// ref 0x1001f900
char aAbcd[5] = "ABCD";
// ref 0x1001f908
char g_wordBreakChars[17] = ".,;:\"'()^%$!?<>&";
// ref 0x1001f91c
char aD_66[3] = "%d";
// ref 0x1001f920
char g_pathSeparator[2] = "\\";
// ref 0x1001f924
char aResourceTextsS_1[36] = "RESOURCE\\TEXTS\\%s\\INI\\interface.ini";
// ref 0x1001f948
char g_templateStartToken[2] = "#";
// ref 0x1001f94c
char g_templateDelimiter[2] = "#";
// ref 0x1001f950
char AppName[5] = "main";
// ref 0x1001f958
char g_templateEndToken[2] = "#";
// ref 0x1001f95c
char aS_21[5] = "#%s#";
// ref 0x1001f964
char aS_18[5] = "#%s#";
// ref 0x1001f96c
char g_appTokenStart[2] = "@";
// ref 0x1001f970
char g_appDelimiter[2] = "@";
// ref 0x1001f974
char g_appTokenEnd[2] = "@";
// ref 0x1001f978
char aDDDD[12] = "%d,%d,%d,%d";
// ref 0x1001f984
char aDDDDS[15] = "%d,%d,%d,%d,%s";
// ref 0x1001f994
char aDDDD_1[12] = "%d,%d,%d,%d";
// ref 0x1001f9a0
char aDDDDS_0[15] = "%d,%d,%d,%d,%s";
// ref 0x1001f9b0
char aDD_5[6] = "%d,%d";
// ref 0x1001f9b8
char aErrorNewfontAp[39] = "ERROR: Newfont - API || API2D == NULL\x0a";
// ref 0x1001f9e0
char aResourceIni[14] = "RESOURCE\\INI\\";
// ref 0x1001f9f0
char aFontsIni[10] = "fonts.ini";
// ref 0x1001f9fc
char aFDDS[12] = "%f,%d,%d,%s";
// ref 0x1001fa08
char String2[8] = "seadogs";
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
char aR[2] = "r";
// ref 0x1001fa3c
char aR_FA3C[2] = "r";
// ref 0x1001fa40
char aComma_FA40[4] = ",";
// ref 0x1001fa44
char aSS_0[5] = "%s%s";
// ref 0x1001fa4c
char aSS_1[5] = "%s%s";
// ref 0x1001fa54
char aRb_0[3] = "rb";
// ref 0x1001fa58
char aWB[4] = "w+b";
