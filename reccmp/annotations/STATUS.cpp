// reccmp catalogue for STATUS (first pass, in progress).
// Nameref markers only: not compiled and in no project.
// Addresses are the reference image's.
//
// Audit documentation (non-marker evidence; see notes/status.md):
// UNCOVERED: 0x1000e11c is the byte lookup table of CSStuff::ProcessMessage;
// its jump pointer table starts at 0x1000e10c (padding/table byte 0x1000e10b);
// data, not a game body.  It is the compiler-emitted table inside the
// CSStuff::ProcessMessage function extent, so its address-only marker at EOF
// has no symbol line: ref_inventory --check-catalogue still sees 0x1000e11c
// marked, while reccmp does not split the ProcessMessage extent at the table.
// UNCOVERED: 0x100093f8 is the byte lookup table of CSGoods::ButtonCallback;
// its jump pointer table starts at 0x100093dc (gap byte 0x100093db), and the
// real function body starts at 0x10009420.  The IDA row 0x100093f8 overlaps it
// and is a table, not a function.
// UNCOVERED: 0x1000f1e0 / 0x1000f1f4 are the pointer and byte switch tables used
// by CEdit (table tail byte 0x1000f1e7); data, not game code.
// UNCOVERED: 0x1000fc9d is the jump pointer table and 0x1000fcbc the byte table
// of CEdit::HandleKey (padding tail 0x1000fcb5); 0x1000fcf6 is an IDA interior
// split of CEdit::OnNotify (real entry 0x1000fcf0).
// UNCOVERED: 0x1000e173 is an IDA duplicate entry 3 bytes inside CSStuff::DrawCrew
// (real entry 0x1000e170, prologue push ebp/mov ebp,esp skipped by IDA).
// UNCOVERED: 0x10004c21 is an IDA interior fragment inside STATUS::Realize
// (module body 0x10004ae0 covers it); not a separate function.
// UNCOVERED: 0x100043a0 is the CRT global-initializer thunk for g_ui (calls
// STATUS_UI_MANAGER ctor 0x100134e0 and _atexit; startup glue, not game body).
// UNCOVERED: 0x100010a3 is alignment padding before IDF scalar deleting
// destructor (0x100010b0).
// UNCOVERED: 0x1000ed0c is alignment padding before CControl::SetTitle (0x1000ed10).
// UNCOVERED: 0x100142a1 is alignment padding in the CRT region before found_bx
// (0x100142b0); 0x1001bd7a is alignment padding before the CRT SEH helper
// 0x1001bd80.  Weak structural starts 0x1000fca0 and 0x100162aa/0x10019f68 are
// table/CRT bytes, not game code. 0x100043c0 is the matching _atexit
// destructor thunk for g_ui (mov ecx, offset g_ui; jmp CRT nullsub).

