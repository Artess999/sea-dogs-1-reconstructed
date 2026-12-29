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
// STRING: MAP 0x1001E208
// "c:\\errors.err"
// STRING: MAP 0x1001E218
// "%s"
// STRING: MAP 0x1001E21C
// "w+b"
// STRING: MAP 0x1001E220
// "RESOURCE\\IMAGES\\MAP\\map.dat"
// STRING: MAP 0x1001E23C
// "Error"
// STRING: MAP 0x1001E244
// "Destructor DST<10000"
// STRING: MAP 0x1001E25C
// "RESOURCE\\INI\\mapparam.ini"
// STRING: MAP 0x1001E278
// "%s%d,"
// STRING: MAP 0x1001E280
// "islands"
// STRING: MAP 0x1001E288
// "Islands"
// STRING: MAP 0x1001E290
// "%.2f,%.2f"
// STRING: MAP 0x1001E29C
// "pnt"
// STRING: MAP 0x1001E2A0
// "Common"
// STRING: MAP 0x1001E2A8
// "%.2f,%.2f"
// STRING: MAP 0x1001E2B4
// "map_shift"
// STRING: MAP 0x1001E2C0
// "Common"
// STRING: MAP 0x1001E2C8
// "%d"
// STRING: MAP 0x1001E2CC
// "first_start"
// STRING: MAP 0x1001E2D8
// "Common"
// STRING: MAP 0x1001E2E0
// "%d"
// STRING: MAP 0x1001E2E4
// "crew_angry_event_message"
// STRING: MAP 0x1001E300
// "Common"
// STRING: MAP 0x1001E308
// "sprite%d"
// STRING: MAP 0x1001E314
// "Sprites"
// STRING: MAP 0x1001E31C
// ","
// STRING: MAP 0x1001E320
// "%d,%s"
// STRING: MAP 0x1001E328
// "Sprites"
// STRING: MAP 0x1001E330
// "flags\\gerb%d-%d.tga"
// STRING: MAP 0x1001E344
// "background"
// STRING: MAP 0x1001E350
// "MainMap"
// STRING: MAP 0x1001E358
// "title%d"
// STRING: MAP 0x1001E360
// "MainMap"
// STRING: MAP 0x1001E368
// "ramka0"
// STRING: MAP 0x1001E370
// "MainMap"
// STRING: MAP 0x1001E378
// "cursors"
// STRING: MAP 0x1001E380
// "MainMap"
// STRING: MAP 0x1001E388
// "%s%d.tga"
// STRING: MAP 0x1001E394
// "yakor.tga"
// STRING: MAP 0x1001E3A0
// "map_close.tga"
// STRING: MAP 0x1001E3B0
// "%s%s\\"
// STRING: MAP 0x1001E3B8
// "map_open.tga"
// STRING: MAP 0x1001E3C8
// "map_rect"
// STRING: MAP 0x1001E3D4
// "MainMap"
// STRING: MAP 0x1001E3DC
// "map_pos"
// STRING: MAP 0x1001E3E4
// "MainMap"
// STRING: MAP 0x1001E3EC
// "mask_black.tga"
// STRING: MAP 0x1001E3FC
// "mask_black_island.tga"
// STRING: MAP 0x1001E414
// "%d,%d"
// STRING: MAP 0x1001E41C
// "D_CELL"
// STRING: MAP 0x1001E424
// "MainMap"
// STRING: MAP 0x1001E42C
// "ship.tga"
// STRING: MAP 0x1001E438
// "lb_IslandUp"
// STRING: MAP 0x1001E444
// "MainMap"
// STRING: MAP 0x1001E44C
// "lb_IslandDown"
// STRING: MAP 0x1001E45C
// "MainMap"
// STRING: MAP 0x1001E464
// "lb_Exit"
// STRING: MAP 0x1001E46C
// "MainMap"
// STRING: MAP 0x1001E474
// "lb_Menu"
// STRING: MAP 0x1001E47C
// "MainMap"
// STRING: MAP 0x1001E484
// "lb_Navigations"
// STRING: MAP 0x1001E494
// "MainMap"
// STRING: MAP 0x1001E49C
// "lb_SetAnchor"
// STRING: MAP 0x1001E4AC
// "MainMap"
// STRING: MAP 0x1001E4B4
// "EditDesc"
// STRING: MAP 0x1001E4C0
// "MainMap"
// STRING: MAP 0x1001E4C8
// "EditTime"
// STRING: MAP 0x1001E4D4
// "MainMap"
// STRING: MAP 0x1001E4DC
// "EditIsland"
// STRING: MAP 0x1001E4E8
// "MainMap"
// STRING: MAP 0x1001E4F0
// "EditAnchor"
// STRING: MAP 0x1001E4FC
// "MainMap"
// STRING: MAP 0x1001E504
// "scroll_islands"
// STRING: MAP 0x1001E514
// "MainMap"
// STRING: MAP 0x1001E51C
// "EditMessages"
// STRING: MAP 0x1001E52C
// "MainMap"
// STRING: MAP 0x1001E534
// "lb_Ok"
// STRING: MAP 0x1001E53C
// "MainMap"
// STRING: MAP 0x1001E544
// "lb_Yes"
// STRING: MAP 0x1001E54C
// "MainMap"
// STRING: MAP 0x1001E554
// "lb_No"
// STRING: MAP 0x1001E55C
// "MainMap"
// STRING: MAP 0x1001E564
// "lb_Yes1"
// STRING: MAP 0x1001E56C
// "MainMap"
// STRING: MAP 0x1001E574
// "lb_No1"
// STRING: MAP 0x1001E57C
// "MainMap"
// STRING: MAP 0x1001E584
// "lb_Continue"
// STRING: MAP 0x1001E590
// "MainMap"
// STRING: MAP 0x1001E598
// "lb_Sail2Island"
// STRING: MAP 0x1001E5A8
// "MainMap"
// STRING: MAP 0x1001E5B0
// "#t_MapArmada#"
// STRING: MAP 0x1001E5C0
// "#t_MapFleet#"
// STRING: MAP 0x1001E5D0
// "white_messages.tga"
// STRING: MAP 0x1001E5E4
// "map_message_sprite"
// STRING: MAP 0x1001E5F8
// "MainMap"
// STRING: MAP 0x1001E600
// "rb"
// STRING: MAP 0x1001E604
// "RESOURCE\\IMAGES\\MAP\\map.dat"
// STRING: MAP 0x1001E620
// "Error"
// STRING: MAP 0x1001E628
// "Init (DWORD*)_API_2D->SpriteLock(map_open) return < 10000"
// STRING: MAP 0x1001E664
// "t_HullStarted"
// STRING: MAP 0x1001E674
// "t_RigStarted"
// STRING: MAP 0x1001E684
// "t_CantRepairPlanks"
// STRING: MAP 0x1001E698
// "t_CantRepairSailcloth"
// STRING: MAP 0x1001E6B0
// "t_CantRepairDamages"
// STRING: MAP 0x1001E6C4
// "t_CantRepairSkill"
// STRING: MAP 0x1001E6D8
// "RESOURCE\\INI\\mapparam.ini"
// STRING: MAP 0x1001E6F4
// "pattern%d"
// STRING: MAP 0x1001E700
// "MapPatterns"
// STRING: MAP 0x1001E70C
// "%d,%d,%d,%d,%d,%d"
// STRING: MAP 0x1001E720
// "Pattern%s"
// STRING: MAP 0x1001E72C
// "map%d"
// STRING: MAP 0x1001E734
// ","
// STRING: MAP 0x1001E738
// "%d"
// STRING: MAP 0x1001E73C
// "%d,%d"
// STRING: MAP 0x1001E744
// "dxdy"
// STRING: MAP 0x1001E74C
// "PatternIsland"
// STRING: MAP 0x1001E75C
// "map%d"
// STRING: MAP 0x1001E764
// "PatternIsland"
// STRING: MAP 0x1001E774
// ","
// STRING: MAP 0x1001E778
// "%d"
// STRING: MAP 0x1001E77C
// "RESOURCE\\INI\\mapparam.ini"
// STRING: MAP 0x1001E798
// "%d"
// STRING: MAP 0x1001E79C
// "first_start"
// STRING: MAP 0x1001E7A8
// "Common"
// STRING: MAP 0x1001E7B0
// "%d"
// STRING: MAP 0x1001E7B4
// "nummessages"
// STRING: MAP 0x1001E7C0
// "Messages"
// STRING: MAP 0x1001E7CC
// "message%d"
// STRING: MAP 0x1001E7D8
// "Messages"
// STRING: MAP 0x1001E7E4
// "%d"
// STRING: MAP 0x1001E7E8
// ","
// STRING: MAP 0x1001E7EC
// "#months#"
// STRING: MAP 0x1001E7F8
// ","
// STRING: MAP 0x1001E7FC
// "RESOURCE\\INI\\mapparam.ini"
// STRING: MAP 0x1001E818
// "%f,%f"
// STRING: MAP 0x1001E820
// "pnt"
// STRING: MAP 0x1001E824
// "Common"
// STRING: MAP 0x1001E82C
// "%f,%f"
// STRING: MAP 0x1001E834
// "map_shift"
// STRING: MAP 0x1001E840
// "Common"
// STRING: MAP 0x1001E848
// "%d"
// STRING: MAP 0x1001E84C
// "crew_angry_event_message"
// STRING: MAP 0x1001E868
// "Common"
// STRING: MAP 0x1001E870
// "RESOURCE\\INI\\mapparam.ini"
// STRING: MAP 0x1001E88C
// "RESOURCE\\WORLDS\\islands_x.idf"
// STRING: MAP 0x1001E8AC
// "islands"
// STRING: MAP 0x1001E8B4
// "Islands"
// STRING: MAP 0x1001E8BC
// "name"
// STRING: MAP 0x1001E8C4
// "%d"
// STRING: MAP 0x1001E8C8
// ","
// STRING: MAP 0x1001E8CC
// "%d,%d,%d"
// STRING: MAP 0x1001E8D8
// "map_cell"
// STRING: MAP 0x1001E8E4
// "class"
// STRING: MAP 0x1001E8EC
// "town"
// STRING: MAP 0x1001E8F4
// "%d"
// STRING: MAP 0x1001E8F8
// "nation"
// STRING: MAP 0x1001E900
// "RESOURCE\\TEXTS\\%s\\GOODS\\ISLANDS\\%s.txt"
// STRING: MAP 0x1001E928
// "RESOURCE\\TEXTS\\%s\\GOODS\\ISLANDS\\%s.nme"
// STRING: MAP 0x1001E950
// "RESOURCE\\INI\\mapparam.ini"
// STRING: MAP 0x1001E96C
// "%d"
// STRING: MAP 0x1001E970
// "numanchors"
// STRING: MAP 0x1001E97C
// "Anchors"
// STRING: MAP 0x1001E984
// "anchor%d"
// STRING: MAP 0x1001E990
// "Anchors"
// STRING: MAP 0x1001E998
// "%d"
// STRING: MAP 0x1001E99C
// "\""
// STRING: MAP 0x1001E9A0
// "\""
// STRING: MAP 0x1001E9A4
// "Error"
// STRING: MAP 0x1001E9AC
// "ShowIslandCell (DWORD*)_API_2D->SpriteLock(sprite) return < 10000"
// STRING: MAP 0x1001E9F0
// "Error"
// STRING: MAP 0x1001E9F8
// "ShowIslandCell (DWORD*)_API_2D->SpriteLock(map_open) return < 10000"
// STRING: MAP 0x1001EA3C
// "Error"
// STRING: MAP 0x1001EA44
// "ShowCell (DWORD*)_API_2D->SpriteLock(sprite) return < 10000"
// STRING: MAP 0x1001EA80
// "Error"
// STRING: MAP 0x1001EA88
// "ShowCell (DWORD*)_API_2D->SpriteLock(map_open) return < 10000"
// STRING: MAP 0x1001EAC8
// "avilia"
// STRING: MAP 0x1001EAD0
// "Belflor"
// STRING: MAP 0x1001EAD8
// "Highrock"
// STRING: MAP 0x1001EAE4
// "Map"
// STRING: MAP 0x1001EAE8
// "Map"
// STRING: MAP 0x1001EAEC
// "sll"
// STRING: MAP 0x1001EAF0
// "Planks"
// STRING: MAP 0x1001EAF8
// "Sailcloth"
// STRING: MAP 0x1001EB04
// "%s\x0a"
// STRING: MAP 0x1001EB08
// "%s\x0a"
// STRING: MAP 0x1001EB0C
// "%s\x0a"
// STRING: MAP 0x1001EB10
// "%s\x0a"
// STRING: MAP 0x1001EB14
// "CMainMap::StartNewSector(long island); api_core == NULL"
// STRING: MAP 0x1001EB4C
// "s"
// STRING: MAP 0x1001EB50
// "s"
// STRING: MAP 0x1001EB54
// "s"
// STRING: MAP 0x1001EB58
// "#map%s#"
// STRING: MAP 0x1001EB60
// "#map%s#"
// STRING: MAP 0x1001EB68
// "mapattack"
// STRING: MAP 0x1001EB74
// "mapattack"
// STRING: MAP 0x1001EB80
// "mapenemy"
// STRING: MAP 0x1001EB8C
// "mapship"
// STRING: MAP 0x1001EB94
// "mapattack"
// STRING: MAP 0x1001EBA0
// "mapship"
// STRING: MAP 0x1001EBA8
// "mapattack"
// STRING: MAP 0x1001EBB4
// "mapenemy"
// STRING: MAP 0x1001EBC0
// "#MapMessageWAR#"
// STRING: MAP 0x1001EBD0
// "#map%s#"
// STRING: MAP 0x1001EBD8
// "#map%s#"
// STRING: MAP 0x1001EBE0
// "#map%s1#"
// STRING: MAP 0x1001EBEC
// "#MapMessageShips#"
// STRING: MAP 0x1001EC00
// "#mapships_%d#"
// STRING: MAP 0x1001EC10
// "#pattern%d#"
// STRING: MAP 0x1001EC1C
// "#MapMessageAttack#"
// STRING: MAP 0x1001EC30
// "#attack%d#"
// STRING: MAP 0x1001EC3C
// "#map%s#"
// STRING: MAP 0x1001EC44
// "#map%s#"
// STRING: MAP 0x1001EC4C
// "#MapparamIslandNoNation#"
// STRING: MAP 0x1001EC68
// "mapisland"
// STRING: MAP 0x1001EC74
// "%d %s"
// STRING: MAP 0x1001EC7C
// "pm"
// STRING: MAP 0x1001EC80
// "am"
// STRING: MAP 0x1001EC84
// "%d %s\x0a%d:0%d %s"
// STRING: MAP 0x1001EC94
// "pm"
// STRING: MAP 0x1001EC98
// "am"
// STRING: MAP 0x1001EC9C
// "%d %s\x0a%d:%d %s"
// STRING: MAP 0x1001ECAC
// "mapweek"
// STRING: MAP 0x1001ECB4
// "WICKED"
// STRING: MAP 0x1001ECBC
// "%s"
// STRING: MAP 0x1001ECC0
// "WICKED"
// STRING: MAP 0x1001ECC8
// "%s"
// STRING: MAP 0x1001ECCC
// "click"
// STRING: MAP 0x1001ECD4
// "click"
// STRING: MAP 0x1001ECDC
// "click"
// STRING: MAP 0x1001ECE4
// "click"
// STRING: MAP 0x1001ECEC
// "mapevent2"
// STRING: MAP 0x1001ECF8
// "pay_yes"
// STRING: MAP 0x1001ED00
// "pay_no"
// STRING: MAP 0x1001ED08
// "BuntR1"
// STRING: MAP 0x1001ED10
// "s"
// STRING: MAP 0x1001ED14
// "s"
// STRING: MAP 0x1001ED18
// "%s"
// STRING: MAP 0x1001ED1C
// "%s"
// STRING: MAP 0x1001ED20
// "yakor"
// STRING: MAP 0x1001ED50
// ".PAX"
// GLOBAL: MAP 0x1001ED58
char g_buttonSuffixes[4][20] = { "-nor", "-hi", "-down", "-dis" };
// GLOBAL: MAP 0x1001EDA8
int g_activeMapIndex = -1;
// GLOBAL: MAP 0x1001EDAC
int g_unk_1edac = -1;
// STRING: MAP 0x1001EEA0
// "RESOURCE\\INI\\map.ini"
// STRING: MAP 0x1001EEB8
// "ERROR: Not found INI\\map.ini\x0a"
// STRING: MAP 0x1001EED8
// "PATH"
// STRING: MAP 0x1001EEE0
// "Common"
// STRING: MAP 0x1001EEE8
// "cursor"
// STRING: MAP 0x1001EEF0
// "Common"
// STRING: MAP 0x1001EEF8
// "trans_137.tga"
// STRING: MAP 0x1001EF08
// "white_137.tga"
// STRING: MAP 0x1001EF18
// "scroll_up"
// STRING: MAP 0x1001EF24
// "Common"
// STRING: MAP 0x1001EF2C
// "-nor.tga"
// STRING: MAP 0x1001EF38
// "-hi.tga"
// STRING: MAP 0x1001EF40
// "-down.tga"
// STRING: MAP 0x1001EF4C
// "scroll_down"
// STRING: MAP 0x1001EF58
// "Common"
// STRING: MAP 0x1001EF60
// "-nor.tga"
// STRING: MAP 0x1001EF6C
// "-hi.tga"
// STRING: MAP 0x1001EF74
// "-down.tga"
// STRING: MAP 0x1001EF80
// "scroll_polzun%d"
// STRING: MAP 0x1001EF90
// "Common"
// STRING: MAP 0x1001EF98
// "FACES\\face%d.tga"
// STRING: MAP 0x1001EFAC
// "Color_%s"
// STRING: MAP 0x1001EFB8
// "Common"
// STRING: MAP 0x1001EFC0
// "frames\\%s%d.tga"
// STRING: MAP 0x1001EFD0
// "frames\\decor\\%s%d.tga"
// STRING: MAP 0x1001EFE8
// "%d,%d,%d,%d"
// STRING: MAP 0x1001EFF4
// "%d,%d,%d,%d,%d"
// STRING: MAP 0x1001F004
// "map"
// STRING: MAP 0x1001F008
// "xo:"
// STRING: MAP 0x1001F00C
// ","
// STRING: MAP 0x1001F010
// "%d"
// STRING: MAP 0x1001F014
// "yo:"
// STRING: MAP 0x1001F018
// ","
// STRING: MAP 0x1001F01C
// "%d"
// STRING: MAP 0x1001F020
// "xl:"
// STRING: MAP 0x1001F024
// ","
// STRING: MAP 0x1001F028
// "%d"
// STRING: MAP 0x1001F02C
// "yl:"
// STRING: MAP 0x1001F030
// ","
// STRING: MAP 0x1001F034
// "%d"
// STRING: MAP 0x1001F038
// "xr:"
// STRING: MAP 0x1001F03C
// ","
// STRING: MAP 0x1001F040
// "%d"
// STRING: MAP 0x1001F044
// "yr:"
// STRING: MAP 0x1001F048
// ","
// STRING: MAP 0x1001F04C
// "%d"
// STRING: MAP 0x1001F050
// "font:\""
// STRING: MAP 0x1001F058
// ","
// STRING: MAP 0x1001F05C
// "%d,%d"
// STRING: MAP 0x1001F064
// "file:\""
// STRING: MAP 0x1001F06C
// "\""
// STRING: MAP 0x1001F070
// "rgb:\""
// STRING: MAP 0x1001F078
// "%d,%d,%d"
// STRING: MAP 0x1001F084
// "txt:\""
// STRING: MAP 0x1001F08C
// "\""
// STRING: MAP 0x1001F090
// "run:\""
// STRING: MAP 0x1001F098
// "\""
// STRING: MAP 0x1001F09C
// "rgbfont:\""
// STRING: MAP 0x1001F0A8
// "%d,%d,%d"
// STRING: MAP 0x1001F0B4
// "font:\""
// STRING: MAP 0x1001F0BC
// ","
// STRING: MAP 0x1001F0C0
// "%d,%d"
// STRING: MAP 0x1001F0C8
// "type:"
// STRING: MAP 0x1001F0D0
// ","
// STRING: MAP 0x1001F0D4
// "%d"
// STRING: MAP 0x1001F0D8
// "shadow:"
// STRING: MAP 0x1001F0E0
// ","
// STRING: MAP 0x1001F0E4
// "%d"
// STRING: MAP 0x1001F0E8
// "dx:"
// STRING: MAP 0x1001F0EC
// "\""
// STRING: MAP 0x1001F0F0
// "%d"
// STRING: MAP 0x1001F0F4
// "dy:"
// STRING: MAP 0x1001F0F8
// "\""
// STRING: MAP 0x1001F0FC
// "%d"
// STRING: MAP 0x1001F100
// "rgb:\""
// STRING: MAP 0x1001F108
// "%d,%d,%d"
// STRING: MAP 0x1001F114
// "rgb1:\""
// STRING: MAP 0x1001F11C
// "%d,%d,%d"
// STRING: MAP 0x1001F128
// "font:\""
// STRING: MAP 0x1001F134
// "%d,%d"
// STRING: MAP 0x1001F13C
// "txt:\""
// STRING: MAP 0x1001F148
// "dx:"
// STRING: MAP 0x1001F150
// "%d"
// STRING: MAP 0x1001F154
// "dy:"
// STRING: MAP 0x1001F15C
// "%d"
// STRING: MAP 0x1001F160
// "xo:"
// STRING: MAP 0x1001F164
// "yo:"
// STRING: MAP 0x1001F168
// "xl:"
// STRING: MAP 0x1001F16C
// "yl:"
// STRING: MAP 0x1001F170
// "xr:"
// STRING: MAP 0x1001F174
// "yr:"
// STRING: MAP 0x1001F178
// "rgb:\""
// STRING: MAP 0x1001F180
// "%d,%d,%d"
// STRING: MAP 0x1001F18C
// "rgbfont:\""
// STRING: MAP 0x1001F198
// "%d,%d,%d"
// STRING: MAP 0x1001F1A4
// "%d"
// STRING: MAP 0x1001F1A8
// "%d"
// STRING: MAP 0x1001F1AC
// "font:\""
// STRING: MAP 0x1001F1B4
// ","
// STRING: MAP 0x1001F1B8
// "%d,%d"
// STRING: MAP 0x1001F1C0
// "file:\""
// STRING: MAP 0x1001F1C8
// "\""
// STRING: MAP 0x1001F1CC
// "%s%s.tga"
// STRING: MAP 0x1001F1D8
// "type:"
// STRING: MAP 0x1001F1E0
// ","
// STRING: MAP 0x1001F1E4
// "%d"
// STRING: MAP 0x1001F1E8
// "txt1:\""
// STRING: MAP 0x1001F1F0
// "\""
// STRING: MAP 0x1001F1F4
// "txt:\""
// STRING: MAP 0x1001F1FC
// "\""
// STRING: MAP 0x1001F200
// "A%sA"
// STRING: MAP 0x1001F208
// "%s"
// STRING: MAP 0x1001F20C
// "dx:"
// STRING: MAP 0x1001F210
// "%d"
// STRING: MAP 0x1001F214
// "dy:"
// STRING: MAP 0x1001F218
// "%d"
// STRING: MAP 0x1001F21C
// "run:\""
// STRING: MAP 0x1001F224
// "\""
// STRING: MAP 0x1001F228
// "rgbn:\""
// STRING: MAP 0x1001F230
// "%d,%d,%d"
// STRING: MAP 0x1001F23C
// "rgba:\""
// STRING: MAP 0x1001F244
// "%d,%d,%d"
// STRING: MAP 0x1001F250
// "rgbd:\""
// STRING: MAP 0x1001F258
// "%d,%d,%d"
// STRING: MAP 0x1001F264
// "rgbi:\""
// STRING: MAP 0x1001F26C
// "%d,%d,%d"
// STRING: MAP 0x1001F278
// "rgbfont:\""
// STRING: MAP 0x1001F284
// "%d,%d,%d"
// STRING: MAP 0x1001F290
// "%s"
// STRING: MAP 0x1001F294
// "%s"
// STRING: MAP 0x1001F298
// "%d,%d,%d,%d,%d,%d,%d,%d"
// GLOBAL: MAP 0x1001F2B0
char *g_monthNames[12] = {g_month_jan, g_month_feb, g_month_mar, g_month_apr, g_month_may, g_month_jun, g_month_jul, g_month_aug, g_month_sep, g_month_oct, g_month_nov, g_month_dec};
// STRING: MAP 0x1001F2E0
// "January"
// STRING: MAP 0x1001F2E8
// "February"
// STRING: MAP 0x1001F2F4
// "March"
// STRING: MAP 0x1001F2FC
// "April"
// STRING: MAP 0x1001F304
// "May"
// STRING: MAP 0x1001F308
// "June"
// STRING: MAP 0x1001F310
// "July"
// STRING: MAP 0x1001F318
// "August"
// STRING: MAP 0x1001F320
// "September"
// STRING: MAP 0x1001F32C
// "October"
// STRING: MAP 0x1001F334
// "November"
// STRING: MAP 0x1001F340
// "December"
// STRING: MAP 0x1001F34C
// "%s %d, %d, %d.%d"
// STRING: MAP 0x1001F360
// "RESOURCE\\WORLDS\\ships.idf"
// STRING: MAP 0x1001F37C
// "class"
// STRING: MAP 0x1001F384
// "%d"
// STRING: MAP 0x1001F388
// "class"
// STRING: MAP 0x1001F390
// "%d"
// STRING: MAP 0x1001F394
// "name"
// STRING: MAP 0x1001F39C
// "type"
// STRING: MAP 0x1001F3A4
// "%d"
// STRING: MAP 0x1001F3A8
// "capacity"
// STRING: MAP 0x1001F3B4
// "%d"
// STRING: MAP 0x1001F3B8
// "maxcrew"
// STRING: MAP 0x1001F3C0
// "%d"
// STRING: MAP 0x1001F3C4
// "mincrew"
// STRING: MAP 0x1001F3CC
// "%d"
// STRING: MAP 0x1001F3D0
// "length"
// STRING: MAP 0x1001F3D8
// "%f"
// STRING: MAP 0x1001F3DC
// "speedrate"
// STRING: MAP 0x1001F3E8
// "%f"
// STRING: MAP 0x1001F3EC
// "turnrate"
// STRING: MAP 0x1001F3F8
// "%d"
// STRING: MAP 0x1001F3FC
// "hitpoint"
// STRING: MAP 0x1001F408
// "%d,%d"
// STRING: MAP 0x1001F410
// "draft"
// STRING: MAP 0x1001F418
// "%d"
// STRING: MAP 0x1001F41C
// "damagemin"
// STRING: MAP 0x1001F428
// "%d,%d,%d"
// STRING: MAP 0x1001F434
// "cannonback"
// STRING: MAP 0x1001F440
// "%d"
// STRING: MAP 0x1001F444
// "cannonforward"
// STRING: MAP 0x1001F454
// "%d"
// STRING: MAP 0x1001F458
// "cannonstotal"
// STRING: MAP 0x1001F468
// "%d"
// STRING: MAP 0x1001F46C
// "buyprice"
// STRING: MAP 0x1001F478
// "%d"
// STRING: MAP 0x1001F47C
// "sellprice"
// STRING: MAP 0x1001F488
// "%d"
// STRING: MAP 0x1001F48C
// "weapon_type"
// STRING: MAP 0x1001F498
// "%d,%d,%d"
// STRING: MAP 0x1001F4A4
// "deckcannons"
// STRING: MAP 0x1001F4B0
// "filename"
// STRING: MAP 0x1001F4BC
// "RESOURCE\\WORLDS\\cannons.idf"
// STRING: MAP 0x1001F4D8
// "name"
// STRING: MAP 0x1001F4E0
// "filename"
// STRING: MAP 0x1001F4EC
// "%d"
// STRING: MAP 0x1001F4F0
// "firerange"
// STRING: MAP 0x1001F4FC
// "%f"
// STRING: MAP 0x1001F500
// "damage"
// STRING: MAP 0x1001F508
// "%d"
// STRING: MAP 0x1001F50C
// "reloadtime"
// STRING: MAP 0x1001F518
// "%d"
// STRING: MAP 0x1001F51C
// "weight"
// STRING: MAP 0x1001F524
// "%d"
// STRING: MAP 0x1001F528
// "price"
// STRING: MAP 0x1001F530
// "%d,%d,%d,%d,%d"
// STRING: MAP 0x1001F540
// "params"
// STRING: MAP 0x1001F548
// "filename"
// STRING: MAP 0x1001F554
// "RESOURCE\\WORLDS\\shells.idf"
// STRING: MAP 0x1001F570
// "shelltypes"
// STRING: MAP 0x1001F57C
// "%d"
// STRING: MAP 0x1001F580
// "class"
// STRING: MAP 0x1001F588
// "shell%d"
// STRING: MAP 0x1001F590
// "%d"
// STRING: MAP 0x1001F594
// "hull"
// STRING: MAP 0x1001F59C
// "%d"
// STRING: MAP 0x1001F5A0
// "rigging"
// STRING: MAP 0x1001F5A8
// "%d"
// STRING: MAP 0x1001F5AC
// "crew"
// STRING: MAP 0x1001F5B4
// "%d"
// STRING: MAP 0x1001F5B8
// "weight"
// STRING: MAP 0x1001F5C0
// "%d"
// STRING: MAP 0x1001F5C4
// "buy"
// STRING: MAP 0x1001F5C8
// "%d"
// STRING: MAP 0x1001F5CC
// "sell"
// STRING: MAP 0x1001F5D4
// "%d"
// STRING: MAP 0x1001F5D8
// "rangeadjust"
// STRING: MAP 0x1001F5E4
// "filename"
// STRING: MAP 0x1001F5F0
// "RESOURCE\\WORLDS\\nations.idf"
// STRING: MAP 0x1001F60C
// "name"
// STRING: MAP 0x1001F614
// "filename"
// STRING: MAP 0x1001F620
// "text"
// STRING: MAP 0x1001F628
// "music"
// STRING: MAP 0x1001F630
// "RESOURCE\\WORLDS\\crew.idf"
// STRING: MAP 0x1001F64C
// "crewtypes"
// STRING: MAP 0x1001F658
// "%d"
// STRING: MAP 0x1001F65C
// "class"
// STRING: MAP 0x1001F664
// "crew%d"
// STRING: MAP 0x1001F66C
// "%d"
// STRING: MAP 0x1001F670
// "buy"
// STRING: MAP 0x1001F674
// "RESOURCE\\WORLDS\\officer.idf"
// STRING: MAP 0x1001F690
// "name"
// STRING: MAP 0x1001F698
// "%d"
// STRING: MAP 0x1001F69C
// "class"
// STRING: MAP 0x1001F6A4
// "%d"
// STRING: MAP 0x1001F6A8
// "shipclass"
// STRING: MAP 0x1001F6B4
// "%d"
// STRING: MAP 0x1001F6B8
// "gradation"
// STRING: MAP 0x1001F6C4
// "%d"
// STRING: MAP 0x1001F6C8
// "min"
// STRING: MAP 0x1001F6CC
// "%d"
// STRING: MAP 0x1001F6D0
// "max"
// STRING: MAP 0x1001F6D4
// "%d"
// STRING: MAP 0x1001F6D8
// "Salary"
// STRING: MAP 0x1001F6E0
// "text"
// STRING: MAP 0x1001F6E8
// "no_exits_text"
// STRING: MAP 0x1001F6F8
// "%s"
// STRING: MAP 0x1001F6FC
// "filename"
// STRING: MAP 0x1001F708
// "0"
// STRING: MAP 0x1001F70C
// "RESOURCE\\WORLDS\\items.idf"
// STRING: MAP 0x1001F728
// "name"
// STRING: MAP 0x1001F730
// "filename"
// STRING: MAP 0x1001F73C
// "%s"
// STRING: MAP 0x1001F740
// "description"
// STRING: MAP 0x1001F74C
// "%s"
// STRING: MAP 0x1001F750
// "RESOURCE\\WORLDS\\skills.idf"
// STRING: MAP 0x1001F76C
// "name"
// STRING: MAP 0x1001F774
// "%s"
// STRING: MAP 0x1001F778
// "filename"
// STRING: MAP 0x1001F784
// "%d"
// STRING: MAP 0x1001F788
// "upgrade_per_point"
// STRING: MAP 0x1001F79C
// "%d"
// STRING: MAP 0x1001F7A0
// "min_value"
// STRING: MAP 0x1001F7AC
// "%d"
// STRING: MAP 0x1001F7B0
// "max_value"
// STRING: MAP 0x1001F7BC
// "%s"
// STRING: MAP 0x1001F7C0
// "text"
// STRING: MAP 0x1001F7C8
// "RESOURCE\\WORLDS\\islands_x.idf"
// STRING: MAP 0x1001F7E8
// "name"
// STRING: MAP 0x1001F7F0
// "class"
// STRING: MAP 0x1001F7F8
// "%d"
// STRING: MAP 0x1001F7FC
// "map_cell"
// STRING: MAP 0x1001F808
// "%d,%d,%d"
// STRING: MAP 0x1001F814
// "type"
// STRING: MAP 0x1001F81C
// "trade_name"
// STRING: MAP 0x1001F828
// "town"
// STRING: MAP 0x1001F830
// "%d"
// STRING: MAP 0x1001F834
// "nation"
// STRING: MAP 0x1001F83C
// "ERROR: Check ships.idf\x0a"
// STRING: MAP 0x1001F854
// "ERROR: Check cannons.idf\x0a"
// STRING: MAP 0x1001F870
// "ERROR: Check Nations.idf\x0a"
// STRING: MAP 0x1001F88C
// "ERROR: Check officers.idf\x0a"
// STRING: MAP 0x1001F8A8
// "ERROR: Check items.idf\x0a"
// STRING: MAP 0x1001F8C0
// "ERROR: Check skills.idf\x0a"
// STRING: MAP 0x1001F8DC
// "ERROR: Check islands_x.idf\x0a"
// STRING: MAP 0x1001F8F8
// "click"
// STRING: MAP 0x1001F900
// "ABCD"
// STRING: MAP 0x1001F908
// ".,;:\"'()^%$!?<>&"
// STRING: MAP 0x1001F91C
// "%d"
// STRING: MAP 0x1001F920
// "\\"
// STRING: MAP 0x1001F924
// "RESOURCE\\TEXTS\\%s\\INI\\interface.ini"
// STRING: MAP 0x1001F948
// "#"
// STRING: MAP 0x1001F94C
// "#"
// STRING: MAP 0x1001F950
// "main"
// STRING: MAP 0x1001F958
// "#"
// STRING: MAP 0x1001F95C
// "#%s#"
// STRING: MAP 0x1001F964
// "#%s#"
// STRING: MAP 0x1001F96C
// "@"
// STRING: MAP 0x1001F970
// "@"
// STRING: MAP 0x1001F974
// "@"
// STRING: MAP 0x1001F978
// "%d,%d,%d,%d"
// STRING: MAP 0x1001F984
// "%d,%d,%d,%d,%s"
// STRING: MAP 0x1001F994
// "%d,%d,%d,%d"
// STRING: MAP 0x1001F9A0
// "%d,%d,%d,%d,%s"
// STRING: MAP 0x1001F9B0
// "%d,%d"
// STRING: MAP 0x1001F9B8
// "ERROR: Newfont - API || API2D == NULL\x0a"
// STRING: MAP 0x1001F9E0
// "RESOURCE\\INI\\"
// STRING: MAP 0x1001F9F0
// "fonts.ini"
// STRING: MAP 0x1001F9FC
// "%f,%d,%d,%s"
// STRING: MAP 0x1001FA08
// "seadogs"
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
// STRING: MAP 0x1001FA3C
// "r"
// STRING: MAP 0x1001FA40
// ","
// STRING: MAP 0x1001FA44
// "%s%s"
// STRING: MAP 0x1001FA4C
// "%s%s"
// STRING: MAP 0x1001FA54
// "rb"
// STRING: MAP 0x1001FA58
// "w+b"

