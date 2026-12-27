// reccmp catalogue for MAP (first pass).
// Nameref markers only: not compiled and in no project.
// Addresses are the reference image's.
//
// Audit documentation (non-marker evidence; see notes/map.md):
// UNCOVERED: 0x1000d844 is the 252-byte switch case map/jump data of CButton::ProcessMessage
// (0x1000d5f0); table data, not a game body.
// UNCOVERED: 0x1000e1a0..0x1000e1f0 (0x1000e19d is 3-byte alignment padding 8d 49 00;
// 0x1000e1a0 is the CEdit::HandleKey jump table; 0x1000e1bc..0x1000e1ef is its case map)
// are switch-table data, not game bodies.
// UNCOVERED: 0x1000e1f6 (29 bytes) is an interior split of CEdit::OnNotify (0x1000e1f0, marked).
// UNCOVERED: 0x1000d80e..0x1000d80f are the first two bytes of the valid
// instruction `mov [esi+0x48], edx` (89 56 48) at 0x1000d80e inside marked
// CButton::ProcessMessage (0x1000d5f0); structure-audit boundary artefact, not a body.
// UNCOVERED: 0x1000e1b7 is the 0x10 high byte of jump-table pointer 0x1000dff4
// in CEdit::HandleKey's table at 0x1000e1a0; table data, not code.
// UNCOVERED: coverage.before gap starts 0x10001093, 0x10009adb, 0x1000d34c,
// 0x1000d830, 0x1000e19d, 0x10019e1a are alignment padding, switch-table data or
// compiler exception funclets inside already-marked bodies; not separate game bodies.
// UNCOVERED: 0x10019e20..0x1001a120 are 49 compiler-generated MSVC6 exception
// handler funclets (10 bytes each); their addresses are:
//   0x10019E20, 0x10019E30, 0x10019E40, 0x10019E50, 0x10019E60, 0x10019E70
//   0x10019E80, 0x10019E90, 0x10019EA0, 0x10019EB0, 0x10019EC0, 0x10019ED0
//   0x10019EE0, 0x10019EF0, 0x10019F00, 0x10019F10, 0x10019F20, 0x10019F30
//   0x10019F40, 0x10019F50, 0x10019F60, 0x10019F70, 0x10019F80, 0x10019F90
//   0x10019FA0, 0x10019FB0, 0x10019FC0, 0x10019FD0, 0x10019FE0, 0x10019FF0
//   0x1001A000, 0x1001A010, 0x1001A020, 0x1001A030, 0x1001A040, 0x1001A050
//   0x1001A060, 0x1001A070, 0x1001A080, 0x1001A090, 0x1001A0A0, 0x1001A0B0
//   0x1001A0C0, 0x1001A0D0, 0x1001A0E0, 0x1001A0F0, 0x1001A100, 0x1001A110
//   0x1001A120
// They are not game bodies; the corresponding SEH frame symbols are compiler data.
// UNCOVERED: 0x100128DC (DllEntryPoint, CRT __DllMainCRTStartup@12) is the
// library entry point; reccmp pairs the module entry point automatically, so
// it is deliberately not given a LIBRARY marker here.