// Module strings and data (reference addresses, generated from the source declarations).
// GLOBAL: STATUS 0x1001d14c
const char g_strLogCLogBookInit[17];
// GLOBAL: STATUS 0x1001d160
const char g_strLogCLogBookStart[18];
// GLOBAL: STATUS 0x1001d174
const char g_strLogCLogBookSetCurrentQuest[39];
// GLOBAL: STATUS 0x1001d19c
const char g_strLogCLogBookLoadFile[35];
// GLOBAL: STATUS 0x1001d1c0
const char g_strLogCLogBookListPages[29];
// GLOBAL: STATUS 0x1001d1e0
const char g_strLogCLogBookRealize[20];
// GLOBAL: STATUS 0x1001d1f4
const char g_strLogCLogBookExecute[20];
// GLOBAL: STATUS 0x1001d208
const char g_strLogCLogBookProcessMessagePacket[40];
// GLOBAL: STATUS 0x1001d230
const char g_strLogCLogBookProcessMessage[63];
// GLOBAL: STATUS 0x1001d270
const char g_strLogCLogBookNewPage[30];
// GLOBAL: STATUS 0x1001d290
const char g_strLogCLogBookButtonCallback[49];
// GLOBAL: STATUS 0x1001d2c4
const char g_strLogCLogBookEditHelpCallback[49];
// GLOBAL: STATUS 0x1001d32c
const char g_strLogStatusInit[32];
// GLOBAL: STATUS 0x1001d34c
const char g_strLogStatusExecute[33];
// GLOBAL: STATUS 0x1001d370
const char g_strLogStatusGetPlayer[20];
// GLOBAL: STATUS 0x1001d384
const char g_strLogStatusGetIslandInfo[25];
// GLOBAL: STATUS 0x1001d3a0
const char g_strLogStatusFillPartyList[25];
// GLOBAL: STATUS 0x1001d3bc
const char g_strLogStatusRealize[53];
// GLOBAL: STATUS 0x1001d3f4
const char g_strLogStatusProcessMessage[38];
// GLOBAL: STATUS 0x1001d41c
const char g_strLogStatusProcessMessageParams[61];
// GLOBAL: STATUS 0x1001d4a4
const char g_strLogCSChestConstructor[19];
// GLOBAL: STATUS 0x1001d4b8
const char g_strLogCSChestDestructor[20];
// GLOBAL: STATUS 0x1001d4cc
const char g_strLogCSChestInit[21];
// GLOBAL: STATUS 0x1001d4e4
const char g_strLogCSChestStart[22];
// GLOBAL: STATUS 0x1001d4fc
const char g_strLogCSChestStop[21];
// GLOBAL: STATUS 0x1001d514
const char g_strLogCSChestRealize[24];
// GLOBAL: STATUS 0x1001d52c
const char g_strLogCSChestExecute[39];
// GLOBAL: STATUS 0x1001d554
const char g_strLogCSChestDrawInventory[30];
// GLOBAL: STATUS 0x1001d574
const char g_strLogCSChestProcessMessagePacket[44];
// GLOBAL: STATUS 0x1001d5a0
const char g_strLogCSChestProcessMessage[67];
// GLOBAL: STATUS 0x1001d5e4
const char g_strLogCSChestButtonCallback[53];
// GLOBAL: STATUS 0x1001d61c
const char g_strLogCSChestEditHelpCallback[53];
// GLOBAL: STATUS 0x1001d654
const char g_strLogCSChestEditLetterCallback[55];
// GLOBAL: STATUS 0x1001d68c
const char g_strLogCSChestNewInventorySelect[47];
// GLOBAL: STATUS 0x1001d6bc
const char g_strSprintf[8];
// GLOBAL: STATUS 0x1001d6c4
const char g_strLogLoadTextFromFile[41];
// GLOBAL: STATUS 0x1001d6f0
const char g_strLogEditInvTextSetText[28];
// GLOBAL: STATUS 0x1001d70c
const char g_strLogEditInvTextClearCursor[27];
// GLOBAL: STATUS 0x1001d728
const char g_strLogCSChestEditInventoryCallback[58];
// GLOBAL: STATUS 0x1001d764
const char g_strLogCSChestScrollTovar[51];
// GLOBAL: STATUS 0x1001d7c4
const char g_strLogCSGoodsConstructor[19];
// GLOBAL: STATUS 0x1001d7d8
const char g_strLogCSGoodsDestructor[20];
// GLOBAL: STATUS 0x1001d7ec
const char g_strLogCSGoodsInit[21];
// GLOBAL: STATUS 0x1001d804
const char g_strLogCSGoodsStart[22];
// GLOBAL: STATUS 0x1001d81c
const char g_strLogCSGoodsRealize[24];
// GLOBAL: STATUS 0x1001d834
const char g_strLogCSGoodsCalculateVirtualWeight[39];
// GLOBAL: STATUS 0x1001d85c
const char g_strLogCSGoodsDrawTovars[27];
// GLOBAL: STATUS 0x1001d878
const char g_strLogCSGoodsExecute[39];
// GLOBAL: STATUS 0x1001d8a0
const char g_strLogCSGoodsProcessMessagePacket[44];
// GLOBAL: STATUS 0x1001d8cc
const char g_strLogCSGoodsProcessMessage[67];
// GLOBAL: STATUS 0x1001d910
const char g_strLogCSGoodsButtonCallback[53];
// GLOBAL: STATUS 0x1001d948
const char g_strLogCSGoodsEditHelpCallback[53];
// GLOBAL: STATUS 0x1001d980
const char g_strLogCSGoodsScrollTovar[51];
// GLOBAL: STATUS 0x1001d9b4
const char g_strLogCSGoodsNewTovarSelect[44];
// GLOBAL: STATUS 0x1001d9e0
const char g_strLogCSGoodsIsDrawTovars[29];
// GLOBAL: STATUS 0x1001da00
const char g_strLogCSGoodsEditShipTovarCallback[58];
// GLOBAL: STATUS 0x1001da64
const char g_strLogCSShipConstructor[17];
// GLOBAL: STATUS 0x1001da78
const char g_strLogCSShipDestructor[18];
// GLOBAL: STATUS 0x1001da8c
const char g_strLogCSShipInit[20];
// GLOBAL: STATUS 0x1001daa0
const char g_strLogCSShipStop[20];
// GLOBAL: STATUS 0x1001dab4
const char g_strLogCSShipStart[21];
// GLOBAL: STATUS 0x1001dacc
const char g_strLogCSShipDrawInfo[24];
// GLOBAL: STATUS 0x1001dae4
const char g_strLogCSShipRealize[23];
// GLOBAL: STATUS 0x1001dafc
const char g_strLogCSShipExecute[38];
// GLOBAL: STATUS 0x1001db24
const char g_strLogCSShipProcessMessagePacket[43];
// GLOBAL: STATUS 0x1001db50
const char g_strLogCSShipProcessMessage[66];
// GLOBAL: STATUS 0x1001db94
const char g_strLogCSShipButtonCallback[52];
// GLOBAL: STATUS 0x1001dbc8
const char g_strLogCSShipEditHelpCallback[52];
// GLOBAL: STATUS 0x1001dbfc
const char g_strLogCSShipEditShipNameCallback[56];
// GLOBAL: STATUS 0x1001dc68
const char g_strLogCSStuffInit[16];
// GLOBAL: STATUS 0x1001dc78
const char g_strLogCSStuffStart[17];
// GLOBAL: STATUS 0x1001dc8c
const char g_strLogCSStuffGetSkillDefine[36];
// GLOBAL: STATUS 0x1001dcb0
const char g_strLogCSStuffGetSkills[70];
// GLOBAL: STATUS 0x1001dcf8
const char g_strLogCSStuffDrawSkills[22];
// GLOBAL: STATUS 0x1001dd10
const char g_strLogCSStuffAddOneSkillPoint[28];
// GLOBAL: STATUS 0x1001dd2c
const char g_strLogCSStuffDelOneSkillPoint[28];
// GLOBAL: STATUS 0x1001dd48
const char g_strLogCSStuffProcessOfficersOrder[32];
// GLOBAL: STATUS 0x1001dd68
const char g_strLogCSStuffRealize[19];
// GLOBAL: STATUS 0x1001dd7c
const char g_strLogCSStuffExecute[34];
// GLOBAL: STATUS 0x1001dda0
const char g_strLogCSStuffProcessMessagePacket[39];
// GLOBAL: STATUS 0x1001ddc8
const char g_strLogCSStuffFireCurrentOfficer[30];
// GLOBAL: STATUS 0x1001dde8
const char g_strLogCSStuffProcessMessage[62];
// GLOBAL: STATUS 0x1001de28
const char g_strLogCSStuffDrawCrew[20];
// GLOBAL: STATUS 0x1001de3c
const char g_strLogCSStuffCalculateVirtualMoney[33];
// GLOBAL: STATUS 0x1001de60
const char g_strLogCSStuffButtonCallback[48];
// GLOBAL: STATUS 0x1001de90
const char g_strLogCSStuffEditHelpCallback[48];
// STRING: STATUS 0x10021040
// "background"
// STRING: STATUS 0x1002104c
// "LogBook"
// STRING: STATUS 0x10021054
// "lb_Chest"
// STRING: STATUS 0x10021060
// "SStuff"
// STRING: STATUS 0x10021068
// "lb_Stuff"
// STRING: STATUS 0x10021074
// "SStuff"
// STRING: STATUS 0x1002107c
// "lb_Goods"
// STRING: STATUS 0x10021088
// "SStuff"
// STRING: STATUS 0x10021090
// "lb_Ship"
// STRING: STATUS 0x10021098
// "SStuff"
// STRING: STATUS 0x100210a0
// "lb_Logbook"
// STRING: STATUS 0x100210ac
// "SStuff"
// STRING: STATUS 0x100210b4
// "lb_Exit"
// STRING: STATUS 0x100210bc
// "SStuff"
// STRING: STATUS 0x100210c4
// "vignette_main"
// STRING: STATUS 0x100210d4
// "Common"
// STRING: STATUS 0x100210dc
// "lb_Next"
// STRING: STATUS 0x100210e4
// "LogBook"
// STRING: STATUS 0x100210ec
// "lb_Prev"
// STRING: STATUS 0x100210f4
// "LogBook"
// STRING: STATUS 0x100210fc
// "page1"
// STRING: STATUS 0x10021104
// "page1"
// STRING: STATUS 0x1002110c
// "s_Loyal"
// STRING: STATUS 0x10021114
// "SStuff"
// STRING: STATUS 0x1002111c
// "s_Neutral"
// STRING: STATUS 0x10021128
// "SStuff"
// STRING: STATUS 0x10021130
// "s_Hostile"
// STRING: STATUS 0x1002113c
// "SStuff"
// STRING: STATUS 0x10021144
// "s_Accepted"
// STRING: STATUS 0x10021150
// "SStuff"
// STRING: STATUS 0x10021158
// "s_NotAccepted"
// STRING: STATUS 0x10021168
// "SStuff"
// STRING: STATUS 0x10021170
// "s_Nation%d"
// STRING: STATUS 0x1002117c
// "LogBook"
// STRING: STATUS 0x10021184
// "EditPage1"
// STRING: STATUS 0x10021190
// "LogBook"
// STRING: STATUS 0x10021198
// "EditPage2"
// STRING: STATUS 0x100211a4
// "LogBook"
// STRING: STATUS 0x100211ac
// "title0"
// STRING: STATUS 0x100211b4
// "LogBook"
// STRING: STATUS 0x100211bc
// "title%d"
// STRING: STATUS 0x100211c4
// "LogBook"
// STRING: STATUS 0x100211cc
// "rect_spanish"
// STRING: STATUS 0x100211dc
// "LogBook"
// STRING: STATUS 0x100211e4
// "rect_english"
// STRING: STATUS 0x100211f4
// "LogBook"
// STRING: STATUS 0x100211fc
// "rect_france"
// STRING: STATUS 0x10021208
// "LogBook"
// STRING: STATUS 0x10021210
// "rect_pirate"
// STRING: STATUS 0x1002121c
// "LogBook"
// STRING: STATUS 0x10021224
// "rect_civil"
// STRING: STATUS 0x10021230
// "LogBook"
// STRING: STATUS 0x10021238
// "ramka"
// STRING: STATUS 0x10021240
// "LogBook"
// STRING: STATUS 0x10021248
// "RESOURCE\\QUESTS\\english.qst"
// STRING: STATUS 0x10021264
// "%s"
// GLOBAL: STATUS 0x10021284
char *g_months[12];
// STRING: STATUS 0x100212b4
// "January"
// STRING: STATUS 0x100212bc
// "February"
// STRING: STATUS 0x100212c8
// "March"
// STRING: STATUS 0x100212d0
// "April"
// STRING: STATUS 0x100212d8
// "May"
// STRING: STATUS 0x100212dc
// "June"
// STRING: STATUS 0x100212e4
// "July"
// STRING: STATUS 0x100212ec
// "August"
// STRING: STATUS 0x100212f4
// "September"
// STRING: STATUS 0x10021300
// "October"
// STRING: STATUS 0x10021308
// "November"
// STRING: STATUS 0x10021314
// "December"
// STRING: STATUS 0x10021320
// "%s %d, %d, %d.%d"
// STRING: STATUS 0x10021334
// "RESOURCE\\WORLDS\\ships.idf"
// STRING: STATUS 0x10021350
// "class"
// STRING: STATUS 0x10021358
// "%d"
// STRING: STATUS 0x1002135c
// "class"
// STRING: STATUS 0x10021364
// "%d"
// STRING: STATUS 0x10021368
// "name"
// STRING: STATUS 0x10021370
// "type"
// STRING: STATUS 0x10021378
// "%d"
// STRING: STATUS 0x1002137c
// "capacity"
// STRING: STATUS 0x10021388
// "%d"
// STRING: STATUS 0x1002138c
// "maxcrew"
// STRING: STATUS 0x10021394
// "%d"
// STRING: STATUS 0x10021398
// "mincrew"
// STRING: STATUS 0x100213a0
// "%d"
// STRING: STATUS 0x100213a4
// "length"
// STRING: STATUS 0x100213b0
// "speedrate"
// STRING: STATUS 0x100213c0
// "turnrate"
// STRING: STATUS 0x100213cc
// "%d"
// STRING: STATUS 0x100213d0
// "hitpoint"
// STRING: STATUS 0x100213dc
// "%d,%d"
// STRING: STATUS 0x100213e4
// "draft"
// STRING: STATUS 0x100213ec
// "%d"
// STRING: STATUS 0x100213f0
// "damagemin"
// STRING: STATUS 0x100213fc
// "%d,%d,%d"
// STRING: STATUS 0x10021408
// "cannonback"
// STRING: STATUS 0x10021414
// "%d"
// STRING: STATUS 0x10021418
// "cannonforward"
// STRING: STATUS 0x10021428
// "%d"
// STRING: STATUS 0x1002142c
// "cannonstotal"
// STRING: STATUS 0x1002143c
// "%d"
// STRING: STATUS 0x10021440
// "buyprice"
// STRING: STATUS 0x1002144c
// "%d"
// STRING: STATUS 0x10021450
// "sellprice"
// STRING: STATUS 0x1002145c
// "%d"
// STRING: STATUS 0x10021460
// "weapon_type"
// STRING: STATUS 0x1002146c
// "%d,%d,%d"
// STRING: STATUS 0x10021478
// "deckcannons"
// STRING: STATUS 0x10021484
// "filename"
// STRING: STATUS 0x10021490
// "RESOURCE\\WORLDS\\cannons.idf"
// STRING: STATUS 0x100214ac
// "name"
// STRING: STATUS 0x100214b4
// "filename"
// STRING: STATUS 0x100214c0
// "%d"
// STRING: STATUS 0x100214c4
// "firerange"
// STRING: STATUS 0x100214d4
// "damage"
// STRING: STATUS 0x100214dc
// "%d"
// STRING: STATUS 0x100214e0
// "reloadtime"
// STRING: STATUS 0x100214ec
// "%d"
// STRING: STATUS 0x100214f0
// "weight"
// STRING: STATUS 0x100214f8
// "%d"
// STRING: STATUS 0x100214fc
// "price"
// STRING: STATUS 0x10021504
// "%d,%d,%d,%d,%d"
// STRING: STATUS 0x10021514
// "params"
// STRING: STATUS 0x1002151c
// "filename"
// STRING: STATUS 0x10021528
// "RESOURCE\\WORLDS\\shells.idf"
// STRING: STATUS 0x10021544
// "shelltypes"
// STRING: STATUS 0x10021550
// "%d"
// STRING: STATUS 0x10021554
// "class"
// STRING: STATUS 0x1002155c
// "shell%d"
// STRING: STATUS 0x10021564
// "%d"
// STRING: STATUS 0x10021568
// "hull"
// STRING: STATUS 0x10021570
// "%d"
// STRING: STATUS 0x10021574
// "rigging"
// STRING: STATUS 0x1002157c
// "%d"
// STRING: STATUS 0x10021580
// "crew"
// STRING: STATUS 0x10021588
// "%d"
// STRING: STATUS 0x1002158c
// "weight"
// STRING: STATUS 0x10021594
// "%d"
// STRING: STATUS 0x10021598
// "buy"
// STRING: STATUS 0x1002159c
// "%d"
// STRING: STATUS 0x100215a0
// "sell"
// STRING: STATUS 0x100215a8
// "%d"
// STRING: STATUS 0x100215ac
// "rangeadjust"
// STRING: STATUS 0x100215b8
// "filename"
// STRING: STATUS 0x100215c4
// "RESOURCE\\WORLDS\\nations.idf"
// STRING: STATUS 0x100215e0
// "name"
// STRING: STATUS 0x100215e8
// "filename"
// STRING: STATUS 0x100215f4
// "text"
// STRING: STATUS 0x100215fc
// "music"
// STRING: STATUS 0x10021604
// "RESOURCE\\WORLDS\\crew.idf"
// STRING: STATUS 0x10021620
// "crewtypes"
// STRING: STATUS 0x1002162c
// "%d"
// STRING: STATUS 0x10021630
// "class"
// STRING: STATUS 0x10021638
// "crew%d"
// STRING: STATUS 0x10021640
// "%d"
// STRING: STATUS 0x10021644
// "buy"
// STRING: STATUS 0x10021648
// "RESOURCE\\WORLDS\\officer.idf"
// STRING: STATUS 0x10021664
// "name"
// STRING: STATUS 0x1002166c
// "%d"
// STRING: STATUS 0x10021670
// "class"
// STRING: STATUS 0x10021678
// "%d"
// STRING: STATUS 0x1002167c
// "shipclass"
// STRING: STATUS 0x10021688
// "%d"
// STRING: STATUS 0x1002168c
// "gradation"
// STRING: STATUS 0x10021698
// "%d"
// STRING: STATUS 0x1002169c
// "min"
// STRING: STATUS 0x100216a0
// "%d"
// STRING: STATUS 0x100216a4
// "max"
// STRING: STATUS 0x100216a8
// "%d"
// STRING: STATUS 0x100216ac
// "Salary"
// STRING: STATUS 0x100216b4
// "text"
// STRING: STATUS 0x100216bc
// "no_exits_text"
// STRING: STATUS 0x100216cc
// "%s"
// STRING: STATUS 0x100216d0
// "filename"
// GLOBAL: STATUS 0x100216dc
char g_strZero[2];
// STRING: STATUS 0x100216e0
// "RESOURCE\\WORLDS\\items.idf"
// STRING: STATUS 0x100216fc
// "name"
// STRING: STATUS 0x10021704
// "filename"
// STRING: STATUS 0x10021710
// "%s"
// STRING: STATUS 0x10021714
// "description"
// STRING: STATUS 0x10021720
// "%s"
// STRING: STATUS 0x10021724
// "RESOURCE\\WORLDS\\skills.idf"
// STRING: STATUS 0x10021740
// "name"
// STRING: STATUS 0x10021748
// "%s"
// STRING: STATUS 0x1002174c
// "filename"
// STRING: STATUS 0x10021758
// "%d"
// STRING: STATUS 0x1002175c
// "upgrade_per_point"
// STRING: STATUS 0x10021770
// "%d"
// STRING: STATUS 0x10021774
// "min_value"
// STRING: STATUS 0x10021780
// "%d"
// STRING: STATUS 0x10021784
// "max_value"
// STRING: STATUS 0x10021790
// "%s"
// STRING: STATUS 0x10021794
// "text"
// STRING: STATUS 0x1002179c
// "RESOURCE\\WORLDS\\islands_x.idf"
// STRING: STATUS 0x100217bc
// "name"
// STRING: STATUS 0x100217c4
// "class"
// STRING: STATUS 0x100217cc
// "%d"
// STRING: STATUS 0x100217d0
// "map_cell"
// STRING: STATUS 0x100217dc
// "%d,%d,%d"
// STRING: STATUS 0x100217e8
// "type"
// STRING: STATUS 0x100217f0
// "trade_name"
// STRING: STATUS 0x100217fc
// "town"
// STRING: STATUS 0x10021804
// "%d"
// STRING: STATUS 0x10021808
// "nation"
// STRING: STATUS 0x10021810
// "ERROR: Check ships.idf\n"
// STRING: STATUS 0x10021828
// "ERROR: Check cannons.idf\n"
// STRING: STATUS 0x10021844
// "ERROR: Check Nations.idf\n"
// STRING: STATUS 0x10021860
// "ERROR: Check officers.idf\n"
// STRING: STATUS 0x1002187c
// "ERROR: Check items.idf\n"
// STRING: STATUS 0x10021894
// "ERROR: Check skills.idf\n"
// STRING: STATUS 0x100218b0
// "ERROR: Check islands_x.idf\n"
// GLOBAL: STATUS 0x10021938
char g_playerTitle[14];
// STRING: STATUS 0x10021a50
// "status.err"
// STRING: STATUS 0x10021a5c
// "ENGLISH"
// STRING: STATUS 0x10021a64
// "RESOURCE\\INI\\status.ini"
// STRING: STATUS 0x10021a7c
// "ERROR: Not found INI\\status.ini\n"
// STRING: STATUS 0x10021aa0
// "ENGLISH"
// STRING: STATUS 0x10021aa8
// "PATH"
// STRING: STATUS 0x10021ab0
// "Common"
// STRING: STATUS 0x10021ab8
// "cursor"
// STRING: STATUS 0x10021ac0
// "Common"
// STRING: STATUS 0x10021ac8
// "trans_137.tga"
// STRING: STATUS 0x10021ad8
// "white_137.tga"
// STRING: STATUS 0x10021ae8
// "frames\\%s%d.tga"
// STRING: STATUS 0x10021af8
// "frames\\decor\\%s%d.tga"
// STRING: STATUS 0x10021b10
// "%d,%d,%d,%d,%d"
// STRING: STATUS 0x10021b20
// "FACES\\"
// STRING: STATUS 0x10021b28
// "ourface.tga"
// STRING: STATUS 0x10021b34
// "xo:"
// STRING: STATUS 0x10021b3c
// "%d"
// STRING: STATUS 0x10021b40
// "yo:"
// STRING: STATUS 0x10021b48
// "%d"
// STRING: STATUS 0x10021b4c
// "xl:"
// STRING: STATUS 0x10021b54
// "%d"
// STRING: STATUS 0x10021b58
// "yl:"
// STRING: STATUS 0x10021b60
// "%d"
// STRING: STATUS 0x10021b64
// "xr:"
// STRING: STATUS 0x10021b6c
// "%d"
// STRING: STATUS 0x10021b70
// "yr:"
// STRING: STATUS 0x10021b78
// "%d"
// STRING: STATUS 0x10021b7c
// "font:\""
// STRING: STATUS 0x10021b88
// "%d,%d"
// STRING: STATUS 0x10021b90
// "file:\""
// STRING: STATUS 0x10021b9c
// "rgb:\""
// STRING: STATUS 0x10021ba4
// "%d,%d,%d"
// STRING: STATUS 0x10021bb0
// "txt:\""
// STRING: STATUS 0x10021bbc
// "run:\""
// STRING: STATUS 0x10021bc8
// "rgbfont:\""
// STRING: STATUS 0x10021bd4
// "%d,%d,%d"
// STRING: STATUS 0x10021be0
// "font:\""
// STRING: STATUS 0x10021bec
// "%d,%d"
// STRING: STATUS 0x10021bf4
// "type:"
// STRING: STATUS 0x10021c00
// "%d"
// STRING: STATUS 0x10021c04
// "shadow:"
// STRING: STATUS 0x10021c10
// "%d"
// STRING: STATUS 0x10021c14
// "dx:"
// STRING: STATUS 0x10021c1c
// "%d"
// STRING: STATUS 0x10021c20
// "dy:"
// STRING: STATUS 0x10021c28
// "%d"
// STRING: STATUS 0x10021c2c
// "rgb:\""
// STRING: STATUS 0x10021c34
// "%d,%d,%d"
// STRING: STATUS 0x10021c40
// "rgb1:\""
// STRING: STATUS 0x10021c48
// "%d,%d,%d"
// STRING: STATUS 0x10021c54
// "font:\""
// STRING: STATUS 0x10021c60
// "%d,%d"
// STRING: STATUS 0x10021c68
// "txt:\""
// STRING: STATUS 0x10021c74
// "dx:"
// STRING: STATUS 0x10021c7c
// "%d"
// STRING: STATUS 0x10021c80
// "dy:"
// STRING: STATUS 0x10021c88
// "%d"
// STRING: STATUS 0x10021c8c
// "xo:"
// STRING: STATUS 0x10021c90
// "yo:"
// STRING: STATUS 0x10021c94
// "xl:"
// STRING: STATUS 0x10021c98
// "yl:"
// STRING: STATUS 0x10021c9c
// "xr:"
// STRING: STATUS 0x10021ca0
// "yr:"
// STRING: STATUS 0x10021ca4
// "rgb:\""
// STRING: STATUS 0x10021cac
// "%d,%d,%d"
// STRING: STATUS 0x10021cb8
// "rgbfont:\""
// STRING: STATUS 0x10021cc4
// "%d,%d,%d"
// STRING: STATUS 0x10021cd0
// "%d"
// STRING: STATUS 0x10021cd4
// "%d"
// STRING: STATUS 0x10021cd8
// "font:\""
// STRING: STATUS 0x10021ce4
// "%d,%d"
// STRING: STATUS 0x10021cec
// "file:\""
// STRING: STATUS 0x10021cf8
// "%s%s.tga"
// STRING: STATUS 0x10021d04
// "type:"
// STRING: STATUS 0x10021d10
// "%d"
// STRING: STATUS 0x10021d14
// "txt1:\""
// STRING: STATUS 0x10021d20
// "txt:\""
// STRING: STATUS 0x10021d2c
// "A%sA"
// STRING: STATUS 0x10021d34
// "%s"
// STRING: STATUS 0x10021d38
// "dx:"
// STRING: STATUS 0x10021d3c
// "%d"
// STRING: STATUS 0x10021d40
// "dy:"
// STRING: STATUS 0x10021d44
// "%d"
// STRING: STATUS 0x10021d48
// "run:\""
// STRING: STATUS 0x10021d54
// "rgbn:\""
// STRING: STATUS 0x10021d5c
// "%d,%d,%d"
// STRING: STATUS 0x10021d68
// "rgba:\""
// STRING: STATUS 0x10021d70
// "%d,%d,%d"
// STRING: STATUS 0x10021d7c
// "rgbd:\""
// STRING: STATUS 0x10021d84
// "%d,%d,%d"
// STRING: STATUS 0x10021d90
// "rgbi:\""
// STRING: STATUS 0x10021d98
// "%d,%d,%d"
// STRING: STATUS 0x10021da4
// "rgbfont:\""
// STRING: STATUS 0x10021db0
// "%d,%d,%d"
// STRING: STATUS 0x10021dbc
// "%s"
// STRING: STATUS 0x10021dc0
// "%s"
// STRING: STATUS 0x10021dc4
// "%d,%d,%d,%d,%d,%d,%d,%d"
// STRING: STATUS 0x10021ddc
// "Abelard"
// STRING: STATUS 0x10021de4
// "Yon"
// STRING: STATUS 0x10021de8
// "Tancrede"
// STRING: STATUS 0x10021df4
// "Varocher"
// STRING: STATUS 0x10021e00
// "Jean"
// STRING: STATUS 0x10021e08
// "Eustache"
// STRING: STATUS 0x10021e14
// "Begon"
// STRING: STATUS 0x10021e1c
// "Fouqueret"
// STRING: STATUS 0x10021e28
// "Fromondin"
// STRING: STATUS 0x10021e34
// "Richard"
// STRING: STATUS 0x10021e3c
// "Mainet"
// STRING: STATUS 0x10021e44
// "Beaudonnier"
// STRING: STATUS 0x10021e50
// "Brantome"
// STRING: STATUS 0x10021e5c
// "Huidemar"
// STRING: STATUS 0x10021e68
// "Richard"
// STRING: STATUS 0x10021e70
// "Robert"
// STRING: STATUS 0x10021e78
// "Turpin"
// STRING: STATUS 0x10021e80
// "Galien"
// STRING: STATUS 0x10021e88
// "Gaidon"
// STRING: STATUS 0x10021e90
// "Fiebras"
// STRING: STATUS 0x10021e98
// "Ayol"
// STRING: STATUS 0x10021ea0
// " Bourbonne"
// STRING: STATUS 0x10021eac
// " Choisi"
// STRING: STATUS 0x10021eb4
// " Coligny"
// STRING: STATUS 0x10021ec0
// " Ibelin"
// STRING: STATUS 0x10021ec8
// " Bracieux"
// STRING: STATUS 0x10021ed4
// " Brienne"
// STRING: STATUS 0x10021ee0
// " Choisi"
// STRING: STATUS 0x10021ee8
// " Colemi"
// STRING: STATUS 0x10021ef0
// " Coligny"
// STRING: STATUS 0x10021efc
// " Cornaut"
// STRING: STATUS 0x10021f08
// " Cressonsacq"
// STRING: STATUS 0x10021f18
// " Fontaines"
// STRING: STATUS 0x10021f24
// " Frouville"
// STRING: STATUS 0x10021f30
// " Fuligny"
// STRING: STATUS 0x10021f3c
// " Ham"
// STRING: STATUS 0x10021f44
// " Heumont"
// STRING: STATUS 0x10021f50
// " Houdain"
// STRING: STATUS 0x10021f5c
// " Ibelin"
// STRING: STATUS 0x10021f64
// " Jenlain"
// STRING: STATUS 0x10021f70
// " Joinville"
// STRING: STATUS 0x10021f7c
// " Jouy"
// STRING: STATUS 0x10021f84
// "resource\\worlds\\goods.idf"
// STRING: STATUS 0x10021fa0
// "name"
// STRING: STATUS 0x10021fa8
// "%d"
// STRING: STATUS 0x10021fac
// "type"
// STRING: STATUS 0x10021fb4
// "%d"
// STRING: STATUS 0x10021fb8
// "weight"
// STRING: STATUS 0x10021fc0
// "background"
// STRING: STATUS 0x10021fcc
// "SChest"
// STRING: STATUS 0x10021fd4
// "title0"
// STRING: STATUS 0x10021fdc
// "SChest"
// STRING: STATUS 0x10021fe4
// "title%d"
// STRING: STATUS 0x10021fec
// "SChest"
// STRING: STATUS 0x10021ff4
// "lb_Stuff"
// STRING: STATUS 0x10022000
// "SStuff"
// STRING: STATUS 0x10022008
// "lb_Goods"
// STRING: STATUS 0x10022014
// "SStuff"
// STRING: STATUS 0x1002201c
// "lb_Ship"
// STRING: STATUS 0x10022024
// "SStuff"
// STRING: STATUS 0x1002202c
// "lb_LogBook"
// STRING: STATUS 0x10022038
// "SStuff"
// STRING: STATUS 0x10022040
// "lb_Chest"
// STRING: STATUS 0x1002204c
// "SStuff"
// STRING: STATUS 0x10022054
// "lb_Exit"
// STRING: STATUS 0x1002205c
// "SStuff"
// STRING: STATUS 0x10022064
// "lb_ItemUp"
// STRING: STATUS 0x10022070
// "SChest"
// STRING: STATUS 0x10022078
// "lb_ItemDown"
// STRING: STATUS 0x10022084
// "SChest"
// STRING: STATUS 0x1002208c
// "lb_DescUp"
// STRING: STATUS 0x10022098
// "SChest"
// STRING: STATUS 0x100220a0
// "lb_DescDown"
// STRING: STATUS 0x100220ac
// "SChest"
// STRING: STATUS 0x100220b4
// "EditInventory"
// STRING: STATUS 0x100220c4
// "SChest"
// STRING: STATUS 0x100220cc
// "scroll_inventory"
// STRING: STATUS 0x100220e0
// "SChest"
// STRING: STATUS 0x100220e8
// "EditInvText"
// STRING: STATUS 0x100220f4
// "SChest"
// STRING: STATUS 0x100220fc
// "inv_pict_rect"
// STRING: STATUS 0x1002210c
// "SChest"
// STRING: STATUS 0x10022114
// "WICKED"
// STRING: STATUS 0x1002211c
// "RESOURCE\\TEXTS\\%s\\GOODS\\ITEMS\\%s.nme"
// STRING: STATUS 0x10022144
// "%s"
// STRING: STATUS 0x10022148
// "%s"
// STRING: STATUS 0x1002214c
// "ABCD"
// STRING: STATUS 0x10022154
// "%s"
// STRING: STATUS 0x10022158
// "GOODS\\ITEMS\\%s.tga"
// STRING: STATUS 0x1002216c
// "RESOURCE\\TEXTS\\%s\\GOODS\\ITEMS\\%s.txt"
// STRING: STATUS 0x10022194
// "background"
// STRING: STATUS 0x100221a0
// "SGoods"
// STRING: STATUS 0x100221a8
// "lb_Ok"
// STRING: STATUS 0x100221b0
// "SGoods"
// STRING: STATUS 0x100221b8
// "lb_Left"
// STRING: STATUS 0x100221c0
// "SGoods"
// STRING: STATUS 0x100221c8
// "lb_Right"
// STRING: STATUS 0x100221d4
// "SGoods"
// STRING: STATUS 0x100221dc
// "lb_Chest"
// STRING: STATUS 0x100221e8
// "SStuff"
// STRING: STATUS 0x100221f0
// "lb_Stuff"
// STRING: STATUS 0x100221fc
// "SStuff"
// STRING: STATUS 0x10022204
// "lb_Ship"
// STRING: STATUS 0x1002220c
// "SStuff"
// STRING: STATUS 0x10022214
// "lb_LogBook"
// STRING: STATUS 0x10022220
// "SStuff"
// STRING: STATUS 0x10022228
// "lb_Goods"
// STRING: STATUS 0x10022234
// "SStuff"
// STRING: STATUS 0x1002223c
// "lb_Exit"
// STRING: STATUS 0x10022244
// "SStuff"
// STRING: STATUS 0x1002224c
// "lb_ItemUp"
// STRING: STATUS 0x10022258
// "SGoods"
// STRING: STATUS 0x10022260
// "lb_ItemDown"
// STRING: STATUS 0x1002226c
// "SGoods"
// STRING: STATUS 0x10022274
// "title0"
// STRING: STATUS 0x1002227c
// "SGoods"
// STRING: STATUS 0x10022284
// "vignette_desc"
// STRING: STATUS 0x10022294
// "Common"
// STRING: STATUS 0x1002229c
// "vignette1"
// STRING: STATUS 0x100222a8
// "SGoods"
// STRING: STATUS 0x100222b0
// "vignette2"
// STRING: STATUS 0x100222bc
// "SGoods"
// STRING: STATUS 0x100222c4
// "title%d"
// STRING: STATUS 0x100222cc
// "SGoods"
// STRING: STATUS 0x100222d4
// "EditInvChars"
// STRING: STATUS 0x100222e4
// "SGoods"
// STRING: STATUS 0x100222ec
// "EditInvText"
// STRING: STATUS 0x100222f8
// "SGoods"
// STRING: STATUS 0x10022300
// "EditTovarName"
// STRING: STATUS 0x10022310
// "SGoods"
// STRING: STATUS 0x10022318
// "EditThrow"
// STRING: STATUS 0x10022324
// "SGoods"
// STRING: STATUS 0x1002232c
// "ramka"
// STRING: STATUS 0x10022334
// "SGoods"
// STRING: STATUS 0x1002233c
// "ramka_tavern"
// STRING: STATUS 0x1002234c
// "SGoods"
// STRING: STATUS 0x10022354
// "ramka_ship"
// STRING: STATUS 0x10022360
// "SGoods"
// STRING: STATUS 0x10022368
// "EditShipTovars"
// STRING: STATUS 0x10022378
// "SGoods"
// STRING: STATUS 0x10022380
// "%d"
// STRING: STATUS 0x10022384
// "p_ShipTovarName"
// STRING: STATUS 0x10022394
// "SGoods"
// STRING: STATUS 0x1002239c
// "%d"
// STRING: STATUS 0x100223a0
// "p_ShipPrice"
// STRING: STATUS 0x100223ac
// "SGoods"
// STRING: STATUS 0x100223b4
// "%d"
// STRING: STATUS 0x100223b8
// "p_ShipOnBoard"
// STRING: STATUS 0x100223c8
// "SGoods"
// STRING: STATUS 0x100223d0
// "RESOURCE\\WORLDS\\goods.idf"
// STRING: STATUS 0x100223ec
// "name"
// STRING: STATUS 0x100223f4
// "filename"
// STRING: STATUS 0x10022400
// "RESOURCE\\TEXTS\\%s\\GOODS\\GOODS\\%s.txt"
// STRING: STATUS 0x10022428
// "RESOURCE\\TEXTS\\%s\\GOODS\\GOODS\\%s.nme"
// STRING: STATUS 0x10022450
// "GOODS\\GOODS\\%s138.tga"
// STRING: STATUS 0x10022468
// "%d"
// STRING: STATUS 0x1002246c
// "type"
// STRING: STATUS 0x10022474
// "%d,%d,%d,%d,%d"
// STRING: STATUS 0x10022484
// "params"
// STRING: STATUS 0x1002248c
// "%d"
// STRING: STATUS 0x10022490
// "weight"
// STRING: STATUS 0x10022498
// "scroll_tovar"
// STRING: STATUS 0x100224a8
// "SGoods"
// STRING: STATUS 0x100224b0
// "s_MaxWeight"
// STRING: STATUS 0x100224bc
// "SGoods"
// STRING: STATUS 0x100224c4
// "s_TotalWeight"
// STRING: STATUS 0x100224d4
// "SGoods"
// STRING: STATUS 0x100224dc
// "rect_0"
// STRING: STATUS 0x100224e4
// "SGoods"
// STRING: STATUS 0x100224ec
// "rect_1"
// STRING: STATUS 0x100224f4
// "SGoods"
// STRING: STATUS 0x100224fc
// "t_%dGoods"
// STRING: STATUS 0x10022508
// "vignette_main"
// STRING: STATUS 0x10022518
// "Common"
// STRING: STATUS 0x10022520
// "WICKED"
// STRING: STATUS 0x10022528
// "%d"
// STRING: STATUS 0x1002252c
// "%d"
// STRING: STATUS 0x10022530
// "rect_tovar"
// STRING: STATUS 0x1002253c
// "SGoods"
// STRING: STATUS 0x10022544
// "%s"
// STRING: STATUS 0x10022548
// "background"
// STRING: STATUS 0x10022554
// "SShip"
// STRING: STATUS 0x1002255c
// "lb_Chest"
// STRING: STATUS 0x10022568
// "SStuff"
// STRING: STATUS 0x10022570
// "lb_Stuff"
// STRING: STATUS 0x1002257c
// "SStuff"
// STRING: STATUS 0x10022584
// "lb_Goods"
// STRING: STATUS 0x10022590
// "SStuff"
// STRING: STATUS 0x10022598
// "lb_LogBook"
// STRING: STATUS 0x100225a4
// "SStuff"
// STRING: STATUS 0x100225ac
// "lb_Ship"
// STRING: STATUS 0x100225b4
// "SStuff"
// STRING: STATUS 0x100225bc
// "lb_Exit"
// STRING: STATUS 0x100225c4
// "SStuff"
// STRING: STATUS 0x100225cc
// "lb_PrevShip"
// STRING: STATUS 0x100225d8
// "SShip"
// STRING: STATUS 0x100225e0
// "lb_NextShip"
// STRING: STATUS 0x100225ec
// "SShip"
// STRING: STATUS 0x100225f4
// "title0"
// STRING: STATUS 0x100225fc
// "SShip"
// STRING: STATUS 0x10022604
// "vignette0"
// STRING: STATUS 0x10022610
// "SShip"
// STRING: STATUS 0x10022618
// "vignette1"
// STRING: STATUS 0x10022624
// "SShip"
// STRING: STATUS 0x1002262c
// "vignette2"
// STRING: STATUS 0x10022638
// "SShip"
// STRING: STATUS 0x10022640
// "vignette3"
// STRING: STATUS 0x1002264c
// "SShip"
// STRING: STATUS 0x10022654
// "vignette_desc"
// STRING: STATUS 0x10022664
// "Common"
// STRING: STATUS 0x1002266c
// "title%d"
// STRING: STATUS 0x10022674
// "SShip"
// STRING: STATUS 0x1002267c
// "ramka"
// STRING: STATUS 0x10022684
// "SShip"
// STRING: STATUS 0x1002268c
// "EditChar"
// STRING: STATUS 0x10022698
// "SShip"
// STRING: STATUS 0x100226a0
// "EditHullPercent"
// STRING: STATUS 0x100226b0
// "SShip"
// STRING: STATUS 0x100226b8
// "EditRigPercent"
// STRING: STATUS 0x100226c8
// "SShip"
// STRING: STATUS 0x100226d0
// "EditHullHP"
// STRING: STATUS 0x100226dc
// "SShip"
// STRING: STATUS 0x100226e4
// "EditRigHP"
// STRING: STATUS 0x100226f0
// "SShip"
// STRING: STATUS 0x100226f8
// "EditHullRepair"
// STRING: STATUS 0x10022708
// "SShip"
// STRING: STATUS 0x10022710
// "EditRigRepair"
// STRING: STATUS 0x10022720
// "SShip"
// STRING: STATUS 0x10022728
// "EditLeaking"
// STRING: STATUS 0x10022734
// "SShip"
// STRING: STATUS 0x1002273c
// "EditMastBroken"
// STRING: STATUS 0x1002274c
// "SShip"
// STRING: STATUS 0x10022754
// "s_ship%d"
// STRING: STATUS 0x10022760
// "SShip"
// STRING: STATUS 0x10022768
// "s_rect"
// STRING: STATUS 0x10022770
// "SShip"
// STRING: STATUS 0x10022778
// "s_leaking"
// STRING: STATUS 0x10022784
// "SShip"
// STRING: STATUS 0x1002278c
// "t_HP"
// STRING: STATUS 0x10022794
// "SShip"
// STRING: STATUS 0x1002279c
// "s_class"
// STRING: STATUS 0x100227a4
// "SShip"
// STRING: STATUS 0x100227ac
// "s_speedrate"
// STRING: STATUS 0x100227b8
// "SShip"
// STRING: STATUS 0x100227c0
// "s_turnrate"
// STRING: STATUS 0x100227cc
// "SShip"
// STRING: STATUS 0x100227d4
// "s_maxcrew"
// STRING: STATUS 0x100227e0
// "SShip"
// STRING: STATUS 0x100227e8
// "s_mincrew"
// STRING: STATUS 0x100227f4
// "SShip"
// STRING: STATUS 0x100227fc
// "s_capacity"
// STRING: STATUS 0x10022808
// "SShip"
// STRING: STATUS 0x10022810
// "s_weight"
// STRING: STATUS 0x1002281c
// "SShip"
// STRING: STATUS 0x10022824
// "s_Hull"
// STRING: STATUS 0x1002282c
// "SShip"
// STRING: STATUS 0x10022834
// "s_Rig"
// STRING: STATUS 0x1002283c
// "SShip"
// STRING: STATUS 0x10022844
// "s_ShipTypeName"
// STRING: STATUS 0x10022854
// "SShip"
// STRING: STATUS 0x1002285c
// "s_gunports"
// STRING: STATUS 0x10022868
// "SShip"
// STRING: STATUS 0x10022870
// "s_Board"
// STRING: STATUS 0x10022878
// "SShip"
// STRING: STATUS 0x10022880
// "s_Stern"
// STRING: STATUS 0x10022888
// "SShip"
// STRING: STATUS 0x10022890
// "s_CaliberSet"
// STRING: STATUS 0x100228a0
// "SShip"
// STRING: STATUS 0x100228a8
// "s_CaliberAllowed"
// STRING: STATUS 0x100228bc
// "SShip"
// STRING: STATUS 0x100228c4
// "s_shotweight"
// STRING: STATUS 0x100228d4
// "SShip"
// STRING: STATUS 0x100228dc
// "s_firerange"
// STRING: STATUS 0x100228e8
// "SShip"
// STRING: STATUS 0x100228f0
// "s_reloadrate"
// STRING: STATUS 0x10022900
// "SShip"
// STRING: STATUS 0x10022908
// "EditShipTypeName"
// STRING: STATUS 0x1002291c
// "SShip"
// STRING: STATUS 0x10022924
// "EditShipName"
// STRING: STATUS 0x10022934
// "SShip"
// STRING: STATUS 0x1002293c
// "EditCannon"
// STRING: STATUS 0x10022948
// "SShip"
// STRING: STATUS 0x10022950
// "EditShipDesc"
// STRING: STATUS 0x10022960
// "SShip"
// STRING: STATUS 0x10022968
// "e_BuyButClass"
// STRING: STATUS 0x10022978
// "SShip"
// STRING: STATUS 0x10022980
// "t_gold"
// STRING: STATUS 0x10022988
// "SShip"
// STRING: STATUS 0x10022990
// "resource\\TEXTS\\%s\\GOODS\\SHIPS\\%s.nme"
// STRING: STATUS 0x100229b8
// "resource\\TEXTS\\%s\\GOODS\\SHIPS\\%s.txt"
// STRING: STATUS 0x100229e0
// "shipsprite_rect"
// STRING: STATUS 0x100229f0
// "SShip"
// STRING: STATUS 0x100229f8
// "r_cannon"
// STRING: STATUS 0x10022a04
// "SShip"
// STRING: STATUS 0x10022a0c
// "#ShipYardWeapon%d#"
// STRING: STATUS 0x10022a20
// "GOODS\\GOODS\\%s64.tga"
// STRING: STATUS 0x10022a38
// "GOODS\\SHIPS\\%s_lg.tga"
// STRING: STATUS 0x10022a50
// "%d"
// STRING: STATUS 0x10022a54
// "%.1f"
// STRING: STATUS 0x10022a5c
// "%.1f"
// STRING: STATUS 0x10022a64
// "%d"
// STRING: STATUS 0x10022a68
// "%d"
// STRING: STATUS 0x10022a6c
// "%d"
// STRING: STATUS 0x10022a70
// "%d"
// STRING: STATUS 0x10022a74
// "%d%%"
// STRING: STATUS 0x10022a7c
// "%d%%"
// STRING: STATUS 0x10022a84
// "(%d/%d %s)"
// STRING: STATUS 0x10022a90
// "(%d/%d %s)"
// STRING: STATUS 0x10022a9c
// "(%d/%d %s)"
// STRING: STATUS 0x10022aa8
// "s_HullRepair0"
// STRING: STATUS 0x10022ab8
// "SShip"
// STRING: STATUS 0x10022ac0
// "s_HullRepair1"
// STRING: STATUS 0x10022ad0
// "SShip"
// STRING: STATUS 0x10022ad8
// "s_RigRepair0"
// STRING: STATUS 0x10022ae8
// "SShip"
// STRING: STATUS 0x10022af0
// "s_RigRepair1"
// STRING: STATUS 0x10022b00
// "SShip"
// STRING: STATUS 0x10022b08
// "%d"
// STRING: STATUS 0x10022b0c
// "%d + %d"
// STRING: STATUS 0x10022b14
// "%d"
// STRING: STATUS 0x10022b18
// "%d"
// STRING: STATUS 0x10022b1c
// "%d"
// STRING: STATUS 0x10022b20
// "%d"
// STRING: STATUS 0x10022b24
// "%d"
// STRING: STATUS 0x10022b28
// "%d"
// STRING: STATUS 0x10022b2c
// "%s"
// STRING: STATUS 0x10022b34
// "background"
// STRING: STATUS 0x10022b40
// "SStuff"
// STRING: STATUS 0x10022b48
// "lb_Chest"
// STRING: STATUS 0x10022b54
// "SStuff"
// STRING: STATUS 0x10022b5c
// "lb_Stuff"
// STRING: STATUS 0x10022b68
// "SStuff"
// STRING: STATUS 0x10022b70
// "lb_Goods"
// STRING: STATUS 0x10022b7c
// "SStuff"
// STRING: STATUS 0x10022b84
// "lb_Ship"
// STRING: STATUS 0x10022b8c
// "SStuff"
// STRING: STATUS 0x10022b94
// "lb_LogBook"
// STRING: STATUS 0x10022ba0
// "SStuff"
// STRING: STATUS 0x10022ba8
// "lb_Exit"
// STRING: STATUS 0x10022bb0
// "SStuff"
// STRING: STATUS 0x10022bb8
// "lb_OfficerFire"
// STRING: STATUS 0x10022bc8
// "SStuff"
// STRING: STATUS 0x10022bd0
// "lb_OfficerUp"
// STRING: STATUS 0x10022be0
// "SStuff"
// STRING: STATUS 0x10022be8
// "lb_OfficerDown"
// STRING: STATUS 0x10022bf8
// "SStuff"
// STRING: STATUS 0x10022c00
// "lb_SkillUp"
// STRING: STATUS 0x10022c0c
// "SStuff"
// STRING: STATUS 0x10022c14
// "lb_SkillDown"
// STRING: STATUS 0x10022c24
// "SStuff"
// STRING: STATUS 0x10022c2c
// "title0"
// STRING: STATUS 0x10022c34
// "SStuff"
// STRING: STATUS 0x10022c3c
// "ramka_captain"
// STRING: STATUS 0x10022c4c
// "SStuff"
// STRING: STATUS 0x10022c54
// "s_CrewNum"
// STRING: STATUS 0x10022c60
// "SStuff"
// STRING: STATUS 0x10022c68
// "rect_crew"
// STRING: STATUS 0x10022c74
// "SStuff"
// STRING: STATUS 0x10022c7c
// "crew_icon.tga"
// STRING: STATUS 0x10022c8c
// "title%d"
// STRING: STATUS 0x10022c94
// "SStuff"
// STRING: STATUS 0x10022c9c
// "EditSkillDesc"
// STRING: STATUS 0x10022cac
// "SStuff"
// STRING: STATUS 0x10022cb4
// "EditOfficerDesc"
// STRING: STATUS 0x10022cc4
// "SStuff"
// STRING: STATUS 0x10022ccc
// "EditCrewHireOnTavern"
// STRING: STATUS 0x10022ce4
// "SStuff"
// STRING: STATUS 0x10022cec
// "EditCrewAvail"
// STRING: STATUS 0x10022cfc
// "SStuff"
// STRING: STATUS 0x10022d04
// "EditCrewHFire"
// STRING: STATUS 0x10022d14
// "SStuff"
// STRING: STATUS 0x10022d1c
// "EditCrewPrice"
// STRING: STATUS 0x10022d2c
// "SStuff"
// STRING: STATUS 0x10022d34
// "EditHireFire"
// STRING: STATUS 0x10022d44
// "SStuff"
// STRING: STATUS 0x10022d4c
// "lb_CrewHire"
// STRING: STATUS 0x10022d58
// "SStuff"
// STRING: STATUS 0x10022d60
// "lb_CrewFire"
// STRING: STATUS 0x10022d6c
// "SStuff"
// STRING: STATUS 0x10022d74
// "lb_CrewOk"
// STRING: STATUS 0x10022d80
// "SStuff"
// STRING: STATUS 0x10022d88
// "lb_CrewCancel"
// STRING: STATUS 0x10022d98
// "SStuff"
// STRING: STATUS 0x10022da0
// "lb_CrewLeft"
// STRING: STATUS 0x10022dac
// "SStuff"
// STRING: STATUS 0x10022db4
// "lb_CrewRight"
// STRING: STATUS 0x10022dc4
// "SStuff"
// STRING: STATUS 0x10022dcc
// "t_CrewAvailable"
// STRING: STATUS 0x10022ddc
// "SStuff"
// STRING: STATUS 0x10022de4
// "t_CrewHire"
// STRING: STATUS 0x10022df0
// "SStuff"
// STRING: STATUS 0x10022df8
// "t_CrewFire"
// STRING: STATUS 0x10022e04
// "SStuff"
// STRING: STATUS 0x10022e0c
// "t_CrewPrice"
// STRING: STATUS 0x10022e18
// "SStuff"
// STRING: STATUS 0x10022e20
// "Officers_rect"
// STRING: STATUS 0x10022e30
// "SStuff"
// STRING: STATUS 0x10022e38
// "s_OfficerName"
// STRING: STATUS 0x10022e48
// "SStuff"
// STRING: STATUS 0x10022e50
// "s_OfficerType"
// STRING: STATUS 0x10022e60
// "SStuff"
// STRING: STATUS 0x10022e68
// "s_OfficerRank"
// STRING: STATUS 0x10022e78
// "SStuff"
// STRING: STATUS 0x10022e80
// "s_OfficerRankNum"
// STRING: STATUS 0x10022e94
// "SStuff"
// STRING: STATUS 0x10022e9c
// "s_OfficerSalary"
// STRING: STATUS 0x10022eac
// "SStuff"
// STRING: STATUS 0x10022eb4
// "s_OfficerGold"
// STRING: STATUS 0x10022ec4
// "SStuff"
// STRING: STATUS 0x10022ecc
// "s_OfficerGoldNum"
// STRING: STATUS 0x10022ee0
// "SStuff"
// STRING: STATUS 0x10022ee8
// "s_OfficerSkill"
// STRING: STATUS 0x10022ef8
// "SStuff"
// STRING: STATUS 0x10022f00
// "GOODS\\OFFICERS\\%s1.tga"
// STRING: STATUS 0x10022f18
// "GOODS\\OFFICERS\\%s2.tga"
// STRING: STATUS 0x10022f30
// "RESOURCE\\TEXTS\\%s\\GOODS\\OFFICERS\\%s.txt"
// STRING: STATUS 0x10022f58
// "RESOURCE\\TEXTS\\%s\\GOODS\\OFFICERS\\%s.nme"
// STRING: STATUS 0x10022f80
// "gerb_rect"
// STRING: STATUS 0x10022f8c
// "SStuff"
// STRING: STATUS 0x10022f94
// "s_GerbName"
// STRING: STATUS 0x10022fa0
// "SStuff"
// STRING: STATUS 0x10022fa8
// "EditOfficer"
// STRING: STATUS 0x10022fb4
// "SStuff"
// STRING: STATUS 0x10022fbc
// "skills_rect"
// STRING: STATUS 0x10022fc8
// "SStuff"
// STRING: STATUS 0x10022fd0
// "skill_dxdy"
// STRING: STATUS 0x10022fdc
// "SStuff"
// STRING: STATUS 0x10022fe4
// "skill_start"
// STRING: STATUS 0x10022ff0
// "SStuff"
// STRING: STATUS 0x10022ff8
// "skill_estart"
// STRING: STATUS 0x10023008
// "SStuff"
// STRING: STATUS 0x10023010
// "skill_bstart"
// STRING: STATUS 0x10023020
// "SStuff"
// STRING: STATUS 0x10023028
// "lb_SkillAdd"
// STRING: STATUS 0x10023034
// "SStuff"
// STRING: STATUS 0x1002303c
// "lb_SkillDel"
// STRING: STATUS 0x10023048
// "SStuff"
// STRING: STATUS 0x10023050
// "white_rect"
// STRING: STATUS 0x1002305c
// "SStuff"
// STRING: STATUS 0x10023064
// "p_SkillAdd"
// STRING: STATUS 0x10023070
// "SStuff"
// STRING: STATUS 0x10023078
// "p_SkillDel"
// STRING: STATUS 0x10023084
// "SStuff"
// STRING: STATUS 0x1002308c
// "s_SkillName"
// STRING: STATUS 0x10023098
// "SStuff"
// STRING: STATUS 0x100230a0
// "s_SkillPoints"
// STRING: STATUS 0x100230b0
// "SStuff"
// STRING: STATUS 0x100230b8
// "skills_order"
// STRING: STATUS 0x100230c8
// "SStuff"
// STRING: STATUS 0x100230d4
// "GOODS\\SKILLS\\%s1.tga"
// STRING: STATUS 0x100230ec
// "GOODS\\SKILLS\\%s2.tga"
// STRING: STATUS 0x10023104
// "RESOURCE\\TEXTS\\%s\\GOODS\\SKILLS\\%s.txt"
// STRING: STATUS 0x1002312c
// "RESOURCE\\TEXTS\\%s\\GOODS\\SKILLS\\%s.nme"
// STRING: STATUS 0x10023154
// "t_Reputation"
// STRING: STATUS 0x10023164
// "SStuff"
// STRING: STATUS 0x10023170
// "#StaffCanHireOnTavern#"
// STRING: STATUS 0x10023188
// "sailing"
// STRING: STATUS 0x10023190
// "commerce"
// STRING: STATUS 0x1002319c
// "repair"
// STRING: STATUS 0x100231a4
// "accuracy"
// STRING: STATUS 0x100231b0
// "reloadspeed"
// STRING: STATUS 0x100231bc
// "hooking"
// STRING: STATUS 0x100231c4
// "shielding"
// STRING: STATUS 0x100231d0
// "combat"
// STRING: STATUS 0x100231d8
// "coordination"
// STRING: STATUS 0x100231f0
// "%d%s%d"
// STRING: STATUS 0x100231f8
// "%d"
// STRING: STATUS 0x100231fc
// "Officer_rect"
// STRING: STATUS 0x1002320c
// "SStuff"
// STRING: STATUS 0x10023214
// "%d"
// STRING: STATUS 0x10023218
// "dy_officer"
// STRING: STATUS 0x10023224
// "SStuff"
// STRING: STATUS 0x1002322c
// "ramka_officer"
// STRING: STATUS 0x1002323c
// "SStuff"
// STRING: STATUS 0x10023244
// "%d"
// STRING: STATUS 0x10023248
// "%d"
// STRING: STATUS 0x1002324c
// "AAA"
// STRING: STATUS 0x10023254
// "%s%d %s\n"
// STRING: STATUS 0x10023260
// "s_Captain"
// STRING: STATUS 0x1002326c
// "SStuff"
// STRING: STATUS 0x10023274
// "s_Rank"
// STRING: STATUS 0x1002327c
// "SStuff"
// STRING: STATUS 0x10023284
// "s_Money"
// STRING: STATUS 0x1002328c
// "SStuff"
// STRING: STATUS 0x10023294
// "s_FreeSkillPoints"
// STRING: STATUS 0x100232a8
// "SStuff"
// STRING: STATUS 0x100232b0
// "s_Experience"
// STRING: STATUS 0x100232c0
// "SStuff"
// STRING: STATUS 0x100232c8
// "s_NextRank"
// STRING: STATUS 0x100232d4
// "SStuff"
// STRING: STATUS 0x100232dc
// "s_CrewNum"
// STRING: STATUS 0x100232e8
// "SStuff"
// STRING: STATUS 0x100232f0
// "s_CrewSalary"
// STRING: STATUS 0x10023300
// "SStuff"
// STRING: STATUS 0x10023308
// "s_Reputation"
// STRING: STATUS 0x10023318
// "SStuff"
// STRING: STATUS 0x10023320
// "%s"
// STRING: STATUS 0x10023324
// "s"
// STRING: STATUS 0x10023328
// "%s"
// STRING: STATUS 0x1002332c
// "%s"
// STRING: STATUS 0x10023330
// "ABCD"
// STRING: STATUS 0x10023338
// "%s"
// STRING: STATUS 0x1002333c
// "ABCD"
// STRING: STATUS 0x10023344
// "%s"
// STRING: STATUS 0x10023348
// "click"
// STRING: STATUS 0x10023350
// "ABCD"
// GLOBAL: STATUS 0x10023358
char g_strTokenDelimiters[17];
// STRING: STATUS 0x1002336c
// "%d"
// STRING: STATUS 0x10023374
// "RESOURCE\\TEXTS\\%s\\INI\\interface.ini"
// STRING: STATUS 0x100233a0
// "main"
// STRING: STATUS 0x100233ac
// "#%s#"
// STRING: STATUS 0x100233b4
// "#%s#"
// STRING: STATUS 0x100233c8
// "%d,%d,%d,%d"
// STRING: STATUS 0x100233d4
// "%d,%d,%d,%d,%s"
// GLOBAL: STATUS 0x100233e4
char g_rectFormat[12];
// STRING: STATUS 0x100233f0
// "%d,%d,%d,%d,%s"
// GLOBAL: STATUS 0x10023400
char g_pointFormat[6];
// STRING: STATUS 0x10023408
// "ERROR: Newfont - API || API2D == NULL\n"
// STRING: STATUS 0x10023430
// "RESOURCE\\INI\\"
// STRING: STATUS 0x10023440
// "fonts.ini"
// STRING: STATUS 0x1002344c
// "%f,%d,%d,%s"
// STRING: STATUS 0x10023458
// "seadogs"
// STRING: STATUS 0x1002348c
// "r"
// STRING: STATUS 0x10023494
// "%s%s"
// STRING: STATUS 0x1002349c
// "%s%s"
// STRING: STATUS 0x100234a4
// "rb"
// STRING: STATUS 0x100234a8
// "w+b"
// STRING: STATUS 0x100213ac
// "%f"
// STRING: STATUS 0x100213bc
// "%f"
// STRING: STATUS 0x100214d0
// "%f"
// STRING: STATUS 0x10021b38
// ","
// STRING: STATUS 0x10021b44
// ","
// STRING: STATUS 0x10021b50
// ","
// STRING: STATUS 0x10021b5c
// ","
// STRING: STATUS 0x10021b68
// ","
// STRING: STATUS 0x10021b74
// ","
// STRING: STATUS 0x10021b84
// ","
// STRING: STATUS 0x10021b98
// "\""
// STRING: STATUS 0x10021bb8
// "\""
// STRING: STATUS 0x10021bc4
// "\""
// STRING: STATUS 0x10021be8
// ","
// STRING: STATUS 0x10021bfc
// ","
// STRING: STATUS 0x10021c0c
// ","
// STRING: STATUS 0x10021c18
// "\""
// STRING: STATUS 0x10021c24
// "\""
// STRING: STATUS 0x10021c5c
// ","
// STRING: STATUS 0x10021c70
// "\""
// STRING: STATUS 0x10021c78
// "\""
// STRING: STATUS 0x10021c84
// "\""
// STRING: STATUS 0x10021ce0
// ","
// STRING: STATUS 0x10021cf4
// "\""
// STRING: STATUS 0x10021d0c
// ","
// STRING: STATUS 0x10021d1c
// "\""
// STRING: STATUS 0x10021d28
// "\""
// STRING: STATUS 0x10021d50
// "\""
// STRING: STATUS 0x10022b30
// "| "
// STRING: STATUS 0x100230d0
// ","
// STRING: STATUS 0x1002316c
// ","
// STRING: STATUS 0x100231e8
// "+"
// STRING: STATUS 0x100231ec
// "-"
// STRING: STATUS 0x10023250
// "+"
// STRING: STATUS 0x10023370
// "\\"
// STRING: STATUS 0x10023398
// "#"
// GLOBAL: STATUS 0x1002339c
char g_iniKeyDelim[2];
// STRING: STATUS 0x100233a8
// "#"
// STRING: STATUS 0x100233bc
// "@"
// GLOBAL: STATUS 0x100233c0
char g_atKeyDelim[2];
// STRING: STATUS 0x100233c4
// "@"
// GLOBAL: STATUS 0x1001d320
float g_editHelpExtraWidth;
// GLOBAL: STATUS 0x1001d324
const float g_zeroFloat;
// GLOBAL: STATUS 0x1001d328
float g_rankThresholdScale;
// GLOBAL: STATUS 0x1001d480
float g_scaleYBaseFactor;
// GLOBAL: STATUS 0x1001d484
float g_scaleXBaseFactor;
// GLOBAL: STATUS 0x1001d488
float g_fontScaleBias;
// GLOBAL: STATUS 0x1001d48c
float g_oneFloat;
// GLOBAL: STATUS 0x1001d490
float g_half;
// GLOBAL: STATUS 0x1001d498
double g_typeIconScale;
// GLOBAL: STATUS 0x1001d4a0
float g_cargoWeightScale;
// GLOBAL: STATUS 0x1001d7c0
float g_wheelDeltaScale;
// GLOBAL: STATUS 0x1001dc5c
float g_riggingBitScale;
// GLOBAL: STATUS 0x1001dc60
float g_percentScale;
// GLOBAL: STATUS 0x1001dc64
float g_cursorOffsetScale;
// GLOBAL: STATUS 0x1001df68
float g_scrollThumbPadding;
// GLOBAL: STATUS 0x1001df6c
float g_screenBaseHeight;
// GLOBAL: STATUS 0x1001df70
float g_screenRoundingBias;
// GLOBAL: STATUS 0x1001df74
float g_screenBaseWidth;
// GLOBAL: STATUS 0x10025ec0
VAPI * g_api;
// GLOBAL: STATUS 0x10025ec4
VAPI_DISPATCH_OBJECT * g_dispatch;
// GLOBAL: STATUS 0x10025ec8
API2D * g_api2d;
// GLOBAL: STATUS 0x10025638
LOG * g_log;
// GLOBAL: STATUS 0x10025edc
FONT * g_uiFont;
// GLOBAL: STATUS 0x10025ebc
LOCALIZED_PATH * g_path;
// GLOBAL: STATUS 0x1002451c
WORLD_DATA * g_data;
// GLOBAL: STATUS 0x10025ef4
PLAYER * g_player;
// GLOBAL: STATUS 0x100242c8
STATUS_UI_MANAGER g_ui;
// GLOBAL: STATUS 0x100486c4
API2D * g_api2dGlobal;
// GLOBAL: STATUS 0x10045fb8
dword g_surfaces[0x400];
// GLOBAL: STATUS 0x10046fb8
int g_surfaceCount;
// GLOBAL: STATUS 0x10025fb8
char g_cacheNames[0x400][0x80];
// GLOBAL: STATUS 0x100234f0
dword g_field234F0;
// GLOBAL: STATUS 0x10023460
dword g_surfaceDefault;
// GLOBAL: STATUS 0x10023464
int g_defaultValueB;
// GLOBAL: STATUS 0x10023468
int g_defaultValueC;
// GLOBAL: STATUS 0x1002346c
float g_scaleX;
// GLOBAL: STATUS 0x10023470
float g_scaleY;
// GLOBAL: STATUS 0x10023474
int g_currentSurface;
// GLOBAL: STATUS 0x10024528
char g_texturePath[0x1000];
// GLOBAL: STATUS 0x10025ef0
CLogBook * g_logBook;
// GLOBAL: STATUS 0x10025eec
CSChest * g_chest;
// GLOBAL: STATUS 0x10025ee4
CSGoods * g_goods;
// GLOBAL: STATUS 0x10025ee8
CSShip * g_ship;
// GLOBAL: STATUS 0x10025ee0
CSStuff * g_stuff;
// GLOBAL: STATUS 0x100242b0
RECT g_screenRect;
// GLOBAL: STATUS 0x100242c0
int g_textureTrans;
// GLOBAL: STATUS 0x10024318
int g_textureWhite;
// GLOBAL: STATUS 0x10025c14
GAME_INFO * g_localeInfo;
// GLOBAL: STATUS 0x10025c68
char g_languageName[0x100];
// GLOBAL: STATUS 0x10025d68
byte g_unk_25D68[0x154];
// GLOBAL: STATUS 0x10025a48
float g_scaleXBase;
// GLOBAL: STATUS 0x10025a90
float g_scaleYBase;
// GLOBAL: STATUS 0x10025a4c
float g_fontScale;
// GLOBAL: STATUS 0x1002563c
int *g_playerCrewPtr;
// GLOBAL: STATUS 0x10025644
int *g_playerRankNumPtr;
// GLOBAL: STATUS 0x10025658
int g_typeImages[64];
// GLOBAL: STATUS 0x10025bd4
int g_mainSurface;
// GLOBAL: STATUS 0x10025bd8
int g_scrollThumbTopImage;
// GLOBAL: STATUS 0x10025bdc
int g_scrollThumbMiddleImage;
// GLOBAL: STATUS 0x10025be0
int g_scrollThumbBottomImage;
// GLOBAL: STATUS 0x10025bec
int g_scrollButtonImages;
// GLOBAL: STATUS 0x10024080
char g_logbookEmptyText[4];
// GLOBAL: STATUS 0x10024084
char g_logbookNoPageText[4];
// GLOBAL: STATUS 0x10024088
int *g_playerGoldPtr;
// GLOBAL: STATUS 0x10025ed0
STATUS_TAVERN_INFO * g_tavernInfo;
// GLOBAL: STATUS 0x10025ef8
PLAYER * g_partyPlayer;
// GLOBAL: STATUS 0x10025efc
int g_partyShipIndex;
// GLOBAL: STATUS 0x10024520
int g_partyIndex;
// GLOBAL: STATUS 0x10025528
int g_partyCount;
// GLOBAL: STATUS 0x1002408c
PLAYER * g_party[8];
// GLOBAL: STATUS 0x10021934
int g_faceImage;
// GLOBAL: STATUS 0x10025c18
UI_PANEL * g_screens[5];
// GLOBAL: STATUS 0x10021930
int g_currentScreen;
// GLOBAL: STATUS 0x10025640
int g_prevScreen;
// GLOBAL: STATUS 0x10025ecc
int g_screenChanged;
// GLOBAL: STATUS 0x10025ed8
int g_screenFlag;
// GLOBAL: STATUS 0x10025f00
char g_emptyPathDir[8];
// GLOBAL: STATUS 0x10025f10
int g_goodsSelectCounter;
// GLOBAL: STATUS 0x10025f14
int g_goodsTexturePrefix;
// GLOBAL: STATUS 0x10025f50
VAPI_DISPATCH_OBJECT * g_dispatchUi;
// GLOBAL: STATUS 0x10025f54
VAPI * g_uiApi;
// GLOBAL: STATUS 0x10025f58
API2D * g_uiApi2d;
// GLOBAL: STATUS 0x10025f5c
SOUND_API * g_sound;
// GLOBAL: STATUS 0x100218e0
char g_stateSuffixes[4][20];
// GLOBAL: STATUS 0x10025f60
char g_defaultStrings[12];
// GLOBAL: STATUS 0x10025fb0
char g_emptyLanguage[8];
// GLOBAL: STATUS 0x100486c8
word g_texturePrefixA;
// GLOBAL: STATUS 0x100486cc
word g_texturePrefixB;
// GLOBAL: STATUS 0x10025f70
dword g_blendSrcPitch;
// GLOBAL: STATUS 0x10025f78
dword g_blendDstPitch;
// GLOBAL: STATUS 0x10025f74
dword g_blendColorKey;
// GLOBAL: STATUS 0x10025fac
dword g_blendAvg;
// GLOBAL: STATUS 0x10025fa4
byte g_blendShift;
// GLOBAL: STATUS 0x10025f7c
dword g_blendWidth;
// GLOBAL: STATUS 0x10025f9c
dword g_blendHeight;
// GLOBAL: STATUS 0x10025fa8
dword g_blendRow;
// GLOBAL: STATUS 0x10025fa0
dword g_blendCol;
// GLOBAL: STATUS 0x10025f6c
dword g_blendPixA;
// GLOBAL: STATUS 0x10025f94
dword g_blendPixB;
// GLOBAL: STATUS 0x100240ac
int g_chestGoodsWeight[128];
// GLOBAL: STATUS 0x1002431c
int g_chestGoodsType[128];
// GLOBAL: STATUS 0x10025f08
char g_chestEmptyText[4];
// GLOBAL: STATUS 0x10025f0c
char g_chestTexturePrefix[4];
// GLOBAL: STATUS 0x10025f18
char g_shipWeaponImagePrefix[4];
// GLOBAL: STATUS 0x10025f1c
char g_shipSpriteImagePrefix[4];
// GLOBAL: STATUS 0x10025f20
char g_shipNoLeakText[4];
// GLOBAL: STATUS 0x10025f24
char g_shipNoMastBrokenText[4];
// GLOBAL: STATUS 0x10025f28
char g_officerNormalPrefix[4];
// GLOBAL: STATUS 0x10025f2c
char g_officerSelectedPrefix[4];
// GLOBAL: STATUS 0x10025f30
char g_skillSelectedPrefix[4];
// GLOBAL: STATUS 0x10025f34
char g_skillNormalPrefix[4];
// GLOBAL: STATUS 0x10025f38
char g_officerSkillEmptySign[4];
// GLOBAL: STATUS 0x10025f3c
char g_officerEmptyText[4];
// GLOBAL: STATUS 0x10025f40
char g_crewAvailableEmptyText[4];
// GLOBAL: STATUS 0x10025f44
char g_crewModeEmptyText[4];
// GLOBAL: STATUS 0x10025f48
char g_crewPriceEmptyText[4];
// GLOBAL: STATUS 0x10025f4c
char g_crewAmountEmptyText[4];
// GLOBAL: STATUS 0x10049CB4
void * __pRawDllMain;
// GLOBAL: STATUS 0x1001e4c8
void * _TI1H;

