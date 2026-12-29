// Module data for MAP, extracted from the reference image.
#include <windows.h>
#include "api2d.h"
#include "MAP.h"
#include "MAP_data.h"

// ref 0x1001b14c
const char g_logCMainMapCtor[21] = "CMainMap::CMainMap()";
// ref 0x1001b164
const char g_logSaveAllFiles[30] = "void CMainMap::SaveAllFiles()";
// ref 0x1001b184
const char g_logCMainMapDtor[22] = "CMainMap::~CMainMap()";
// ref 0x1001b19c
const char g_logLoadFlags[27] = "void CMainMap::LoadFlags()";
// ref 0x1001b1b8
const char g_logInit[22] = "void CMainMap::Init()";
// ref 0x1001b1d0
const char g_logUpdateIslandsLayer[36] = "void CMainMap::UpdateIslandsLayer()";
// ref 0x1001b1f4
const char g_logLoadPatterns[30] = "void CMainMap::LoadPatterns()";
// ref 0x1001b214
const char g_logLoadMessages[30] = "void CMainMap::LoadMessages()";
// ref 0x1001b234
const char g_logLoadSprites[29] = "void CMainMap::LoadSprites()";
// ref 0x1001b254
const char g_logLoadIslands[29] = "void CMainMap::LoadIslands()";
// ref 0x1001b274
const char g_logLoadAnchors[29] = "void CMainMap::LoadAnchors()";
// ref 0x1001b294
const char g_logShowIslandCell[70] = "BOOL CMainMap::ShowIslandCell(long x, long y, long flag, long sprite)";
// ref 0x1001b2dc
const char g_logShowCell[64] = "BOOL CMainMap::ShowCell(long x, long y, long flag, long sprite)";
// ref 0x1001b31c
const char g_logStart[23] = "void CMainMap::Start()";
// ref 0x1001b334
const char g_logStop[22] = "BOOL CMainMap::Stop()";
// ref 0x1001b34c
const char g_logRealize[25] = "BOOL CMainMap::Realize()";
// ref 0x1001b368
const char g_logCheckCell[36] = "void CMainMap::CheckCell(long CELL)";
// ref 0x1001b38c
const char g_logWaitForTime[44] = "void CMainMap::WaitForTime(DWORD DeltaTime)";
// ref 0x1001b3b8
const char g_logStartNewSector[43] = "void CMainMap::StartNewSector(long island)";
// ref 0x1001b3e4
const char g_logStartNewSectorNoApi[56] = "CMainMap::StartNewSector(long island); api_core == NULL";
// ref 0x1001b41c
const char g_logGetNationFromLayer[95] =
    "long CMainMap::GetNationFromLayer(long layer, long x, long z, long near_island, long *pattern)";
// ref 0x1001b47c
const char g_logGetShipTypeByClassRange[74] =
    "long CMainMap::GetShipType(BOOL merchant, long min_class, long max_class)";
// ref 0x1001b4c8
const char g_logGetShipTypeByClass[59] = "long CMainMap::GetShipType(BOOL merchant, long class_code)";
// ref 0x1001b504
const char g_logProcessPattern[69] = "long CMainMap::ProcessPattern(long idx, long _nation, long _pattern)";
// ref 0x1001b54c
const char g_logCalculateOurEnemyHP[65] = "void CMainMap::CalculateOurEnemyHP(long *our_hp, long *enemy_hp)";
// ref 0x1001b590
const char g_logIsEnemy[51] = "BOOL CMainMap::isEnemy(long nation1, long nation2)";
// ref 0x1001b5c4
const char g_logGetWar[107] =
    "BOOL CMainMap::GetWar(long exist_layer, long x, long y, long first_nation, long near_island, long *nation)";