// Module data and strings (reference addresses, declarations from 0_data.cpp).
// GLOBAL: MAP 0x1001B14C
char g_logCMainMapCtor[21] = "CMainMap::CMainMap()";
// GLOBAL: MAP 0x1001B164
char g_logSaveAllFiles[30] = "void CMainMap::SaveAllFiles()";
// GLOBAL: MAP 0x1001B184
char g_logCMainMapDtor[22] = "CMainMap::~CMainMap()";
// GLOBAL: MAP 0x1001B19C
char g_logLoadFlags[27] = "void CMainMap::LoadFlags()";
// GLOBAL: MAP 0x1001B1B8
char g_logInit[22] = "void CMainMap::Init()";
// GLOBAL: MAP 0x1001B1D0
char g_logUpdateIslandsLayer[36] = "void CMainMap::UpdateIslandsLayer()";
// GLOBAL: MAP 0x1001B1F4
char g_logLoadPatterns[30] = "void CMainMap::LoadPatterns()";
// GLOBAL: MAP 0x1001B214
char g_logLoadMessages[30] = "void CMainMap::LoadMessages()";
// GLOBAL: MAP 0x1001B234
char g_logLoadSprites[29] = "void CMainMap::LoadSprites()";
// GLOBAL: MAP 0x1001B254
char g_logLoadIslands[29] = "void CMainMap::LoadIslands()";
// GLOBAL: MAP 0x1001B274
char g_logLoadAnchors[29] = "void CMainMap::LoadAnchors()";
// GLOBAL: MAP 0x1001B294
char g_logShowIslandCell[70] = "BOOL CMainMap::ShowIslandCell(long x, long y, long flag, long sprite)";
// GLOBAL: MAP 0x1001B2DC
char g_logShowCell[64] = "BOOL CMainMap::ShowCell(long x, long y, long flag, long sprite)";
// GLOBAL: MAP 0x1001B31C
char g_logStart[23] = "void CMainMap::Start()";
// GLOBAL: MAP 0x1001B334
char g_logStop[22] = "BOOL CMainMap::Stop()";
// GLOBAL: MAP 0x1001B34C
char g_logRealize[25] = "BOOL CMainMap::Realize()";
// GLOBAL: MAP 0x1001B368
char g_logCheckCell[36] = "void CMainMap::CheckCell(long CELL)";
// GLOBAL: MAP 0x1001B38C
char g_logWaitForTime[44] = "void CMainMap::WaitForTime(DWORD DeltaTime)";
// GLOBAL: MAP 0x1001B3B8
char g_logStartNewSector[43] = "void CMainMap::StartNewSector(long island)";
// GLOBAL: MAP 0x1001B3E4
char g_logStartNewSectorNoApi[56] = "CMainMap::StartNewSector(long island);
// GLOBAL: MAP 0x1001B41C
char g_logGetNationFromLayer[95] = "long CMainMap::GetNationFromLayer(long layer, long x, long z, long near_island, long *pattern)";
// GLOBAL: MAP 0x1001B47C
char g_logGetShipTypeByClassRange[74] = "long CMainMap::GetShipType(BOOL merchant, long min_class, long max_class)";
// GLOBAL: MAP 0x1001B4C8
char g_logGetShipTypeByClass[59] = "long CMainMap::GetShipType(BOOL merchant, long class_code)";
// GLOBAL: MAP 0x1001B504
char g_logProcessPattern[69] = "long CMainMap::ProcessPattern(long idx, long _nation, long _pattern)";
// GLOBAL: MAP 0x1001B54C
char g_logCalculateOurEnemyHP[65] = "void CMainMap::CalculateOurEnemyHP(long *our_hp, long *enemy_hp)";
// GLOBAL: MAP 0x1001B590
char g_logIsEnemy[51] = "BOOL CMainMap::isEnemy(long nation1, long nation2)";
// GLOBAL: MAP 0x1001B5C4
char g_logGetWar[107] = "BOOL CMainMap::GetWar(long exist_layer, long x, long y, long first_nation, long near_island, long *nation)";
// GLOBAL: MAP 0x1001B630
char g_logMapSailAndEvent[66] = "void CMainMap::MapSailAndEvent(DWORD DeltaTime, float x, float z)";
// GLOBAL: MAP 0x1001B674
char g_logOpenIslandByName[62] = "void CMainMap::OpenIsland(char *_NewIslandName,BOOL set_ship)";
// GLOBAL: MAP 0x1001B6B4
char g_logOpenIslandByIndex[45] = "void CMainMap::OpenIsland(long i, long cell)";
// GLOBAL: MAP 0x1001B6E4
char g_logExecute[40] = "BOOL CMainMap::Execute(DWORD DeltaTime)";
// GLOBAL: MAP 0x1001B70C
char g_logProcessMessageData[45] = "BOOL CMainMap::ProcessMessage(LPBYTE pMData)";
// GLOBAL: MAP 0x1001B73C
char g_logGoGoGo[24] = "void CMainMap::GoGoGo()";
// GLOBAL: MAP 0x1001B754
char g_logProcessMessage[68] = "BOOL CMainMap::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)";
// GLOBAL: MAP 0x1001B798
char g_logDrawIslands[29] = "void CMainMap::DrawIslands()";
// GLOBAL: MAP 0x1001B7B8
char g_logDrawAnchors[29] = "void CMainMap::DrawAnchors()";
// GLOBAL: MAP 0x1001B7D8
char g_logDrawIslandsFlags[34] = "void CMainMap::DrawIslandsFlags()";
// GLOBAL: MAP 0x1001B7FC
char g_logSetMessages[61] = "void CMainMap::SetMessages(BOOL flag,long message,char *txt)";
// GLOBAL: MAP 0x1001B83C
char g_logSetReputationMessage[38] = "long CMainMap::SetReputationMessage()";
// GLOBAL: MAP 0x1001B864
char g_logTryBuntInSea[30] = "void CMainMap::TryBuntInSea()";
// GLOBAL: MAP 0x1001B884
char g_logTryBunt[25] = "void CMainMap::TryBunt()";
// GLOBAL: MAP 0x1001B8A0
char g_logProcessButtonYes[34] = "void CMainMap::ProcessButtonYes()";
// GLOBAL: MAP 0x1001B8C4
char g_logPressExit[27] = "void CMainMap::PressExit()";
// GLOBAL: MAP 0x1001B8E0
char g_logButtonCallback[54] = "void CMainMap::ButtonCallback(CButton *b, char *Temp)";
// GLOBAL: MAP 0x1001B918
char g_logEditCallback[50] = "void CMainMap::EditCallback(CEdit *e, char *Temp)";
// GLOBAL: MAP 0x1001B94C
char g_logEditMessagesCallback[58] = "void CMainMap::EditMessagesCallback(CEdit *e, char *Temp)";
// GLOBAL: MAP 0x1001B988
char g_logEditAnchorCallback[56] = "void CMainMap::EditAnchorCallback(CEdit *e, char *Temp)";
// GLOBAL: MAP 0x1001B9C0
char g_logSail2Island[40] = "BOOL CMainMap::Sail2Island(long island)";
// GLOBAL: MAP 0x1001B9E8
char g_logEditIslandCallback[56] = "void CMainMap::EditIslandCallback(CEdit *e, char *Temp)";
// GLOBAL: MAP 0x1001BA20
double g_angleThreeHalfPi = 4.7123889803846897;
// GLOBAL: MAP 0x1001BA28
double g_angleHalfPi = 1.5707963267948966;
// GLOBAL: MAP 0x1001BA30
double g_anglePi = 3.1415926535897931;
// GLOBAL: MAP 0x1001BA38
float g_zeroFloat = 0.0f;
// GLOBAL: MAP 0x1001BA8C
float g_designHalfWidth = 400.0f;
// GLOBAL: MAP 0x1001BA90
float g_half = 0.5f;
// GLOBAL: MAP 0x1001BA94
float g_designHalfHeight = 300.0f;
// GLOBAL: MAP 0x1001BA98
float g_messageHeightScale = 0.00130208337f;
// GLOBAL: MAP 0x1001BA9C
float g_messageWidthScale = 0.0009765625f;
// GLOBAL: MAP 0x1001BAA0
float g_repairTimeFactor = 1.5f;
// GLOBAL: MAP 0x1001BAA4
float g_oneFloat = 1.0f;
// GLOBAL: MAP 0x1001BAA8
float g_cellGridScale = 0.0166666675f;
// GLOBAL: MAP 0x1001BAAC
float g_negCellGridScale = -0.0166666675f;
// GLOBAL: MAP 0x1001BAB0
float g_anchorTimeRate = 192.0f;
// GLOBAL: MAP 0x1001BAB4
float g_anchorTimeStep = 0.0250000004f;
// GLOBAL: MAP 0x1001BAB8
float g_deltaTimeFactor = 0.0500000007f;
// GLOBAL: MAP 0x1001BABC
float g_minEnemyHpRatio = 0.666666687f;
// GLOBAL: MAP 0x1001BAC0
float g_enemyStrongHpRatio = 0.588235259f;
// GLOBAL: MAP 0x1001BAC4
float g_encounterIntervalBase = 2000.0f;
// GLOBAL: MAP 0x1001BAC8
float g_encounterEpsilon = 0.00999999978f;
// GLOBAL: MAP 0x1001BACC
float g_cellCenterOffset = 0.400000006f;
// GLOBAL: MAP 0x1001BAD0
float g_shipCenterOffset = 20.0f;
// GLOBAL: MAP 0x1001BAD4
float g_sailingTimeRate = 96000.0f;
// GLOBAL: MAP 0x1001BAD8
char g_logMapInit[24] = "MAP::Init(void * __API)";
// GLOBAL: MAP 0x1001BB14
float g_uiBaseScaleY = 0.00166666671f;
// GLOBAL: MAP 0x1001BB18
float g_uiBaseScaleX = 0.00124999997f;
// GLOBAL: MAP 0x1001BB1C
float g_unk_1bb1c = 0.100000001f;
// GLOBAL: MAP 0x1001BB20
double g_unk_1bb20 = 1.2;
// GLOBAL: MAP 0x1001BB28
float g_editBoxScrollWidth = 22.0f;
// GLOBAL: MAP 0x1001BBAC
float g_unk_1bbac = 40.0f;
// GLOBAL: MAP 0x1001BBB0
float g_screenBaseHeight = 600.0f;
// GLOBAL: MAP 0x1001BBB4
float g_screenRoundBias = 0.300000012f;
// GLOBAL: MAP 0x1001BBB8
float g_screenBaseWidth = 800.0f;
// GLOBAL: MAP 0x1001E040
int g_mapWidth = 240;
// GLOBAL: MAP 0x1001E044
int g_mapHeight = 240;
// GLOBAL: MAP 0x1001E048
int g_mapCellWidth = 16;
// GLOBAL: MAP 0x1001E04C
int g_mapCellHeight = 16;
// GLOBAL: MAP 0x1001E050
int g_whiteMessagesTexture = -1;
// GLOBAL: MAP 0x1001E054
int g_mapMessageTexture2 = -1;
// GLOBAL: MAP 0x1001E058
int g_lastClickTick = 1000;
// GLOBAL: MAP 0x1001E05C
int g_lastMessageValue = -1;
// GLOBAL: MAP 0x1001E060
char g_monthTable[13][32] = {"", "January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};
// GLOBAL: MAP 0x1001E200
int g_firstMovePending = 1;
// GLOBAL: MAP 0x1001E204
int g_unk_1e204 = 97;
// GLOBAL: MAP 0x1001E208
char g_errorPath[14] = "c:\\errors.err";
// GLOBAL: MAP 0x1001E218
char g_unk_1e218[3] = "%s";
// GLOBAL: MAP 0x1001E21C
char g_mapDataWriteMode[4] = "w+b";
// GLOBAL: MAP 0x1001E220
char g_mapDataPath[28] = "RESOURCE\\IMAGES\\MAP\\map.dat";
// GLOBAL: MAP 0x1001E23C
char g_saveAllFilesErrorCaption[6] = "Error";
// GLOBAL: MAP 0x1001E244
char g_saveAllFilesPixelLockErrorText[21] = "Destructor DST<10000";
// GLOBAL: MAP 0x1001E25C
char g_mapParamPath[26] = "RESOURCE\\INI\\mapparam.ini";
// GLOBAL: MAP 0x1001E278
char g_islandActiveListFormat[6] = "%s%d,";
// GLOBAL: MAP 0x1001E280
char g_islandsSectionKey[8] = "islands";
// GLOBAL: MAP 0x1001E288
char g_islandsSection[8] = "Islands";
// GLOBAL: MAP 0x1001E290
char g_pointWriteFormat[10] = "%.2f,%.2f";
// GLOBAL: MAP 0x1001E29C
char g_pointWriteKey[4] = "pnt";
// GLOBAL: MAP 0x1001E2A0
char g_commonSectionPointWrite[7] = "Common";
// GLOBAL: MAP 0x1001E2A8
char g_mapShiftWriteFormat[10] = "%.2f,%.2f";
// GLOBAL: MAP 0x1001E2B4
char g_mapShiftWriteKey[10] = "map_shift";
// GLOBAL: MAP 0x1001E2C0
char g_commonSectionShiftWrite[7] = "Common";
// GLOBAL: MAP 0x1001E2C8
char g_firstStartWriteFormat[3] = "%d";
// GLOBAL: MAP 0x1001E2CC
char g_firstStartWriteKey[12] = "first_start";
// GLOBAL: MAP 0x1001E2D8
char g_commonSectionFirstStartWrite[7] = "Common";
// GLOBAL: MAP 0x1001E2E0
char g_crewAngryWriteFormat[3] = "%d";
// GLOBAL: MAP 0x1001E2E4
char g_crewAngryWriteKey[25] = "crew_angry_event_message";
// GLOBAL: MAP 0x1001E300
char g_commonSectionCrewAngryWrite[7] = "Common";
// GLOBAL: MAP 0x1001E308
char g_spriteKeyFormat[9] = "sprite%d";
// GLOBAL: MAP 0x1001E314
char g_spritesSectionRead[8] = "Sprites";
// GLOBAL: MAP 0x1001E31C
char g_unk_1e31c[2] = ",";
// GLOBAL: MAP 0x1001E320
char g_spriteValueFormat[6] = "%d,%s";
// GLOBAL: MAP 0x1001E328
char g_spritesSectionWrite[8] = "Sprites";
// GLOBAL: MAP 0x1001E330
char g_flagTexturePathFormat[20] = "flags\\gerb%d-%d.tga";
// GLOBAL: MAP 0x1001E344
char g_backgroundKey[11] = "background";
// GLOBAL: MAP 0x1001E350
char g_mainMapSectionBackground[8] = "MainMap";
// GLOBAL: MAP 0x1001E358
char g_titleKeyFormat[8] = "title%d";
// GLOBAL: MAP 0x1001E360
char g_mainMapSectionTitles[8] = "MainMap";
// GLOBAL: MAP 0x1001E368
char g_frameKey[7] = "ramka0";
// GLOBAL: MAP 0x1001E370
char g_mainMapSectionFrame[8] = "MainMap";
// GLOBAL: MAP 0x1001E378
char g_cursorsKey[8] = "cursors";
// GLOBAL: MAP 0x1001E380
char g_mainMapSectionCursors[8] = "MainMap";
// GLOBAL: MAP 0x1001E388
char g_cursorTextureFormat[9] = "%s%d.tga";
// GLOBAL: MAP 0x1001E394
char g_anchorTextureFile[10] = "yakor.tga";
// GLOBAL: MAP 0x1001E3A0
char g_mapCloseTextureFile[14] = "map_close.tga";
// GLOBAL: MAP 0x1001E3B0
char g_texturePrefixFormat[6] = "%s%s\\";
// GLOBAL: MAP 0x1001E3B8
char g_mapOpenTextureFile[13] = "map_open.tga";
// GLOBAL: MAP 0x1001E3C8
char g_mapRectKey[9] = "map_rect";
// GLOBAL: MAP 0x1001E3D4
char g_mainMapSectionMapRect[8] = "MainMap";
// GLOBAL: MAP 0x1001E3DC
char g_mapPosKey[8] = "map_pos";
// GLOBAL: MAP 0x1001E3E4
char g_mainMapSectionMapPos[8] = "MainMap";
// GLOBAL: MAP 0x1001E3EC
char g_maskBlackTextureFile[15] = "mask_black.tga";
// GLOBAL: MAP 0x1001E3FC
char g_maskBlackIslandTextureFile[22] = "mask_black_island.tga";
// GLOBAL: MAP 0x1001E414
char g_mapCellSizeFormat[6] = "%d,%d";
// GLOBAL: MAP 0x1001E41C
char g_mapCellSizeKey[7] = "D_CELL";
// GLOBAL: MAP 0x1001E424
char g_mainMapSectionCellSize[8] = "MainMap";
// GLOBAL: MAP 0x1001E42C
char g_shipTextureFile[9] = "ship.tga";
// GLOBAL: MAP 0x1001E438
char g_islandUpKey[12] = "lb_IslandUp";
// GLOBAL: MAP 0x1001E444
char g_mainMapSectionIslandUp[8] = "MainMap";
// GLOBAL: MAP 0x1001E44C
char g_islandDownKey[14] = "lb_IslandDown";
// GLOBAL: MAP 0x1001E45C
char g_mainMapSectionIslandDown[8] = "MainMap";
// GLOBAL: MAP 0x1001E464
char g_exitButtonKey[8] = "lb_Exit";
// GLOBAL: MAP 0x1001E46C
char g_mainMapSectionExit[8] = "MainMap";
// GLOBAL: MAP 0x1001E474
char g_menuButtonKey[8] = "lb_Menu";
// GLOBAL: MAP 0x1001E47C
char g_mainMapSectionMenu[8] = "MainMap";
// GLOBAL: MAP 0x1001E484
char g_navigationsButtonKey[15] = "lb_Navigations";
// GLOBAL: MAP 0x1001E494
char g_mainMapSectionNavigations[8] = "MainMap";
// GLOBAL: MAP 0x1001E49C
char g_setAnchorButtonKey[13] = "lb_SetAnchor";
// GLOBAL: MAP 0x1001E4AC
char g_mainMapSectionSetAnchor[8] = "MainMap";
// GLOBAL: MAP 0x1001E4B4
char g_editDescKey[9] = "EditDesc";
// GLOBAL: MAP 0x1001E4C0
char g_mainMapSectionEditDesc[8] = "MainMap";
// GLOBAL: MAP 0x1001E4C8
char g_editTimeKey[9] = "EditTime";
// GLOBAL: MAP 0x1001E4D4
char g_mainMapSectionEditTime[8] = "MainMap";
// GLOBAL: MAP 0x1001E4DC
char g_editIslandKey[11] = "EditIsland";
// GLOBAL: MAP 0x1001E4E8
char g_mainMapSectionEditIsland[8] = "MainMap";
// GLOBAL: MAP 0x1001E4F0
char g_editAnchorKey[11] = "EditAnchor";
// GLOBAL: MAP 0x1001E4FC
char g_mainMapSectionEditAnchor[8] = "MainMap";
// GLOBAL: MAP 0x1001E504
char g_scrollIslandsKey[15] = "scroll_islands";
// GLOBAL: MAP 0x1001E514
char g_mainMapSectionScrollIslands[8] = "MainMap";
// GLOBAL: MAP 0x1001E51C
char g_editMessagesKey[13] = "EditMessages";
// GLOBAL: MAP 0x1001E52C
char g_mainMapSectionEditMessages[8] = "MainMap";
// GLOBAL: MAP 0x1001E534
char g_okButtonKey[6] = "lb_Ok";
// GLOBAL: MAP 0x1001E53C
char g_mainMapSectionOk[8] = "MainMap";
// GLOBAL: MAP 0x1001E544
char g_yesButtonKey[7] = "lb_Yes";
// GLOBAL: MAP 0x1001E54C
char g_mainMapSectionYes[8] = "MainMap";
// GLOBAL: MAP 0x1001E554
char g_noButtonKey[6] = "lb_No";
// GLOBAL: MAP 0x1001E55C
char g_mainMapSectionNo[8] = "MainMap";
// GLOBAL: MAP 0x1001E564
char g_yes1ButtonKey[8] = "lb_Yes1";
// GLOBAL: MAP 0x1001E56C
char g_mainMapSectionYes1[8] = "MainMap";
// GLOBAL: MAP 0x1001E574
char g_no1ButtonKey[7] = "lb_No1";
// GLOBAL: MAP 0x1001E57C
char g_mainMapSectionNo1[8] = "MainMap";
// GLOBAL: MAP 0x1001E584
char g_continueButtonKey[12] = "lb_Continue";
// GLOBAL: MAP 0x1001E590
char g_mainMapSectionContinue[8] = "MainMap";
// GLOBAL: MAP 0x1001E598
char g_sail2IslandButtonKey[15] = "lb_Sail2Island";
// GLOBAL: MAP 0x1001E5A8
char g_mainMapSectionSail2Island[8] = "MainMap";
// GLOBAL: MAP 0x1001E5B0
char g_armadaLabelTemplate[14] = "#t_MapArmada#";
// GLOBAL: MAP 0x1001E5C0
char g_fleetLabelTemplate[13] = "#t_MapFleet#";
// GLOBAL: MAP 0x1001E5D0
char g_whiteMessagesTextureFile[19] = "white_messages.tga";
// GLOBAL: MAP 0x1001E5E4
char g_messageSpriteKey[19] = "map_message_sprite";
// GLOBAL: MAP 0x1001E5F8
char g_mainMapSectionMessageSprite[8] = "MainMap";
// GLOBAL: MAP 0x1001E600
char g_mapDataReadMode[3] = "rb";
// GLOBAL: MAP 0x1001E604
char g_mapDataReadPath[28] = "RESOURCE\\IMAGES\\MAP\\map.dat";
// GLOBAL: MAP 0x1001E620
char g_mapInitErrorCaption[6] = "Error";
// GLOBAL: MAP 0x1001E628
char g_mapOpenLockErrorText[58] = "Init (DWORD*)_API_2D->SpriteLock(map_open) return < 10000";
// GLOBAL: MAP 0x1001E664
char g_repairHullStartedKey[14] = "t_HullStarted";
// GLOBAL: MAP 0x1001E674
char g_repairRigStartedKey[13] = "t_RigStarted";
// GLOBAL: MAP 0x1001E684
char g_repairCannotPlanksKey[19] = "t_CantRepairPlanks";
// GLOBAL: MAP 0x1001E698
char g_repairCannotSailclothKey[22] = "t_CantRepairSailcloth";
// GLOBAL: MAP 0x1001E6B0
char g_repairCannotDamagesKey[20] = "t_CantRepairDamages";
// GLOBAL: MAP 0x1001E6C4
char g_repairCannotSkillKey[18] = "t_CantRepairSkill";
// GLOBAL: MAP 0x1001E6D8
char g_mapParamPathPatterns[26] = "RESOURCE\\INI\\mapparam.ini";
// GLOBAL: MAP 0x1001E6F4
char g_patternKeyFormat[10] = "pattern%d";
// GLOBAL: MAP 0x1001E700
char g_mapPatternsSection[12] = "MapPatterns";
// GLOBAL: MAP 0x1001E70C
char g_patternInfoFormat[18] = "%d,%d,%d,%d,%d,%d";
// GLOBAL: MAP 0x1001E720
char g_nationPatternSectionFormat[10] = "Pattern%s";
// GLOBAL: MAP 0x1001E72C
char g_patternRowKeyFormat[6] = "map%d";
// GLOBAL: MAP 0x1001E734
char g_patternRowDelim[2] = ",";
// GLOBAL: MAP 0x1001E738
char g_patternCellFormat[3] = "%d";
// GLOBAL: MAP 0x1001E73C
char g_patternSizeFormat[6] = "%d,%d";
// GLOBAL: MAP 0x1001E744
char g_patternSizeKey[5] = "dxdy";
// GLOBAL: MAP 0x1001E74C
char g_patternIslandSizeSection[14] = "PatternIsland";
// GLOBAL: MAP 0x1001E75C
char g_patternIslandRowKeyFormat[6] = "map%d";
// GLOBAL: MAP 0x1001E764
char g_patternIslandSection[14] = "PatternIsland";
// GLOBAL: MAP 0x1001E774
char g_patternIslandDelim[2] = ",";
// GLOBAL: MAP 0x1001E778
char g_patternIslandCellFormat[3] = "%d";
// GLOBAL: MAP 0x1001E77C
char g_mapParamPathMessages[26] = "RESOURCE\\INI\\mapparam.ini";
// GLOBAL: MAP 0x1001E798
char g_firstStartLoadFormat[3] = "%d";
// GLOBAL: MAP 0x1001E79C
char g_firstStartLoadKey[12] = "first_start";
// GLOBAL: MAP 0x1001E7A8
char g_commonSectionFirstStartLoad[7] = "Common";
// GLOBAL: MAP 0x1001E7B0
char g_messageCountFormat[3] = "%d";
// GLOBAL: MAP 0x1001E7B4
char g_numMessagesKey[12] = "nummessages";
// GLOBAL: MAP 0x1001E7C0
char g_messagesSectionRead[9] = "Messages";
// GLOBAL: MAP 0x1001E7CC
char g_messageKeyFormat[10] = "message%d";
// GLOBAL: MAP 0x1001E7D8
char g_messagesSectionGet[9] = "Messages";
// GLOBAL: MAP 0x1001E7E4
char g_messageNumberFormat[3] = "%d";
// GLOBAL: MAP 0x1001E7E8
char g_messageNumberDelim[2] = ",";
// GLOBAL: MAP 0x1001E7EC
char g_monthsTemplateKey[9] = "#months#";
// GLOBAL: MAP 0x1001E7F8
char g_monthDelim[2] = ",";
// GLOBAL: MAP 0x1001E7FC
char g_mapParamPathSprites[26] = "RESOURCE\\INI\\mapparam.ini";
// GLOBAL: MAP 0x1001E818
char g_pointLoadFormat[6] = "%f,%f";
// GLOBAL: MAP 0x1001E820
char g_pointLoadKey[4] = "pnt";
// GLOBAL: MAP 0x1001E824
char g_commonSectionPointLoad[7] = "Common";
// GLOBAL: MAP 0x1001E82C
char g_mapShiftLoadFormat[6] = "%f,%f";
// GLOBAL: MAP 0x1001E834
char g_mapShiftLoadKey[10] = "map_shift";
// GLOBAL: MAP 0x1001E840
char g_commonSectionShiftLoad[7] = "Common";
// GLOBAL: MAP 0x1001E848
char g_crewAngryLoadFormat[3] = "%d";
// GLOBAL: MAP 0x1001E84C
char g_crewAngryLoadKey[25] = "crew_angry_event_message";
// GLOBAL: MAP 0x1001E868
char g_commonSectionCrewAngryLoad[7] = "Common";
// GLOBAL: MAP 0x1001E870
char g_mapParamPathIslands[26] = "RESOURCE\\INI\\mapparam.ini";
// GLOBAL: MAP 0x1001E88C
char g_mapIslandsIdfPath[30] = "RESOURCE\\WORLDS\\islands_x.idf";
// GLOBAL: MAP 0x1001E8AC
char g_islandsListKey[8] = "islands";
// GLOBAL: MAP 0x1001E8B4
char g_islandsSectionLoad[8] = "Islands";
// GLOBAL: MAP 0x1001E8BC
char g_islandNameFieldKey[5] = "name";
// GLOBAL: MAP 0x1001E8C4
char g_islandActiveFormat[3] = "%d";
// GLOBAL: MAP 0x1001E8C8
char g_islandListDelim[2] = ",";
// GLOBAL: MAP 0x1001E8CC
char g_islandMapCellParseFormat[9] = "%d,%d,%d";
// GLOBAL: MAP 0x1001E8D8
char g_islandMapCellParseKey[9] = "map_cell";
// GLOBAL: MAP 0x1001E8E4
char g_islandClassFieldKey[6] = "class";
// GLOBAL: MAP 0x1001E8EC
char g_islandTownFieldKey[5] = "town";
// GLOBAL: MAP 0x1001E8F4
char g_islandNationLoadFormat[3] = "%d";
// GLOBAL: MAP 0x1001E8F8
char g_islandNationFieldKey[7] = "nation";
// GLOBAL: MAP 0x1001E900
char g_islandTextFilePathFormat[39] = "RESOURCE\\TEXTS\\%s\\GOODS\\ISLANDS\\%s.txt";
// GLOBAL: MAP 0x1001E928
char g_islandNameFilePathFormat[39] = "RESOURCE\\TEXTS\\%s\\GOODS\\ISLANDS\\%s.nme";
// GLOBAL: MAP 0x1001E950
char g_mapParamPathAnchors[26] = "RESOURCE\\INI\\mapparam.ini";
// GLOBAL: MAP 0x1001E96C
char g_anchorCountFormat[3] = "%d";
// GLOBAL: MAP 0x1001E970
char g_numAnchorsKey[11] = "numanchors";
// GLOBAL: MAP 0x1001E97C
char g_anchorsSectionRead[8] = "Anchors";
// GLOBAL: MAP 0x1001E984
char g_anchorKeyFormat[9] = "anchor%d";
// GLOBAL: MAP 0x1001E990
char g_anchorsSectionGet[8] = "Anchors";
// GLOBAL: MAP 0x1001E998
char g_anchorIslandFormat[3] = "%d";
// GLOBAL: MAP 0x1001E99C
char g_anchorQuoteSearch[2] = "\"";
// GLOBAL: MAP 0x1001E9A0
char g_anchorQuoteDelim[2] = "\"";
// GLOBAL: MAP 0x1001E9A4
char g_showIslandCellSpriteErrorCaption[6] = "Error";
// GLOBAL: MAP 0x1001E9AC
char g_showIslandCellSpriteLockErrorText[66] = "ShowIslandCell (DWORD*)_API_2D->SpriteLock(sprite) return < 10000";
// GLOBAL: MAP 0x1001E9F0
char g_showIslandCellMapErrorCaption[6] = "Error";
// GLOBAL: MAP 0x1001E9F8
char g_showIslandCellMapLockErrorText[68] = "ShowIslandCell (DWORD*)_API_2D->SpriteLock(map_open) return < 10000";
// GLOBAL: MAP 0x1001EA3C
char g_showCellSpriteErrorCaption[6] = "Error";
// GLOBAL: MAP 0x1001EA44
char g_showCellSpriteLockErrorText[60] = "ShowCell (DWORD*)_API_2D->SpriteLock(sprite) return < 10000";
// GLOBAL: MAP 0x1001EA80
char g_showCellMapErrorCaption[6] = "Error";
// GLOBAL: MAP 0x1001EA88
char g_showCellMapLockErrorText[62] = "ShowCell (DWORD*)_API_2D->SpriteLock(map_open) return < 10000";
// GLOBAL: MAP 0x1001EAC8
char g_initialIslandAvilia[7] = "avilia";
// GLOBAL: MAP 0x1001EAD0
char g_initialIslandBelflor[8] = "Belflor";
// GLOBAL: MAP 0x1001EAD8
char g_initialIslandHighrock[9] = "Highrock";
// GLOBAL: MAP 0x1001EAE4
char g_mapScriptName[4] = "Map";
// GLOBAL: MAP 0x1001EAE8
char g_mapScriptNameUnused[4] = "Map";
// GLOBAL: MAP 0x1001EAEC
char g_startScriptName[4] = "sll";
// GLOBAL: MAP 0x1001EAF0
char g_itemPlanks[7] = "Planks";
// GLOBAL: MAP 0x1001EAF8
char g_itemSailcloth[10] = "Sailcloth";
// GLOBAL: MAP 0x1001EB04
char g_repairLineFormat[4] = "%s\x0a";
// GLOBAL: MAP 0x1001EB08
char g_repairLineFormatUnused[4] = "%s\x0a";
// GLOBAL: MAP 0x1001EB0C
char g_sailRepairLineFormat[4] = "%s\x0a";
// GLOBAL: MAP 0x1001EB10
char g_sailRepairMissingLineFormat[4] = "%s\x0a";
// GLOBAL: MAP 0x1001EB14
char g_logStartNewSectorNoApiUnused[56] = "CMainMap::StartNewSector(long island);
// GLOBAL: MAP 0x1001EB4C
char g_sectorEventTag1[2] = "s";
// GLOBAL: MAP 0x1001EB50
char g_sectorEventTag2[2] = "s";
// GLOBAL: MAP 0x1001EB54
char g_sectorEventTag3[2] = "s";
// GLOBAL: MAP 0x1001EB58
char g_armadaNationTemplate[8] = "#map%s#";
// GLOBAL: MAP 0x1001EB60
char g_fleetNationTemplate[8] = "#map%s#";
// GLOBAL: MAP 0x1001EB68
char g_soundMapAttackHostile1[10] = "mapattack";
// GLOBAL: MAP 0x1001EB74
char g_soundMapAttackStrongNation[10] = "mapattack";
// GLOBAL: MAP 0x1001EB80
char g_soundMapEnemyStrongNation[9] = "mapenemy";
// GLOBAL: MAP 0x1001EB8C
char g_soundMapShipMerchant[8] = "mapship";
// GLOBAL: MAP 0x1001EB94
char g_soundMapAttackHostile2[10] = "mapattack";
// GLOBAL: MAP 0x1001EBA0
char g_soundMapShipNoRelation[8] = "mapship";
// GLOBAL: MAP 0x1001EBA8
char g_soundMapAttackStrongOther[10] = "mapattack";
// GLOBAL: MAP 0x1001EBB4
char g_soundMapEnemyStrongOther[9] = "mapenemy";
// GLOBAL: MAP 0x1001EBC0
char g_warMessageTemplate[16] = "#MapMessageWAR#";
// GLOBAL: MAP 0x1001EBD0
char g_warMessageNation1Template[8] = "#map%s#";
// GLOBAL: MAP 0x1001EBD8
char g_warMessageNation2Template[8] = "#map%s#";
// GLOBAL: MAP 0x1001EBE0
char g_shipMessageNationTemplate[9] = "#map%s1#";
// GLOBAL: MAP 0x1001EBEC
char g_shipMessageTemplate[18] = "#MapMessageShips#";
// GLOBAL: MAP 0x1001EC00
char g_shipCountTemplate[14] = "#mapships_%d#";
// GLOBAL: MAP 0x1001EC10
char g_patternIdTemplate[12] = "#pattern%d#";
// GLOBAL: MAP 0x1001EC1C
char g_attackMessageTemplate[19] = "#MapMessageAttack#";
// GLOBAL: MAP 0x1001EC30
char g_attackCountTemplate[11] = "#attack%d#";
// GLOBAL: MAP 0x1001EC3C
char g_attackMessageNationTemplate[8] = "#map%s#";
// GLOBAL: MAP 0x1001EC44
char g_islandMessageNationTemplate[8] = "#map%s#";
// GLOBAL: MAP 0x1001EC4C
char g_islandNoNationTemplate[25] = "#MapparamIslandNoNation#";
// GLOBAL: MAP 0x1001EC68
char g_soundMapIsland[10] = "mapisland";
// GLOBAL: MAP 0x1001EC74
char g_intAndStringFormat[6] = "%d %s";
// GLOBAL: MAP 0x1001EC7C
char g_periodPm[3] = "pm";
// GLOBAL: MAP 0x1001EC80
char g_periodAm[3] = "am";
// GLOBAL: MAP 0x1001EC84
char g_timeFormatSingleDigitMinute[16] = "%d %s\x0a%d:0%d %s";
// GLOBAL: MAP 0x1001EC94
char g_periodPmUnused[3] = "pm";
// GLOBAL: MAP 0x1001EC98
char g_periodAmUnused[3] = "am";
// GLOBAL: MAP 0x1001EC9C
char g_timeFormatDoubleDigitMinute[15] = "%d %s\x0a%d:%d %s";
// GLOBAL: MAP 0x1001ECAC
char g_soundMapWeek[8] = "mapweek";
// GLOBAL: MAP 0x1001ECB4
char g_islandListMeasureChars[7] = "WICKED";
// GLOBAL: MAP 0x1001ECBC
char g_islandListTextFormat[3] = "%s";
// GLOBAL: MAP 0x1001ECC0
char g_anchorListMeasureChars[7] = "WICKED";
// GLOBAL: MAP 0x1001ECC8
char g_anchorListTextFormat[3] = "%s";
// GLOBAL: MAP 0x1001ECCC
char g_yes1DefaultTitle[6] = "click";
// GLOBAL: MAP 0x1001ECD4
char g_no1DefaultTitle[6] = "click";
// GLOBAL: MAP 0x1001ECDC
char g_yesDefaultTitle[6] = "click";
// GLOBAL: MAP 0x1001ECE4
char g_noDefaultTitle[6] = "click";
// GLOBAL: MAP 0x1001ECEC
char g_soundMapEvent2[10] = "mapevent2";
// GLOBAL: MAP 0x1001ECF8
char g_payYesTitle[8] = "pay_yes";
// GLOBAL: MAP 0x1001ED00
char g_payNoTitle[7] = "pay_no";
// GLOBAL: MAP 0x1001ED08
char g_buntEventString[7] = "BuntR1";
// GLOBAL: MAP 0x1001ED10
char g_buntEventTag[2] = "s";
// GLOBAL: MAP 0x1001ED14
char g_eventTagYes[2] = "s";
// GLOBAL: MAP 0x1001ED18
char g_editTextFormat[3] = "%s";
// GLOBAL: MAP 0x1001ED1C
char g_editMessagesTextFormat[3] = "%s";
// GLOBAL: MAP 0x1001ED20
char g_soundAnchor[6] = "yakor";
// GLOBAL: MAP 0x1001ED50
char g_paxExtensionUnused[5] = ".PAX";
// GLOBAL: MAP 0x1001ED58
char g_buttonSuffixes[4][20] = { "-nor", "-hi", "-down", "-dis" };
// GLOBAL: MAP 0x1001EDA8
int g_activeMapIndex = -1;
// GLOBAL: MAP 0x1001EDAC
int g_unk_1edac = -1;
// GLOBAL: MAP 0x1001EEA0
char g_mapIniPath[21] = "RESOURCE\\INI\\map.ini";
// GLOBAL: MAP 0x1001EEB8
char g_mapIniNotFoundMessage[30] = "ERROR: Not found INI\\map.ini\x0a";
// GLOBAL: MAP 0x1001EED8
char g_pathKey[5] = "PATH";
// GLOBAL: MAP 0x1001EEE0
char g_commonSectionPath[7] = "Common";
// GLOBAL: MAP 0x1001EEE8
char g_cursorKey[7] = "cursor";
// GLOBAL: MAP 0x1001EEF0
char g_commonSectionCursor[7] = "Common";
// GLOBAL: MAP 0x1001EEF8
char g_shadowTextureFile[14] = "trans_137.tga";
// GLOBAL: MAP 0x1001EF08
char g_highlightTextureFile[14] = "white_137.tga";
// GLOBAL: MAP 0x1001EF18
char g_scrollUpKey[10] = "scroll_up";
// GLOBAL: MAP 0x1001EF24
char g_commonSectionScrollUp[7] = "Common";
// GLOBAL: MAP 0x1001EF2C
char g_scrollUpNormalSuffix[9] = "-nor.tga";
// GLOBAL: MAP 0x1001EF38
char g_scrollUpHighlightSuffix[8] = "-hi.tga";
// GLOBAL: MAP 0x1001EF40
char g_scrollUpPressedSuffix[10] = "-down.tga";
// GLOBAL: MAP 0x1001EF4C
char g_scrollDownKey[12] = "scroll_down";
// GLOBAL: MAP 0x1001EF58
char g_commonSectionScrollDown[7] = "Common";
// GLOBAL: MAP 0x1001EF60
char g_scrollDownNormalSuffix[9] = "-nor.tga";
// GLOBAL: MAP 0x1001EF6C
char g_scrollDownHighlightSuffix[8] = "-hi.tga";
// GLOBAL: MAP 0x1001EF74
char g_scrollDownPressedSuffix[10] = "-down.tga";
// GLOBAL: MAP 0x1001EF80
char g_scrollThumbKeyFormat[16] = "scroll_polzun%d";
// GLOBAL: MAP 0x1001EF90
char g_commonSectionScrollThumb[7] = "Common";
// GLOBAL: MAP 0x1001EF98
char g_faceTextureFormat[17] = "FACES\\face%d.tga";
// GLOBAL: MAP 0x1001EFAC
char g_nationColorKeyFormat[9] = "Color_%s";
// GLOBAL: MAP 0x1001EFB8
char g_commonSectionNationColor[7] = "Common";
// GLOBAL: MAP 0x1001EFC0
char g_frameTextureFormatUnused[16] = "frames\\%s%d.tga";
// GLOBAL: MAP 0x1001EFD0
char g_decorFrameTextureFormatUnused[22] = "frames\\decor\\%s%d.tga";
// GLOBAL: MAP 0x1001EFE8
char g_rectFormatUnused1[12] = "%d,%d,%d,%d";
// GLOBAL: MAP 0x1001EFF4
char g_layoutRectFormat[15] = "%d,%d,%d,%d,%d";
// GLOBAL: MAP 0x1001F004
char g_mapMessageName[4] = "map";
// GLOBAL: MAP 0x1001F008
char g_layoutXOffsetToken[4] = "xo:";
// GLOBAL: MAP 0x1001F00C
char g_layoutXoDelim[2] = ",";
// GLOBAL: MAP 0x1001F010
char g_layoutXOffsetFormat[3] = "%d";
// GLOBAL: MAP 0x1001F014
char g_layoutYOffsetToken[4] = "yo:";
// GLOBAL: MAP 0x1001F018
char g_layoutYoDelim[2] = ",";
// GLOBAL: MAP 0x1001F01C
char g_layoutYOffsetFormat[3] = "%d";
// GLOBAL: MAP 0x1001F020
char g_layoutLeftToken[4] = "xl:";
// GLOBAL: MAP 0x1001F024
char g_layoutXlDelim[2] = ",";
// GLOBAL: MAP 0x1001F028
char g_layoutLeftFormat[3] = "%d";
// GLOBAL: MAP 0x1001F02C
char g_layoutTopToken[4] = "yl:";
// GLOBAL: MAP 0x1001F030
char g_layoutYlDelim[2] = ",";
// GLOBAL: MAP 0x1001F034
char g_layoutTopFormat[3] = "%d";
// GLOBAL: MAP 0x1001F038
char g_layoutRightToken[4] = "xr:";
// GLOBAL: MAP 0x1001F03C
char g_layoutXrDelim[2] = ",";
// GLOBAL: MAP 0x1001F040
char g_layoutRightFormat[3] = "%d";
// GLOBAL: MAP 0x1001F044
char g_layoutBottomToken[4] = "yr:";
// GLOBAL: MAP 0x1001F048
char g_layoutYrDelim[2] = ",";
// GLOBAL: MAP 0x1001F04C
char g_layoutBottomFormat[3] = "%d";
// GLOBAL: MAP 0x1001F050
char g_formatFontToken[7] = "font:\"";
// GLOBAL: MAP 0x1001F058
char g_formatFontDelim[2] = ",";
// GLOBAL: MAP 0x1001F05C
char g_formatFontSizeFormat[6] = "%d,%d";
// GLOBAL: MAP 0x1001F064
char g_formatFileToken[7] = "file:\"";
// GLOBAL: MAP 0x1001F06C
char g_formatFileQuote[2] = "\"";
// GLOBAL: MAP 0x1001F070
char g_formatRgbToken[6] = "rgb:\"";
// GLOBAL: MAP 0x1001F078
char g_formatColorFormat[9] = "%d,%d,%d";
// GLOBAL: MAP 0x1001F084
char g_formatTextToken[6] = "txt:\"";
// GLOBAL: MAP 0x1001F08C
char g_formatTxtQuote[2] = "\"";
// GLOBAL: MAP 0x1001F090
char g_formatRunToken[6] = "run:\"";
// GLOBAL: MAP 0x1001F098
char g_formatRunQuote[2] = "\"";
// GLOBAL: MAP 0x1001F09C
char g_formatRgbFontToken[10] = "rgbfont:\"";
// GLOBAL: MAP 0x1001F0A8
char g_formatRgbFontColorFormat[9] = "%d,%d,%d";
// GLOBAL: MAP 0x1001F0B4
char g_textFontToken[7] = "font:\"";
// GLOBAL: MAP 0x1001F0BC
char g_textFontDelim[2] = ",";
// GLOBAL: MAP 0x1001F0C0
char g_textFontSizeFormat[6] = "%d,%d";
// GLOBAL: MAP 0x1001F0C8
char g_textTypeToken[6] = "type:";
// GLOBAL: MAP 0x1001F0D0
char g_textTypeDelim[2] = ",";
// GLOBAL: MAP 0x1001F0D4
char g_textTypeFormat[3] = "%d";
// GLOBAL: MAP 0x1001F0D8
char g_textShadowToken[8] = "shadow:";
// GLOBAL: MAP 0x1001F0E0
char g_textShadowDelim[2] = ",";
// GLOBAL: MAP 0x1001F0E4
char g_textShadowFormat[3] = "%d";
// GLOBAL: MAP 0x1001F0E8
char g_textDxToken[4] = "dx:";
// GLOBAL: MAP 0x1001F0EC
char g_textDxQuote[2] = "\"";
// GLOBAL: MAP 0x1001F0F0
char g_textDxFormat[3] = "%d";
// GLOBAL: MAP 0x1001F0F4
char g_textDyToken[4] = "dy:";
// GLOBAL: MAP 0x1001F0F8
char g_textDyQuote[2] = "\"";
// GLOBAL: MAP 0x1001F0FC
char g_textDyFormat[3] = "%d";
// GLOBAL: MAP 0x1001F100
char g_textRgbToken[6] = "rgb:\"";
// GLOBAL: MAP 0x1001F108
char g_textColorFormat[9] = "%d,%d,%d";
// GLOBAL: MAP 0x1001F114
char g_textRgb1Token[7] = "rgb1:\"";
// GLOBAL: MAP 0x1001F11C
char g_textColor2Format[9] = "%d,%d,%d";
// GLOBAL: MAP 0x1001F128
char g_unusedFontToken[7] = "font:\"";
// GLOBAL: MAP 0x1001F134
char g_unusedFontSizeFormat[6] = "%d,%d";
// GLOBAL: MAP 0x1001F13C
char g_unusedTextToken[6] = "txt:\"";
// GLOBAL: MAP 0x1001F148
char g_unusedDxToken[4] = "dx:";
// GLOBAL: MAP 0x1001F150
char g_unusedDxFormat[3] = "%d";
// GLOBAL: MAP 0x1001F154
char g_unusedDyToken[4] = "dy:";
// GLOBAL: MAP 0x1001F15C
char g_unusedDyFormat[3] = "%d";
// GLOBAL: MAP 0x1001F160
char g_unusedXOffsetToken[4] = "xo:";
// GLOBAL: MAP 0x1001F164
char g_unusedYOffsetToken[4] = "yo:";
// GLOBAL: MAP 0x1001F168
char g_unusedLeftToken[4] = "xl:";
// GLOBAL: MAP 0x1001F16C
char g_unusedTopToken[4] = "yl:";
// GLOBAL: MAP 0x1001F170
char g_unusedRightToken[4] = "xr:";
// GLOBAL: MAP 0x1001F174
char g_unusedBottomToken[4] = "yr:";
// GLOBAL: MAP 0x1001F178
char g_unusedRgbToken[6] = "rgb:\"";
// GLOBAL: MAP 0x1001F180
char g_unusedColorFormat[9] = "%d,%d,%d";
// GLOBAL: MAP 0x1001F18C
char g_unusedRgbFontToken[10] = "rgbfont:\"";
// GLOBAL: MAP 0x1001F198
char g_unusedRgbFontColorFormat[9] = "%d,%d,%d";
// GLOBAL: MAP 0x1001F1A4
char g_unusedFormatInt1[3] = "%d";
// GLOBAL: MAP 0x1001F1A8
char g_unusedFormatInt2[3] = "%d";
// GLOBAL: MAP 0x1001F1AC
char g_buttonFontToken[7] = "font:\"";
// GLOBAL: MAP 0x1001F1B4
char g_buttonFontDelim[2] = ",";
// GLOBAL: MAP 0x1001F1B8
char g_buttonFontSizeFormat[6] = "%d,%d";
// GLOBAL: MAP 0x1001F1C0
char g_buttonFileToken[7] = "file:\"";
// GLOBAL: MAP 0x1001F1C8
char g_buttonFileQuote[2] = "\"";
// GLOBAL: MAP 0x1001F1CC
char g_buttonTextureFormat[9] = "%s%s.tga";
// GLOBAL: MAP 0x1001F1D8
char g_buttonTypeToken[6] = "type:";
// GLOBAL: MAP 0x1001F1E0
char g_buttonTypeDelim[2] = ",";
// GLOBAL: MAP 0x1001F1E4
char g_buttonTypeFormat[3] = "%d";
// GLOBAL: MAP 0x1001F1E8
char g_buttonCaption2Token[7] = "txt1:\"";
// GLOBAL: MAP 0x1001F1F0
char g_buttonCaption2Quote[2] = "\"";
// GLOBAL: MAP 0x1001F1F4
char g_buttonCaptionToken[6] = "txt:\"";
// GLOBAL: MAP 0x1001F1FC
char g_buttonCaptionQuote[2] = "\"";
// GLOBAL: MAP 0x1001F200
char g_buttonWideCaptionFormat[5] = "A%sA";
// GLOBAL: MAP 0x1001F208
char g_buttonNarrowCaptionFormat[3] = "%s";
// GLOBAL: MAP 0x1001F20C
char g_buttonDxToken[4] = "dx:";
// GLOBAL: MAP 0x1001F210
char g_buttonDxFormat[3] = "%d";
// GLOBAL: MAP 0x1001F214
char g_buttonDyToken[4] = "dy:";
// GLOBAL: MAP 0x1001F218
char g_buttonDyFormat[3] = "%d";
// GLOBAL: MAP 0x1001F21C
char g_buttonRunToken[6] = "run:\"";
// GLOBAL: MAP 0x1001F224
char g_buttonRunQuote[2] = "\"";
// GLOBAL: MAP 0x1001F228
char g_buttonNormalColorToken[7] = "rgbn:\"";
// GLOBAL: MAP 0x1001F230
char g_buttonNormalColorFormat[9] = "%d,%d,%d";
// GLOBAL: MAP 0x1001F23C
char g_buttonActiveColorToken[7] = "rgba:\"";
// GLOBAL: MAP 0x1001F244
char g_buttonActiveColorFormat[9] = "%d,%d,%d";
// GLOBAL: MAP 0x1001F250
char g_buttonDisabledColorToken[7] = "rgbd:\"";
// GLOBAL: MAP 0x1001F258
char g_buttonDisabledColorFormat[9] = "%d,%d,%d";
// GLOBAL: MAP 0x1001F264
char g_buttonInactiveColorToken[7] = "rgbi:\"";
// GLOBAL: MAP 0x1001F26C
char g_buttonInactiveColorFormat[9] = "%d,%d,%d";
// GLOBAL: MAP 0x1001F278
char g_buttonRgbFontToken[10] = "rgbfont:\"";
// GLOBAL: MAP 0x1001F284
char g_buttonRgbFontColorFormat[9] = "%d,%d,%d";
// GLOBAL: MAP 0x1001F290
char g_stringFormatUnused1[3] = "%s";
// GLOBAL: MAP 0x1001F294
char g_stringFormatUnused2[3] = "%s";
// GLOBAL: MAP 0x1001F298
char g_textBoxLayoutFormat[24] = "%d,%d,%d,%d,%d,%d,%d,%d";
// GLOBAL: MAP 0x1001F2B0
char *g_monthNames[12] = {g_month_jan, g_month_feb, g_month_mar, g_month_apr, g_month_may, g_month_jun, g_month_jul, g_month_aug, g_month_sep, g_month_oct, g_month_nov, g_month_dec};
// GLOBAL: MAP 0x1001F2E0
char g_month_jan[8] = "January";
// GLOBAL: MAP 0x1001F2E8
char g_month_feb[9] = "February";
// GLOBAL: MAP 0x1001F2F4
char g_month_mar[6] = "March";
// GLOBAL: MAP 0x1001F2FC
char g_month_apr[6] = "April";
// GLOBAL: MAP 0x1001F304
char g_month_may[4] = "May";
// GLOBAL: MAP 0x1001F308
char g_month_jun[5] = "June";
// GLOBAL: MAP 0x1001F310
char g_month_jul[5] = "July";
// GLOBAL: MAP 0x1001F318
char g_month_aug[7] = "August";
// GLOBAL: MAP 0x1001F320
char g_month_sep[10] = "September";
// GLOBAL: MAP 0x1001F32C
char g_month_oct[8] = "October";
// GLOBAL: MAP 0x1001F334
char g_month_nov[9] = "November";
// GLOBAL: MAP 0x1001F340
char g_month_dec[9] = "December";
// GLOBAL: MAP 0x1001F34C
char g_dateFormat[17] = "%s %d, %d, %d.%d";
// GLOBAL: MAP 0x1001F360
char g_shipsIdfPath[26] = "RESOURCE\\WORLDS\\ships.idf";
// GLOBAL: MAP 0x1001F37C
char g_classKey[6] = "class";
// GLOBAL: MAP 0x1001F384
char g_shipClassFormat[3] = "%d";
// GLOBAL: MAP 0x1001F388
char g_shipClassKey[6] = "class";
// GLOBAL: MAP 0x1001F390
char g_shipNameFormat[3] = "%d";
// GLOBAL: MAP 0x1001F394
char g_shipNameKey[5] = "name";
// GLOBAL: MAP 0x1001F39C
char g_shipTypeKey[5] = "type";
// GLOBAL: MAP 0x1001F3A4
char g_shipCapacityFormat[3] = "%d";
// GLOBAL: MAP 0x1001F3A8
char g_shipCapacityKey[9] = "capacity";
// GLOBAL: MAP 0x1001F3B4
char g_shipMaxCrewFormat[3] = "%d";
// GLOBAL: MAP 0x1001F3B8
char g_shipMaxCrewKey[8] = "maxcrew";
// GLOBAL: MAP 0x1001F3C0
char g_shipMinCrewFormat[3] = "%d";
// GLOBAL: MAP 0x1001F3C4
char g_shipMinCrewKey[8] = "mincrew";
// GLOBAL: MAP 0x1001F3CC
char g_shipLengthFormat[3] = "%d";
// GLOBAL: MAP 0x1001F3D0
char g_shipLengthKey[7] = "length";
// GLOBAL: MAP 0x1001F3D8
char g_speedRateFormat[3] = "%f";
// GLOBAL: MAP 0x1001F3DC
char g_shipSpeedRateKey[10] = "speedrate";
// GLOBAL: MAP 0x1001F3E8
char g_turnRateFormat[3] = "%f";
// GLOBAL: MAP 0x1001F3EC
char g_shipTurnRateKey[9] = "turnrate";
// GLOBAL: MAP 0x1001F3F8
char g_shipHitPointFormat[3] = "%d";
// GLOBAL: MAP 0x1001F3FC
char g_shipHitPointKey[9] = "hitpoint";
// GLOBAL: MAP 0x1001F408
char g_shipDraftFormat[6] = "%d,%d";
// GLOBAL: MAP 0x1001F410
char g_shipDraftKey[6] = "draft";
// GLOBAL: MAP 0x1001F418
char g_shipDamageMinFormat[3] = "%d";
// GLOBAL: MAP 0x1001F41C
char g_shipDamageMinKey[10] = "damagemin";
// GLOBAL: MAP 0x1001F428
char g_shipCannonBackFormat[9] = "%d,%d,%d";
// GLOBAL: MAP 0x1001F434
char g_shipCannonBackKey[11] = "cannonback";
// GLOBAL: MAP 0x1001F440
char g_shipCannonForwardFormat[3] = "%d";
// GLOBAL: MAP 0x1001F444
char g_shipCannonForwardKey[14] = "cannonforward";
// GLOBAL: MAP 0x1001F454
char g_shipCannonTotalFormat[3] = "%d";
// GLOBAL: MAP 0x1001F458
char g_shipCannonTotalKey[13] = "cannonstotal";
// GLOBAL: MAP 0x1001F468
char g_shipBuyPriceFormat[3] = "%d";
// GLOBAL: MAP 0x1001F46C
char g_shipBuyPriceKey[9] = "buyprice";
// GLOBAL: MAP 0x1001F478
char g_shipSellPriceFormat[3] = "%d";
// GLOBAL: MAP 0x1001F47C
char g_shipSellPriceKey[10] = "sellprice";
// GLOBAL: MAP 0x1001F488
char g_shipWeaponTypeFormat[3] = "%d";
// GLOBAL: MAP 0x1001F48C
char g_shipWeaponTypeKey[12] = "weapon_type";
// GLOBAL: MAP 0x1001F498
char g_shipDeckCannonsFormat[9] = "%d,%d,%d";
// GLOBAL: MAP 0x1001F4A4
char g_shipDeckCannonsKey[12] = "deckcannons";
// GLOBAL: MAP 0x1001F4B0
char g_shipFilenameKey[9] = "filename";
// GLOBAL: MAP 0x1001F4BC
char g_cannonsIdfPath[28] = "RESOURCE\\WORLDS\\cannons.idf";
// GLOBAL: MAP 0x1001F4D8
char g_cannonNameKey[5] = "name";
// GLOBAL: MAP 0x1001F4E0
char g_cannonFilenameLookupKey[9] = "filename";
// GLOBAL: MAP 0x1001F4EC
char g_cannonFireRangeFormat[3] = "%d";
// GLOBAL: MAP 0x1001F4F0
char g_cannonFireRangeKey[10] = "firerange";
// GLOBAL: MAP 0x1001F4FC
char g_cannonDamageFormat[3] = "%f";
// GLOBAL: MAP 0x1001F500
char g_cannonDamageKey[7] = "damage";
// GLOBAL: MAP 0x1001F508
char g_cannonReloadTimeFormat[3] = "%d";
// GLOBAL: MAP 0x1001F50C
char g_cannonReloadTimeKey[11] = "reloadtime";
// GLOBAL: MAP 0x1001F518
char g_cannonWeightFormat[3] = "%d";
// GLOBAL: MAP 0x1001F51C
char g_cannonWeightKey[7] = "weight";
// GLOBAL: MAP 0x1001F524
char g_cannonPriceFormat[3] = "%d";
// GLOBAL: MAP 0x1001F528
char g_cannonPriceKey[6] = "price";
// GLOBAL: MAP 0x1001F530
char g_cannonParamsFormat[15] = "%d,%d,%d,%d,%d";
// GLOBAL: MAP 0x1001F540
char g_cannonParamsKey[7] = "params";
// GLOBAL: MAP 0x1001F548
char g_cannonFilenameKey[9] = "filename";
// GLOBAL: MAP 0x1001F554
char g_shellsIdfPath[27] = "RESOURCE\\WORLDS\\shells.idf";
// GLOBAL: MAP 0x1001F570
char g_shellTypesKey[11] = "shelltypes";
// GLOBAL: MAP 0x1001F57C
char g_shellTypesFormat[3] = "%d";
// GLOBAL: MAP 0x1001F580
char g_shellClassKey[6] = "class";
// GLOBAL: MAP 0x1001F588
char g_shellNameFormat[8] = "shell%d";
// GLOBAL: MAP 0x1001F590
char g_shellClassFormat[3] = "%d";
// GLOBAL: MAP 0x1001F594
char g_shellHullKey[5] = "hull";
// GLOBAL: MAP 0x1001F59C
char g_shellHullFormat[3] = "%d";
// GLOBAL: MAP 0x1001F5A0
char g_shellRiggingKey[8] = "rigging";
// GLOBAL: MAP 0x1001F5A8
char g_shellRiggingFormat[3] = "%d";
// GLOBAL: MAP 0x1001F5AC
char g_shellCrewKey[5] = "crew";
// GLOBAL: MAP 0x1001F5B4
char g_shellCrewFormat[3] = "%d";
// GLOBAL: MAP 0x1001F5B8
char g_shellWeightKey[7] = "weight";
// GLOBAL: MAP 0x1001F5C0
char g_shellWeightFormat[3] = "%d";
// GLOBAL: MAP 0x1001F5C4
char g_shellBuyKey[4] = "buy";
// GLOBAL: MAP 0x1001F5C8
char g_shellBuyFormat[3] = "%d";
// GLOBAL: MAP 0x1001F5CC
char g_shellSellKey[5] = "sell";
// GLOBAL: MAP 0x1001F5D4
char g_shellSellFormat[3] = "%d";
// GLOBAL: MAP 0x1001F5D8
char g_shellRangeAdjustKey[12] = "rangeadjust";
// GLOBAL: MAP 0x1001F5E4
char g_shellFilenameKey[9] = "filename";
// GLOBAL: MAP 0x1001F5F0
char g_nationsIdfPath[28] = "RESOURCE\\WORLDS\\nations.idf";
// GLOBAL: MAP 0x1001F60C
char g_nationNameKey[5] = "name";
// GLOBAL: MAP 0x1001F614
char g_nationFilenameKey[9] = "filename";
// GLOBAL: MAP 0x1001F620
char g_nationTextKey[5] = "text";
// GLOBAL: MAP 0x1001F628
char g_nationMusicKey[6] = "music";
// GLOBAL: MAP 0x1001F630
char g_crewIdfPath[25] = "RESOURCE\\WORLDS\\crew.idf";
// GLOBAL: MAP 0x1001F64C
char g_crewTypesKey[10] = "crewtypes";
// GLOBAL: MAP 0x1001F658
char g_crewTypesFormat[3] = "%d";
// GLOBAL: MAP 0x1001F65C
char g_crewClassKey[6] = "class";
// GLOBAL: MAP 0x1001F664
char g_crewNameFormat[7] = "crew%d";
// GLOBAL: MAP 0x1001F66C
char g_crewClassFormat[3] = "%d";
// GLOBAL: MAP 0x1001F670
char g_crewBuyKey[4] = "buy";
// GLOBAL: MAP 0x1001F674
char g_officersIdfPath[28] = "RESOURCE\\WORLDS\\officer.idf";
// GLOBAL: MAP 0x1001F690
char g_officerNameKey[5] = "name";
// GLOBAL: MAP 0x1001F698
char g_officerClassFormat[3] = "%d";
// GLOBAL: MAP 0x1001F69C
char g_officerClassKey[6] = "class";
// GLOBAL: MAP 0x1001F6A4
char g_officerShipClassFormat[3] = "%d";
// GLOBAL: MAP 0x1001F6A8
char g_officerShipClassKey[10] = "shipclass";
// GLOBAL: MAP 0x1001F6B4
char g_officerGradationFormat[3] = "%d";
// GLOBAL: MAP 0x1001F6B8
char g_officerGradationKey[10] = "gradation";
// GLOBAL: MAP 0x1001F6C4
char g_officerMinFormat[3] = "%d";
// GLOBAL: MAP 0x1001F6C8
char g_officerMinKey[4] = "min";
// GLOBAL: MAP 0x1001F6CC
char g_officerMaxFormat[3] = "%d";
// GLOBAL: MAP 0x1001F6D0
char g_officerMaxKey[4] = "max";
// GLOBAL: MAP 0x1001F6D4
char g_officerSalaryFormat[3] = "%d";
// GLOBAL: MAP 0x1001F6D8
char g_officerSalaryKey[7] = "Salary";
// GLOBAL: MAP 0x1001F6E0
char g_officerTextKey[5] = "text";
// GLOBAL: MAP 0x1001F6E8
char g_officerNoExitsTextKey[14] = "no_exits_text";
// GLOBAL: MAP 0x1001F6F8
char g_officerFilenameFormat[3] = "%s";
// GLOBAL: MAP 0x1001F6FC
char g_officerFilenameKey[9] = "filename";
// GLOBAL: MAP 0x1001F708
char g_defaultFieldValue[2] = "0";
// GLOBAL: MAP 0x1001F70C
char g_itemsIdfPath[26] = "RESOURCE\\WORLDS\\items.idf";
// GLOBAL: MAP 0x1001F728
char g_itemNameKey[5] = "name";
// GLOBAL: MAP 0x1001F730
char g_itemFilenameKey[9] = "filename";
// GLOBAL: MAP 0x1001F73C
char g_itemFilenameFormat[3] = "%s";
// GLOBAL: MAP 0x1001F740
char g_itemDescriptionKey[12] = "description";
// GLOBAL: MAP 0x1001F74C
char g_itemDescriptionFormat[3] = "%s";
// GLOBAL: MAP 0x1001F750
char g_skillsIdfPath[27] = "RESOURCE\\WORLDS\\skills.idf";
// GLOBAL: MAP 0x1001F76C
char g_skillNameKey[5] = "name";
// GLOBAL: MAP 0x1001F774
char g_skillFilenameFormat[3] = "%s";
// GLOBAL: MAP 0x1001F778
char g_skillFilenameKey[9] = "filename";
// GLOBAL: MAP 0x1001F784
char g_skillUpgradePerPointFormat[3] = "%d";
// GLOBAL: MAP 0x1001F788
char g_skillUpgradePerPointKey[18] = "upgrade_per_point";
// GLOBAL: MAP 0x1001F79C
char g_skillMinValueFormat[3] = "%d";
// GLOBAL: MAP 0x1001F7A0
char g_skillMinValueKey[10] = "min_value";
// GLOBAL: MAP 0x1001F7AC
char g_skillMaxValueFormat[3] = "%d";
// GLOBAL: MAP 0x1001F7B0
char g_skillMaxValueKey[10] = "max_value";
// GLOBAL: MAP 0x1001F7BC
char g_skillTextFormat[3] = "%s";
// GLOBAL: MAP 0x1001F7C0
char g_skillTextKey[5] = "text";
// GLOBAL: MAP 0x1001F7C8
char g_islandsIdfPath[30] = "RESOURCE\\WORLDS\\islands_x.idf";
// GLOBAL: MAP 0x1001F7E8
char g_islandNameKey[5] = "name";
// GLOBAL: MAP 0x1001F7F0
char g_islandClassKey[6] = "class";
// GLOBAL: MAP 0x1001F7F8
char g_islandMapCellFormat[3] = "%d";
// GLOBAL: MAP 0x1001F7FC
char g_islandMapCellKey[9] = "map_cell";
// GLOBAL: MAP 0x1001F808
char g_islandTypeFormat[9] = "%d,%d,%d";
// GLOBAL: MAP 0x1001F814
char g_islandTypeKey[5] = "type";
// GLOBAL: MAP 0x1001F81C
char g_islandTradeNameKey[11] = "trade_name";
// GLOBAL: MAP 0x1001F828
char g_islandTownKey[5] = "town";
// GLOBAL: MAP 0x1001F830
char g_islandNationFormat[3] = "%d";
// GLOBAL: MAP 0x1001F834
char g_islandNationKey[7] = "nation";
// GLOBAL: MAP 0x1001F83C
char g_errorShipsIdf[24] = "ERROR: Check ships.idf\x0a";
// GLOBAL: MAP 0x1001F854
char g_errorCannonsIdf[26] = "ERROR: Check cannons.idf\x0a";
// GLOBAL: MAP 0x1001F870
char g_errorNationsIdf[26] = "ERROR: Check Nations.idf\x0a";
// GLOBAL: MAP 0x1001F88C
char g_errorOfficersIdf[27] = "ERROR: Check officers.idf\x0a";
// GLOBAL: MAP 0x1001F8A8
char g_errorItemsIdf[24] = "ERROR: Check items.idf\x0a";
// GLOBAL: MAP 0x1001F8C0
char g_errorSkillsIdf[25] = "ERROR: Check skills.idf\x0a";
// GLOBAL: MAP 0x1001F8DC
char g_errorIslandsIdf[28] = "ERROR: Check islands_x.idf\x0a";
// GLOBAL: MAP 0x1001F8F8
char g_buttonDefaultTitle[6] = "click";
// GLOBAL: MAP 0x1001F900
char g_lineHeightSampleText[5] = "ABCD";
// GLOBAL: MAP 0x1001F908
char g_wordBreakChars[17] = ".,;
// GLOBAL: MAP 0x1001F91C
char g_integerTextFormat[3] = "%d";
// STRING: MAP 0x1001F920
// "\\"
// GLOBAL: MAP 0x1001F924
char g_interfaceIniPathFormat[36] = "RESOURCE\\TEXTS\\%s\\INI\\interface.ini";
// GLOBAL: MAP 0x1001F948
char g_templateStartToken[2] = "#";
// GLOBAL: MAP 0x1001F94C
char g_templateDelimiter[2] = "#";
// GLOBAL: MAP 0x1001F950
char g_interfaceIniSection[5] = "main";
// GLOBAL: MAP 0x1001F958
char g_templateEndToken[2] = "#";
// GLOBAL: MAP 0x1001F95C
char g_localizedKeyFormatUnused[5] = "#%s#";
// GLOBAL: MAP 0x1001F964
char g_localizedKeyFormat[5] = "#%s#";
// GLOBAL: MAP 0x1001F96C
char g_appTokenStart[2] = "@";
// GLOBAL: MAP 0x1001F970
char g_appDelimiter[2] = "@";
// GLOBAL: MAP 0x1001F974
char g_appTokenEnd[2] = "@";
// GLOBAL: MAP 0x1001F978
char g_rectKeyFormat[12] = "%d,%d,%d,%d";
// GLOBAL: MAP 0x1001F984
char g_rectStringFormatUnused1[15] = "%d,%d,%d,%d,%s";
// GLOBAL: MAP 0x1001F994
char g_rectFormatUnused2[12] = "%d,%d,%d,%d";
// GLOBAL: MAP 0x1001F9A0
char g_rectStringFormatUnused2[15] = "%d,%d,%d,%d,%s";
// GLOBAL: MAP 0x1001F9B0
char g_pointKeyFormat[6] = "%d,%d";
// GLOBAL: MAP 0x1001F9B8
char g_fontInitErrorMessage[39] = "ERROR: Newfont - API || API2D == NULL\x0a";
// GLOBAL: MAP 0x1001F9E0
char g_iniResourceDir[14] = "RESOURCE\\INI\\";
// GLOBAL: MAP 0x1001F9F0
char g_fontsIniFilename[10] = "fonts.ini";
// GLOBAL: MAP 0x1001F9FC
char g_fontConfigFormat[12] = "%f,%d,%d,%s";
// GLOBAL: MAP 0x1001FA08
char g_boldFontName[8] = "seadogs";
// GLOBAL: MAP 0x1001FA10
int g_bgSurface = -1;
// GLOBAL: MAP 0x1001FA14
int g_bgOffsetX = 3000;
// GLOBAL: MAP 0x1001FA18
int g_bgOffsetY = 3000;
// GLOBAL: MAP 0x1001FA1C
float g_scaleX = 1.0f;
// GLOBAL: MAP 0x1001FA20
float g_scaleY = 1.0f;
// GLOBAL: MAP 0x1001FA24
int g_currentSurface = -1;
// GLOBAL: MAP 0x1001FA28
int g_unk_1fa28 = 0x20000;
// GLOBAL: MAP 0x1001FA2C
int g_unk_1fa2c = 0;
// GLOBAL: MAP 0x1001FA30
int g_unk_1fa30 = 0;
// GLOBAL: MAP 0x1001FA34
int g_unk_1fa34 = 0;
// GLOBAL: MAP 0x1001FA38
int g_unk_1fa38 = 0x10;
// GLOBAL: MAP 0x1001FA3C
char g_readMode[2] = "r";
// GLOBAL: MAP 0x1001FA40
char g_imageNameDelimiter[4] = ",";
// GLOBAL: MAP 0x1001FA44
char g_imageVariantNameFormat[5] = "%s%s";
// GLOBAL: MAP 0x1001FA4C
char g_imageVariantNameFormatUnused[5] = "%s%s";
// GLOBAL: MAP 0x1001FA54
char g_readBinaryMode[3] = "rb";
// GLOBAL: MAP 0x1001FA58
char g_writeBinaryModeUnused[4] = "w+b";

// Module vtables.
// VTABLE: MAP 0x1001B120
class Entity {};

// VTABLE: MAP 0x1001B144
class IDF {};

// VTABLE: MAP 0x1001BA3C
class CMainMap {};

// VTABLE: MAP 0x1001BA64
class MAP_WINDOW_BASE {};

// VTABLE: MAP 0x1001BAF0
class MAP {};

// VTABLE: MAP 0x1001BB2C
class CControl {};

// VTABLE: MAP 0x1001BB4C
class CButton {};

// VTABLE: MAP 0x1001BB6C
class CEdit {};

// VTABLE: MAP 0x1001BB8C
class CScrollBar {};

// Module functions.
// FUNCTION: MAP 0x10001000 SYMBOL
// ?CreateState@Entity@@UAEKKK@Z

// FUNCTION: MAP 0x10001010 SYMBOL
// ?Execute@Entity@@UAEKK@Z

// FUNCTION: MAP 0x10001020 SYMBOL
// ?ProcessMessage@Entity@@UAEKKKK@Z

// FUNCTION: MAP 0x10001030 SYMBOL
// ??_GEntity@@UAEPAXI@Z

// FUNCTION: MAP 0x10001050 SYMBOL
// ??0IDF@@QAE@XZ

// FUNCTION: MAP 0x100010A0 SYMBOL
// ??_GIDF@@UAEPAXI@Z

// FUNCTION: MAP 0x10001120 SYMBOL
// ??1IDF@@UAE@XZ

// FUNCTION: MAP 0x10001190 SYMBOL
// ?Open@IDF@@UAEHPBD@Z

// FUNCTION: MAP 0x10001260 SYMBOL
// ?Close@IDF@@QAEXXZ

// FUNCTION: MAP 0x100012C0 SYMBOL
// ?LoadIndex@IDF@@QAEHXZ

// FUNCTION: MAP 0x10001390 SYMBOL
// ?LoadRecord@IDF@@QAEHH@Z

// FUNCTION: MAP 0x10001570 SYMBOL
// ?FindField@IDF@@QAEPBDHPBD@Z

// FUNCTION: MAP 0x100015E0 SYMBOL
// ??0CMainMap@@QAE@XZ

// FUNCTION: MAP 0x100016B0 SYMBOL
// ?Stop@MAP_WINDOW_BASE@@UAEHXZ

// FUNCTION: MAP 0x100016C0 SYMBOL
// ?Realize@MAP_WINDOW_BASE@@UAEHXZ

// FUNCTION: MAP 0x100016D0 SYMBOL
// ?ProcessMessage@MAP_WINDOW_BASE@@UAEHPAE@Z

// FUNCTION: MAP 0x100016E0 SYMBOL
// ?ProcessMessage@MAP_WINDOW_BASE@@UAEHKKK@Z

// FUNCTION: MAP 0x100016F0 SYMBOL
// ?v8@MAP_WINDOW_BASE@@UAEXK@Z

// FUNCTION: MAP 0x10001700 SYMBOL
// ?SaveAllFiles@CMainMap@@QAEXXZ

// FUNCTION: MAP 0x10001B60 SYMBOL
// ??1CMainMap@@QAE@XZ

// FUNCTION: MAP 0x10001C30 SYMBOL
// ?LoadFlags@CMainMap@@QAEXXZ

// FUNCTION: MAP 0x10001D30 SYMBOL
// ?Init@CMainMap@@UAEXXZ

// FUNCTION: MAP 0x10002A00 SYMBOL
// ?UpdateIslandsLayer@CMainMap@@QAEXXZ

// FUNCTION: MAP 0x10002BA0 SYMBOL
// ?LoadPatterns@CMainMap@@QAEXXZ

// FUNCTION: MAP 0x10002F90 SYMBOL
// ?LoadMessages@CMainMap@@QAEXXZ

// FUNCTION: MAP 0x10003240 SYMBOL
// ?LoadSprites@CMainMap@@QAEXXZ

// FUNCTION: MAP 0x100033B0 SYMBOL
// ?LoadIslands@CMainMap@@QAEXXZ

// FUNCTION: MAP 0x100037E0 SYMBOL
// ?LoadAnchors@CMainMap@@QAEXXZ

// FUNCTION: MAP 0x100039B0 SYMBOL
// ?ShowIslandCell@CMainMap@@QAEHJJJJ@Z

// FUNCTION: MAP 0x10003BF0 SYMBOL
// ?ShowCell@CMainMap@@QAEHJJJJ@Z

// FUNCTION: MAP 0x10003E40 SYMBOL
// ?Start@CMainMap@@UAEXXZ

// FUNCTION: MAP 0x100042C0 SYMBOL
// ?Stop@CMainMap@@UAEHXZ

// FUNCTION: MAP 0x10004350 SYMBOL
// ?Realize@CMainMap@@UAEHXZ

// FUNCTION: MAP 0x10004550 SYMBOL
// ?CheckCell@CMainMap@@QAEXJ@Z

// FUNCTION: MAP 0x10004630 SYMBOL
// ?WaitForTime@CMainMap@@QAEXK@Z

// FUNCTION: MAP 0x100048B0 SYMBOL
// ?StartNewSector@CMainMap@@QAEXJ@Z

// FUNCTION: MAP 0x10004D40 SYMBOL
// ?GetNationFromLayer@CMainMap@@QAEJJJJJPAJ@Z

// FUNCTION: MAP 0x10004E60 SYMBOL
// ?GetShipType@CMainMap@@QAEJHJJ@Z

// FUNCTION: MAP 0x10004F80 SYMBOL
// ?GetShipType@CMainMap@@QAEJHJ@Z

// FUNCTION: MAP 0x100050D0 SYMBOL
// ?ProcessPattern@CMainMap@@QAEJJJJ@Z

// FUNCTION: MAP 0x10005230 SYMBOL
// ?CalculateOurEnemyHP@CMainMap@@QAEXPAJ0@Z

// FUNCTION: MAP 0x10005360 SYMBOL
// ?isEnemy@CMainMap@@QAEHJJ@Z

// FUNCTION: MAP 0x10005480 SYMBOL
// ?GetWar@CMainMap@@QAEHJJJJJPAJ@Z

// FUNCTION: MAP 0x10005640 SYMBOL
// ?MapSailAndEvent@CMainMap@@QAEXKMM@Z

// FUNCTION: MAP 0x10006420 SYMBOL
// ?OpenIsland@CMainMap@@QAEXPADH@Z

// FUNCTION: MAP 0x100065C0 SYMBOL
// ?OpenIsland@CMainMap@@QAEXJJ@Z

// FUNCTION: MAP 0x10006770 SYMBOL
// ?CalculateCrewSalary@CMainMap@@QAEHXZ

// FUNCTION: MAP 0x100067F0 SYMBOL
// ?Execute@CMainMap@@UAEHK@Z

// FUNCTION: MAP 0x10007980 SYMBOL
// ?ProcessMessage@CMainMap@@UAEHPAE@Z

// FUNCTION: MAP 0x10007B80 SYMBOL
// ?GoGoGo@CMainMap@@QAEXXZ

// FUNCTION: MAP 0x10007CC0 SYMBOL
// ?ProcessMessage@CMainMap@@UAEHKKK@Z

// FUNCTION: MAP 0x10007FF0 SYMBOL
// ?DrawIslands@CMainMap@@QAEXXZ

// FUNCTION: MAP 0x100081F0 SYMBOL
// ?DrawAnchors@CMainMap@@QAEXXZ

// FUNCTION: MAP 0x10008390 SYMBOL
// ?DrawIslandsFlags@CMainMap@@QAEXXZ

// FUNCTION: MAP 0x10008580 SYMBOL
// ?SetMessages@CMainMap@@QAEXHJPAD@Z

// FUNCTION: MAP 0x10008A50 SYMBOL
// ?SetReputationMessage@CMainMap@@QAEJXZ

// FUNCTION: MAP 0x10008B50 SYMBOL
// ?TryBuntInSea@CMainMap@@QAEHXZ

// FUNCTION: MAP 0x10008C40 SYMBOL
// ?TryBunt@CMainMap@@QAEXXZ

// FUNCTION: MAP 0x10008D30 SYMBOL
// ?ProcessButtonYes@CMainMap@@QAEXXZ

// FUNCTION: MAP 0x10008F00 SYMBOL
// ?PressExit@CMainMap@@QAEXXZ

// FUNCTION: MAP 0x10008FE0 SYMBOL
// ?ButtonCallback@CMainMap@@SIXPAVCButton@@PAD@Z

// FUNCTION: MAP 0x10009270 SYMBOL
// ?EditCallback@CMainMap@@SIXPAVCEdit@@PAD@Z

// FUNCTION: MAP 0x10009480 SYMBOL
// ?EditMessagesCallback@CMainMap@@SIXPAVCEdit@@PAD@Z

// FUNCTION: MAP 0x10009710 SYMBOL
// ?EditAnchorCallback@CMainMap@@SIXPAVCEdit@@PAD@Z

// FUNCTION: MAP 0x100098B0 SYMBOL
// ?Sail2Island@CMainMap@@QAEHJ@Z

// FUNCTION: MAP 0x100099F0 SYMBOL
// ?EditIslandCallback@CMainMap@@SIXPAVCEdit@@PAD@Z

// FUNCTION: MAP 0x10009AC0 SYMBOL
// ?CreateEntity@@YAPAVEntity@@PAD@Z

// FUNCTION: MAP 0x10009AE0 SYMBOL
// ??_EMAP@@UAEPAXI@Z

// FUNCTION: MAP 0x10009BC0 SYMBOL
// ?Init@MAP@@UAEKPAX@Z

// FUNCTION: MAP 0x1000A140 SYMBOL
// ?MapFillRect@@YIXHHHHHHPAUtagRECT@@@Z

// FUNCTION: MAP 0x1000A1A0 SYMBOL
// ?MapLoadLayoutRect@@YIXPBD0HHHHPAUtagRECT@@@Z

// FUNCTION: MAP 0x1000A290 SYMBOL
// ?Execute@MAP@@UAEKK@Z

// FUNCTION: MAP 0x1000A3A0 SYMBOL
// ?Realize@MAP@@UAEJKJ@Z

// FUNCTION: MAP 0x1000A420 SYMBOL
// ?ProcessMessage@MAP@@UAEKPAE@Z

// FUNCTION: MAP 0x1000A4F0 SYMBOL
// ?ProcessMessage@MAP@@UAEKKKK@Z

// FUNCTION: MAP 0x1000A570 SYMBOL
// ?MapLayoutPositions@@YIHPBDPAUtagRECT@@PAH2@Z

// FUNCTION: MAP 0x1000A7A0 SYMBOL
// ?MapParseFormat@@YIHPBD0HPAX@Z

// FUNCTION: MAP 0x1000ABB0 SYMBOL
// ?MapCreateText@@YIPAVCEdit@@PBD0HHP6IXPAXK@ZKPAVMAP_2D@@@Z

// FUNCTION: MAP 0x1000AF30 SYMBOL
// ?MapCreateButton@@YIHPBD0HHHHP6IXPAXK@ZK1PAVMAP_2D@@@Z

// FUNCTION: MAP 0x1000B700 SYMBOL
// ?MapCreateTextBox@@YIPAVCScrollBar@@PBD0HPAVMAP_2D@@HPAXP6IX2K@ZK@Z

// FUNCTION: MAP 0x1000B940 SYMBOL
// ?TimeSet@MAP_PLAYER_TIME@@QAEHM@Z

// FUNCTION: MAP 0x1000B970 SYMBOL
// ?TimeUpdate@MAP_PLAYER_TIME@@QAEXH@Z

// FUNCTION: MAP 0x1000BA20 SYMBOL
// ?GetGoods@MAP_PLAYER@@QAEHPBD@Z

// FUNCTION: MAP 0x1000BA90 SYMBOL
// ?PlayerUpdate@MAP_PLAYER@@QAEXH@Z

// FUNCTION: MAP 0x1000BB20 SYMBOL
// ?GetSkill@MAP_PLAYER@@QAEHH@Z

// FUNCTION: MAP 0x1000BB80 SYMBOL
// ??0WORLD_DATA@@QAE@XZ

// FUNCTION: MAP 0x1000BBC0 SYMBOL
// ??1WORLD_DATA@@QAE@XZ

// FUNCTION: MAP 0x1000BBD0 SYMBOL
// ?LoadShips@WORLD_DATA@@QAEHXZ

// FUNCTION: MAP 0x1000C330 SYMBOL
// ?LoadCannons@WORLD_DATA@@QAEHXZ

// FUNCTION: MAP 0x1000C690 SYMBOL
// ?LoadNations@WORLD_DATA@@QAEHXZ

// FUNCTION: MAP 0x1000C810 SYMBOL
// ?LoadOfficers@WORLD_DATA@@QAEHXZ

// FUNCTION: MAP 0x1000CB90 SYMBOL
// ?LoadItems@WORLD_DATA@@QAEHXZ

// FUNCTION: MAP 0x1000CD00 SYMBOL
// ?LoadSkills@WORLD_DATA@@QAEHXZ

// FUNCTION: MAP 0x1000CF40 SYMBOL
// ?LoadIslands@WORLD_DATA@@QAEHXZ

// FUNCTION: MAP 0x1000D270 SYMBOL
// ?LoadAll@WORLD_DATA@@QAEXXZ

// FUNCTION: MAP 0x1000D300 SYMBOL
// ??0CControl@@QAE@XZ

// FUNCTION: MAP 0x1000D350 SYMBOL
// ?SetTitle@CControl@@UAEXPBD@Z

// FUNCTION: MAP 0x1000D390 SYMBOL
// ?ProcessMessage@CControl@@UAEKPAHKKK@Z

// FUNCTION: MAP 0x1000D3A0 SYMBOL
// ?SetEnabled@CControl@@UAEXK@Z

// FUNCTION: MAP 0x1000D3B0 SYMBOL
// ?Start@MAP_WINDOW_BASE@@UAEXXZ

// FUNCTION: MAP 0x1000D3C0 SYMBOL
// ?PointInRect@CControl@@UAEKPAH0@Z

// FUNCTION: MAP 0x1000D400 SYMBOL
// ?SetWidth@CControl@@UAEKK@Z

// FUNCTION: MAP 0x1000D410 SYMBOL
// ?OffsetRect@CControl@@UAEKHH@Z

// FUNCTION: MAP 0x1000D450 SYMBOL
// ??0CButton@@QAE@PAVAPI2D@@@Z

// FUNCTION: MAP 0x1000D4C0 SYMBOL
// ??1CControl@@QAE@XZ

// FUNCTION: MAP 0x1000D4D0 SYMBOL
// ?Setup@CButton@@QAEHKPAUtagRECT@@KKP6IXPAXK@ZK@Z

// FUNCTION: MAP 0x1000D520 SYMBOL
// ?Update@CButton@@UAEXXZ

// FUNCTION: MAP 0x1000D560 SYMBOL
// ?SetEnabledState@CButton@@QAEXH@Z

// FUNCTION: MAP 0x1000D5B0 SYMBOL
// ?SetEnabled@CButton@@UAEXK@Z

// FUNCTION: MAP 0x1000D5E0 SYMBOL
// ?PointInRect@CButton@@UAEKPAH0@Z

// FUNCTION: MAP 0x1000D5F0 SYMBOL
// ?ProcessMessage@CButton@@UAEKPAHKKK@Z

// FUNCTION: MAP 0x1000D940 SYMBOL
// ??0CEdit@@QAE@XZ

// FUNCTION: MAP 0x1000D970 SYMBOL
// ?Setup@CEdit@@QAEHKPAUtagRECT@@PBDHKP6IXPAXK@ZK@Z

// FUNCTION: MAP 0x1000DAC0 SYMBOL
// ?SetLineHeight@CEdit@@QAEHH@Z

// FUNCTION: MAP 0x1000DAE0 SYMBOL
// ?Layout@CEdit@@QAEHHPBDH@Z

// FUNCTION: MAP 0x1000DCD0 SYMBOL
// ?SetText@CEdit@@QAEXPBD@Z

// FUNCTION: MAP 0x1000DD50 SYMBOL
// ?SetInputEnabled@CEdit@@QAEHH@Z

// FUNCTION: MAP 0x1000DD60 SYMBOL
// ?Update@CEdit@@UAEXXZ

// FUNCTION: MAP 0x1000DEB0 SYMBOL
// ?SetEnabled@CEdit@@UAEXK@Z

// FUNCTION: MAP 0x1000DED0 SYMBOL
// ?InputChar@CEdit@@QAEHI@Z

// FUNCTION: MAP 0x1000DFD0 SYMBOL
// ?HandleKey@CEdit@@QAEXH@Z

// FUNCTION: MAP 0x1000E1F0 SYMBOL
// ?OnNotify@CEdit@@UAEXXZ

// FUNCTION: MAP 0x1000E220 SYMBOL
// ?ProcessMessage@CEdit@@UAEKPAHKKK@Z

// FUNCTION: MAP 0x1000E3F0 SYMBOL
// ??0LOCALIZED_PATH@@QAE@PBD00@Z

// FUNCTION: MAP 0x1000E4D0 SYMBOL
// ?ResolveTemplate@LOCALIZED_PATH@@QAEXPAD@Z

// FUNCTION: MAP 0x1000E650 SYMBOL
// ?ResolveKey@LOCALIZED_PATH@@QAEXPADPBD@Z

// FUNCTION: MAP 0x1000E680 SYMBOL
// ?ResolveApp@LOCALIZED_PATH@@QAEXPBDPAD@Z

// FUNCTION: MAP 0x1000E8F0 SYMBOL
// ?GetKey@LOCALIZED_PATH@@QAEXPBD0PAD@Z

// FUNCTION: MAP 0x1000EA00 SYMBOL
// ?GetKey@LOCALIZED_PATH@@QAEPADPBD0@Z

// FUNCTION: MAP 0x1000EB20 SYMBOL
// ?GetText@LOCALIZED_PATH@@QAEXPAD@Z

// FUNCTION: MAP 0x1000EBB0 SYMBOL
// ?WriteKey@LOCALIZED_PATH@@QAEXPBD00@Z

// FUNCTION: MAP 0x1000EBE0 SYMBOL
// ?GetRectKey@LOCALIZED_PATH@@QAEXPBD0PAHMM@Z

// FUNCTION: MAP 0x1000ED50 SYMBOL
// ?GetPoint@LOCALIZED_PATH@@QAEXPBD0PAHMM@Z

// FUNCTION: MAP 0x1000EE90 SYMBOL
// ??0MAP_2D@@QAE@PAVVAPI@@PAX@Z

// FUNCTION: MAP 0x1000EF30 SYMBOL
// ??1MAP_2D@@QAE@XZ

// FUNCTION: MAP 0x1000EF90 SYMBOL
// ?SetViewport@MAP_2D@@QAEXHH@Z

// FUNCTION: MAP 0x1000EFB0 SYMBOL
// ?CreateButton@MAP_2D@@QAEPAVCButton@@HPAUtagRECT@@HHP6IXPAXK@ZK@Z

// FUNCTION: MAP 0x1000F050 SYMBOL
// ?CreateTextPanel@MAP_2D@@QAEPAVCEdit@@HPAUtagRECT@@PAVFONT@@PBDHHP6IXPAXK@ZK@Z

// FUNCTION: MAP 0x1000F0F0 SYMBOL
// ?CreateEditBox@MAP_2D@@QAEPAVCScrollBar@@HPAUtagRECT@@HP6IXPAXK@ZK@Z

// FUNCTION: MAP 0x1000F190 SYMBOL
// ?AttachEditBoxButtons@MAP_2D@@QAEXPAVCScrollBar@@PAUtagRECT@@1HH@Z

// FUNCTION: MAP 0x1000F310 SYMBOL
// ?Reset@MAP_2D@@QAEHXZ

// FUNCTION: MAP 0x1000F370 SYMBOL
// ?SetModal@MAP_2D@@QAEHH@Z

// FUNCTION: MAP 0x1000F430 SYMBOL
// ?ProcessEvent@MAP_2D@@QAEHPAUtagPOINT@@HHH@Z

// FUNCTION: MAP 0x1000F870 SYMBOL
// ?BlendSurfaces@FONT@@QAEXHH@Z

// FUNCTION: MAP 0x1000FB10 SYMBOL
// ?ClipBlit@FONT@@QAEXHPAUtagRECT@@0@Z

// FUNCTION: MAP 0x1000FC50 SYMBOL
// ??0FONT@@QAE@PAVVAPI@@PAVAPI2D@@@Z

// FUNCTION: MAP 0x1000FD40 SYMBOL
// ??1FONT@@QAE@XZ

// FUNCTION: MAP 0x1000FDC0 SYMBOL
// ?GetFont@FONT@@QAEHPADH@Z

// FUNCTION: MAP 0x10010020 SYMBOL
// ?MapDrawText@@YAJPAVFONT@@PADHHHHHHKPBDZZ

// FUNCTION: MAP 0x10010420 SYMBOL
// ?MeasureText@FONT@@QAEPAHPADHHPBDPAH2@Z

// FUNCTION: MAP 0x100104E0 SYMBOL
// ?GetFontId@FONT@@QAEHPBDH@Z

// FUNCTION: MAP 0x10010500 SYMBOL
// ?MeasureFont@FONT@@QAEPAHHPBDPAH1@Z

// FUNCTION: MAP 0x100105B0 SYMBOL
// ?Reset@CScrollBar@@QAEHXZ

// FUNCTION: MAP 0x100105D0 SYMBOL
// ??0CScrollBar@@QAE@XZ

// FUNCTION: MAP 0x100105F0 SYMBOL
// ?Setup@CScrollBar@@QAEHHPAUtagRECT@@HP6IXPAXK@ZK@Z

// FUNCTION: MAP 0x10010680 SYMBOL
// ?Update@CScrollBar@@UAEXXZ

// FUNCTION: MAP 0x10010690 SYMBOL
// ?SetEnabled@CScrollBar@@UAEXK@Z

// FUNCTION: MAP 0x100106A0 SYMBOL
// ?UpdateScrollBar@CScrollBar@@QAEXXZ

// FUNCTION: MAP 0x100107C0 SYMBOL
// ?SetPageSize@CScrollBar@@QAEXH@Z

// FUNCTION: MAP 0x100107E0 SYMBOL
// ?SetScrollPos@CScrollBar@@QAEXH@Z

// FUNCTION: MAP 0x10010860 SYMBOL
// ?SetScrollRange@CScrollBar@@QAEXHHH@Z

// FUNCTION: MAP 0x100108C0 SYMBOL
// ?ProcessMessage@CScrollBar@@UAEKPAHKKK@Z

// FUNCTION: MAP 0x100108D0 SYMBOL
// ?MapRegisterApi2D@@YIXPAVAPI2D@@@Z

// FUNCTION: MAP 0x100108F0 SYMBOL
// ?MapSetCurrentSurface@@YIXK@Z

// FUNCTION: MAP 0x10010900 SYMBOL
// ?MapSetScale@@YGXMM@Z

// FUNCTION: MAP 0x10010920 SYMBOL
// ?MapFileExists@@YIHPBD@Z

// FUNCTION: MAP 0x10010950 SYMBOL
// ?MapBlitBackground@@YAXXZ

// FUNCTION: MAP 0x100109E0 SYMBOL
// ?MapGetCursor@@YIHPAUtagPOINT@@@Z

// FUNCTION: MAP 0x100109F0 SYMBOL
// ?MapLoadImageVariant@@YIHPBD00@Z

// FUNCTION: MAP 0x10010A90 SYMBOL
// ?MapReleaseSurfaces@@YIXXZ

// FUNCTION: MAP 0x10010AF0 SYMBOL
// ?MapCreateSurface@@YIHPAUtagRECT@@@Z

// FUNCTION: MAP 0x10010B20 SYMBOL
// ?MapLoadImage@@YIHPBD0@Z

// FUNCTION: MAP 0x10010C70 SYMBOL
// ?MapFindToken@@YIPADPBD0@Z

// FUNCTION: MAP 0x10010D30 SYMBOL
// ?MapReadFile@@YIXPBDPAXI@Z

// FUNCTION: MAP 0x10010D80 SYMBOL
// ?MapSplitToken@@YIPADPBDPAD0@Z

// FUNCTION: MAP 0x10010DE0 SYMBOL
// ?MapClipScreenRects@@YIXPAUtagRECT@@0@Z

// FUNCTION: MAP 0x10010F30 SYMBOL
// ?MapClipRects@@YIXPAUtagRECT@@00@Z

// FUNCTION: MAP 0x100110B0 SYMBOL
// ?MapBlit@@YIXHHHH@Z

// FUNCTION: MAP 0x10011140 SYMBOL
// ?MapBlitImage@@YIXHHHHH@Z

// FUNCTION: MAP 0x100111D0 SYMBOL
// ?MapBlitImageRaw@@YIXHHHHH@Z

// FUNCTION: MAP 0x10011250 SYMBOL
// ?MapBlitClipped@@YIXHHPAUtagRECT@@HHH@Z

// FUNCTION: MAP 0x100112E0 SYMBOL
// ?MapBlitRect@@YIXHHPAUtagRECT@@H@Z

// FUNCTION: MAP 0x10011340 SYMBOL
// ?MapBlitRectAt@@YIXHHPAUtagRECT@@HHH@Z

// FUNCTION: MAP 0x100113C0 SYMBOL
// ?MapBlitScaled@@YIXHHPAUtagRECT@@HHH@Z

// FUNCTION: MAP 0x10011460 SYMBOL
// ?MapBlitRects@@YIXHHPAUtagRECT@@0H@Z

// FUNCTION: MAP 0x100114A0 SYMBOL
// ??0MAP_UI_MANAGER@@QAE@XZ

// FUNCTION: MAP 0x100114C0 SYMBOL
// ?UiAdd@MAP_UI_MANAGER@@QAEXPAX@Z

// FUNCTION: MAP 0x10011540 SYMBOL
// ?UiRemove@MAP_UI_MANAGER@@QAEHPAX@Z

// FUNCTION: MAP 0x100115C0 SYMBOL
// ?UiUpdate@MAP_UI_MANAGER@@QAEHXZ

// FUNCTION: MAP 0x100116A0 SYMBOL
// ?UiMouseMove@MAP_UI_MANAGER@@QAEHH@Z

// FUNCTION: MAP 0x10011770 SYMBOL
// ?UiNotify@MAP_UI_MANAGER@@QAEHPAX@Z

// FUNCTION: MAP 0x100117B0 SYMBOL
// ?UiBringToFront@MAP_UI_MANAGER@@QAEXH@Z

// FUNCTION: MAP 0x10011820 SYMBOL
// ?UiDispatch@MAP_UI_MANAGER@@QAEHHHH@Z

// FUNCTION: MAP 0x100124FF SYMBOL
// _srand

// Generated global init/atexit thunks (PDB local symbols).
// Zero-initialized BSS globals referenced by the CRT initializers.
// GLOBAL: MAP 0x10020630
int g_flagTextures[40];
// GLOBAL: MAP 0x100206F8
int g_flagCounts[4];
// GLOBAL: MAP 0x1002070C
int g_flagMissing[4];
// GLOBAL: MAP 0x10020720
RECT g_messageEditRect = {0, 0, 0, 0};
// GLOBAL: MAP 0x10020730
int g_sectorActive;
// GLOBAL: MAP 0x10020734
float g_timeRate;
// GLOBAL: MAP 0x1002073C
int g_moveSpeedRemainder;
// GLOBAL: MAP 0x10020740
char g_emptyDirs[6][4];
// GLOBAL: MAP 0x10020758
char g_emptyDescription[4];
// GLOBAL: MAP 0x1002075C
char g_emptyMessage[4];
// GLOBAL: MAP 0x10020760
RECT g_screenRect;
// GLOBAL: MAP 0x10020770
VAPI_DISPATCH_OBJECT *g_dispatch;
// GLOBAL: MAP 0x10020774
int g_shadowTexture;
// GLOBAL: MAP 0x10020778
MAP_UI_MANAGER g_uiManager;
// GLOBAL: MAP 0x100207C8
int g_savedCursorMode;
// GLOBAL: MAP 0x100207CC
int g_highlightTexture;
// GLOBAL: MAP 0x100207D0
int g_cursorTex[9];
// GLOBAL: MAP 0x10020810
WORLD_DATA g_worldData;
// GLOBAL: MAP 0x10054094
int g_cursorOffsetX;
// GLOBAL: MAP 0x10054098
int g_cursorOffsetY;
// GLOBAL: MAP 0x1001C110
void * _TI1H;
// GLOBAL: MAP 0x1001C8C0
void * _TI2PAD;
// GLOBAL: MAP 0x1005409C
char ReturnedString[4096];
// GLOBAL: MAP 0x1005509C
int g_facesTex[27];
// GLOBAL: MAP 0x10055114
LOG *g_log;
// GLOBAL: MAP 0x10055118
int g_prevMapIndex;
// GLOBAL: MAP 0x10055120
RECT g_screenRect2;
// GLOBAL: MAP 0x10055140
MAP_TYPE_ICON g_typeIcons[32];
// GLOBAL: MAP 0x10055544
int g_cursorIndex;
// GLOBAL: MAP 0x100555A0
int g_unk_100555A0;
// GLOBAL: MAP 0x100555A4
int g_unk_100555A4;
// GLOBAL: MAP 0x100555A8
int g_unk_100555A8;
// GLOBAL: MAP 0x100555F0
int g_playerMonth;
// GLOBAL: MAP 0x100555F4
int g_screenSurface;
// GLOBAL: MAP 0x1005560C
char g_islandNameBuf[0x100];
// GLOBAL: MAP 0x100555F8
int g_scrollTexUp[3];
// GLOBAL: MAP 0x10055548
float g_uiScaleX;
// GLOBAL: MAP 0x1005558C
float g_uiScaleY;
// GLOBAL: MAP 0x1005570C
int g_scrollUpTex[3];
// GLOBAL: MAP 0x10055720
int g_scrollDownTex[3];
// GLOBAL: MAP 0x10055734
MAP_GAME_INFO *g_gameInfo;
// GLOBAL: MAP 0x10055738
CMainMap *g_maps[20];
// GLOBAL: MAP 0x10055788
RECT g_cursorBaseRect;
// GLOBAL: MAP 0x10055798
RECT g_cursorRects[8];
// GLOBAL: MAP 0x10055888
int g_unk_10055888[0x55];
// GLOBAL: MAP 0x100559DC
LOCALIZED_PATH *g_path;
// GLOBAL: MAP 0x100559E0
VAPI *g_api;
// GLOBAL: MAP 0x100559E4
API2D *g_api2d;
// GLOBAL: MAP 0x100559E8
SOUND_API *g_soundApi;
// GLOBAL: MAP 0x100559EC
int g_mapActive;
// GLOBAL: MAP 0x100559F4
int g_pendingIslandOpen;
// GLOBAL: MAP 0x100559FC
int g_lastDelta;
// GLOBAL: MAP 0x10055A04
CMainMap *g_mainMapA;
// GLOBAL: MAP 0x10055A08
FONT *g_font;
// GLOBAL: MAP 0x10055A0C
MAP_PLAYER *g_player;
// GLOBAL: MAP 0x10055A10
int g_fps;
// GLOBAL: MAP 0x10055A14
int g_frameTimeAccum;
// GLOBAL: MAP 0x10055A18
int g_frameCount;
// GLOBAL: MAP 0x10055A1C
char g_emptyPath[4];
// GLOBAL: MAP 0x10055A20
char g_emptyPath2[4];
// GLOBAL: MAP 0x10055A2C
VAPI_DISPATCH_OBJECT *g_uiDispatch;
// GLOBAL: MAP 0x10055A30
VAPI *g_uiApi;
// GLOBAL: MAP 0x10055A34
API2D *g_uiApi2d;
// GLOBAL: MAP 0x10055A38
SOUND_API *g_sound;
// GLOBAL: MAP 0x10055A40
char Default[4];
// GLOBAL: MAP 0x10055A44
char g_empty1[4];
// GLOBAL: MAP 0x10055A48
char g_empty2[4];
// GLOBAL: MAP 0x10055A4C
dword g_blendP0;
// GLOBAL: MAP 0x10055A50
dword g_blendSrcPitch;
// GLOBAL: MAP 0x10055A54
dword g_blendMask;
// GLOBAL: MAP 0x10055A58
dword g_blendDstPitch;
// GLOBAL: MAP 0x10055A5C
dword g_blendWidth;
// GLOBAL: MAP 0x10055A74
dword g_blendP1;
// GLOBAL: MAP 0x10055A7C
dword g_blendHeight;
// GLOBAL: MAP 0x10055A80
dword g_blendCol;
// GLOBAL: MAP 0x10055A84
byte g_blendShift;
// GLOBAL: MAP 0x10055A88
dword g_blendRow;
// GLOBAL: MAP 0x10055A8C
dword g_blendAverage;
// GLOBAL: MAP 0x10055A90
char g_fontLang[4];
// GLOBAL: MAP 0x10055A98
char g_surfaceNames[1024][0x80];
// GLOBAL: MAP 0x10075A98
int g_surfaceHandles[1024];
// GLOBAL: MAP 0x10076A98
int g_surfaceCount;
// GLOBAL: MAP 0x100781A4
API2D *g_blitApi2d;
// GLOBAL: MAP 0x100781AC
char g_imagePrefix[2];
// GLOBAL: MAP 0x10079784
void * __pRawDllMain;

// FUNCTION: MAP 0x10009B60
// $E4
// FUNCTION: MAP 0x10009B80
// $E2
// FUNCTION: MAP 0x10009B90
// $E9
// FUNCTION: MAP 0x10009BB0
// $E7
// CRT/library and other non-module code.
// LIBRARY: MAP 0x10011A50 SYMBOL
// ??3@YAXPAX@Z

// LIBRARY: MAP 0x10011A5B SYMBOL
// __fpmath

// LIBRARY: MAP 0x10011A72 SYMBOL
// nullsub_5

// LIBRARY: MAP 0x10011A73 SYMBOL
// __cfltcvt_init

// LIBRARY: MAP 0x10011AAB SYMBOL
// _free

// LIBRARY: MAP 0x10011ADA SYMBOL
// _malloc

// LIBRARY: MAP 0x10011AEC SYMBOL
// __nh_malloc

// LIBRARY: MAP 0x10011B18 SYMBOL
// __heap_alloc

// LIBRARY: MAP 0x10011B4E SYMBOL
// ??1type_info@@UAE@XZ

// LIBRARY: MAP 0x10011B63 SYMBOL
// ??_Gtype_info@@UAEPAXI@Z

// LIBRARY: MAP 0x10011B7F SYMBOL
// ?_JumpToContinuation@@YGXPAXPAUEHRegistrationNode@@@Z

// LIBRARY: MAP 0x10011BAC SYMBOL
// sub_10011BAC

// LIBRARY: MAP 0x10011BB3 SYMBOL
// sub_10011BB3

// LIBRARY: MAP 0x10011BBA SYMBOL
// sub_10011BBA

// LIBRARY: MAP 0x10011BC1 SYMBOL
// ?_UnwindNestedFrames@@YGXPAUEHRegistrationNode@@PAUEHExceptionRecord@@@Z

// LIBRARY: MAP 0x10011C10 SYMBOL
// ___CxxFrameHandler

// LIBRARY: MAP 0x10011C46 SYMBOL
// ?_CallCatchBlock2@@YAPAXPAUEHRegistrationNode@@PBU_s_FuncInfo@@PAXHK@Z

// LIBRARY: MAP 0x10011C9A SYMBOL
// ?CatchGuardHandler@@YA?AW4_EXCEPTION_DISPOSITION@@PAUEHExceptionRecord@@PAUCatchGuardRN@@PAX2@Z

// LIBRARY: MAP 0x10011CBF SYMBOL
// ?_CallSETranslator@@YAHPAUEHExceptionRecord@@PAUEHRegistrationNode@@PAX2PBU_s_FuncInfo@@H1@Z

// LIBRARY: MAP 0x10011D73 SYMBOL
// ?TranslatorGuardHandler@@YA?AW4_EXCEPTION_DISPOSITION@@PAUEHExceptionRecord@@PAUTranslatorGuardRN@@PAX2@Z

// LIBRARY: MAP 0x10011DE8 SYMBOL
// ?_GetRangeOfTrysToCheck@@YAPBU_s_TryBlockMapEntry@@PBU_s_FuncInfo@@HHPAI1@Z

// LIBRARY: MAP 0x10011E64 SYMBOL
// __global_unwind2

// LIBRARY: MAP 0x10011E84 SYMBOL
// __unwind_handler

// LIBRARY: MAP 0x10011EA6 SYMBOL
// __local_unwind2

// LIBRARY: MAP 0x10011F0E SYMBOL
// __abnormal_termination

// LIBRARY: MAP 0x10011F31 SYMBOL
// __NLG_Notify1

// LIBRARY: MAP 0x10011F3A SYMBOL
// __NLG_Notify

// LIBRARY: MAP 0x10011F52 SYMBOL
// __CxxThrowException@8

// LIBRARY: MAP 0x10011F8C SYMBOL
// _fflush

// LIBRARY: MAP 0x10011FC7 SYMBOL
// __flush

// LIBRARY: MAP 0x10012023 SYMBOL
// __flushall

// LIBRARY: MAP 0x1001202C SYMBOL
// _flsall

// LIBRARY: MAP 0x10012099 SYMBOL
// _sprintf

// LIBRARY: MAP 0x100120EB SYMBOL
// ??2@YAPAXI@Z

// LIBRARY: MAP 0x100120F9 SYMBOL
// _fclose

// LIBRARY: MAP 0x1001214F SYMBOL
// _fwrite

// LIBRARY: MAP 0x10012259 SYMBOL
// __fsopen

// LIBRARY: MAP 0x10012279 SYMBOL
// _fopen

// LIBRARY: MAP 0x1001228C SYMBOL
// _fread

// LIBRARY: MAP 0x10012374 SYMBOL
// _sscanf

// LIBRARY: MAP 0x100123A8 SYMBOL
// __ftol

// LIBRARY: MAP 0x100123D0 SYMBOL
// _strncpy

// LIBRARY: MAP 0x100124D0 SYMBOL
// __chkstk

// LIBRARY: MAP 0x10012509 SYMBOL
// _rand

// LIBRARY: MAP 0x10012527 SYMBOL
// __onexit

// LIBRARY: MAP 0x10012594 SYMBOL
// _atexit

// LIBRARY: MAP 0x100125A6 SYMBOL
// ___onexitinit

// LIBRARY: MAP 0x100125E0 SYMBOL
// found_bx

// LIBRARY: MAP 0x100125F0 SYMBOL
// _strchr

// LIBRARY: MAP 0x100125F6 SYMBOL
// ___from_strstr_to_strchr

// LIBRARY: MAP 0x100126B0 SYMBOL
// _strncat

// LIBRARY: MAP 0x100127D3 SYMBOL
// _vsprintf

// LIBRARY: MAP 0x10012824 SYMBOL
// __CRT_INIT@12

// LIBRARY: MAP 0x10012979 SYMBOL
// __amsg_exit

// LIBRARY: MAP 0x100129AC SYMBOL
// __setdefaultprecision

// LIBRARY: MAP 0x100129BE SYMBOL
// __ms_p5_test_fdiv

// LIBRARY: MAP 0x100129FC SYMBOL
// __ms_p5_mp_test_fdiv

// LIBRARY: MAP 0x10012A25 SYMBOL
// __forcdecpt

// LIBRARY: MAP 0x10012A7F SYMBOL
// __cropzeros

// LIBRARY: MAP 0x10012ACD SYMBOL
// __positive

// LIBRARY: MAP 0x10012AE5 SYMBOL
// __fassign

// LIBRARY: MAP 0x10012B23 SYMBOL
// __cftoe

// LIBRARY: MAP 0x10012C27 SYMBOL
// __cftof

// LIBRARY: MAP 0x10012D05 SYMBOL
// __cftog

// LIBRARY: MAP 0x10012DA0 SYMBOL
// __cftoe_g

// LIBRARY: MAP 0x10012DC7 SYMBOL
// __cftof_g

// LIBRARY: MAP 0x10012DEA SYMBOL
// __cfltcvt

// LIBRARY: MAP 0x10012E3B SYMBOL
// __shift

// LIBRARY: MAP 0x10012E60 SYMBOL
// __heap_init

// LIBRARY: MAP 0x10012E9C SYMBOL
// __heap_term

// LIBRARY: MAP 0x10012F11 SYMBOL
// ___sbh_heap_init

// LIBRARY: MAP 0x10012F4F SYMBOL
// ___sbh_find_block

// LIBRARY: MAP 0x10012F7A SYMBOL
// ___sbh_free_block

// LIBRARY: MAP 0x100132A5 SYMBOL
// ___sbh_alloc_block

// LIBRARY: MAP 0x100135AE SYMBOL
// ___sbh_alloc_new_region

// LIBRARY: MAP 0x1001365F SYMBOL
// ___sbh_alloc_new_group

// LIBRARY: MAP 0x1001375A SYMBOL
// ___sbh_resize_block

// LIBRARY: MAP 0x10013A50 SYMBOL
// __callnewh

// LIBRARY: MAP 0x10013A6B SYMBOL
// __isctype

// LIBRARY: MAP 0x10013AE0 SYMBOL
// __allmul

// LIBRARY: MAP 0x10013B20 SYMBOL
// _strlen

// LIBRARY: MAP 0x10013BA0 SYMBOL
// _strcmp

// LIBRARY: MAP 0x10013C24 SYMBOL
// ___InternalCxxFrameHandler

// LIBRARY: MAP 0x10013CBF SYMBOL
// ?FindHandler@@YAXPAUEHExceptionRecord@@PAUEHRegistrationNode@@PAU_CONTEXT@@PAXPBU_s_FuncInfo@@EH1@Z

// LIBRARY: MAP 0x10013E66 SYMBOL
// ?FindHandlerForForeignException@@YAXPAUEHExceptionRecord@@PAUEHRegistrationNode@@PAU_CONTEXT@@PAXPBU_s_FuncInfo@@HH1@Z

// LIBRARY: MAP 0x10013F0E SYMBOL
// ?TypeMatch@@YAHPBU_s_HandlerType@@PBU_s_CatchableType@@PBU_s_ThrowInfo@@@Z

// LIBRARY: MAP 0x10013F6B SYMBOL
// ___FrameUnwindToState

// LIBRARY: MAP 0x10014009 SYMBOL
// unknown_libname_3

// LIBRARY: MAP 0x1001401F SYMBOL
// ?CatchIt@@YAXPAUEHExceptionRecord@@PAUEHRegistrationNode@@PAU_CONTEXT@@PAXPBU_s_FuncInfo@@PBU_s_HandlerType@@PBU_s_CatchableType@@PBU_s_TryBlockMapEntry@@H1E@Z

// LIBRARY: MAP 0x1001409A SYMBOL
// ?CallCatchBlock@@YAPAXPAUEHExceptionRecord@@PAUEHRegistrationNode@@PAU_CONTEXT@@PBU_s_FuncInfo@@PAXHK@Z

// LIBRARY: MAP 0x100141A6 SYMBOL
// ?ExFilterRethrow@@YAHPAU_EXCEPTION_POINTERS@@@Z

// LIBRARY: MAP 0x100141D0 SYMBOL
// ?BuildCatchObject@@YAXPAUEHExceptionRecord@@PAUEHRegistrationNode@@PBU_s_HandlerType@@PBU_s_CatchableType@@@Z

// LIBRARY: MAP 0x10014394 SYMBOL
// unknown_libname_4

// LIBRARY: MAP 0x100143FB SYMBOL
// ?AdjustPointer@@YAPAXPAXABUPMD@@@Z

// LIBRARY: MAP 0x10014420 SYMBOL
// __CallSettingFrame@12

// LIBRARY: MAP 0x1001446C SYMBOL
// sub_1001446C

// LIBRARY: MAP 0x100144C2 SYMBOL
// sub_100144C2

// LIBRARY: MAP 0x10014518 SYMBOL
// ?__CxxUnhandledExceptionFilter@@YGJPAU_EXCEPTION_POINTERS@@@Z

// LIBRARY: MAP 0x1001455E SYMBOL
// sub_1001455E

// LIBRARY: MAP 0x1001456F SYMBOL
// sub_1001456F

// LIBRARY: MAP 0x1001457C SYMBOL
// __commit

// LIBRARY: MAP 0x100145D3 SYMBOL
// __write

// LIBRARY: MAP 0x10014780 SYMBOL
// ___initstdio

// LIBRARY: MAP 0x10014825 SYMBOL
// ___endstdio

// LIBRARY: MAP 0x10014839 SYMBOL
// __flsbuf

// LIBRARY: MAP 0x1001494E SYMBOL
// __output

// LIBRARY: MAP 0x1001508F SYMBOL
// _write_char

// LIBRARY: MAP 0x100150C4 SYMBOL
// _write_multi_char

// LIBRARY: MAP 0x100150F5 SYMBOL
// _write_string

// LIBRARY: MAP 0x1001512D SYMBOL
// _get_int_arg

// LIBRARY: MAP 0x1001513A SYMBOL
// _get_int64_arg

// LIBRARY: MAP 0x1001514A SYMBOL
// _get_short_arg

// LIBRARY: MAP 0x10015158 SYMBOL
// __close

// LIBRARY: MAP 0x1001520B SYMBOL
// __freebuf

// LIBRARY: MAP 0x10015240 SYMBOL
// _memcpy

// LIBRARY: MAP 0x10015575 SYMBOL
// __openfile

// LIBRARY: MAP 0x100156E5 SYMBOL
// __getstream

// LIBRARY: MAP 0x1001575D SYMBOL
// __filbuf

// LIBRARY: MAP 0x10015836 SYMBOL
// __read

// LIBRARY: MAP 0x10015A2C SYMBOL
// __input

// LIBRARY: MAP 0x10016451 SYMBOL
// __hextodec

// LIBRARY: MAP 0x10016488 SYMBOL
// _fgetc

// LIBRARY: MAP 0x100164A2 SYMBOL
// __un_inc

// LIBRARY: MAP 0x100164B9 SYMBOL
// __whiteout

// LIBRARY: MAP 0x100164DD SYMBOL
// _realloc

// LIBRARY: MAP 0x100165FD SYMBOL
// __cinit

// LIBRARY: MAP 0x1001662A SYMBOL
// __exit

// LIBRARY: MAP 0x1001663B SYMBOL
// __cexit

// LIBRARY: MAP 0x1001664A SYMBOL
// _doexit

// LIBRARY: MAP 0x100166E3 SYMBOL
// __initterm

// LIBRARY: MAP 0x100166FD SYMBOL
// __msize

// LIBRARY: MAP 0x10016726 SYMBOL
// __ioinit

// LIBRARY: MAP 0x100168D1 SYMBOL
// __ioterm

// LIBRARY: MAP 0x100168F4 SYMBOL
// __setenvp

// LIBRARY: MAP 0x100169AD SYMBOL
// __setargv

// LIBRARY: MAP 0x10016A46 SYMBOL
// _parse_cmdline

// LIBRARY: MAP 0x10016BFA SYMBOL
// ___crtGetEnvironmentStringsA

// LIBRARY: MAP 0x10016D2C SYMBOL
// _DllMain@12

// LIBRARY: MAP 0x10016D4C SYMBOL
// __FF_MSGBANNER

// LIBRARY: MAP 0x10016D85 SYMBOL
// __NMSG_WRITE

// LIBRARY: MAP 0x10016ED8 SYMBOL
// __control87

// LIBRARY: MAP 0x10016F0D SYMBOL
// __controlfp

// LIBRARY: MAP 0x10016F23 SYMBOL
// __abstract_cw

// LIBRARY: MAP 0x10016FB5 SYMBOL
// __hw_cw

// LIBRARY: MAP 0x1001703E SYMBOL
// _tolower

// LIBRARY: MAP 0x10017109 SYMBOL
// __ZeroTail

// LIBRARY: MAP 0x10017152 SYMBOL
// __IncMan

// LIBRARY: MAP 0x100171A8 SYMBOL
// __RoundMan

// LIBRARY: MAP 0x10017234 SYMBOL
// __CopyMan

// LIBRARY: MAP 0x1001724F SYMBOL
// __FillZeroMan

// LIBRARY: MAP 0x1001725B SYMBOL
// __IsZeroMan

// LIBRARY: MAP 0x10017276 SYMBOL
// __ShrMan

// LIBRARY: MAP 0x10017303 SYMBOL
// __ld12cvt

// LIBRARY: MAP 0x1001746F SYMBOL
// sub_1001746F

// LIBRARY: MAP 0x10017485 SYMBOL
// sub_10017485

// LIBRARY: MAP 0x1001749B SYMBOL
// sub_1001749B

// LIBRARY: MAP 0x100174C8 SYMBOL
// sub_100174C8

// LIBRARY: MAP 0x10017500 SYMBOL
// _strcpy

// LIBRARY: MAP 0x10017510 SYMBOL
// _strcat

// LIBRARY: MAP 0x100175F0 SYMBOL
// __fptostr

// LIBRARY: MAP 0x10017667 SYMBOL
// __fltout

// LIBRARY: MAP 0x100176CB SYMBOL
// ___dtold

// LIBRARY: MAP 0x10017790 SYMBOL
// _memset

// LIBRARY: MAP 0x100177F0 SYMBOL
// _memcpy_0

// LIBRARY: MAP 0x10017B25 SYMBOL
// __fptrap

// LIBRARY: MAP 0x10017B2C SYMBOL
// sub_10017B2C

// LIBRARY: MAP 0x10017B2E SYMBOL
// ___crtGetStringTypeA

// LIBRARY: MAP 0x10017C77 SYMBOL
// ___strgtold12

// LIBRARY: MAP 0x10018148 SYMBOL
// ?_ValidateRead@@YAHPBXI@Z

// LIBRARY: MAP 0x10018164 SYMBOL
// ?_ValidateWrite@@YAHPAXI@Z

// LIBRARY: MAP 0x10018180 SYMBOL
// ?_ValidateExecute@@YAHP6GHXZ@Z

// LIBRARY: MAP 0x100181A0 SYMBOL
// __except_handler3

// LIBRARY: MAP 0x1001825D SYMBOL
// __seh_longjmp_unwind@4

// LIBRARY: MAP 0x10018278 SYMBOL
// _abort

// LIBRARY: MAP 0x1001828F SYMBOL
// __alloc_osfhnd

// LIBRARY: MAP 0x10018324 SYMBOL
// __set_osfhnd

// LIBRARY: MAP 0x1001839B SYMBOL
// __free_osfhnd

// LIBRARY: MAP 0x10018415 SYMBOL
// __get_osfhandle

// LIBRARY: MAP 0x10018452 SYMBOL
// __dosmaperr

// LIBRARY: MAP 0x100184B9 SYMBOL
// __lseek

// LIBRARY: MAP 0x10018553 SYMBOL
// _calloc

// LIBRARY: MAP 0x100185D0 SYMBOL
// __fcloseall

// LIBRARY: MAP 0x10018628 SYMBOL
// __getbuf

// LIBRARY: MAP 0x1001866C SYMBOL
// __isatty

// LIBRARY: MAP 0x10018692 SYMBOL
// _wctomb

// LIBRARY: MAP 0x10018700 SYMBOL
// __aulldiv

// LIBRARY: MAP 0x10018770 SYMBOL
// __aullrem

// LIBRARY: MAP 0x100187E5 SYMBOL
// __sopen

// LIBRARY: MAP 0x10018A9E SYMBOL
// _mbtowc

// LIBRARY: MAP 0x10018B66 SYMBOL
// _isspace

// LIBRARY: MAP 0x10018B90 SYMBOL
// __allshl

// LIBRARY: MAP 0x10018BAF SYMBOL
// _ungetc

// LIBRARY: MAP 0x10018C1D SYMBOL
// __setmbcp

// LIBRARY: MAP 0x10018DB6 SYMBOL
// _getSystemCP

// LIBRARY: MAP 0x10018E00 SYMBOL
// _CPtoLCID

// LIBRARY: MAP 0x10018E33 SYMBOL
// _setSBCS

// LIBRARY: MAP 0x10018E5C SYMBOL
// _setSBUpLow

// LIBRARY: MAP 0x10018FE1 SYMBOL
// ___initmbctable

// LIBRARY: MAP 0x10018FFD SYMBOL
// ___crtMessageBoxA

// LIBRARY: MAP 0x10019086 SYMBOL
// ___crtLCMapStringA

// LIBRARY: MAP 0x100192AA SYMBOL
// _strncnt

// LIBRARY: MAP 0x100192D5 SYMBOL
// ___addl

// LIBRARY: MAP 0x100192F6 SYMBOL
// ___add_12

// LIBRARY: MAP 0x10019354 SYMBOL
// ___shl_12

// LIBRARY: MAP 0x10019382 SYMBOL
// ___shr_12

// LIBRARY: MAP 0x100193AF SYMBOL
// ___mtold12

// LIBRARY: MAP 0x10019476 SYMBOL
// _$I10_OUTPUT

// LIBRARY: MAP 0x10019709 SYMBOL
// ___ld12mul

// LIBRARY: MAP 0x10019929 SYMBOL
// ___multtenpow12

// LIBRARY: MAP 0x100199A5 SYMBOL
// _raise

// LIBRARY: MAP 0x10019AD2 SYMBOL
// _siglookup

// LIBRARY: MAP 0x10019B17 SYMBOL
// __chsize

// LIBRARY: MAP 0x10019C5D SYMBOL
// __setmode

// LIBRARY: MAP 0x10019CE0 SYMBOL
// RtlUnwind

// LIBRARY: MAP 0x10019CF0 SYMBOL
// __strcmpi

// LIBRARY: MAP 0x10019D7C SYMBOL
// __strlwr