// Module functions.
// FUNCTION: STATUS 0x10001000 SYMBOL
// ?f2@Entity@@UAEKK@Z

// FUNCTION: STATUS 0x10001010 SYMBOL
// ?CreateState@Entity@@UAEKKK@Z

// FUNCTION: STATUS 0x10001020 SYMBOL
// ?Init@Entity@@UAEHPAX@Z

// FUNCTION: STATUS 0x10001030 SYMBOL
// ?ProcessMessage@Entity@@UAEJKKK@Z

// FUNCTION: STATUS 0x10001040 SYMBOL
// ??_GEntity@@UAEPAXI@Z

// FUNCTION: STATUS 0x10001060 SYMBOL
// ??0IDF@@QAE@XZ

// FUNCTION: STATUS 0x100010b0 SYMBOL
// ??_GIDF@@UAEPAXI@Z

// FUNCTION: STATUS 0x10001130 SYMBOL
// ??1IDF@@UAE@XZ

// FUNCTION: STATUS 0x100011a0 SYMBOL
// ?Open@IDF@@UAEHPBD@Z

// FUNCTION: STATUS 0x10001270 SYMBOL
// ?Close@IDF@@QAEXXZ

// FUNCTION: STATUS 0x100012d0 SYMBOL
// ?LoadIndex@IDF@@QAEHXZ