// ref 0x1001b630
const char g_logMapSailAndEvent[66] = "void CMainMap::MapSailAndEvent(DWORD DeltaTime, float x, float z)";
// ref 0x1001b674
const char g_logOpenIslandByName[62] = "void CMainMap::OpenIsland(char *_NewIslandName,BOOL set_ship)";
// ref 0x1001b6b4
const char g_logOpenIslandByIndex[45] = "void CMainMap::OpenIsland(long i, long cell)";
// ref 0x1001b6e4
const char g_logExecute[40] = "BOOL CMainMap::Execute(DWORD DeltaTime)";
// ref 0x1001b70c
const char g_logProcessMessageData[45] = "BOOL CMainMap::ProcessMessage(LPBYTE pMData)";
// ref 0x1001b73c
const char g_logGoGoGo[24] = "void CMainMap::GoGoGo()";
// ref 0x1001b754
const char g_logProcessMessage[68] = "BOOL CMainMap::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)";
// ref 0x1001b798
const char g_logDrawIslands[29] = "void CMainMap::DrawIslands()";
// ref 0x1001b7b8
const char g_logDrawAnchors[29] = "void CMainMap::DrawAnchors()";
// ref 0x1001b7d8
const char g_logDrawIslandsFlags[34] = "void CMainMap::DrawIslandsFlags()";
// ref 0x1001b7fc
const char g_logSetMessages[61] = "void CMainMap::SetMessages(BOOL flag,long message,char *txt)";
// ref 0x1001b83c
const char g_logSetReputationMessage[38] = "long CMainMap::SetReputationMessage()";
// ref 0x1001b864
const char g_logTryBuntInSea[30] = "void CMainMap::TryBuntInSea()";
// ref 0x1001b884
const char g_logTryBunt[25] = "void CMainMap::TryBunt()";
// ref 0x1001b8a0
const char g_logProcessButtonYes[34] = "void CMainMap::ProcessButtonYes()";
// ref 0x1001b8c4
const char g_logPressExit[27] = "void CMainMap::PressExit()";
// ref 0x1001b8e0
const char g_logButtonCallback[54] = "void CMainMap::ButtonCallback(CButton *b, char *Temp)";
// ref 0x1001b918
const char g_logEditCallback[50] = "void CMainMap::EditCallback(CEdit *e, char *Temp)";
// ref 0x1001b94c
const char g_logEditMessagesCallback[58] = "void CMainMap::EditMessagesCallback(CEdit *e, char *Temp)";
// ref 0x1001b988
const char g_logEditAnchorCallback[56] = "void CMainMap::EditAnchorCallback(CEdit *e, char *Temp)";
// ref 0x1001b9c0
const char g_logSail2Island[40] = "BOOL CMainMap::Sail2Island(long island)";
// ref 0x1001b9e8
const char g_logEditIslandCallback[56] = "void CMainMap::EditIslandCallback(CEdit *e, char *Temp)";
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
const char g_logMapInit[24] = "MAP::Init(void * __API)";
// ref 0x1001bb14
float g_uiBaseScaleY = 0.00166666671f;
// ref 0x1001bb18
float g_uiBaseScaleX = 0.00124999997f;
// ref 0x1001bb1c
float g_unk_1bb1c = 0.100000001f;
// ref 0x1001bb28
float g_editBoxScrollWidth = 22.0f;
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
int g_whiteMessagesTexture = INVALID_TEXTURE;
// ref 0x1001e054
int g_mapMessageTexture2 = INVALID_TEXTURE;
// ref 0x1001e058
int g_lastClickTick = 1000;
// ref 0x1001e05c
int g_lastMessageValue = -1;
// ref 0x1001e060
char g_monthTable[13][32] = {"",     "January", "February",  "March",   "April",    "May",     "June",
                             "July", "August",  "September", "October", "November", "December"};