// Module vtables.
// VTABLE: MAP 0x1001B120
class Entity {};

// VTABLE: MAP 0x1001B144
class IDF {};

// VTABLE: MAP 0x1001BA3C
class CMainMap {};

// VTABLE: MAP 0x1001BA64
class UI_PANEL {};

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
// ?Execute@Entity@@UAEJK@Z

// FUNCTION: MAP 0x10001020 SYMBOL
// ?ProcessMessage@Entity@@UAEJKKK@Z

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
// ?Stop@UI_PANEL@@UAEHXZ

// FUNCTION: MAP 0x100016C0 SYMBOL
// ?Realize@UI_PANEL@@UAEHXZ

// FUNCTION: MAP 0x100016D0 SYMBOL
// ?ProcessMessage@UI_PANEL@@UAEHPAE@Z

// FUNCTION: MAP 0x100016E0 SYMBOL
// ?ProcessMessage@UI_PANEL@@UAEHKKK@Z

// FUNCTION: MAP 0x100016F0 SYMBOL
// ?v8@UI_PANEL@@UAEXK@Z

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
// ?Init@MAP@@UAEHPAX@Z

// FUNCTION: MAP 0x1000A140 SYMBOL
// ?MapFillRect@@YIXHHHHHHPAUtagRECT@@@Z