// FUNCTION: STATUS 0x100013a0 SYMBOL
// ?LoadRecord@IDF@@QAEHH@Z

// FUNCTION: STATUS 0x10001580 SYMBOL
// ?FindField@IDF@@QAEPBDHPBD@Z

// FUNCTION: STATUS 0x100015f0 SYMBOL
// ??0CLogBook@@QAE@XZ

// FUNCTION: STATUS 0x10001640 SYMBOL
// ?Stop@UI_PANEL@@UAEHXZ

// FUNCTION: STATUS 0x10001650 SYMBOL
// ?Ready@UI_PANEL@@UAEHXZ

// FUNCTION: STATUS 0x10001660 SYMBOL
// ?v8@UI_PANEL@@UAEXK@Z

// FUNCTION: STATUS 0x10001670 SYMBOL
// ?Update@CControl@@UAEXXZ

// FUNCTION: STATUS 0x10001680 SYMBOL
// ??1CLogBook@@QAE@XZ

// FUNCTION: STATUS 0x100016c0 SYMBOL
// ?Init@CLogBook@@UAEXXZ

// FUNCTION: STATUS 0x10001c90 SYMBOL
// ?Start@CLogBook@@UAEXXZ

// FUNCTION: STATUS 0x10001db0 SYMBOL
// ?SetCurrentQuest@CLogBook@@QAEXJ@Z