// ref 0x1001e200
int g_firstMovePending = 1;
// ref 0x1001e204
int g_unk_1e204 = 97;
// ref 0x1001e208
// ref 0x1001e218
// ref 0x1001e21c
// ref 0x1001e220
// ref 0x1001e23c
// ref 0x1001e244
// ref 0x1001e25c
// ref 0x1001e278
// ref 0x1001e280
// ref 0x1001e288
// ref 0x1001e290
// ref 0x1001e29c
// ref 0x1001e2a0
// ref 0x1001e2a8
// ref 0x1001e2b4
// ref 0x1001e2c0
// ref 0x1001e2c8
// ref 0x1001e2cc
// ref 0x1001e2d8
// ref 0x1001e2e0
// ref 0x1001e2e4
// ref 0x1001e300
// ref 0x1001e308
// ref 0x1001e314
// ref 0x1001e31c
// ref 0x1001e320
// ref 0x1001e328
// ref 0x1001e330
// ref 0x1001e344
// ref 0x1001e350
// ref 0x1001e358
// ref 0x1001e360
// ref 0x1001e368
// ref 0x1001e370
// ref 0x1001e378
// ref 0x1001e380
// ref 0x1001e388
// ref 0x1001e394
// ref 0x1001e3a0
// ref 0x1001e3b0
// ref 0x1001e3b8
// ref 0x1001e3c8
// ref 0x1001e3d4
// ref 0x1001e3dc
// ref 0x1001e3e4
// ref 0x1001e3ec
// ref 0x1001e3fc
// ref 0x1001e414
// ref 0x1001e41c
// ref 0x1001e424
// ref 0x1001e42c
// ref 0x1001e438
// ref 0x1001e444
// ref 0x1001e44c
// ref 0x1001e45c
// ref 0x1001e464
// ref 0x1001e46c
// ref 0x1001e474
// ref 0x1001e47c
// ref 0x1001e484
// ref 0x1001e494
// ref 0x1001e49c
// ref 0x1001e4ac
// ref 0x1001e4b4
// ref 0x1001e4c0
// ref 0x1001e4c8
// ref 0x1001e4d4
// ref 0x1001e4dc
// ref 0x1001e4e8
// ref 0x1001e4f0
// ref 0x1001e4fc
// ref 0x1001e504
// ref 0x1001e514
// ref 0x1001e51c
// ref 0x1001e52c
// ref 0x1001e534
// ref 0x1001e53c
// ref 0x1001e544
// ref 0x1001e54c
// ref 0x1001e554
// ref 0x1001e55c
// ref 0x1001e564
// ref 0x1001e56c
// ref 0x1001e574
// ref 0x1001e57c
// ref 0x1001e584
// ref 0x1001e590
// ref 0x1001e598
// ref 0x1001e5a8
// ref 0x1001e5b0
// ref 0x1001e5c0
// ref 0x1001e5d0
// ref 0x1001e5e4
// ref 0x1001e5f8
// ref 0x1001e600
// ref 0x1001e604
// ref 0x1001e620
// ref 0x1001e628
// ref 0x1001e664
// ref 0x1001e674
// ref 0x1001e684
// ref 0x1001e698
// ref 0x1001e6b0
// ref 0x1001e6c4
// ref 0x1001e6d8
// ref 0x1001e6f4
// ref 0x1001e700
// ref 0x1001e70c
// ref 0x1001e720
// ref 0x1001e72c
// ref 0x1001e734
// ref 0x1001e738
// ref 0x1001e73c
// ref 0x1001e744
// ref 0x1001e74c
// ref 0x1001e75c
// ref 0x1001e764
// ref 0x1001e774
// ref 0x1001e778
// ref 0x1001e77c
// ref 0x1001e798
// ref 0x1001e79c
// ref 0x1001e7a8
// ref 0x1001e7b0
// ref 0x1001e7b4
// ref 0x1001e7c0
// ref 0x1001e7cc
// ref 0x1001e7d8
// ref 0x1001e7e4
// ref 0x1001e7e8
// ref 0x1001e7ec
// ref 0x1001e7f8
// ref 0x1001e7fc
// ref 0x1001e818
// ref 0x1001e820
// ref 0x1001e824
// ref 0x1001e82c
// ref 0x1001e834
// ref 0x1001e840
// ref 0x1001e848
// ref 0x1001e84c
// ref 0x1001e868
// ref 0x1001e870
// ref 0x1001e88c
// ref 0x1001e8ac
// ref 0x1001e8b4
// ref 0x1001e8bc
// ref 0x1001e8c4
// ref 0x1001e8c8
// ref 0x1001e8cc
// ref 0x1001e8d8
// ref 0x1001e8e4
// ref 0x1001e8ec
// ref 0x1001e8f4
// ref 0x1001e8f8
// ref 0x1001e900
// ref 0x1001e928
// ref 0x1001e950
// ref 0x1001e96c
// ref 0x1001e970
// ref 0x1001e97c
// ref 0x1001e984
// ref 0x1001e990
// ref 0x1001e998
// ref 0x1001e99c
// ref 0x1001e9a0
// ref 0x1001e9a4
// ref 0x1001e9ac
// ref 0x1001e9f0
// ref 0x1001e9f8
// ref 0x1001ea3c
// ref 0x1001ea44
// ref 0x1001ea80
// ref 0x1001ea88
// ref 0x1001eac8
// ref 0x1001ead0
// ref 0x1001ead8
// ref 0x1001eae4
// ref 0x1001eae8
// ref 0x1001eaec
// ref 0x1001eaf0
// ref 0x1001eaf8
// ref 0x1001eb04
// ref 0x1001eb08
// ref 0x1001eb0c
// ref 0x1001eb10
// ref 0x1001eb14
// ref 0x1001eb4c
// ref 0x1001eb50
// ref 0x1001eb54
// ref 0x1001eb58
// ref 0x1001eb60
// ref 0x1001eb68
// ref 0x1001eb74
// ref 0x1001eb80
// ref 0x1001eb8c
// ref 0x1001eb94
// ref 0x1001eba0
// ref 0x1001eba8
// ref 0x1001ebb4
// ref 0x1001ebc0
// ref 0x1001ebd0
// ref 0x1001ebd8
// ref 0x1001ebe0
// ref 0x1001ebec
// ref 0x1001ec00
// ref 0x1001ec10
// ref 0x1001ec1c
// ref 0x1001ec30
// ref 0x1001ec3c
// ref 0x1001ec44
// ref 0x1001ec4c
// ref 0x1001ec68
// ref 0x1001ec74
// ref 0x1001ec7c
// ref 0x1001ec80
// ref 0x1001ec84
// ref 0x1001ec94
// ref 0x1001ec98
// ref 0x1001ec9c
// ref 0x1001ecac
// ref 0x1001ecb4
// ref 0x1001ecbc
// ref 0x1001ecc0
// ref 0x1001ecc8
// ref 0x1001eccc
// ref 0x1001ecd4
// ref 0x1001ecdc
// ref 0x1001ece4
// ref 0x1001ecec
// ref 0x1001ecf8
// ref 0x1001ed00
// ref 0x1001ed08
// ref 0x1001ed10
// ref 0x1001ed14
// ref 0x1001ed18
// ref 0x1001ed1c
// ref 0x1001ed20
// ref 0x1001ed50
// ref 0x1001ed58
char g_buttonSuffixes[4][20] = {"-nor", "-hi", "-down", "-dis"};
// ref 0x1001eda8
int g_activeMapIndex = -1;
// ref 0x1001edac
int g_unk_1edac = -1;
// ref 0x1001eea0
// ref 0x1001eeb8
// ref 0x1001eed8
// ref 0x1001eee0
// ref 0x1001eee8
// ref 0x1001eef0
// ref 0x1001eef8
// ref 0x1001ef08
// ref 0x1001ef18
// ref 0x1001ef24
// ref 0x1001ef2c
// ref 0x1001ef38
// ref 0x1001ef40
// ref 0x1001ef4c
// ref 0x1001ef58
// ref 0x1001ef60
// ref 0x1001ef6c
// ref 0x1001ef74
// ref 0x1001ef80
// ref 0x1001ef90
// ref 0x1001ef98
// ref 0x1001efac
// ref 0x1001efb8
// ref 0x1001efc0
// ref 0x1001efd0
// ref 0x1001efe8
// ref 0x1001eff4
// ref 0x1001f004
// ref 0x1001f008
// ref 0x1001f00c
// ref 0x1001f010
// ref 0x1001f014
// ref 0x1001f018
// ref 0x1001f01c
// ref 0x1001f020
// ref 0x1001f024
// ref 0x1001f028
// ref 0x1001f02c
// ref 0x1001f030
// ref 0x1001f034
// ref 0x1001f038
// ref 0x1001f03c
// ref 0x1001f040
// ref 0x1001f044
// ref 0x1001f048
// ref 0x1001f04c
// ref 0x1001f050
// ref 0x1001f058
// ref 0x1001f05c
// ref 0x1001f064
// ref 0x1001f06c
// ref 0x1001f070
// ref 0x1001f078
// ref 0x1001f084
// ref 0x1001f08c
// ref 0x1001f090
// ref 0x1001f098
// ref 0x1001f09c
// ref 0x1001f0a8
// ref 0x1001f0b4
// ref 0x1001f0bc
// ref 0x1001f0c0
// ref 0x1001f0c8
// ref 0x1001f0d0
// ref 0x1001f0d4
// ref 0x1001f0d8
// ref 0x1001f0e0
// ref 0x1001f0e4
// ref 0x1001f0e8
// ref 0x1001f0ec
// ref 0x1001f0f0
// ref 0x1001f0f4
// ref 0x1001f0f8
// ref 0x1001f0fc
// ref 0x1001f100
// ref 0x1001f108
// ref 0x1001f114
// ref 0x1001f11c
// ref 0x1001f128
// ref 0x1001f134
// ref 0x1001f13c
// ref 0x1001f148
// ref 0x1001f150
// ref 0x1001f154
// ref 0x1001f15c
// ref 0x1001f160
// ref 0x1001f164
// ref 0x1001f168
// ref 0x1001f16c
// ref 0x1001f170
// ref 0x1001f174
// ref 0x1001f178
// ref 0x1001f180
// ref 0x1001f18c
// ref 0x1001f198
// ref 0x1001f1a4
// ref 0x1001f1a8
// ref 0x1001f1ac
// ref 0x1001f1b4
// ref 0x1001f1b8
// ref 0x1001f1c0
// ref 0x1001f1c8
// ref 0x1001f1cc
// ref 0x1001f1d8
// ref 0x1001f1e0
// ref 0x1001f1e4
// ref 0x1001f1e8
// ref 0x1001f1f0
// ref 0x1001f1f4
// ref 0x1001f1fc
// ref 0x1001f200
// ref 0x1001f208
// ref 0x1001f20c
// ref 0x1001f210
// ref 0x1001f214
// ref 0x1001f218
// ref 0x1001f21c
// ref 0x1001f224
// ref 0x1001f228
// ref 0x1001f230
// ref 0x1001f23c
// ref 0x1001f244
// ref 0x1001f250
// ref 0x1001f258
// ref 0x1001f264
// ref 0x1001f26c
// ref 0x1001f278
// ref 0x1001f284
// ref 0x1001f290
// ref 0x1001f294
// ref 0x1001f298
// ref 0x1001f2b0
char *g_monthNames[12] = {"January", "February", "March",     "April",   "May",      "June",
                          "July",    "August",   "September", "October", "November", "December"};