// FUNCTION: MAP 0x1000A1A0 SYMBOL
// ?MapLoadLayoutRect@@YIXPBD0HHHHPAUtagRECT@@@Z

// FUNCTION: MAP 0x1000A290 SYMBOL
// ?Execute@MAP@@UAEJK@Z

// FUNCTION: MAP 0x1000A3A0 SYMBOL
// ?Realize@MAP@@UAEJKJ@Z

// FUNCTION: MAP 0x1000A420 SYMBOL
// ?ProcessMessage@MAP@@UAEJPAE@Z

// FUNCTION: MAP 0x1000A4F0 SYMBOL
// ?ProcessMessage@MAP@@UAEJKKK@Z

// FUNCTION: MAP 0x1000A570 SYMBOL
// ?MapLayoutPositions@@YIHPBDPAUtagRECT@@PAH2@Z

// FUNCTION: MAP 0x1000A7A0 SYMBOL
// ?MapParseFormat@@YIHPBD0HPAX@Z

// FUNCTION: MAP 0x1000ABB0 SYMBOL
// ?MapCreateText@@YIPAVCEdit@@PBD0HHP6IXPAXK@ZKPAVUI_2D@@@Z

// FUNCTION: MAP 0x1000AF30 SYMBOL
// ?MapCreateButton@@YIHPBD0HHHHP6IXPAXK@ZK1PAVUI_2D@@@Z