// FUNCTION: STATUS 0x10001e50 SYMBOL
// ?LoadFile@CLogBook@@QAEPADPAD@Z

// FUNCTION: STATUS 0x10001f20 SYMBOL
// ?ListPages@CLogBook@@QAEXPAD@Z

// FUNCTION: STATUS 0x10002130 SYMBOL
// ?Realize@CLogBook@@UAEHXZ

// FUNCTION: STATUS 0x10002280 SYMBOL
// ?Execute@CLogBook@@UAEHK@Z

// FUNCTION: STATUS 0x10002360 SYMBOL
// ?ProcessMessage@UI_PANEL@@UAEHPAE@Z

// FUNCTION: STATUS 0x10002370 SYMBOL
// ?ProcessMessage@CLogBook@@UAEHKKK@Z

// FUNCTION: STATUS 0x10002440 SYMBOL
// ?NewPage@CLogBook@@QAEXJ@Z

// FUNCTION: STATUS 0x10002650 SYMBOL
// ?ButtonCallback@CLogBook@@SIXPAVCButton@@PAD@Z

// FUNCTION: STATUS 0x100027b0 SYMBOL
// ?EditHelpCallback@CLogBook@@SIXPAVCEdit@@PAD@Z

// FUNCTION: STATUS 0x10002970 SYMBOL
// ?UpdateExperience@PLAYER@@QAEHH@Z

// FUNCTION: STATUS 0x10002ad0 SYMBOL
// ?FireSlot@PLAYER@@QAEHPAV1@@Z

// FUNCTION: STATUS 0x10002b20 SYMBOL
// ??0WORLD_DATA@@QAE@XZ

// FUNCTION: STATUS 0x10002b60 SYMBOL
// ??1WORLD_DATA@@QAE@XZ