// ref 0x1001f2e0
// ref 0x1001f2e8
// ref 0x1001f2f4
// ref 0x1001f2fc
// ref 0x1001f304
// ref 0x1001f308
// ref 0x1001f310
// ref 0x1001f318
// ref 0x1001f320
// ref 0x1001f32c
// ref 0x1001f334
// ref 0x1001f340
// ref 0x1001f34c
// ref 0x1001f360
// ref 0x1001f37c
// ref 0x1001f384
// ref 0x1001f388
// ref 0x1001f390
// ref 0x1001f394
// ref 0x1001f39c
// ref 0x1001f3a4
// ref 0x1001f3a8
// ref 0x1001f3b4
// ref 0x1001f3b8
// ref 0x1001f3c0
// ref 0x1001f3c4
// ref 0x1001f3cc
// ref 0x1001f3d0
// ref 0x1001f3d8
// ref 0x1001f3dc
// ref 0x1001f3e8
// ref 0x1001f3ec
// ref 0x1001f3f8
// ref 0x1001f3fc
// ref 0x1001f408
// ref 0x1001f410
// ref 0x1001f418
// ref 0x1001f41c
// ref 0x1001f428
// ref 0x1001f434
// ref 0x1001f440
// ref 0x1001f444
// ref 0x1001f454
// ref 0x1001f458
// ref 0x1001f468
// ref 0x1001f46c
// ref 0x1001f478
// ref 0x1001f47c
// ref 0x1001f488
// ref 0x1001f48c
// ref 0x1001f498
// ref 0x1001f4a4
// ref 0x1001f4b0
// ref 0x1001f4bc
// ref 0x1001f4d8
// ref 0x1001f4e0
// ref 0x1001f4ec
// ref 0x1001f4f0
// ref 0x1001f4fc
// ref 0x1001f500
// ref 0x1001f508
// ref 0x1001f50c
// ref 0x1001f518
// ref 0x1001f51c
// ref 0x1001f524
// ref 0x1001f528
// ref 0x1001f530
// ref 0x1001f540
// ref 0x1001f548
// ref 0x1001f554
// ref 0x1001f570
// ref 0x1001f57c
// ref 0x1001f580
// ref 0x1001f588
// ref 0x1001f590
// ref 0x1001f594
// ref 0x1001f59c
// ref 0x1001f5a0
// ref 0x1001f5a8
// ref 0x1001f5ac
// ref 0x1001f5b4
// ref 0x1001f5b8
// ref 0x1001f5c0
// ref 0x1001f5c4
// ref 0x1001f5c8
// ref 0x1001f5cc
// ref 0x1001f5d4
// ref 0x1001f5d8
// ref 0x1001f5e4
// ref 0x1001f5f0
// ref 0x1001f60c
// ref 0x1001f614
// ref 0x1001f620
// ref 0x1001f628
// ref 0x1001f630
// ref 0x1001f64c
// ref 0x1001f658
// ref 0x1001f65c
// ref 0x1001f664
// ref 0x1001f66c
// ref 0x1001f670
// ref 0x1001f674
// ref 0x1001f690
// ref 0x1001f698
// ref 0x1001f69c
// ref 0x1001f6a4
// ref 0x1001f6a8
// ref 0x1001f6b4
// ref 0x1001f6b8
// ref 0x1001f6c4
// ref 0x1001f6c8
// ref 0x1001f6cc
// ref 0x1001f6d0
// ref 0x1001f6d4
// ref 0x1001f6d8
// ref 0x1001f6e0
// ref 0x1001f6e8
// ref 0x1001f6f8
// ref 0x1001f6fc
// ref 0x1001f708
char g_defaultFieldValue[2] = "0";
// ref 0x1001f708
// ref 0x1001f70c
// ref 0x1001f728
// ref 0x1001f730
// ref 0x1001f73c
// ref 0x1001f740
// ref 0x1001f74c
// ref 0x1001f750
// ref 0x1001f76c
// ref 0x1001f774
// ref 0x1001f778
// ref 0x1001f784
// ref 0x1001f788
// ref 0x1001f79c
// ref 0x1001f7a0
// ref 0x1001f7ac
// ref 0x1001f7b0
// ref 0x1001f7bc
// ref 0x1001f7c0
// ref 0x1001f7c8
// ref 0x1001f7e8
// ref 0x1001f7f0
// ref 0x1001f7f8
// ref 0x1001f7fc
// ref 0x1001f808
// ref 0x1001f814
// ref 0x1001f81c
// ref 0x1001f828
// ref 0x1001f830
// ref 0x1001f834
// ref 0x1001f83c
// ref 0x1001f854
// ref 0x1001f870
// ref 0x1001f88c
// ref 0x1001f8a8
// ref 0x1001f8c0
// ref 0x1001f8dc
// ref 0x1001f8f8
// ref 0x1001f900
// ref 0x1001f908
// ref 0x1001f91c
// ref 0x1001f920 is the string literal "\\" used by LOCALIZED_PATH::LOCALIZED_PATH.
// ref 0x1001f924
// ref 0x1001f948
// ref 0x1001f94c
char g_templateDelimiter[2] = "#";
// ref 0x1001f94c
// ref 0x1001f950
// ref 0x1001f958
// ref 0x1001f95c
// ref 0x1001f964
// ref 0x1001f96c
// ref 0x1001f970
char g_appDelimiter[2] = "@";
// ref 0x1001f970
// ref 0x1001f974
// ref 0x1001f978
// ref 0x1001f984
// ref 0x1001f994
// ref 0x1001f9a0
// ref 0x1001f9b0
// ref 0x1001f9b8
// ref 0x1001f9e0
// ref 0x1001f9f0
// ref 0x1001f9fc
// ref 0x1001fa08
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
// ref 0x1001fa40
char g_imageNameDelimiter[4] = ",";
// ref 0x1001fa40
// ref 0x1001fa44
// ref 0x1001fa4c
// ref 0x1001fa54
// ref 0x1001fa58