// FUNCTION: MAP 0x1000B700 SYMBOL
// ?MapCreateTextBox@@YIPAVCScrollBar@@PBD0HPAVUI_2D@@HPAXP6IX2K@ZK@Z

// FUNCTION: MAP 0x1000B940 SYMBOL
// ?TimeSet@MAP_PLAYER_TIME@@QAEHM@Z

// FUNCTION: MAP 0x1000B970 SYMBOL
// ?TimeUpdate@MAP_PLAYER_TIME@@QAEXH@Z

// FUNCTION: MAP 0x1000BA20 SYMBOL
// ?GetGoods@PLAYER@@QAEHPBD@Z

// FUNCTION: MAP 0x1000BA90 SYMBOL
// ?PlayerUpdate@PLAYER@@QAEXH@Z

// FUNCTION: MAP 0x1000BB20 SYMBOL
// ?GetSkill@PLAYER@@QAEHH@Z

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
// ?Start@UI_PANEL@@UAEXXZ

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
// ??0UI_2D@@QAE@PAVVAPI@@PAX@Z

// FUNCTION: MAP 0x1000EF30 SYMBOL
// ??1UI_2D@@QAE@XZ

// FUNCTION: MAP 0x1000EF90 SYMBOL
// ?SetViewport@UI_2D@@QAEXHH@Z