// FUNCTION: STATUS 0x10002b70 SYMBOL
// ?LoadShips@WORLD_DATA@@QAEHXZ

// FUNCTION: STATUS 0x100032d0 SYMBOL
// ?LoadCannons@WORLD_DATA@@QAEHXZ

// FUNCTION: STATUS 0x10003630 SYMBOL
// ?LoadNations@WORLD_DATA@@QAEHXZ

// FUNCTION: STATUS 0x100037b0 SYMBOL
// ?LoadOfficers@WORLD_DATA@@QAEHXZ

// FUNCTION: STATUS 0x10003b30 SYMBOL
// ?LoadItems@WORLD_DATA@@QAEHXZ

// FUNCTION: STATUS 0x10003ca0 SYMBOL
// ?FindSkill@WORLD_DATA@@QAEHPBD@Z

// FUNCTION: STATUS 0x10003d00 SYMBOL
// ?FindIsland@WORLD_DATA@@QAEHPBD@Z

// FUNCTION: STATUS 0x10003d60 SYMBOL
// ?LoadSkills@WORLD_DATA@@QAEHXZ

// FUNCTION: STATUS 0x10003fa0 SYMBOL
// ?LoadIslands@WORLD_DATA@@QAEHXZ

// FUNCTION: STATUS 0x100042d0 SYMBOL
// ?CheckAll@WORLD_DATA@@QAEXXZ

// FUNCTION: STATUS 0x10004360 SYMBOL
// ?CreateEntity@@YAPAVEntity@@PAD@Z

// FUNCTION: STATUS 0x10004380 SYMBOL
// ??_ESTATUS@@UAEPAXI@Z

// FUNCTION: STATUS 0x100043d0 SYMBOL
// ??1STATUS@@UAE@XZ

// FUNCTION: STATUS 0x100044f0 SYMBOL
// ??1Entity@@UAE@XZ

// FUNCTION: STATUS 0x10004500 SYMBOL
// ?Init@STATUS@@UAEHPAX@Z

// FUNCTION: STATUS 0x100049d0 SYMBOL
// ?STATUS_GetIniRect@@YIXPBD0HHHHPAUtagRECT@@@Z

// FUNCTION: STATUS 0x10004ab0 SYMBOL
// ?STATUS_SwitchScreen@@YIXH@Z

// FUNCTION: STATUS 0x10004ae0 SYMBOL
// ?Execute@STATUS@@UAEJK@Z

// FUNCTION: STATUS 0x10005000 SYMBOL
// ?Realize@STATUS@@UAEJKJ@Z

// FUNCTION: STATUS 0x100050f0 SYMBOL
// ?ProcessMessage@STATUS@@UAEJPAE@Z

// FUNCTION: STATUS 0x10005200 SYMBOL
// ?ProcessMessage@STATUS@@UAEJKKK@Z

// FUNCTION: STATUS 0x100052b0 SYMBOL
// ?STATUS_ParseRect@@YIXPBDPAUtagRECT@@PAH2@Z

// FUNCTION: STATUS 0x100054e0 SYMBOL
// ?STATUS_CreateText@@YIHPBD0HPAUSTATUS_ITEM_DESC@@@Z

// FUNCTION: STATUS 0x100058f0 SYMBOL
// ?STATUS_CreateEdit@@YIPAVCEdit@@PBD0HHHPAXPAVUI_2D@@@Z

// FUNCTION: STATUS 0x10005c40 SYMBOL
// ?STATUS_CreateLabel@@YIHPBD0HPAUSTATUS_LABEL_DESC@@HHHH@Z

// FUNCTION: STATUS 0x10006110 SYMBOL
// ?STATUS_CreateButton@@YIHPBD0HHHHHPAXPAUSTATUS_ITEM_DESC@@PAVUI_2D@@@Z

// FUNCTION: STATUS 0x100068c0 SYMBOL
// ?STATUS_EditTextCallback@@YIXPAVCEdit@@PAVUI_PANEL@@@Z

// FUNCTION: STATUS 0x10006c90 SYMBOL
// ?STATUS_CreateScroll@@YIPAVCScroll@@PBD0HPAVUI_2D@@HPAXH2@Z

// FUNCTION: STATUS 0x10006cf0 SYMBOL
// ?STATUS_FindShipIndex@@YIHPAVPLAYER@@@Z

// FUNCTION: STATUS 0x10006d50 SYMBOL
// ?STATUS_LoadGoods@@YIXXZ

// FUNCTION: STATUS 0x10006e80 SYMBOL
// ?STATUS_CalcCargoWeight@@YIHPAVPLAYER@@@Z

// FUNCTION: STATUS 0x10006ee0 SYMBOL
// ??0CSChest@@QAE@XZ

// FUNCTION: STATUS 0x10006f20 SYMBOL
// ??1CSChest@@QAE@XZ

// FUNCTION: STATUS 0x10006fd0 SYMBOL
// ?Init@CSChest@@UAEXXZ

// FUNCTION: STATUS 0x10007470 SYMBOL
// ?Start@CSChest@@UAEXXZ

// FUNCTION: STATUS 0x100075a0 SYMBOL
// ?Stop@CSChest@@UAEHXZ

// FUNCTION: STATUS 0x100075b0 SYMBOL
// ?Realize@CSChest@@UAEHXZ

// FUNCTION: STATUS 0x10007690 SYMBOL
// ?Execute@CSChest@@UAEHK@Z

// FUNCTION: STATUS 0x10007790 SYMBOL
// ?DrawInventory@CSChest@@QAEXXZ

// FUNCTION: STATUS 0x100079b0 SYMBOL
// ?ProcessMessage@CSChest@@UAEHKKK@Z

// FUNCTION: STATUS 0x10007b60 SYMBOL
// ?ButtonCallback@CSChest@@SIXPAVCButton@@PAD@Z

// FUNCTION: STATUS 0x10007d40 SYMBOL
// ?NewInventorySelect@CSChest@@QAEXJ@Z

// FUNCTION: STATUS 0x10007f70 SYMBOL
// ?EditInventoryCallback@CSChest@@SIXPAVCEdit@@PAD@Z

// FUNCTION: STATUS 0x10008040 SYMBOL
// ??0CSGoods@@QAE@XZ

// FUNCTION: STATUS 0x10008080 SYMBOL
// ??1CSGoods@@QAE@XZ

// FUNCTION: STATUS 0x10008130 SYMBOL
// ?Init@CSGoods@@UAEXXZ

// FUNCTION: STATUS 0x10008a80 SYMBOL
// ?Start@CSGoods@@UAEXXZ

// FUNCTION: STATUS 0x10008ba0 SYMBOL
// ?Realize@CSGoods@@UAEHXZ

// FUNCTION: STATUS 0x10008d30 SYMBOL
// ?CalculateVirtualWeight@CSGoods@@QAEJXZ

// FUNCTION: STATUS 0x10008dc0 SYMBOL
// ?DrawTovars@CSGoods@@QAEXXZ

// FUNCTION: STATUS 0x100090c0 SYMBOL
// ?Execute@CSGoods@@UAEHK@Z

// FUNCTION: STATUS 0x10009190 SYMBOL
// ?ProcessMessage@CSGoods@@UAEHPAE@Z

// FUNCTION: STATUS 0x100091d0 SYMBOL
// ?ProcessMessage@CSGoods@@UAEHKKK@Z

// FUNCTION: STATUS 0x10009420 SYMBOL
// ?ButtonCallback@CSGoods@@SIXPAVCButton@@PAD@Z

// FUNCTION: STATUS 0x100096a0 SYMBOL
// ?EditHelpCallback@CSGoods@@SIXPAVCEdit@@PAD@Z

// FUNCTION: STATUS 0x10009840 SYMBOL
// ?Scroll_Tovar@CSGoods@@SIXPAVCScroll@@PAD@Z

// FUNCTION: STATUS 0x10009a10 SYMBOL
// ?NewTovarSelect@CSGoods@@QAEXJ@Z

// FUNCTION: STATUS 0x10009b00 SYMBOL
// ?isDrawTovars@CSGoods@@QAEXXZ

// FUNCTION: STATUS 0x10009c60 SYMBOL
// ?EditShipTovarCallback@CSGoods@@SIXPAVCEdit@@PAD@Z

// FUNCTION: STATUS 0x10009d30 SYMBOL
// ??0CSShip@@QAE@XZ

// FUNCTION: STATUS 0x10009d70 SYMBOL
// ??1CSShip@@QAE@XZ

// FUNCTION: STATUS 0x10009e20 SYMBOL
// ?Init@CSShip@@UAEXXZ

// FUNCTION: STATUS 0x1000a8f0 SYMBOL
// ?Stop@CSShip@@UAEHXZ

// FUNCTION: STATUS 0x1000a900 SYMBOL
// ?Start@CSShip@@UAEXXZ

// FUNCTION: STATUS 0x1000abb0 SYMBOL
// ?DrawInfo@CSShip@@QAEXXZ

// FUNCTION: STATUS 0x1000b370 SYMBOL
// ?Realize@CSShip@@UAEHXZ

// FUNCTION: STATUS 0x1000b450 SYMBOL
// ?Execute@CSShip@@UAEHK@Z

// FUNCTION: STATUS 0x1000b510 SYMBOL
// ?ProcessMessage@CSShip@@UAEHKKK@Z

// FUNCTION: STATUS 0x1000b5e0 SYMBOL
// ?ButtonCallback@CSShip@@SIXPAVCButton@@PAD@Z

// FUNCTION: STATUS 0x1000b7d0 SYMBOL
// ?EditHelpCallback@CSShip@@SIXPAVCEdit@@PAD@Z

// FUNCTION: STATUS 0x1000b970 SYMBOL
// ?EditShipNameCallback@CSShip@@SIXPAVCEdit@@PAD@Z

// FUNCTION: STATUS 0x1000bc40 SYMBOL
// ??0CSStuff@@QAE@XZ

// FUNCTION: STATUS 0x1000bc80 SYMBOL
// ??1CSStuff@@QAE@XZ

// FUNCTION: STATUS 0x1000bcb0 SYMBOL
// ?Init@CSStuff@@UAEXXZ

// FUNCTION: STATUS 0x1000cab0 SYMBOL
// ?Start@CSStuff@@UAEXXZ

// FUNCTION: STATUS 0x1000cc70 SYMBOL
// ?GetSkills@CSStuff@@QAEXJPAJ0@Z

// FUNCTION: STATUS 0x1000ccd0 SYMBOL
// ?DrawSkills@CSStuff@@QAEXXZ

// FUNCTION: STATUS 0x1000d080 SYMBOL
// ?AddOneSkillPoint@CSStuff@@QAEXXZ

// FUNCTION: STATUS 0x1000d0d0 SYMBOL
// ?DelOneSkillPoint@CSStuff@@QAEXXZ

// FUNCTION: STATUS 0x1000d120 SYMBOL
// ?ProcessOfficersOrder@CSStuff@@QAEXXZ

// FUNCTION: STATUS 0x1000d180 SYMBOL
// ?DrawOfficers@CSStuff@@QAEXXZ

// FUNCTION: STATUS 0x1000d7b0 SYMBOL
// ?Realize@CSStuff@@UAEHXZ

// FUNCTION: STATUS 0x1000dca0 SYMBOL
// ?Execute@CSStuff@@UAEHK@Z

// FUNCTION: STATUS 0x1000dd70 SYMBOL
// ?FireCurrentOfficer@CSStuff@@QAEXXZ

// FUNCTION: STATUS 0x1000dea0 SYMBOL
// ?ProcessMessage@CSStuff@@UAEHKKK@Z

// FUNCTION: STATUS 0x1000e170 SYMBOL
// ?DrawCrew@CSStuff@@QAEXXZ

// FUNCTION: STATUS 0x1000e320 SYMBOL
// ?CalculateVirtualMoney@CSStuff@@QAEHXZ

// FUNCTION: STATUS 0x1000e3e0 SYMBOL
// ?ButtonCallback@CSStuff@@SIXPAVCButton@@PAD@Z

// FUNCTION: STATUS 0x1000e8e0 SYMBOL
// ?EditHelpCallback@CSStuff@@SIXPAVCEdit@@PAD@Z

// FUNCTION: STATUS 0x1000ea70 SYMBOL
// ?CrewEditCallback@CSStuff@@SIXPAVCEdit@@PAD@Z

// FUNCTION: STATUS 0x1000eba0 SYMBOL
// ?OfficerEditCallback@CSStuff@@SIXPAVCEdit@@PAD@Z

// FUNCTION: STATUS 0x1000ecc0 SYMBOL
// ??0CControl@@QAE@XZ

// FUNCTION: STATUS 0x1000ed10 SYMBOL
// ?SetTitle@CControl@@UAEXPBD@Z

// FUNCTION: STATUS 0x1000ed50 SYMBOL
// ?ProcessMessage@CControl@@UAEKPAHKKK@Z

// FUNCTION: STATUS 0x1000ed60 SYMBOL
// ?SetEnabled@CControl@@UAEXK@Z

// FUNCTION: STATUS 0x1000ed70 SYMBOL
// ?PointInRect@CControl@@UAEKPAH0@Z

// FUNCTION: STATUS 0x1000edb0 SYMBOL
// ?SetWidth@CControl@@UAEKK@Z

// FUNCTION: STATUS 0x1000edc0 SYMBOL
// ?OffsetRect@CControl@@UAEKHH@Z

// FUNCTION: STATUS 0x1000ee00 SYMBOL
// ??0CButton@@QAE@PAVAPI2D@@@Z

// FUNCTION: STATUS 0x1000ee70 SYMBOL
// ??1CControl@@QAE@XZ

// FUNCTION: STATUS 0x1000ee80 SYMBOL
// ?Setup@CButton@@QAEHKPAUtagRECT@@KKP6IXPAXK@ZK@Z

// FUNCTION: STATUS 0x1000eed0 SYMBOL
// ?Update@CButton@@UAEXXZ

// FUNCTION: STATUS 0x1000ef10 SYMBOL
// ?SetEnabledState@CButton@@QAEXH@Z

// FUNCTION: STATUS 0x1000ef60 SYMBOL
// ?SetEnabled@CButton@@UAEXK@Z

// FUNCTION: STATUS 0x1000ef90 SYMBOL
// ?PointInRect@CButton@@UAEKPAH0@Z

// FUNCTION: STATUS 0x1000efa0 SYMBOL
// ?ProcessMessage@CButton@@UAEKPAHKKK@Z

// FUNCTION: STATUS 0x1000f2f0 SYMBOL
// ??0CEdit@@QAE@XZ

// FUNCTION: STATUS 0x1000f320 SYMBOL
// ?Setup@CEdit@@QAEHKPAUtagRECT@@PBDHKP6IXPAXK@ZK@Z

// FUNCTION: STATUS 0x1000f470 SYMBOL
// ?SetLineHeight@CEdit@@QAEHH@Z

// FUNCTION: STATUS 0x1000f490 SYMBOL
// ?IsEditCharAllowed@@YIHE@Z

// FUNCTION: STATUS 0x1000f4f0 SYMBOL
// ?Layout@CEdit@@QAEHHPBDH@Z

// FUNCTION: STATUS 0x1000f6e0 SYMBOL
// ?SetMaxLen@CEdit@@QAEHH@Z

// FUNCTION: STATUS 0x1000f710 SYMBOL
// ?SetText@CEdit@@QAEXPBD@Z

// FUNCTION: STATUS 0x1000f790 SYMBOL
// ?SetIntText@CEdit@@QAEXH@Z

// FUNCTION: STATUS 0x1000f850 SYMBOL
// ?SetInputEnabled@CEdit@@QAEHH@Z

// FUNCTION: STATUS 0x1000f860 SYMBOL
// ?Update@CEdit@@UAEXXZ

// FUNCTION: STATUS 0x1000f9b0 SYMBOL
// ?SetEnabled@CEdit@@UAEXK@Z

// FUNCTION: STATUS 0x1000f9d0 SYMBOL
// ?InputChar@CEdit@@QAEHI@Z

// FUNCTION: STATUS 0x1000fad0 SYMBOL
// ?HandleKey@CEdit@@QAEXH@Z

// FUNCTION: STATUS 0x1000fcf0 SYMBOL
// ?OnNotify@CEdit@@UAEXXZ

// FUNCTION: STATUS 0x1000fd20 SYMBOL
// ?ProcessMessage@CEdit@@UAEKPAHKKK@Z