// FUNCTION: MAP 0x1000EFB0 SYMBOL
// ?CreateButton@UI_2D@@QAEPAVCButton@@HPAUtagRECT@@HHP6IXPAXK@ZK@Z

// FUNCTION: MAP 0x1000F050 SYMBOL
// ?CreateTextPanel@UI_2D@@QAEPAVCEdit@@HPAUtagRECT@@PAVFONT@@PBDHHP6IXPAXK@ZK@Z

// FUNCTION: MAP 0x1000F0F0 SYMBOL
// ?CreateEditBox@UI_2D@@QAEPAVCScrollBar@@HPAUtagRECT@@HP6IXPAXK@ZK@Z

// FUNCTION: MAP 0x1000F190 SYMBOL
// ?AttachEditBoxButtons@UI_2D@@QAEXPAVCScrollBar@@PAUtagRECT@@1HH@Z

// FUNCTION: MAP 0x1000F310 SYMBOL
// ?Reset@UI_2D@@QAEHXZ

// FUNCTION: MAP 0x1000F370 SYMBOL
// ?SetModal@UI_2D@@QAEHH@Z

// FUNCTION: MAP 0x1000F430 SYMBOL
// ?ProcessEvent@UI_2D@@QAEHPAUtagPOINT@@HHH@Z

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
// ??0UI_MANAGER@@QAE@XZ

// FUNCTION: MAP 0x100114C0 SYMBOL
// ?Add@UI_MANAGER@@QAEXPAX@Z

// FUNCTION: MAP 0x10011540 SYMBOL
// ?Remove@UI_MANAGER@@QAEHPAX@Z

// FUNCTION: MAP 0x100115C0 SYMBOL
// ?Update@UI_MANAGER@@QAEHXZ

// FUNCTION: MAP 0x100116A0 SYMBOL
// ?MouseMove@UI_MANAGER@@QAEHH@Z

// FUNCTION: MAP 0x10011770 SYMBOL
// ?Notify@UI_MANAGER@@QAEHPAX@Z

// FUNCTION: MAP 0x100117B0 SYMBOL
// ?BringToFront@UI_MANAGER@@QAEXH@Z

// FUNCTION: MAP 0x10011820 SYMBOL
// ?Dispatch@UI_MANAGER@@QAEHHHH@Z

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
UI_MANAGER g_uiManager;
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
ENGINE_CONFIG *g_gameInfo;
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
PLAYER *g_player;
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