// FUNCTION: STATUS 0x1000fef0 SYMBOL
// ?FindMarker@@YIPBDPBD0@Z

// FUNCTION: STATUS 0x1000ffb0 SYMBOL
// ??0LOCALIZED_PATH@@QAE@PBD00@Z

// FUNCTION: STATUS 0x10010090 SYMBOL
// ?ResolveIni@LOCALIZED_PATH@@QAEXPAD@Z

// FUNCTION: STATUS 0x10010210 SYMBOL
// ?ResolveHashString@LOCALIZED_PATH@@QAEXPADPBD@Z

// FUNCTION: STATUS 0x10010240 SYMBOL
// ?ResolveAt@LOCALIZED_PATH@@QAEXPBDPAD@Z

// FUNCTION: STATUS 0x100104b0 SYMBOL
// ?GetKey@LOCALIZED_PATH@@QAEXPBD0PAD@Z

// FUNCTION: STATUS 0x100105c0 SYMBOL
// ?GetString@LOCALIZED_PATH@@QAEPADPBD0@Z

// FUNCTION: STATUS 0x100106e0 SYMBOL
// ?GetText@LOCALIZED_PATH@@QAEXPBD0PAD@Z

// FUNCTION: STATUS 0x10010840 SYMBOL
// ?GetText@LOCALIZED_PATH@@QAEXPAD@Z

// FUNCTION: STATUS 0x100108d0 SYMBOL
// ?GetRectKey@LOCALIZED_PATH@@QAEXPBD0PAHMM@Z

// FUNCTION: STATUS 0x10010a40 SYMBOL
// ?GetRect@LOCALIZED_PATH@@QAEXPBD0PAUtagRECT@@@Z

// FUNCTION: STATUS 0x10010b90 SYMBOL
// ?GetRectEx@LOCALIZED_PATH@@QAEXPBD0PAUtagRECT@@MM@Z

// FUNCTION: STATUS 0x10010d30 SYMBOL
// ?GetRectWithText@LOCALIZED_PATH@@QAEXPBD0PAUtagRECT@@PAD@Z

// FUNCTION: STATUS 0x10010e90 SYMBOL
// ?GetPair@LOCALIZED_PATH@@QAEHPBD0PAH@Z

// FUNCTION: STATUS 0x10010fb0 SYMBOL
// ?GetPairScaled@LOCALIZED_PATH@@QAEXPBD0PAHMM@Z

// FUNCTION: STATUS 0x100110f0 SYMBOL
// ??0UI_2D@@QAE@PAVVAPI@@PAX@Z

// FUNCTION: STATUS 0x10011190 SYMBOL
// ?ReleaseWidgets@UI_2D@@QAEXXZ

// FUNCTION: STATUS 0x100111f0 SYMBOL
// ?SetViewport@UI_2D@@QAEXHH@Z

// FUNCTION: STATUS 0x10011210 SYMBOL
// ?CreateButton@UI_2D@@QAEPAVCButton@@HPAUtagRECT@@HHP6IXPAXK@ZK@Z

// FUNCTION: STATUS 0x10011300 SYMBOL
// ?CreateTextPanel@UI_2D@@QAEPAVCEdit@@HPAUtagRECT@@PAVFONT@@PBDHHP6IXPAXK@ZK@Z

// FUNCTION: STATUS 0x10011400 SYMBOL
// ?CreateCustomControl@UI_2D@@QAEPAVCScroll@@KPAUtagRECT@@HHH@Z

// FUNCTION: STATUS 0x100114f0 SYMBOL
// ?SelectWidget@UI_2D@@QAEHPAVCControl@@@Z

// FUNCTION: STATUS 0x10011550 SYMBOL
// ?Reset@UI_2D@@QAEHXZ

// FUNCTION: STATUS 0x100115b0 SYMBOL
// ?SetModal@UI_2D@@QAEHH@Z

// FUNCTION: STATUS 0x10011670 SYMBOL
// ?ProcessEvent@UI_2D@@QAEHPAUtagPOINT@@HHH@Z

// FUNCTION: STATUS 0x10011ab0 SYMBOL
// ?BlendSurfaces@FONT@@QAEXHH@Z

// FUNCTION: STATUS 0x10011d50 SYMBOL
// ?ClipBlit@FONT@@QAEXHPAUtagRECT@@0@Z

// FUNCTION: STATUS 0x10011e90 SYMBOL
// ??0FONT@@QAE@PAVVAPI@@PAVAPI2D@@@Z

// FUNCTION: STATUS 0x10011fa0 SYMBOL
// ??1FONT@@QAE@XZ

// FUNCTION: STATUS 0x10012020 SYMBOL
// ?GetFont@FONT@@QAEHPADH@Z

// FUNCTION: STATUS 0x10012280 SYMBOL
// ?STATUS_DrawText@@YAJPAVFONT@@PADHHHHHHK1ZZ

// FUNCTION: STATUS 0x10012680 SYMBOL
// ?MeasureText@FONT@@QAEPAHPADHHPBDPAH2@Z

// FUNCTION: STATUS 0x10012740 SYMBOL
// ?GetFontId@FONT@@QAEHPBDH@Z

// FUNCTION: STATUS 0x10012760 SYMBOL
// ?MeasureFont@FONT@@QAEPAHHPBDPAH1@Z

// FUNCTION: STATUS 0x10012810 SYMBOL
// ??1CScroll@@QAE@XZ

// FUNCTION: STATUS 0x10012830 SYMBOL
// ??0CScroll@@QAE@XZ

// FUNCTION: STATUS 0x10012850 SYMBOL
// ?Setup@CScroll@@QAEHKPAUtagRECT@@KKK@Z

// FUNCTION: STATUS 0x100128e0 SYMBOL
// ?SetEnabled@CScroll@@UAEXK@Z

// FUNCTION: STATUS 0x100128f0 SYMBOL
// ?UpdateThumb@CScroll@@QAEXXZ

// FUNCTION: STATUS 0x10012a10 SYMBOL
// ?SetPageSize@CScroll@@QAEXH@Z

// FUNCTION: STATUS 0x10012a30 SYMBOL
// ?SetPos@CScroll@@QAEXH@Z

// FUNCTION: STATUS 0x10012ab0 SYMBOL
// ?SetRange@CScroll@@QAEXHHH@Z

// FUNCTION: STATUS 0x10012b10 SYMBOL
// ?ProcessMessage@CScroll@@UAEKPAHKKK@Z

// FUNCTION: STATUS 0x10012b20 SYMBOL
// ?RegisterApi2D@@YIXPAVAPI2D@@@Z

// FUNCTION: STATUS 0x10012b40 SYMBOL
// ?SetCurrentSurface@@YIXK@Z

// FUNCTION: STATUS 0x10012b50 SYMBOL
// ?SetRenderScale@@YGXMM@Z

// FUNCTION: STATUS 0x10012b70 SYMBOL
// ?STATUS_FileExists@@YIHPBD@Z

// FUNCTION: STATUS 0x10012ba0 SYMBOL
// ?STATUS_ScaleRect@@YIXPAUtagRECT@@@Z

// FUNCTION: STATUS 0x10012bf0 SYMBOL
// ?GetCursorPoint@@YIHPAUtagPOINT@@@Z

// FUNCTION: STATUS 0x10012c00 SYMBOL
// ?ReleaseSurfaces@@YIXXZ

// FUNCTION: STATUS 0x10012c60 SYMBOL
// ?CreateSurface@@YIKPAUtagRECT@@@Z

// FUNCTION: STATUS 0x10012c90 SYMBOL
// ?LoadTextureName@@YIHPBD0@Z

// FUNCTION: STATUS 0x10012d40 SYMBOL
// ?LoadCachedImage@@YIHPBD0@Z

// FUNCTION: STATUS 0x10012e90 SYMBOL
// ?LoadTextFromFile@@YIXPADPAXI@Z

// FUNCTION: STATUS 0x10012ee0 SYMBOL
// ?STATUS_CutToken@@YIPADPBDPAD0@Z

// FUNCTION: STATUS 0x10012f40 SYMBOL
// ?ClipScreenRects@@YIXPAUtagRECT@@0@Z

// FUNCTION: STATUS 0x10013090 SYMBOL
// ?ClipRects@@YIXPAUtagRECT@@00@Z

// FUNCTION: STATUS 0x10013210 SYMBOL
// ?DrawImageRect@@YIHHHHH@Z

// FUNCTION: STATUS 0x100132a0 SYMBOL
// ?BlitImageAuto@@YIHHHHHH@Z

// FUNCTION: STATUS 0x10013330 SYMBOL
// ?BlitImageRect@@YIHHHPAUtagRECT@@H@Z

// FUNCTION: STATUS 0x10013390 SYMBOL
// ?BlitImage@@YIHKHPAUtagRECT@@HHH@Z

// FUNCTION: STATUS 0x10013400 SYMBOL
// ?BlitRect@@YIHHHPAUtagRECT@@KKK@Z

// FUNCTION: STATUS 0x100134a0 SYMBOL
// ?DrawImageRaw@@YIXHHPAUtagRECT@@0H@Z

// FUNCTION: STATUS 0x100134e0 SYMBOL
// ??0STATUS_UI_MANAGER@@QAE@XZ

// FUNCTION: STATUS 0x10013500 SYMBOL
// ?Scroll_Tovar@CSChest@@SIXPAVCScroll@@PAD@Z

// FUNCTION: STATUS 0x10013510 SYMBOL
// ?Add@STATUS_UI_MANAGER@@QAEXPAVUI_PANEL@@@Z

// FUNCTION: STATUS 0x10013590 SYMBOL
// ?Remove@STATUS_UI_MANAGER@@QAEXPAVUI_PANEL@@@Z

// FUNCTION: STATUS 0x10013610 SYMBOL
// ?Realize@STATUS_UI_MANAGER@@QAEKXZ

// FUNCTION: STATUS 0x100136f0 SYMBOL
// ?Execute@STATUS_UI_MANAGER@@QAEKK@Z

// FUNCTION: STATUS 0x100137c0 SYMBOL
// ?Broadcast@STATUS_UI_MANAGER@@QAEKK@Z

// FUNCTION: STATUS 0x10013800 SYMBOL
// ?BringToFront@STATUS_UI_MANAGER@@QAEXH@Z

// FUNCTION: STATUS 0x10013870 SYMBOL
// ?Dispatch@STATUS_UI_MANAGER@@QAEKKKK@Z

// LIBRARY: STATUS 0x100141cb SYMBOL
// _srand

// Module vtables.
// VTABLE: STATUS 0x1001d120
class Entity {};

// VTABLE: STATUS 0x1001d144
class IDF {};

// VTABLE: STATUS 0x1001d2f8
class CLogBook {};

// VTABLE: STATUS 0x1001d45c
class STATUS {};

// VTABLE: STATUS 0x1001d798
class CSChest {};

// VTABLE: STATUS 0x1001da3c
class CSGoods {};

// VTABLE: STATUS 0x1001dc34
class CSShip {};

// VTABLE: STATUS 0x1001dec0
class CSStuff {};

// VTABLE: STATUS 0x1001dee8
class CControl {};

// VTABLE: STATUS 0x1001df08
class CButton {};

// VTABLE: STATUS 0x1001df28
class CEdit {};

// VTABLE: STATUS 0x1001df48
class CScroll {};

// Library (CRT) functions after the module code range.
// LIBRARY: STATUS 0x10013aa0 SYMBOL
// ??3@YAXPAX@Z

// LIBRARY: STATUS 0x10013aab SYMBOL
// __fpmath

// LIBRARY: STATUS 0x10013ac2 SYMBOL
// nullsub_5

// LIBRARY: STATUS 0x10013ac3 SYMBOL
// __cfltcvt_init

// LIBRARY: STATUS 0x10013afb SYMBOL
// _free

// LIBRARY: STATUS 0x10013b2a SYMBOL
// _malloc

// LIBRARY: STATUS 0x10013b3c SYMBOL
// __nh_malloc

// LIBRARY: STATUS 0x10013b68 SYMBOL
// __heap_alloc

// LIBRARY: STATUS 0x10013b9e SYMBOL
// ??1type_info@@UAE@XZ

// LIBRARY: STATUS 0x10013bb3 SYMBOL
// ??_Gtype_info@@UAEPAXI@Z

// LIBRARY: STATUS 0x10013bcf SYMBOL
// _sprintf

// LIBRARY: STATUS 0x10013c21 SYMBOL
// ??2@YAPAXI@Z

// LIBRARY: STATUS 0x10013c2f SYMBOL
// ?_JumpToContinuation@@YGXPAXPAUEHRegistrationNode@@@Z

// LIBRARY: STATUS 0x10013c5c SYMBOL
// sub_10013C5C

// LIBRARY: STATUS 0x10013c63 SYMBOL
// sub_10013C63

// LIBRARY: STATUS 0x10013c6a SYMBOL
// sub_10013C6A

// LIBRARY: STATUS 0x10013c71 SYMBOL
// ?_UnwindNestedFrames@@YGXPAUEHRegistrationNode@@PAUEHExceptionRecord@@@Z

// LIBRARY: STATUS 0x10013cc0 SYMBOL
// ___CxxFrameHandler

// LIBRARY: STATUS 0x10013cf6 SYMBOL
// ?_CallCatchBlock2@@YAPAXPAUEHRegistrationNode@@PBU_s_FuncInfo@@PAXHK@Z

// LIBRARY: STATUS 0x10013d4a SYMBOL
// ?CatchGuardHandler@@YA?AW4_EXCEPTION_DISPOSITION@@PAUEHExceptionRecord@@PAUCatchGuardRN@@PAX2@Z

// LIBRARY: STATUS 0x10013d6f SYMBOL
// ?_CallSETranslator@@YAHPAUEHExceptionRecord@@PAUEHRegistrationNode@@PAX2PBU_s_FuncInfo@@H1@Z

// LIBRARY: STATUS 0x10013e23 SYMBOL
// ?TranslatorGuardHandler@@YA?AW4_EXCEPTION_DISPOSITION@@PAUEHExceptionRecord@@PAUTranslatorGuardRN@@PAX2@Z

// LIBRARY: STATUS 0x10013e98 SYMBOL
// ?_GetRangeOfTrysToCheck@@YAPBU_s_TryBlockMapEntry@@PBU_s_FuncInfo@@HHPAI1@Z

// LIBRARY: STATUS 0x10013f14 SYMBOL
// __global_unwind2

// LIBRARY: STATUS 0x10013f34 SYMBOL
// __unwind_handler

// LIBRARY: STATUS 0x10013f56 SYMBOL
// __local_unwind2

// LIBRARY: STATUS 0x10013fbe SYMBOL
// __abnormal_termination

// LIBRARY: STATUS 0x10013fe1 SYMBOL
// __NLG_Notify1

// LIBRARY: STATUS 0x10013fea SYMBOL
// __NLG_Notify

// LIBRARY: STATUS 0x10014002 SYMBOL
// __CxxThrowException@8

// LIBRARY: STATUS 0x10014040 SYMBOL
// _strncpy

// LIBRARY: STATUS 0x10014140 SYMBOL
// __chkstk

// LIBRARY: STATUS 0x10014170 SYMBOL
// __ftol

// LIBRARY: STATUS 0x10014197 SYMBOL
// _sscanf

// LIBRARY: STATUS 0x100141d5 SYMBOL
// _rand

// LIBRARY: STATUS 0x100141f3 SYMBOL
// __onexit

// LIBRARY: STATUS 0x10014260 SYMBOL
// _atexit

// LIBRARY: STATUS 0x10014272 SYMBOL
// ___onexitinit

// LIBRARY: STATUS 0x100142b0 SYMBOL
// found_bx

// LIBRARY: STATUS 0x100142c0 SYMBOL
// _strchr

// LIBRARY: STATUS 0x10014380 SYMBOL
// _strncat

// LIBRARY: STATUS 0x100144a3 SYMBOL
// _vsprintf

// LIBRARY: STATUS 0x100144f4 SYMBOL
// _fclose

// LIBRARY: STATUS 0x1001454a SYMBOL
// __fsopen

// LIBRARY: STATUS 0x1001456a SYMBOL
// _fopen

// LIBRARY: STATUS 0x1001457d SYMBOL
// _fread

// LIBRARY: STATUS 0x10014665 SYMBOL
// __CRT_INIT@12

// LIBRARY: STATUS 0x1001471d SYMBOL
// __DllMainCRTStartup@12

// LIBRARY: STATUS 0x100147ba SYMBOL
// __amsg_exit

// LIBRARY: STATUS 0x100147ed SYMBOL
// __setdefaultprecision

// LIBRARY: STATUS 0x100147ff SYMBOL
// __ms_p5_test_fdiv

// LIBRARY: STATUS 0x1001483d SYMBOL
// __ms_p5_mp_test_fdiv

// LIBRARY: STATUS 0x10014866 SYMBOL
// __forcdecpt

// LIBRARY: STATUS 0x100148c0 SYMBOL
// __cropzeros

// LIBRARY: STATUS 0x1001490e SYMBOL
// __positive

// LIBRARY: STATUS 0x10014926 SYMBOL
// __fassign

// LIBRARY: STATUS 0x10014964 SYMBOL
// __cftoe

// LIBRARY: STATUS 0x10014a68 SYMBOL
// __cftof

// LIBRARY: STATUS 0x10014b46 SYMBOL
// __cftog

// LIBRARY: STATUS 0x10014be1 SYMBOL
// __cftoe_g

// LIBRARY: STATUS 0x10014c08 SYMBOL
// __cftof_g

// LIBRARY: STATUS 0x10014c2b SYMBOL
// __cfltcvt

// LIBRARY: STATUS 0x10014c7c SYMBOL
// __shift

// LIBRARY: STATUS 0x10014ca1 SYMBOL
// __heap_init

// LIBRARY: STATUS 0x10014cdd SYMBOL
// __heap_term

// LIBRARY: STATUS 0x10014d52 SYMBOL
// ___sbh_heap_init

// LIBRARY: STATUS 0x10014d90 SYMBOL
// ___sbh_find_block

// LIBRARY: STATUS 0x10014dbb SYMBOL
// ___sbh_free_block

// LIBRARY: STATUS 0x100150e6 SYMBOL
// ___sbh_alloc_block

// LIBRARY: STATUS 0x100153ef SYMBOL
// ___sbh_alloc_new_region

// LIBRARY: STATUS 0x100154a0 SYMBOL
// ___sbh_alloc_new_group

// LIBRARY: STATUS 0x1001559b SYMBOL
// ___sbh_resize_block

// LIBRARY: STATUS 0x10015891 SYMBOL
// __callnewh

// LIBRARY: STATUS 0x100158ac SYMBOL
// __isctype

// LIBRARY: STATUS 0x10015930 SYMBOL
// __allmul

// LIBRARY: STATUS 0x10015970 SYMBOL
// _strlen

// LIBRARY: STATUS 0x100159f0 SYMBOL
// _strcmp

// LIBRARY: STATUS 0x10015a74 SYMBOL
// __flsbuf

// LIBRARY: STATUS 0x10015b89 SYMBOL
// __output

// LIBRARY: STATUS 0x100162ca SYMBOL
// _write_char

// LIBRARY: STATUS 0x100162ff SYMBOL
// _write_multi_char

// LIBRARY: STATUS 0x10016330 SYMBOL
// _write_string

// LIBRARY: STATUS 0x10016368 SYMBOL
// _get_int_arg

// LIBRARY: STATUS 0x10016375 SYMBOL
// _get_int64_arg

// LIBRARY: STATUS 0x10016385 SYMBOL
// _get_short_arg

// LIBRARY: STATUS 0x10016393 SYMBOL
// ___InternalCxxFrameHandler

// LIBRARY: STATUS 0x1001642e SYMBOL
// ?FindHandler@@YAXPAUEHExceptionRecord@@PAUEHRegistrationNode@@PAU_CONTEXT@@PAXPBU_s_FuncInfo@@EH1@Z

// LIBRARY: STATUS 0x100165d5 SYMBOL
// ?FindHandlerForForeignException@@YAXPAUEHExceptionRecord@@PAUEHRegistrationNode@@PAU_CONTEXT@@PAXPBU_s_FuncInfo@@HH1@Z

// LIBRARY: STATUS 0x1001667d SYMBOL
// ?TypeMatch@@YAHPBU_s_HandlerType@@PBU_s_CatchableType@@PBU_s_ThrowInfo@@@Z

// LIBRARY: STATUS 0x100166da SYMBOL
// ___FrameUnwindToState

// LIBRARY: STATUS 0x10016778 SYMBOL
// unknown_libname_2

// LIBRARY: STATUS 0x1001678e SYMBOL
// ?CatchIt@@YAXPAUEHExceptionRecord@@PAUEHRegistrationNode@@PAU_CONTEXT@@PAXPBU_s_FuncInfo@@PBU_s_HandlerType@@PBU_s_CatchableType@@PBU_s_TryBlockMapEntry@@H1E@Z

// LIBRARY: STATUS 0x10016809 SYMBOL
// ?CallCatchBlock@@YAPAXPAUEHExceptionRecord@@PAUEHRegistrationNode@@PAU_CONTEXT@@PBU_s_FuncInfo@@PAXHK@Z

// LIBRARY: STATUS 0x100168cf SYMBOL
// 

// LIBRARY: STATUS 0x10016915 SYMBOL
// ?ExFilterRethrow@@YAHPAU_EXCEPTION_POINTERS@@@Z

// LIBRARY: STATUS 0x1001693f SYMBOL
// ?BuildCatchObject@@YAXPAUEHExceptionRecord@@PAUEHRegistrationNode@@PBU_s_HandlerType@@PBU_s_CatchableType@@@Z

// LIBRARY: STATUS 0x10016b03 SYMBOL
// unknown_libname_3

// LIBRARY: STATUS 0x10016b6a SYMBOL
// ?AdjustPointer@@YAPAXPAXABUPMD@@@Z

// LIBRARY: STATUS 0x10016b90 SYMBOL
// __CallSettingFrame@12

// LIBRARY: STATUS 0x10016bdc SYMBOL
// sub_10016BDC

// LIBRARY: STATUS 0x10016c32 SYMBOL
// sub_10016C32

// LIBRARY: STATUS 0x10016c88 SYMBOL
// ?__CxxUnhandledExceptionFilter@@YGJPAU_EXCEPTION_POINTERS@@@Z

// LIBRARY: STATUS 0x10016cce SYMBOL
// sub_10016CCE

// LIBRARY: STATUS 0x10016cdf SYMBOL
// sub_10016CDF

// LIBRARY: STATUS 0x10016cec SYMBOL
// __input

// LIBRARY: STATUS 0x10017711 SYMBOL
// __hextodec

// LIBRARY: STATUS 0x10017748 SYMBOL
// _fgetc

// LIBRARY: STATUS 0x10017762 SYMBOL
// __un_inc

// LIBRARY: STATUS 0x10017779 SYMBOL
// __whiteout

// LIBRARY: STATUS 0x1001779d SYMBOL
// _realloc

// LIBRARY: STATUS 0x100178bd SYMBOL
// __cinit

// LIBRARY: STATUS 0x100178ea SYMBOL
// __exit

// LIBRARY: STATUS 0x100178fb SYMBOL
// __cexit

// LIBRARY: STATUS 0x1001790a SYMBOL
// _doexit

// LIBRARY: STATUS 0x100179a3 SYMBOL
// __initterm

// LIBRARY: STATUS 0x100179bd SYMBOL
// __msize

// LIBRARY: STATUS 0x100179e6 SYMBOL
// __close

// LIBRARY: STATUS 0x10017a99 SYMBOL
// __freebuf

// LIBRARY: STATUS 0x10017ac4 SYMBOL
// _fflush

// LIBRARY: STATUS 0x10017aff SYMBOL
// __flush

// LIBRARY: STATUS 0x10017b5b SYMBOL
// sub_10017B5B

// LIBRARY: STATUS 0x10017b64 SYMBOL
// _flsall

// LIBRARY: STATUS 0x10017bd1 SYMBOL
// __openfile

// LIBRARY: STATUS 0x10017d41 SYMBOL
// __getstream

// LIBRARY: STATUS 0x10017db9 SYMBOL
// __filbuf

// LIBRARY: STATUS 0x10017e92 SYMBOL
// __read

// LIBRARY: STATUS 0x10018090 SYMBOL
// _memcpy

// LIBRARY: STATUS 0x100183c5 SYMBOL
// __write

// LIBRARY: STATUS 0x10018572 SYMBOL
// __ioinit

// LIBRARY: STATUS 0x1001871d SYMBOL
// __ioterm

// LIBRARY: STATUS 0x10018740 SYMBOL
// __setenvp

// LIBRARY: STATUS 0x100187f9 SYMBOL
// __setargv

// LIBRARY: STATUS 0x10018892 SYMBOL
// _parse_cmdline

// LIBRARY: STATUS 0x10018a46 SYMBOL
// ___crtGetEnvironmentStringsA

// LIBRARY: STATUS 0x10018b78 SYMBOL
// _DllMain@12

// LIBRARY: STATUS 0x10018b98 SYMBOL
// __FF_MSGBANNER

// LIBRARY: STATUS 0x10018bd1 SYMBOL
// __NMSG_WRITE

// LIBRARY: STATUS 0x10018d24 SYMBOL
// __control87

// LIBRARY: STATUS 0x10018d59 SYMBOL
// __controlfp

// LIBRARY: STATUS 0x10018d6f SYMBOL
// __abstract_cw

// LIBRARY: STATUS 0x10018e01 SYMBOL
// __hw_cw

// LIBRARY: STATUS 0x10018e8a SYMBOL
// _tolower

// LIBRARY: STATUS 0x10018f55 SYMBOL
// __ZeroTail

// LIBRARY: STATUS 0x10018f9e SYMBOL
// __IncMan

// LIBRARY: STATUS 0x10018ff4 SYMBOL
// __RoundMan

// LIBRARY: STATUS 0x10019080 SYMBOL
// __CopyMan

// LIBRARY: STATUS 0x1001909b SYMBOL
// __FillZeroMan

// LIBRARY: STATUS 0x100190a7 SYMBOL
// __IsZeroMan

// LIBRARY: STATUS 0x100190c2 SYMBOL
// __ShrMan

// LIBRARY: STATUS 0x1001914f SYMBOL
// __ld12cvt

// LIBRARY: STATUS 0x100192bb SYMBOL
// sub_100192BB

// LIBRARY: STATUS 0x100192d1 SYMBOL
// sub_100192D1

// LIBRARY: STATUS 0x100192e7 SYMBOL
// sub_100192E7

// LIBRARY: STATUS 0x10019314 SYMBOL
// sub_10019314

// LIBRARY: STATUS 0x10019350 SYMBOL
// _strcpy

// LIBRARY: STATUS 0x10019360 SYMBOL
// _strcat

// LIBRARY: STATUS 0x10019440 SYMBOL
// __fptostr

// LIBRARY: STATUS 0x100194b7 SYMBOL
// __fltout

// LIBRARY: STATUS 0x1001951b SYMBOL
// ___dtold

// LIBRARY: STATUS 0x100195e0 SYMBOL
// _memset

// LIBRARY: STATUS 0x10019640 SYMBOL
// _memcpy_0

// LIBRARY: STATUS 0x10019975 SYMBOL
// __fptrap

// LIBRARY: STATUS 0x1001997c SYMBOL
// sub_1001997C

// LIBRARY: STATUS 0x1001997e SYMBOL
// ___crtGetStringTypeA

// LIBRARY: STATUS 0x10019ac7 SYMBOL
// ___strgtold12

// LIBRARY: STATUS 0x10019f98 SYMBOL
// __lseek

// LIBRARY: STATUS 0x1001a032 SYMBOL
// __getbuf

// LIBRARY: STATUS 0x1001a076 SYMBOL
// __isatty

// LIBRARY: STATUS 0x1001a09c SYMBOL
// ___initstdio

// LIBRARY: STATUS 0x1001a141 SYMBOL
// ___endstdio

// LIBRARY: STATUS 0x1001a155 SYMBOL
// _wctomb

// LIBRARY: STATUS 0x1001a1c0 SYMBOL
// __aulldiv

// LIBRARY: STATUS 0x1001a230 SYMBOL
// __aullrem

// LIBRARY: STATUS 0x1001a2a5 SYMBOL
// ?_ValidateRead@@YAHPBXI@Z

// LIBRARY: STATUS 0x1001a2c1 SYMBOL
// ?_ValidateWrite@@YAHPAXI@Z

// LIBRARY: STATUS 0x1001a2dd SYMBOL
// ?_ValidateExecute@@YAHP6GHXZ@Z

// LIBRARY: STATUS 0x1001a300 SYMBOL
// __except_handler3

// LIBRARY: STATUS 0x1001a3bd SYMBOL
// __seh_longjmp_unwind@4

// LIBRARY: STATUS 0x1001a3d8 SYMBOL
// _abort

// LIBRARY: STATUS 0x1001a3ef SYMBOL
// _mbtowc

// LIBRARY: STATUS 0x1001a4b7 SYMBOL
// _isspace

// LIBRARY: STATUS 0x1001a4e0 SYMBOL
// __allshl

// LIBRARY: STATUS 0x1001a4ff SYMBOL
// _ungetc

// LIBRARY: STATUS 0x1001a56d SYMBOL
// __dosmaperr

// LIBRARY: STATUS 0x1001a5d4 SYMBOL
// __alloc_osfhnd

// LIBRARY: STATUS 0x1001a669 SYMBOL
// __set_osfhnd

// LIBRARY: STATUS 0x1001a6e0 SYMBOL
// __free_osfhnd

// LIBRARY: STATUS 0x1001a75a SYMBOL
// __get_osfhandle

// LIBRARY: STATUS 0x1001a797 SYMBOL
// __commit

// LIBRARY: STATUS 0x1001a7ee SYMBOL
// __sopen

// LIBRARY: STATUS 0x1001aaa7 SYMBOL
// __setmbcp

// LIBRARY: STATUS 0x1001ac40 SYMBOL
// _getSystemCP

// LIBRARY: STATUS 0x1001ac8a SYMBOL
// _CPtoLCID

// LIBRARY: STATUS 0x1001acbd SYMBOL
// _setSBCS

// LIBRARY: STATUS 0x1001ace6 SYMBOL
// _setSBUpLow

// LIBRARY: STATUS 0x1001ae6b SYMBOL
// ___initmbctable

// LIBRARY: STATUS 0x1001ae87 SYMBOL
// ___crtMessageBoxA

// LIBRARY: STATUS 0x1001af10 SYMBOL
// ___crtLCMapStringA

// LIBRARY: STATUS 0x1001b134 SYMBOL
// _strncnt

// LIBRARY: STATUS 0x1001b15f SYMBOL
// ___addl

// LIBRARY: STATUS 0x1001b180 SYMBOL
// ___add_12

// LIBRARY: STATUS 0x1001b1de SYMBOL
// ___shl_12

// LIBRARY: STATUS 0x1001b20c SYMBOL
// ___shr_12

// LIBRARY: STATUS 0x1001b239 SYMBOL
// ___mtold12

// LIBRARY: STATUS 0x1001b300 SYMBOL
// _$I10_OUTPUT

// LIBRARY: STATUS 0x1001b593 SYMBOL
// ___ld12mul

// LIBRARY: STATUS 0x1001b7b3 SYMBOL
// ___multtenpow12

// LIBRARY: STATUS 0x1001b82f SYMBOL
// _calloc

// LIBRARY: STATUS 0x1001b8ac SYMBOL
// __fcloseall

// LIBRARY: STATUS 0x1001b904 SYMBOL
// _raise

// LIBRARY: STATUS 0x1001ba31 SYMBOL
// _siglookup

// LIBRARY: STATUS 0x1001ba76 SYMBOL
// __chsize

// LIBRARY: STATUS 0x1001bbbc SYMBOL
// __setmode

// LIBRARY: STATUS 0x1001bc40 SYMBOL
// RtlUnwind

// LIBRARY: STATUS 0x1001bc50 SYMBOL
// __strcmpi

// LIBRARY: STATUS 0x1001bcdc SYMBOL
// __strlwr

// Address-only catalogue marker for the 0x1000e11c switch byte table (data
// inside CSStuff::ProcessMessage's compiler-emitted extent).  Keep unnamed and
// last so reccmp does not treat it as a separate function start.
// LIBRARY: STATUS 0x1000e11c SYMBOL
