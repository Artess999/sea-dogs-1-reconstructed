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
// UNCOVERED: 0x100010a3 is alignment padding before STATUS_IDF scalar deleting
// destructor (0x100010b0).
// UNCOVERED: 0x1000ed0c is alignment padding before CControl::SetTitle (0x1000ed10).
// UNCOVERED: 0x100142a1 is alignment padding in the CRT region before found_bx
// (0x100142b0); 0x1001bd7a is alignment padding before the CRT SEH helper
// 0x1001bd80.  Weak structural starts 0x1000fca0 and 0x100162aa/0x10019f68 are
// table/CRT bytes, not game code. 0x100043c0 is the matching _atexit
// destructor thunk for g_ui (mov ecx, offset g_ui; jmp CRT nullsub).

// Module strings and data (reference addresses, generated from the source declarations).
// GLOBAL: STATUS 0x1001d14c
char g_strLogCLogBookInit[17];
// GLOBAL: STATUS 0x1001d160
char g_strLogCLogBookStart[18];
// GLOBAL: STATUS 0x1001d174
char g_strLogCLogBookSetCurrentQuest[39];
// GLOBAL: STATUS 0x1001d19c
char g_strLogCLogBookLoadFile[35];
// GLOBAL: STATUS 0x1001d1c0
char g_strLogCLogBookListPages[29];
// GLOBAL: STATUS 0x1001d1e0
char g_strLogCLogBookRealize[20];
// GLOBAL: STATUS 0x1001d1f4
char g_strLogCLogBookExecute[20];
// GLOBAL: STATUS 0x1001d208
char g_strLogCLogBookProcessMessage_0[40];
// GLOBAL: STATUS 0x1001d230
char g_strLogCLogBookProcessMessage[63];
// GLOBAL: STATUS 0x1001d270
char g_strLogCLogBookNewPage[30];
// GLOBAL: STATUS 0x1001d290
char g_strLogCLogBookButtonCallback[49];
// GLOBAL: STATUS 0x1001d2c4
char g_strLogCLogBookEditHelpCallback[49];
// GLOBAL: STATUS 0x1001d32c
char g_strLogStatusInit[32];
// GLOBAL: STATUS 0x1001d34c
char g_strLogStatusExecute[33];
// GLOBAL: STATUS 0x1001d370
char g_strLogStatusGetPlayer[20];
// GLOBAL: STATUS 0x1001d384
char g_strLogStatusGetIslandInfo[25];
// GLOBAL: STATUS 0x1001d3a0
char g_strLogStatusFillPartyList[25];
// GLOBAL: STATUS 0x1001d3bc
char g_strLogStatusRealize[53];
// GLOBAL: STATUS 0x1001d3f4
char g_strLogStatusProcessMessage[38];
// GLOBAL: STATUS 0x1001d41c
char g_strLogStatusProcessMessage_0[61];
// GLOBAL: STATUS 0x1001d4a4
char g_strLogCSChestConstructor[19];
// GLOBAL: STATUS 0x1001d4b8
char g_strLogCSChestDestructor[20];
// GLOBAL: STATUS 0x1001d4cc
char g_strLogCSChestInit[21];
// GLOBAL: STATUS 0x1001d4e4
char g_strLogCSChestStart[22];
// GLOBAL: STATUS 0x1001d4fc
char g_strLogCSChestStop[21];
// GLOBAL: STATUS 0x1001d514
char g_strLogCSChestRealize[24];
// GLOBAL: STATUS 0x1001d52c
char g_strLogCSChestExecute[39];
// GLOBAL: STATUS 0x1001d554
char g_strLogCSChestDrawInventory[30];
// GLOBAL: STATUS 0x1001d574
char g_strLogCSChestProcessMessage_0[44];
// GLOBAL: STATUS 0x1001d5a0
char g_strLogCSChestProcessMessage[67];
// GLOBAL: STATUS 0x1001d5e4
char g_strLogCSChestButtonCallback[53];
// GLOBAL: STATUS 0x1001d61c
char g_strLogCSChestEditHelpCallback[53];
// GLOBAL: STATUS 0x1001d654
char g_strLogCSChestEditLetterCallback[55];
// GLOBAL: STATUS 0x1001d68c
char g_strLogCSChestNewInventorySelect[47];
// GLOBAL: STATUS 0x1001d6bc
char g_strSprintf[8];
// GLOBAL: STATUS 0x1001d6c4
char g_strLogLoadTextFromFile[41];
// GLOBAL: STATUS 0x1001d6f0
char g_strLogEditInvTextSetText[28];
// GLOBAL: STATUS 0x1001d70c
char g_strLogEditInvTextClearCursor[27];
// GLOBAL: STATUS 0x1001d728
char g_strLogCSChestEditInventoryCallback[58];
// GLOBAL: STATUS 0x1001d764
char g_strLogCSChestScrollTovar[51];
// GLOBAL: STATUS 0x1001d7c4
char g_strLogCSGoodsConstructor[19];
// GLOBAL: STATUS 0x1001d7d8
char g_strLogCSGoodsDestructor[20];
// GLOBAL: STATUS 0x1001d7ec
char g_strLogCSGoodsInit[21];
// GLOBAL: STATUS 0x1001d804
char g_strLogCSGoodsStart[22];
// GLOBAL: STATUS 0x1001d81c
char g_strLogCSGoodsRealize[24];
// GLOBAL: STATUS 0x1001d834
char g_strLogCSGoodsCalculateVirtualWeight[39];
// GLOBAL: STATUS 0x1001d85c
char g_strLogCSGoodsDrawTovars[27];
// GLOBAL: STATUS 0x1001d878
char g_strLogCSGoodsExecute[39];
// GLOBAL: STATUS 0x1001d8a0
char g_strLogCSGoodsProcessMessage_0[44];
// GLOBAL: STATUS 0x1001d8cc
char g_strLogCSGoodsProcessMessage[67];
// GLOBAL: STATUS 0x1001d910
char g_strLogCSGoodsButtonCallback[53];
// GLOBAL: STATUS 0x1001d948
char g_strLogCSGoodsEditHelpCallback[53];
// GLOBAL: STATUS 0x1001d980
char g_strLogCSGoodsScrollTovar[51];
// GLOBAL: STATUS 0x1001d9b4
char g_strLogCSGoodsNewTovarSelect[44];
// GLOBAL: STATUS 0x1001d9e0
char g_strLogCSGoodsIsDrawTovars[29];
// GLOBAL: STATUS 0x1001da00
char g_strLogCSGoodsEditShipTovarCallback[58];
// GLOBAL: STATUS 0x1001da64
char g_strLogCSShipConstructor[17];
// GLOBAL: STATUS 0x1001da78
char g_strLogCSShipDestructor[18];
// GLOBAL: STATUS 0x1001da8c
char g_strLogCSShipInit[20];
// GLOBAL: STATUS 0x1001daa0
char g_strLogCSShipStop[20];
// GLOBAL: STATUS 0x1001dab4
char g_strLogCSShipStart[21];
// GLOBAL: STATUS 0x1001dacc
char g_strLogCSShipDrawInfo[24];
// GLOBAL: STATUS 0x1001dae4
char g_strLogCSShipRealize[23];
// GLOBAL: STATUS 0x1001dafc
char g_strLogCSShipExecute[38];
// GLOBAL: STATUS 0x1001db24
char g_strLogCSShipProcessMessage_0[43];
// GLOBAL: STATUS 0x1001db50
char g_strLogCSShipProcessMessage[66];
// GLOBAL: STATUS 0x1001db94
char g_strLogCSShipButtonCallback[52];
// GLOBAL: STATUS 0x1001dbc8
char g_strLogCSShipEditHelpCallback[52];
// GLOBAL: STATUS 0x1001dbfc
char g_strLogCSShipEditShipNameCallback[56];
// GLOBAL: STATUS 0x1001dc68
char g_strLogCSStuffInit[16];
// GLOBAL: STATUS 0x1001dc78
char g_strLogCSStuffStart[17];
// GLOBAL: STATUS 0x1001dc8c
char g_strLogCSStuffGetSkillDefine[36];
// GLOBAL: STATUS 0x1001dcb0
char g_strLogCSStuffGetSkills[70];
// GLOBAL: STATUS 0x1001dcf8
char g_strLogCSStuffDrawSkills[22];
// GLOBAL: STATUS 0x1001dd10
char g_strLogCSStuffAddOneSkillPoint[28];
// GLOBAL: STATUS 0x1001dd2c
char g_strLogCSStuffDelOneSkillPoint[28];
// GLOBAL: STATUS 0x1001dd48
char g_strLogCSStuffProcessOfficersOrder[32];
// GLOBAL: STATUS 0x1001dd68
char g_strLogCSStuffRealize[19];
// GLOBAL: STATUS 0x1001dd7c
char g_strLogCSStuffExecute[34];
// GLOBAL: STATUS 0x1001dda0
char g_strLogCSStuffProcessMessage_1[39];
// GLOBAL: STATUS 0x1001ddc8
char g_strLogCSStuffFireCurrentOfficer[30];
// GLOBAL: STATUS 0x1001dde8
char g_strLogCSStuffProcessMessage[62];
// GLOBAL: STATUS 0x1001de28
char g_strLogCSStuffDrawCrew[20];
// GLOBAL: STATUS 0x1001de3c
char g_strLogCSStuffCalculateVirtualMoney[33];
// GLOBAL: STATUS 0x1001de60
char g_strLogCSStuffButtonCallback[48];
// GLOBAL: STATUS 0x1001de90
char g_strLogCSStuffEditHelpCallback[48];
// GLOBAL: STATUS 0x10021040
char g_strBackground[11];
// GLOBAL: STATUS 0x1002104c
char g_strLogBook[8];
// GLOBAL: STATUS 0x10021054
char g_strLbChest[9];
// GLOBAL: STATUS 0x10021060
char g_strSStuff[7];
// GLOBAL: STATUS 0x10021068
char g_strLbStuff[9];
// GLOBAL: STATUS 0x10021074
char g_strSStuff_0[7];
// GLOBAL: STATUS 0x1002107c
char g_strLbGoods[9];
// GLOBAL: STATUS 0x10021088
char g_strSStuff_1[7];
// GLOBAL: STATUS 0x10021090
char g_strLbShip[8];
// GLOBAL: STATUS 0x10021098
char g_strSStuff_2[7];
// GLOBAL: STATUS 0x100210a0
char g_strLbLogbook[11];
// GLOBAL: STATUS 0x100210ac
char g_strSStuff_3[7];
// GLOBAL: STATUS 0x100210b4
char g_strLbExit[8];
// GLOBAL: STATUS 0x100210bc
char g_strSStuff_4[7];
// GLOBAL: STATUS 0x100210c4
char g_strVignetteMain[14];
// GLOBAL: STATUS 0x100210d4
char g_strCommon[7];
// GLOBAL: STATUS 0x100210dc
char g_strLbNext[8];
// GLOBAL: STATUS 0x100210e4
char g_strLogBook_0[8];
// GLOBAL: STATUS 0x100210ec
char g_strLbPrev[8];
// GLOBAL: STATUS 0x100210f4
char g_strLogBook_1[8];
// GLOBAL: STATUS 0x100210fc
char g_strPage1[6];
// GLOBAL: STATUS 0x10021104
char g_strPage1_0[6];
// GLOBAL: STATUS 0x1002110c
char g_strKeyLoyal[8];
// GLOBAL: STATUS 0x10021114
char g_strSStuff_5[7];
// GLOBAL: STATUS 0x1002111c
char g_strKeyNeutral[10];
// GLOBAL: STATUS 0x10021128
char g_strSStuff_6[7];
// GLOBAL: STATUS 0x10021130
char g_strKeyHostile[10];
// GLOBAL: STATUS 0x1002113c
char g_strSStuff_7[7];
// GLOBAL: STATUS 0x10021144
char g_strKeyAccepted[11];
// GLOBAL: STATUS 0x10021150
char g_strSStuff_8[7];
// GLOBAL: STATUS 0x10021158
char g_strKeyNotAccepted[14];
// GLOBAL: STATUS 0x10021168
char g_strSStuff_9[7];
// GLOBAL: STATUS 0x10021170
char g_strFormatNationKey[11];
// GLOBAL: STATUS 0x1002117c
char g_strLogBook_2[8];
// GLOBAL: STATUS 0x10021184
char g_strEditPage1[10];
// GLOBAL: STATUS 0x10021190
char g_strLogBook_3[8];
// GLOBAL: STATUS 0x10021198
char g_strEditPage2[10];
// GLOBAL: STATUS 0x100211a4
char g_strLogBook_4[8];
// GLOBAL: STATUS 0x100211ac
char g_strTitle0[7];
// GLOBAL: STATUS 0x100211b4
char g_strLogBook_5[8];
// GLOBAL: STATUS 0x100211bc
char g_strTitleD[8];
// GLOBAL: STATUS 0x100211c4
char g_strLogBook_6[8];
// GLOBAL: STATUS 0x100211cc
char g_strRectSpanish[13];
// GLOBAL: STATUS 0x100211dc
char g_strLogBook_7[8];
// GLOBAL: STATUS 0x100211e4
char g_strRectEnglish[13];
// GLOBAL: STATUS 0x100211f4
char g_strLogBook_8[8];
// GLOBAL: STATUS 0x100211fc
char g_strRectFrance[12];
// GLOBAL: STATUS 0x10021208
char g_strLogBook_9[8];
// GLOBAL: STATUS 0x10021210
char g_strRectPirate[12];
// GLOBAL: STATUS 0x1002121c
char g_strLogBook_10[8];
// GLOBAL: STATUS 0x10021224
char g_strRectCivil[11];
// GLOBAL: STATUS 0x10021230
char g_strLogBook_11[8];
// GLOBAL: STATUS 0x10021238
char g_strRamka[6];
// GLOBAL: STATUS 0x10021240
char g_strLogBook_12[8];
// GLOBAL: STATUS 0x10021248
char g_strResourceQuestsEnglishQst[28];
// GLOBAL: STATUS 0x10021264
char g_strFormatStr[3];
// GLOBAL: STATUS 0x100212b4
char g_strJanuary[8];
// GLOBAL: STATUS 0x100212bc
char g_strFebruary[9];
// GLOBAL: STATUS 0x100212c8
char g_strMarch[6];
// GLOBAL: STATUS 0x100212d0
char g_strApril[6];
// GLOBAL: STATUS 0x100212d8
char g_strMay[4];
// GLOBAL: STATUS 0x100212dc
char g_strJune[5];
// GLOBAL: STATUS 0x100212e4
char g_strJuly[5];
// GLOBAL: STATUS 0x100212ec
char g_strAugust[7];
// GLOBAL: STATUS 0x100212f4
char g_strSeptember[10];
// GLOBAL: STATUS 0x10021300
char g_strOctober[8];
// GLOBAL: STATUS 0x10021308
char g_strNovember[9];
// GLOBAL: STATUS 0x10021314
char g_strDecember[9];
// GLOBAL: STATUS 0x10021320
char g_strFormatDate[17];
// GLOBAL: STATUS 0x10021334
char g_strResourceWorldsShipsIdf[26];
// GLOBAL: STATUS 0x10021350
char g_strClass[6];
// GLOBAL: STATUS 0x10021358
char g_strFormatInt[3];
// GLOBAL: STATUS 0x1002135c
char g_strClass_0[6];
// GLOBAL: STATUS 0x10021364
char g_strFormatInt_0[3];
// GLOBAL: STATUS 0x10021368
char g_strName[5];
// GLOBAL: STATUS 0x10021370
char g_strType[5];
// GLOBAL: STATUS 0x10021378
char g_strFormatInt_1[3];
// GLOBAL: STATUS 0x1002137c
char g_strCapacity[9];
// GLOBAL: STATUS 0x10021388
char g_strFormatInt_2[3];
// GLOBAL: STATUS 0x1002138c
char g_strMaxcrew[8];
// GLOBAL: STATUS 0x10021394
char g_strFormatInt_3[3];
// GLOBAL: STATUS 0x10021398
char g_strMincrew[8];
// GLOBAL: STATUS 0x100213a0
char g_strFormatInt_4[3];
// GLOBAL: STATUS 0x100213a4
char g_strLength[7];
// GLOBAL: STATUS 0x100213b0
char g_strSpeedrate[10];
// GLOBAL: STATUS 0x100213c0
char g_strTurnrate[9];
// GLOBAL: STATUS 0x100213cc
char g_strFormatInt_5[3];
// GLOBAL: STATUS 0x100213d0
char g_strHitpoint[9];
// GLOBAL: STATUS 0x100213dc
char g_strFormatInt2[6];
// GLOBAL: STATUS 0x100213e4
char g_strDraft[6];
// GLOBAL: STATUS 0x100213ec
char g_strFormatInt_6[3];
// GLOBAL: STATUS 0x100213f0
char g_strDamagemin[10];
// GLOBAL: STATUS 0x100213fc
char g_strFormatInt3[9];
// GLOBAL: STATUS 0x10021408
char g_strCannonback[11];
// GLOBAL: STATUS 0x10021414
char g_strFormatInt_7[3];
// GLOBAL: STATUS 0x10021418
char g_strCannonforward[14];
// GLOBAL: STATUS 0x10021428
char g_strFormatInt_8[3];
// GLOBAL: STATUS 0x1002142c
char g_strCannonstotal[13];
// GLOBAL: STATUS 0x1002143c
char g_strFormatInt_9[3];
// GLOBAL: STATUS 0x10021440
char g_strBuyprice[9];
// GLOBAL: STATUS 0x1002144c
char g_strFormatInt_10[3];
// GLOBAL: STATUS 0x10021450
char g_strSellprice[10];
// GLOBAL: STATUS 0x1002145c
char g_strFormatInt_11[3];
// GLOBAL: STATUS 0x10021460
char g_strWeaponType[12];
// GLOBAL: STATUS 0x1002146c
char g_strFormatInt3_0[9];
// GLOBAL: STATUS 0x10021478
char g_strDeckcannons[12];
// GLOBAL: STATUS 0x10021484
char g_strFilename[9];
// GLOBAL: STATUS 0x10021490
char g_strResourceWorldsCannonsIdf[28];
// GLOBAL: STATUS 0x100214ac
char g_strName_0[5];
// GLOBAL: STATUS 0x100214b4
char g_strFilename_0[9];
// GLOBAL: STATUS 0x100214c0
char g_strFormatInt_12[3];
// GLOBAL: STATUS 0x100214c4
char g_strFirerange[10];
// GLOBAL: STATUS 0x100214d4
char g_strDamage[7];
// GLOBAL: STATUS 0x100214dc
char g_strFormatInt_13[3];
// GLOBAL: STATUS 0x100214e0
char g_strReloadtime[11];
// GLOBAL: STATUS 0x100214ec
char g_strFormatInt_14[3];
// GLOBAL: STATUS 0x100214f0
char g_strWeight[7];
// GLOBAL: STATUS 0x100214f8
char g_strFormatInt_15[3];
// GLOBAL: STATUS 0x100214fc
char g_strPrice[6];
// GLOBAL: STATUS 0x10021504
char g_strFormatInt5[15];
// GLOBAL: STATUS 0x10021514
char g_strParams[7];
// GLOBAL: STATUS 0x1002151c
char g_strFilename_1[9];
// GLOBAL: STATUS 0x10021528
char g_strResourceWorldsShellsIdf[27];
// GLOBAL: STATUS 0x10021544
char g_strShelltypes[11];
// GLOBAL: STATUS 0x10021550
char g_strFormatInt_72[3];
// GLOBAL: STATUS 0x10021554
char g_strClass_3[6];
// GLOBAL: STATUS 0x1002155c
char g_strFormatShellName[8];
// GLOBAL: STATUS 0x10021564
char g_strFormatInt_73[3];
// GLOBAL: STATUS 0x10021568
char g_strHull[5];
// GLOBAL: STATUS 0x10021570
char g_strFormatInt_74[3];
// GLOBAL: STATUS 0x10021574
char g_strRigging[8];
// GLOBAL: STATUS 0x1002157c
char g_strFormatInt_75[3];
// GLOBAL: STATUS 0x10021580
char g_strCrew[5];
// GLOBAL: STATUS 0x10021588
char g_strFormatInt_76[3];
// GLOBAL: STATUS 0x1002158c
char g_strWeight_2[7];
// GLOBAL: STATUS 0x10021594
char g_strFormatInt_77[3];
// GLOBAL: STATUS 0x10021598
char g_strBuy[4];
// GLOBAL: STATUS 0x1002159c
char g_strFormatInt_78[3];
// GLOBAL: STATUS 0x100215a0
char g_strSell[5];
// GLOBAL: STATUS 0x100215a8
char g_strFormatInt_79[3];
// GLOBAL: STATUS 0x100215ac
char g_strRangeadjust[12];
// GLOBAL: STATUS 0x100215b8
char g_strFilename_7[9];
// GLOBAL: STATUS 0x100215c4
char g_strResourceWorldsNationsIdf[28];
// GLOBAL: STATUS 0x100215e0
char g_strName_1[5];
// GLOBAL: STATUS 0x100215e8
char g_strFilename_2[9];
// GLOBAL: STATUS 0x100215f4
char g_strText[5];
// GLOBAL: STATUS 0x100215fc
char g_strMusic[6];
// GLOBAL: STATUS 0x10021604
char g_strResourceWorldsCrewIdf[25];
// GLOBAL: STATUS 0x10021620
char g_strCrewtypes[10];
// GLOBAL: STATUS 0x1002162c
char g_strFormatInt_80[3];
// GLOBAL: STATUS 0x10021630
char g_strClass_4[6];
// GLOBAL: STATUS 0x10021638
char g_strFormatCrewName[7];
// GLOBAL: STATUS 0x10021640
char g_strFormatInt_81[3];
// GLOBAL: STATUS 0x10021644
char g_strBuy_0[4];
// GLOBAL: STATUS 0x10021648
char g_strResourceWorldsOfficerIdf[28];
// GLOBAL: STATUS 0x10021664
char g_strName_2[5];
// GLOBAL: STATUS 0x1002166c
char g_strFormatInt_16[3];
// GLOBAL: STATUS 0x10021670
char g_strClass_1[6];
// GLOBAL: STATUS 0x10021678
char g_strFormatInt_17[3];
// GLOBAL: STATUS 0x1002167c
char g_strShipclass[10];
// GLOBAL: STATUS 0x10021688
char g_strFormatInt_18[3];
// GLOBAL: STATUS 0x1002168c
char g_strGradation[10];
// GLOBAL: STATUS 0x10021698
char g_strFormatInt_19[3];
// GLOBAL: STATUS 0x1002169c
char g_strMin[4];
// GLOBAL: STATUS 0x100216a0
char g_strFormatInt_70[3];
// GLOBAL: STATUS 0x100216a4
char g_strMax[4];
// GLOBAL: STATUS 0x100216a8
char g_strFormatInt_71[3];
// GLOBAL: STATUS 0x100216ac
char g_strSalary[7];
// GLOBAL: STATUS 0x100216b4
char g_strText_0[5];
// GLOBAL: STATUS 0x100216bc
char g_strNoExitsText[14];
// GLOBAL: STATUS 0x100216cc
char g_strFormatStr_0[3];
// GLOBAL: STATUS 0x100216d0
char g_strFilename_3[9];
// GLOBAL: STATUS 0x100216dc
char g_strZero[2];
// GLOBAL: STATUS 0x100216e0
char g_strResourceWorldsItemsIdf[26];
// GLOBAL: STATUS 0x100216fc
char g_strName_3[5];
// GLOBAL: STATUS 0x10021704
char g_strFilename_4[9];
// GLOBAL: STATUS 0x10021710
char g_strFormatStr_1[3];
// GLOBAL: STATUS 0x10021714
char g_strDescription[12];
// GLOBAL: STATUS 0x10021720
char g_strFormatStr_2[3];
// GLOBAL: STATUS 0x10021724
char g_strResourceWorldsSkillsIdf[27];
// GLOBAL: STATUS 0x10021740
char g_strName_4[5];
// GLOBAL: STATUS 0x10021748
char g_strFormatStr_3[3];
// GLOBAL: STATUS 0x1002174c
char g_strFilename_5[9];
// GLOBAL: STATUS 0x10021758
char g_strFormatInt_20[3];
// GLOBAL: STATUS 0x1002175c
char g_strUpgradePerPoint[18];
// GLOBAL: STATUS 0x10021770
char g_strFormatInt_21[3];
// GLOBAL: STATUS 0x10021774
char g_strMinValue[10];
// GLOBAL: STATUS 0x10021780
char g_strFormatInt_22[3];
// GLOBAL: STATUS 0x10021784
char g_strMaxValue[10];
// GLOBAL: STATUS 0x10021790
char g_strFormatStr_4[3];
// GLOBAL: STATUS 0x10021794
char g_strText_1[5];
// GLOBAL: STATUS 0x1002179c
char g_strResourceWorldsIslandsXIdf[30];
// GLOBAL: STATUS 0x100217bc
char g_strName_5[5];
// GLOBAL: STATUS 0x100217c4
char g_strClass_2[6];
// GLOBAL: STATUS 0x100217cc
char g_strFormatInt_23[3];
// GLOBAL: STATUS 0x100217d0
char g_strMapCell[9];
// GLOBAL: STATUS 0x100217dc
char g_strFormatInt3_1[9];
// GLOBAL: STATUS 0x100217e8
char g_strType_0[5];
// GLOBAL: STATUS 0x100217f0
char g_strTradeName[11];
// GLOBAL: STATUS 0x100217fc
char g_strTown[5];
// GLOBAL: STATUS 0x10021804
char g_strFormatInt_24[3];
// GLOBAL: STATUS 0x10021808
char g_strNation[7];
// GLOBAL: STATUS 0x10021810
char g_strErrorCheckShips[24];
// GLOBAL: STATUS 0x10021828
char g_strErrorCheckCannons[26];
// GLOBAL: STATUS 0x10021844
char g_strErrorCheckNations[26];
// GLOBAL: STATUS 0x10021860
char g_strErrorCheckOfficers[27];
// GLOBAL: STATUS 0x1002187c
char g_strErrorCheckItems[24];
// GLOBAL: STATUS 0x10021894
char g_strErrorCheckSkills[25];
// GLOBAL: STATUS 0x100218b0
char g_strErrorCheckIslandsX[28];
// GLOBAL: STATUS 0x10021938
char g_playerTitle[14];
// GLOBAL: STATUS 0x10021a50
char g_strStatusErrFileName[11];
// GLOBAL: STATUS 0x10021a5c
char g_strEnglish[8];
// GLOBAL: STATUS 0x10021a64
char g_strResourceIniStatusIni[24];
// GLOBAL: STATUS 0x10021a7c
char g_strErrorNotFoundStatusIni[33];
// GLOBAL: STATUS 0x10021aa0
char g_strEnglish_0[8];
// GLOBAL: STATUS 0x10021aa8
char g_strIniPathKey[5];
// GLOBAL: STATUS 0x10021ab0
char g_strCommon_0[7];
// GLOBAL: STATUS 0x10021ab8
char g_strCursor[7];
// GLOBAL: STATUS 0x10021ac0
char g_strCommon_1[7];
// GLOBAL: STATUS 0x10021ac8
char g_strTrans137Tga[14];
// GLOBAL: STATUS 0x10021ad8
char g_strWhite137Tga[14];
// GLOBAL: STATUS 0x10021ae8
char g_strFormatFramesTga[16];
// GLOBAL: STATUS 0x10021af8
char g_strFormatFramesDecorTga[22];
// GLOBAL: STATUS 0x10021b10
char g_strFormatInt5_0[15];
// GLOBAL: STATUS 0x10021b20
char g_strFacesDir[7];
// GLOBAL: STATUS 0x10021b28
char g_strOurFaceTga[12];
// GLOBAL: STATUS 0x10021b34
char g_strTextXoMarker[4];
// GLOBAL: STATUS 0x10021b3c
char g_strFormatInt_25[3];
// GLOBAL: STATUS 0x10021b40
char g_strTextYoMarker[4];
// GLOBAL: STATUS 0x10021b48
char g_strFormatInt_26[3];
// GLOBAL: STATUS 0x10021b4c
char g_strTextXlMarker[4];
// GLOBAL: STATUS 0x10021b54
char g_strFormatInt_27[3];
// GLOBAL: STATUS 0x10021b58
char g_strTextYlMarker[4];
// GLOBAL: STATUS 0x10021b60
char g_strFormatInt_28[3];
// GLOBAL: STATUS 0x10021b64
char g_strTextXrMarker[4];
// GLOBAL: STATUS 0x10021b6c
char g_strFormatInt_29[3];
// GLOBAL: STATUS 0x10021b70
char g_strTextYrMarker[4];
// GLOBAL: STATUS 0x10021b78
char g_strFormatInt_30[3];
// GLOBAL: STATUS 0x10021b7c
char g_strTextFontTag[7];
// GLOBAL: STATUS 0x10021b88
char g_strFormatInt2_0[6];
// GLOBAL: STATUS 0x10021b90
char g_strTextFileTag[7];
// GLOBAL: STATUS 0x10021b9c
char g_strTextRgbTag[6];
// GLOBAL: STATUS 0x10021ba4
char g_strFormatInt3_2[9];
// GLOBAL: STATUS 0x10021bb0
char g_strTextTextTag[6];
// GLOBAL: STATUS 0x10021bbc
char g_strTextRunTag[6];
// GLOBAL: STATUS 0x10021bc8
char g_strTextRgbFontTag[10];
// GLOBAL: STATUS 0x10021bd4
char g_strFormatInt3_3[9];
// GLOBAL: STATUS 0x10021be0
char g_strEditFontTag[7];
// GLOBAL: STATUS 0x10021bec
char g_strFormatInt2_1[6];
// GLOBAL: STATUS 0x10021bf4
char g_strEditTypeTag[6];
// GLOBAL: STATUS 0x10021c00
char g_strFormatInt_31[3];
// GLOBAL: STATUS 0x10021c04
char g_strEditShadowTag[8];
// GLOBAL: STATUS 0x10021c10
char g_strFormatInt_32[3];
// GLOBAL: STATUS 0x10021c14
char g_strEditDxTag[4];
// GLOBAL: STATUS 0x10021c1c
char g_strFormatInt_33[3];
// GLOBAL: STATUS 0x10021c20
char g_strEditDyTag[4];
// GLOBAL: STATUS 0x10021c28
char g_strFormatInt_34[3];
// GLOBAL: STATUS 0x10021c2c
char g_strEditRgbTag[6];
// GLOBAL: STATUS 0x10021c34
char g_strFormatInt3_4[9];
// GLOBAL: STATUS 0x10021c40
char g_strEditRgbBgrTag[7];
// GLOBAL: STATUS 0x10021c48
char g_strFormatInt3_5[9];
// GLOBAL: STATUS 0x10021c54
char g_strLabelFontTag[7];
// GLOBAL: STATUS 0x10021c60
char g_strFormatInt2_2[6];
// GLOBAL: STATUS 0x10021c68
char g_strLabelTextTag[6];
// GLOBAL: STATUS 0x10021c74
char g_strLabelDxTag[4];
// GLOBAL: STATUS 0x10021c7c
char g_strFormatInt_35[3];
// GLOBAL: STATUS 0x10021c80
char g_strLabelDyTag[4];
// GLOBAL: STATUS 0x10021c88
char g_strFormatInt_36[3];
// GLOBAL: STATUS 0x10021c8c
char g_strLabelXoMarker[4];
// GLOBAL: STATUS 0x10021c90
char g_strLabelYoMarker[4];
// GLOBAL: STATUS 0x10021c94
char g_strLabelXlMarker[4];
// GLOBAL: STATUS 0x10021c98
char g_strLabelYlMarker[4];
// GLOBAL: STATUS 0x10021c9c
char g_strLabelXrMarker[4];
// GLOBAL: STATUS 0x10021ca0
char g_strLabelYrMarker[4];
// GLOBAL: STATUS 0x10021ca4
char g_strLabelRgbTag[6];
// GLOBAL: STATUS 0x10021cac
char g_strFormatInt3_6[9];
// GLOBAL: STATUS 0x10021cb8
char g_strLabelRgbFontTag[10];
// GLOBAL: STATUS 0x10021cc4
char g_strFormatInt3_7[9];
// GLOBAL: STATUS 0x10021cd0
char g_strFormatInt_37[3];
// GLOBAL: STATUS 0x10021cd4
char g_strFormatInt_38[3];
// GLOBAL: STATUS 0x10021cd8
char g_strButtonFontTag[7];
// GLOBAL: STATUS 0x10021ce4
char g_strFormatInt2_3[6];
// GLOBAL: STATUS 0x10021cec
char g_strButtonFileTag[7];
// GLOBAL: STATUS 0x10021cf8
char g_strFormatStrStrTga[9];
// GLOBAL: STATUS 0x10021d04
char g_strButtonTypeTag[6];
// GLOBAL: STATUS 0x10021d10
char g_strFormatInt_39[3];
// GLOBAL: STATUS 0x10021d14
char g_strButtonAltTextTag[7];
// GLOBAL: STATUS 0x10021d20
char g_strButtonTextTag[6];
// GLOBAL: STATUS 0x10021d2c
char g_strFormatMeasureSample[5];
// GLOBAL: STATUS 0x10021d34
char g_strFormatStr_5[3];
// GLOBAL: STATUS 0x10021d38
char g_strButtonDxTag[4];
// GLOBAL: STATUS 0x10021d3c
char g_strFormatInt_40[3];
// GLOBAL: STATUS 0x10021d40
char g_strButtonDyTag[4];
// GLOBAL: STATUS 0x10021d44
char g_strFormatInt_41[3];
// GLOBAL: STATUS 0x10021d48
char g_strButtonRunTag[6];
// GLOBAL: STATUS 0x10021d54
char g_strButtonRgbNormalTag[7];
// GLOBAL: STATUS 0x10021d5c
char g_strFormatInt3_8[9];
// GLOBAL: STATUS 0x10021d68
char g_strButtonRgbHighlightTag[7];
// GLOBAL: STATUS 0x10021d70
char g_strFormatInt3_9[9];
// GLOBAL: STATUS 0x10021d7c
char g_strButtonRgbDownTag[7];
// GLOBAL: STATUS 0x10021d84
char g_strFormatInt3_10[9];
// GLOBAL: STATUS 0x10021d90
char g_strButtonRgbDisabledTag[7];
// GLOBAL: STATUS 0x10021d98
char g_strFormatInt3_11[9];
// GLOBAL: STATUS 0x10021da4
char g_strButtonRgbFontTag[10];
// GLOBAL: STATUS 0x10021db0
char g_strFormatInt3_12[9];
// GLOBAL: STATUS 0x10021dbc
char g_strFormatStr_14[3];
// GLOBAL: STATUS 0x10021dc0
char g_strFormatStr_17[3];
// GLOBAL: STATUS 0x10021dc4
char g_strFormatInt8[24];
// GLOBAL: STATUS 0x10021ddc
char g_strAbelard[8];
// GLOBAL: STATUS 0x10021de4
char g_strYon[4];
// GLOBAL: STATUS 0x10021de8
char g_strTancrede[9];
// GLOBAL: STATUS 0x10021df4
char g_strVarocher[9];
// GLOBAL: STATUS 0x10021e00
char g_strJean[5];
// GLOBAL: STATUS 0x10021e08
char g_strEustache[9];
// GLOBAL: STATUS 0x10021e14
char g_strBegon[6];
// GLOBAL: STATUS 0x10021e1c
char g_strFouqueret[10];
// GLOBAL: STATUS 0x10021e28
char g_strFromondin[10];
// GLOBAL: STATUS 0x10021e34
char g_strRichard[8];
// GLOBAL: STATUS 0x10021e3c
char g_strMainet[7];
// GLOBAL: STATUS 0x10021e44
char g_strBeaudonnier[12];
// GLOBAL: STATUS 0x10021e50
char g_strBrantome[9];
// GLOBAL: STATUS 0x10021e5c
char g_strHuidemar[9];
// GLOBAL: STATUS 0x10021e68
char g_strRichard_0[8];
// GLOBAL: STATUS 0x10021e70
char g_strRobert[7];
// GLOBAL: STATUS 0x10021e78
char g_strTurpin[7];
// GLOBAL: STATUS 0x10021e80
char g_strGalien[7];
// GLOBAL: STATUS 0x10021e88
char g_strGaidon[7];
// GLOBAL: STATUS 0x10021e90
char g_strFiebras[8];
// GLOBAL: STATUS 0x10021e98
char g_strAyol[5];
// GLOBAL: STATUS 0x10021ea0
char g_strBourbonne[11];
// GLOBAL: STATUS 0x10021eac
char g_strChoisi[8];
// GLOBAL: STATUS 0x10021eb4
char g_strColigny[9];
// GLOBAL: STATUS 0x10021ec0
char g_strIbelin[8];
// GLOBAL: STATUS 0x10021ec8
char g_strBracieux[10];
// GLOBAL: STATUS 0x10021ed4
char g_strBrienne[9];
// GLOBAL: STATUS 0x10021ee0
char g_strChoisi_0[8];
// GLOBAL: STATUS 0x10021ee8
char g_strColemi[8];
// GLOBAL: STATUS 0x10021ef0
char g_strColigny_0[9];
// GLOBAL: STATUS 0x10021efc
char g_strCornaut[9];
// GLOBAL: STATUS 0x10021f08
char g_strCressonsacq[13];
// GLOBAL: STATUS 0x10021f18
char g_strFontaines[11];
// GLOBAL: STATUS 0x10021f24
char g_strFrouville[11];
// GLOBAL: STATUS 0x10021f30
char g_strFuligny[9];
// GLOBAL: STATUS 0x10021f3c
char g_strHam[5];
// GLOBAL: STATUS 0x10021f44
char g_strHeumont[9];
// GLOBAL: STATUS 0x10021f50
char g_strHoudain[9];
// GLOBAL: STATUS 0x10021f5c
char g_strIbelin_0[8];
// GLOBAL: STATUS 0x10021f64
char g_strJenlain[9];
// GLOBAL: STATUS 0x10021f70
char g_strJoinville[11];
// GLOBAL: STATUS 0x10021f7c
char g_strJouy[6];
// GLOBAL: STATUS 0x10021f84
char g_strResourceWorldsGoodsIdfLower[26];
// GLOBAL: STATUS 0x10021fa0
char g_strName_6[5];
// GLOBAL: STATUS 0x10021fa8
char g_strFormatInt_42[3];
// GLOBAL: STATUS 0x10021fac
char g_strType_3[5];
// GLOBAL: STATUS 0x10021fb4
char g_strFormatInt_43[3];
// GLOBAL: STATUS 0x10021fb8
char g_strWeight_0[7];
// GLOBAL: STATUS 0x10021fc0
char g_strBackground_0[11];
// GLOBAL: STATUS 0x10021fcc
char g_strSChest[7];
// GLOBAL: STATUS 0x10021fd4
char g_strTitle0_0[7];
// GLOBAL: STATUS 0x10021fdc
char g_strSChest_0[7];
// GLOBAL: STATUS 0x10021fe4
char g_strTitleD_0[8];
// GLOBAL: STATUS 0x10021fec
char g_strSChest_1[7];
// GLOBAL: STATUS 0x10021ff4
char g_strLbStuff_0[9];
// GLOBAL: STATUS 0x10022000
char g_strSStuff_10[7];
// GLOBAL: STATUS 0x10022008
char g_strLbGoods_0[9];
// GLOBAL: STATUS 0x10022014
char g_strSStuff_11[7];
// GLOBAL: STATUS 0x1002201c
char g_strLbShip_0[8];
// GLOBAL: STATUS 0x10022024
char g_strSStuff_12[7];
// GLOBAL: STATUS 0x1002202c
char g_strLbLogBook_0[11];
// GLOBAL: STATUS 0x10022038
char g_strSStuff_13[7];
// GLOBAL: STATUS 0x10022040
char g_strLbChest_0[9];
// GLOBAL: STATUS 0x1002204c
char g_strSStuff_14[7];
// GLOBAL: STATUS 0x10022054
char g_strLbExit_0[8];
// GLOBAL: STATUS 0x1002205c
char g_strSStuff_15[7];
// GLOBAL: STATUS 0x10022064
char g_strLbItemUp[10];
// GLOBAL: STATUS 0x10022070
char g_strSChest_2[7];
// GLOBAL: STATUS 0x10022078
char g_strLbItemDown[12];
// GLOBAL: STATUS 0x10022084
char g_strSChest_3[7];
// GLOBAL: STATUS 0x1002208c
char g_strLbDescUp[10];
// GLOBAL: STATUS 0x10022098
char g_strSChest_4[7];
// GLOBAL: STATUS 0x100220a0
char g_strLbDescDown[12];
// GLOBAL: STATUS 0x100220ac
char g_strSChest_5[7];
// GLOBAL: STATUS 0x100220b4
char g_strEditInventory[14];
// GLOBAL: STATUS 0x100220c4
char g_strSChest_6[7];
// GLOBAL: STATUS 0x100220cc
char g_strScrollInventory[17];
// GLOBAL: STATUS 0x100220e0
char g_strSChest_7[7];
// GLOBAL: STATUS 0x100220e8
char g_strEditInvText[12];
// GLOBAL: STATUS 0x100220f4
char g_strSChest_8[7];
// GLOBAL: STATUS 0x100220fc
char g_strInvPictRect[14];
// GLOBAL: STATUS 0x1002210c
char g_strSChest_9[7];
// GLOBAL: STATUS 0x10022114
char g_strSampleWicked[7];
// GLOBAL: STATUS 0x1002211c
char g_strResourceTextsGoodsItemsNme[37];
// GLOBAL: STATUS 0x10022144
char g_strFormatStr_6[3];
// GLOBAL: STATUS 0x10022148
char g_strFormatStr_18[3];
// GLOBAL: STATUS 0x1002214c
char g_strSampleAbcd_2[5];
// GLOBAL: STATUS 0x10022154
char g_strFormatStr_19[3];
// GLOBAL: STATUS 0x10022158
char g_strGoodsItemsTga[19];
// GLOBAL: STATUS 0x1002216c
char g_strResourceTextsGoodsItemsTxt[37];
// GLOBAL: STATUS 0x10022194
char g_strBackground_1[11];
// GLOBAL: STATUS 0x100221a0
char g_strSGoods[7];
// GLOBAL: STATUS 0x100221a8
char g_strLbOk[6];
// GLOBAL: STATUS 0x100221b0
char g_strSGoods_0[7];
// GLOBAL: STATUS 0x100221b8
char g_strLbLeft[8];
// GLOBAL: STATUS 0x100221c0
char g_strSGoods_1[7];
// GLOBAL: STATUS 0x100221c8
char g_strLbRight[9];
// GLOBAL: STATUS 0x100221d4
char g_strSGoods_2[7];
// GLOBAL: STATUS 0x100221dc
char g_strLbChest_1[9];
// GLOBAL: STATUS 0x100221e8
char g_strSStuff_16[7];
// GLOBAL: STATUS 0x100221f0
char g_strLbStuff_1[9];
// GLOBAL: STATUS 0x100221fc
char g_strSStuff_17[7];
// GLOBAL: STATUS 0x10022204
char g_strLbShip_1[8];
// GLOBAL: STATUS 0x1002220c
char g_strSStuff_18[7];
// GLOBAL: STATUS 0x10022214
char g_strLbLogBook_1[11];
// GLOBAL: STATUS 0x10022220
char g_strSStuff_19[7];
// GLOBAL: STATUS 0x10022228
char g_strLbGoods_1[9];
// GLOBAL: STATUS 0x10022234
char g_strSStuff_20[7];
// GLOBAL: STATUS 0x1002223c
char g_strLbExit_1[8];
// GLOBAL: STATUS 0x10022244
char g_strSStuff_21[7];
// GLOBAL: STATUS 0x1002224c
char g_strLbItemUp_0[10];
// GLOBAL: STATUS 0x10022258
char g_strSGoods_3[7];
// GLOBAL: STATUS 0x10022260
char g_strLbItemDown_0[12];
// GLOBAL: STATUS 0x1002226c
char g_strSGoods_4[7];
// GLOBAL: STATUS 0x10022274
char g_strTitle0_1[7];
// GLOBAL: STATUS 0x1002227c
char g_strSGoods_5[7];
// GLOBAL: STATUS 0x10022284
char g_strVignetteDesc[14];
// GLOBAL: STATUS 0x10022294
char g_strCommon_2[7];
// GLOBAL: STATUS 0x1002229c
char g_strVignette1[10];
// GLOBAL: STATUS 0x100222a8
char g_strSGoods_6[7];
// GLOBAL: STATUS 0x100222b0
char g_strVignette2[10];
// GLOBAL: STATUS 0x100222bc
char g_strSGoods_7[7];
// GLOBAL: STATUS 0x100222c4
char g_strTitleD_1[8];
// GLOBAL: STATUS 0x100222cc
char g_strSGoods_8[7];
// GLOBAL: STATUS 0x100222d4
char g_strEditInvChars[13];
// GLOBAL: STATUS 0x100222e4
char g_strSGoods_9[7];
// GLOBAL: STATUS 0x100222ec
char g_strEditInvText_0[12];
// GLOBAL: STATUS 0x100222f8
char g_strSGoods_10[7];
// GLOBAL: STATUS 0x10022300
char g_strEditTovarName[14];
// GLOBAL: STATUS 0x10022310
char g_strSGoods_11[7];
// GLOBAL: STATUS 0x10022318
char g_strEditThrow[10];
// GLOBAL: STATUS 0x10022324
char g_strSGoods_12[7];
// GLOBAL: STATUS 0x1002232c
char g_strRamka_0[6];
// GLOBAL: STATUS 0x10022334
char g_strSGoods_13[7];
// GLOBAL: STATUS 0x1002233c
char g_strRamkaTavern[13];
// GLOBAL: STATUS 0x1002234c
char g_strSGoods_14[7];
// GLOBAL: STATUS 0x10022354
char g_strRamkaShip[11];
// GLOBAL: STATUS 0x10022360
char g_strSGoods_15[7];
// GLOBAL: STATUS 0x10022368
char g_strEditShipTovars[15];
// GLOBAL: STATUS 0x10022378
char g_strSGoods_16[7];
// GLOBAL: STATUS 0x10022380
char g_strFormatInt_44[3];
// GLOBAL: STATUS 0x10022384
char g_strPositionShipTovarName[16];
// GLOBAL: STATUS 0x10022394
char g_strSGoods_17[7];
// GLOBAL: STATUS 0x1002239c
char g_strFormatInt_45[3];
// GLOBAL: STATUS 0x100223a0
char g_strPositionShipPrice[12];
// GLOBAL: STATUS 0x100223ac
char g_strSGoods_18[7];
// GLOBAL: STATUS 0x100223b4
char g_strFormatInt_46[3];
// GLOBAL: STATUS 0x100223b8
char g_strPositionShipOnBoard[14];
// GLOBAL: STATUS 0x100223c8
char g_strSGoods_19[7];
// GLOBAL: STATUS 0x100223d0
char g_strResourceWorldsGoodsIdf[26];
// GLOBAL: STATUS 0x100223ec
char g_strName_7[5];
// GLOBAL: STATUS 0x100223f4
char g_strFilename_6[9];
// GLOBAL: STATUS 0x10022400
char g_strResourceTextsGoodsGoodsTxt[37];
// GLOBAL: STATUS 0x10022428
char g_strResourceTextsGoodsGoodsNme[37];
// GLOBAL: STATUS 0x10022450
char g_strGoodsGoodsS138Tga[22];
// GLOBAL: STATUS 0x10022468
char g_strFormatInt_47[3];
// GLOBAL: STATUS 0x1002246c
char g_strType_4[5];
// GLOBAL: STATUS 0x10022474
char g_strFormatInt5_1[15];
// GLOBAL: STATUS 0x10022484
char g_strParams_0[7];
// GLOBAL: STATUS 0x1002248c
char g_strFormatInt_48[3];
// GLOBAL: STATUS 0x10022490
char g_strWeight_1[7];
// GLOBAL: STATUS 0x10022498
char g_strScrollTovar[13];
// GLOBAL: STATUS 0x100224a8
char g_strSGoods_20[7];
// GLOBAL: STATUS 0x100224b0
char g_strKeyMaxWeight[12];
// GLOBAL: STATUS 0x100224bc
char g_strSGoods_21[7];
// GLOBAL: STATUS 0x100224c4
char g_strKeyTotalWeight[14];
// GLOBAL: STATUS 0x100224d4
char g_strSGoods_22[7];
// GLOBAL: STATUS 0x100224dc
char g_strRect0[7];
// GLOBAL: STATUS 0x100224e4
char g_strSGoods_23[7];
// GLOBAL: STATUS 0x100224ec
char g_strRect1[7];
// GLOBAL: STATUS 0x100224f4
char g_strSGoods_24[7];
// GLOBAL: STATUS 0x100224fc
char g_strFormatTemplateGoodsKey[10];
// GLOBAL: STATUS 0x10022508
char g_strVignetteMain_0[14];
// GLOBAL: STATUS 0x10022518
char g_strCommon_3[7];
// GLOBAL: STATUS 0x10022520
char g_strSampleWicked_0[7];
// GLOBAL: STATUS 0x10022528
char g_strFormatInt_49[3];
// GLOBAL: STATUS 0x1002252c
char g_strFormatInt_50[3];
// GLOBAL: STATUS 0x10022530
char g_strRectTovar[11];
// GLOBAL: STATUS 0x1002253c
char g_strSGoods_25[7];
// GLOBAL: STATUS 0x10022544
char g_strFormatStr_7[3];
// GLOBAL: STATUS 0x10022548
char g_strBackground_2[11];
// GLOBAL: STATUS 0x10022554
char g_strSShip[6];
// GLOBAL: STATUS 0x1002255c
char g_strLbChest_2[9];
// GLOBAL: STATUS 0x10022568
char g_strSStuff_22[7];
// GLOBAL: STATUS 0x10022570
char g_strLbStuff_2[9];
// GLOBAL: STATUS 0x1002257c
char g_strSStuff_23[7];
// GLOBAL: STATUS 0x10022584
char g_strLbGoods_2[9];
// GLOBAL: STATUS 0x10022590
char g_strSStuff_24[7];
// GLOBAL: STATUS 0x10022598
char g_strLbLogBook_2[11];
// GLOBAL: STATUS 0x100225a4
char g_strSStuff_25[7];
// GLOBAL: STATUS 0x100225ac
char g_strLbShip_2[8];
// GLOBAL: STATUS 0x100225b4
char g_strSStuff_26[7];
// GLOBAL: STATUS 0x100225bc
char g_strLbExit_2[8];
// GLOBAL: STATUS 0x100225c4
char g_strSStuff_27[7];
// GLOBAL: STATUS 0x100225cc
char g_strLbPrevShip[12];
// GLOBAL: STATUS 0x100225d8
char g_strSShip_0[6];
// GLOBAL: STATUS 0x100225e0
char g_strLbNextShip[12];
// GLOBAL: STATUS 0x100225ec
char g_strSShip_1[6];
// GLOBAL: STATUS 0x100225f4
char g_strTitle0_2[7];
// GLOBAL: STATUS 0x100225fc
char g_strSShip_2[6];
// GLOBAL: STATUS 0x10022604
char g_strVignette0[10];
// GLOBAL: STATUS 0x10022610
char g_strSShip_3[6];
// GLOBAL: STATUS 0x10022618
char g_strVignette1_0[10];
// GLOBAL: STATUS 0x10022624
char g_strSShip_4[6];
// GLOBAL: STATUS 0x1002262c
char g_strVignette2_0[10];
// GLOBAL: STATUS 0x10022638
char g_strSShip_5[6];
// GLOBAL: STATUS 0x10022640
char g_strVignette3[10];
// GLOBAL: STATUS 0x1002264c
char g_strSShip_6[6];
// GLOBAL: STATUS 0x10022654
char g_strVignetteDesc_0[14];
// GLOBAL: STATUS 0x10022664
char g_strCommon_4[7];
// GLOBAL: STATUS 0x1002266c
char g_strTitleD_2[8];
// GLOBAL: STATUS 0x10022674
char g_strSShip_7[6];
// GLOBAL: STATUS 0x1002267c
char g_strRamka_1[6];
// GLOBAL: STATUS 0x10022684
char g_strSShip_8[6];
// GLOBAL: STATUS 0x1002268c
char g_strEditChar[9];
// GLOBAL: STATUS 0x10022698
char g_strSShip_9[6];
// GLOBAL: STATUS 0x100226a0
char g_strEditHullPercent[16];
// GLOBAL: STATUS 0x100226b0
char g_strSShip_10[6];
// GLOBAL: STATUS 0x100226b8
char g_strEditRigPercent[15];
// GLOBAL: STATUS 0x100226c8
char g_strSShip_11[6];
// GLOBAL: STATUS 0x100226d0
char g_strEditHullHP[11];
// GLOBAL: STATUS 0x100226dc
char g_strSShip_12[6];
// GLOBAL: STATUS 0x100226e4
char g_strEditRigHP[10];
// GLOBAL: STATUS 0x100226f0
char g_strSShip_13[6];
// GLOBAL: STATUS 0x100226f8
char g_strEditHullRepair[15];
// GLOBAL: STATUS 0x10022708
char g_strSShip_14[6];
// GLOBAL: STATUS 0x10022710
char g_strEditRigRepair[14];
// GLOBAL: STATUS 0x10022720
char g_strSShip_15[6];
// GLOBAL: STATUS 0x10022728
char g_strEditLeaking[12];
// GLOBAL: STATUS 0x10022734
char g_strSShip_16[6];
// GLOBAL: STATUS 0x1002273c
char g_strEditMastBroken[15];
// GLOBAL: STATUS 0x1002274c
char g_strSShip_17[6];
// GLOBAL: STATUS 0x10022754
char g_strFormatShipKey[9];
// GLOBAL: STATUS 0x10022760
char g_strSShip_18[6];
// GLOBAL: STATUS 0x10022768
char g_strKeyRect[7];
// GLOBAL: STATUS 0x10022770
char g_strSShip_19[6];
// GLOBAL: STATUS 0x10022778
char g_strKeyLeaking[10];
// GLOBAL: STATUS 0x10022784
char g_strSShip_20[6];
// GLOBAL: STATUS 0x1002278c
char g_strTextHP[5];
// GLOBAL: STATUS 0x10022794
char g_strSShip_21[6];
// GLOBAL: STATUS 0x1002279c
char g_strKeyClass[8];
// GLOBAL: STATUS 0x100227a4
char g_strSShip_22[6];
// GLOBAL: STATUS 0x100227ac
char g_strKeySpeedrate[12];
// GLOBAL: STATUS 0x100227b8
char g_strSShip_23[6];
// GLOBAL: STATUS 0x100227c0
char g_strKeyTurnrate[11];
// GLOBAL: STATUS 0x100227cc
char g_strSShip_24[6];
// GLOBAL: STATUS 0x100227d4
char g_strKeyMaxcrew[10];
// GLOBAL: STATUS 0x100227e0
char g_strSShip_25[6];
// GLOBAL: STATUS 0x100227e8
char g_strKeyMincrew[10];
// GLOBAL: STATUS 0x100227f4
char g_strSShip_26[6];
// GLOBAL: STATUS 0x100227fc
char g_strKeyCapacity[11];
// GLOBAL: STATUS 0x10022808
char g_strSShip_27[6];
// GLOBAL: STATUS 0x10022810
char g_strKeyWeight[9];
// GLOBAL: STATUS 0x1002281c
char g_strSShip_28[6];
// GLOBAL: STATUS 0x10022824
char g_strKeyHull[7];
// GLOBAL: STATUS 0x1002282c
char g_strSShip_29[6];
// GLOBAL: STATUS 0x10022834
char g_strKeyRig[6];
// GLOBAL: STATUS 0x1002283c
char g_strSShip_30[6];
// GLOBAL: STATUS 0x10022844
char g_strKeyShipTypeName[15];
// GLOBAL: STATUS 0x10022854
char g_strSShip_31[6];
// GLOBAL: STATUS 0x1002285c
char g_strKeyGunports[11];
// GLOBAL: STATUS 0x10022868
char g_strSShip_32[6];
// GLOBAL: STATUS 0x10022870
char g_strKeyBoard[8];
// GLOBAL: STATUS 0x10022878
char g_strSShip_33[6];
// GLOBAL: STATUS 0x10022880
char g_strKeyStern[8];
// GLOBAL: STATUS 0x10022888
char g_strSShip_34[6];
// GLOBAL: STATUS 0x10022890
char g_strKeyCaliberSet[13];
// GLOBAL: STATUS 0x100228a0
char g_strSShip_35[6];
// GLOBAL: STATUS 0x100228a8
char g_strKeyCaliberAllowed[17];
// GLOBAL: STATUS 0x100228bc
char g_strSShip_36[6];
// GLOBAL: STATUS 0x100228c4
char g_strKeyShotweight[13];
// GLOBAL: STATUS 0x100228d4
char g_strSShip_37[6];
// GLOBAL: STATUS 0x100228dc
char g_strKeyFirerange[12];
// GLOBAL: STATUS 0x100228e8
char g_strSShip_38[6];
// GLOBAL: STATUS 0x100228f0
char g_strKeyReloadrate[13];
// GLOBAL: STATUS 0x10022900
char g_strSShip_39[6];
// GLOBAL: STATUS 0x10022908
char g_strEditShipTypeName[17];
// GLOBAL: STATUS 0x1002291c
char g_strSShip_40[6];
// GLOBAL: STATUS 0x10022924
char g_strEditShipName[13];
// GLOBAL: STATUS 0x10022934
char g_strSShip_41[6];
// GLOBAL: STATUS 0x1002293c
char g_strEditCannon[11];
// GLOBAL: STATUS 0x10022948
char g_strSShip_42[6];
// GLOBAL: STATUS 0x10022950
char g_strEditShipDesc[13];
// GLOBAL: STATUS 0x10022960
char g_strSShip_43[6];
// GLOBAL: STATUS 0x10022968
char g_strEditBuyButClass[14];
// GLOBAL: STATUS 0x10022978
char g_strSShip_44[6];
// GLOBAL: STATUS 0x10022980
char g_strTextGold[7];
// GLOBAL: STATUS 0x10022988
char g_strSShip_45[6];
// GLOBAL: STATUS 0x10022990
char g_strResourceTextsGoodsShipsNme[37];
// GLOBAL: STATUS 0x100229b8
char g_strResourceTextsGoodsShipsTxt[37];
// GLOBAL: STATUS 0x100229e0
char g_strShipspriteRect[16];
// GLOBAL: STATUS 0x100229f0
char g_strSShip_46[6];
// GLOBAL: STATUS 0x100229f8
char g_strRectCannon[9];
// GLOBAL: STATUS 0x10022a04
char g_strSShip_47[6];
// GLOBAL: STATUS 0x10022a0c
char g_strFormatShipyardWeaponKey[19];
// GLOBAL: STATUS 0x10022a20
char g_strGoodsGoodsS64Tga[21];
// GLOBAL: STATUS 0x10022a38
char g_strGoodsShipsLgTga[22];
// GLOBAL: STATUS 0x10022a50
char g_strFormatInt_51[3];
// GLOBAL: STATUS 0x10022a54
char g_strFormatFloat1[5];
// GLOBAL: STATUS 0x10022a5c
char g_strFormatFloat1_0[5];
// GLOBAL: STATUS 0x10022a64
char g_strFormatInt_52[3];
// GLOBAL: STATUS 0x10022a68
char g_strFormatInt_53[3];
// GLOBAL: STATUS 0x10022a6c
char g_strFormatInt_54[3];
// GLOBAL: STATUS 0x10022a70
char g_strFormatInt_55[3];
// GLOBAL: STATUS 0x10022a74
char g_strFormatPercent_56[5];
// GLOBAL: STATUS 0x10022a7c
char g_strFormatPercent_57[5];
// GLOBAL: STATUS 0x10022a84
char g_strFormatParenFraction[11];
// GLOBAL: STATUS 0x10022a90
char g_strFormatParenFraction_0[11];
// GLOBAL: STATUS 0x10022a9c
char g_strFormatParenFraction_1[11];
// GLOBAL: STATUS 0x10022aa8
char g_strKeyHullRepair0[14];
// GLOBAL: STATUS 0x10022ab8
char g_strSShip_48[6];
// GLOBAL: STATUS 0x10022ac0
char g_strKeyHullRepair1[14];
// GLOBAL: STATUS 0x10022ad0
char g_strSShip_49[6];
// GLOBAL: STATUS 0x10022ad8
char g_strKeyRigRepair0[13];
// GLOBAL: STATUS 0x10022ae8
char g_strSShip_50[6];
// GLOBAL: STATUS 0x10022af0
char g_strKeyRigRepair1[13];
// GLOBAL: STATUS 0x10022b00
char g_strSShip_51[6];
// GLOBAL: STATUS 0x10022b08
char g_strFormatInt_58[3];
// GLOBAL: STATUS 0x10022b0c
char g_strFormatIntPlusInt[8];
// GLOBAL: STATUS 0x10022b14
char g_strFormatInt_59[3];
// GLOBAL: STATUS 0x10022b18
char g_strFormatInt_60[3];
// GLOBAL: STATUS 0x10022b1c
char g_strFormatInt_61[3];
// GLOBAL: STATUS 0x10022b20
char g_strFormatInt_62[3];
// GLOBAL: STATUS 0x10022b24
char g_strFormatInt_63[3];
// GLOBAL: STATUS 0x10022b28
char g_strFormatInt_64[3];
// GLOBAL: STATUS 0x10022b2c
char g_strFormatStr_8[3];
// GLOBAL: STATUS 0x10022b34
char g_strBackground_3[11];
// GLOBAL: STATUS 0x10022b40
char g_strSStuff_28[7];
// GLOBAL: STATUS 0x10022b48
char g_strLbChest_3[9];
// GLOBAL: STATUS 0x10022b54
char g_strSStuff_29[7];
// GLOBAL: STATUS 0x10022b5c
char g_strLbStuff_3[9];
// GLOBAL: STATUS 0x10022b68
char g_strSStuff_30[7];
// GLOBAL: STATUS 0x10022b70
char g_strLbGoods_3[9];
// GLOBAL: STATUS 0x10022b7c
char g_strSStuff_31[7];
// GLOBAL: STATUS 0x10022b84
char g_strLbShip_3[8];
// GLOBAL: STATUS 0x10022b8c
char g_strSStuff_32[7];
// GLOBAL: STATUS 0x10022b94
char g_strLbLogBook_3[11];
// GLOBAL: STATUS 0x10022ba0
char g_strSStuff_33[7];
// GLOBAL: STATUS 0x10022ba8
char g_strLbExit_3[8];
// GLOBAL: STATUS 0x10022bb0
char g_strSStuff_34[7];
// GLOBAL: STATUS 0x10022bb8
char g_strLbOfficerFire[15];
// GLOBAL: STATUS 0x10022bc8
char g_strSStuff_35[7];
// GLOBAL: STATUS 0x10022bd0
char g_strLbOfficerUp[13];
// GLOBAL: STATUS 0x10022be0
char g_strSStuff_36[7];
// GLOBAL: STATUS 0x10022be8
char g_strLbOfficerDown[15];
// GLOBAL: STATUS 0x10022bf8
char g_strSStuff_37[7];
// GLOBAL: STATUS 0x10022c00
char g_strLbSkillUp[11];
// GLOBAL: STATUS 0x10022c0c
char g_strSStuff_38[7];
// GLOBAL: STATUS 0x10022c14
char g_strLbSkillDown[13];
// GLOBAL: STATUS 0x10022c24
char g_strSStuff_39[7];
// GLOBAL: STATUS 0x10022c2c
char g_strTitle0_3[7];
// GLOBAL: STATUS 0x10022c34
char g_strSStuff_40[7];
// GLOBAL: STATUS 0x10022c3c
char g_strRamkaCaptain[14];
// GLOBAL: STATUS 0x10022c4c
char g_strSStuff_41[7];
// GLOBAL: STATUS 0x10022c54
char g_strKeyCrewNum[10];
// GLOBAL: STATUS 0x10022c60
char g_strSStuff_42[7];
// GLOBAL: STATUS 0x10022c68
char g_strRectCrew[10];
// GLOBAL: STATUS 0x10022c74
char g_strSStuff_43[7];
// GLOBAL: STATUS 0x10022c7c
char g_strCrewIconTga[14];
// GLOBAL: STATUS 0x10022c8c
char g_strTitleD_3[8];
// GLOBAL: STATUS 0x10022c94
char g_strSStuff_44[7];
// GLOBAL: STATUS 0x10022c9c
char g_strEditSkillDesc[14];
// GLOBAL: STATUS 0x10022cac
char g_strSStuff_45[7];
// GLOBAL: STATUS 0x10022cb4
char g_strEditOfficerDesc[16];
// GLOBAL: STATUS 0x10022cc4
char g_strSStuff_46[7];
// GLOBAL: STATUS 0x10022ccc
char g_strEditCrewHireOnTavern[21];
// GLOBAL: STATUS 0x10022ce4
char g_strSStuff_47[7];
// GLOBAL: STATUS 0x10022cec
char g_strEditCrewAvail[14];
// GLOBAL: STATUS 0x10022cfc
char g_strSStuff_48[7];
// GLOBAL: STATUS 0x10022d04
char g_strEditCrewHFire[14];
// GLOBAL: STATUS 0x10022d14
char g_strSStuff_49[7];
// GLOBAL: STATUS 0x10022d1c
char g_strEditCrewPrice[14];
// GLOBAL: STATUS 0x10022d2c
char g_strSStuff_50[7];
// GLOBAL: STATUS 0x10022d34
char g_strEditHireFire[13];
// GLOBAL: STATUS 0x10022d44
char g_strSStuff_51[7];
// GLOBAL: STATUS 0x10022d4c
char g_strLbCrewHire[12];
// GLOBAL: STATUS 0x10022d58
char g_strSStuff_52[7];
// GLOBAL: STATUS 0x10022d60
char g_strLbCrewFire[12];
// GLOBAL: STATUS 0x10022d6c
char g_strSStuff_53[7];
// GLOBAL: STATUS 0x10022d74
char g_strLbCrewOk[10];
// GLOBAL: STATUS 0x10022d80
char g_strSStuff_54[7];
// GLOBAL: STATUS 0x10022d88
char g_strLbCrewCancel[14];
// GLOBAL: STATUS 0x10022d98
char g_strSStuff_55[7];
// GLOBAL: STATUS 0x10022da0
char g_strLbCrewLeft[12];
// GLOBAL: STATUS 0x10022dac
char g_strSStuff_56[7];
// GLOBAL: STATUS 0x10022db4
char g_strLbCrewRight[13];
// GLOBAL: STATUS 0x10022dc4
char g_strSStuff_57[7];
// GLOBAL: STATUS 0x10022dcc
char g_strTextCrewAvailable[16];
// GLOBAL: STATUS 0x10022ddc
char g_strSStuff_58[7];
// GLOBAL: STATUS 0x10022de4
char g_strTextCrewHire[11];
// GLOBAL: STATUS 0x10022df0
char g_strSStuff_59[7];
// GLOBAL: STATUS 0x10022df8
char g_strTextCrewFire[11];
// GLOBAL: STATUS 0x10022e04
char g_strSStuff_60[7];
// GLOBAL: STATUS 0x10022e0c
char g_strTextCrewPrice[12];
// GLOBAL: STATUS 0x10022e18
char g_strSStuff_61[7];
// GLOBAL: STATUS 0x10022e20
char g_strOfficersRect[14];
// GLOBAL: STATUS 0x10022e30
char g_strSStuff_62[7];
// GLOBAL: STATUS 0x10022e38
char g_strKeyOfficerName[14];
// GLOBAL: STATUS 0x10022e48
char g_strSStuff_63[7];
// GLOBAL: STATUS 0x10022e50
char g_strKeyOfficerType[14];
// GLOBAL: STATUS 0x10022e60
char g_strSStuff_64[7];
// GLOBAL: STATUS 0x10022e68
char g_strKeyOfficerRank[14];
// GLOBAL: STATUS 0x10022e78
char g_strSStuff_65[7];
// GLOBAL: STATUS 0x10022e80
char g_strKeyOfficerRankNum[17];
// GLOBAL: STATUS 0x10022e94
char g_strSStuff_66[7];
// GLOBAL: STATUS 0x10022e9c
char g_strKeyOfficerSalary[16];
// GLOBAL: STATUS 0x10022eac
char g_strSStuff_67[7];
// GLOBAL: STATUS 0x10022eb4
char g_strKeyOfficerGold[14];
// GLOBAL: STATUS 0x10022ec4
char g_strSStuff_68[7];
// GLOBAL: STATUS 0x10022ecc
char g_strKeyOfficerGoldNum[17];
// GLOBAL: STATUS 0x10022ee0
char g_strSStuff_69[7];
// GLOBAL: STATUS 0x10022ee8
char g_strKeyOfficerSkill[15];
// GLOBAL: STATUS 0x10022ef8
char g_strSStuff_70[7];
// GLOBAL: STATUS 0x10022f00
char g_strGoodsOfficersS1Tga[23];
// GLOBAL: STATUS 0x10022f18
char g_strGoodsOfficersS2Tga[23];
// GLOBAL: STATUS 0x10022f30
char g_strResourceTextsGoodsOfficersTxt[40];
// GLOBAL: STATUS 0x10022f58
char g_strResourceTextsGoodsOfficersNme[40];
// GLOBAL: STATUS 0x10022f80
char g_strGerbRect[10];
// GLOBAL: STATUS 0x10022f8c
char g_strSStuff_71[7];
// GLOBAL: STATUS 0x10022f94
char g_strKeyGerbName[11];
// GLOBAL: STATUS 0x10022fa0
char g_strSStuff_72[7];
// GLOBAL: STATUS 0x10022fa8
char g_strEditOfficer[12];
// GLOBAL: STATUS 0x10022fb4
char g_strSStuff_73[7];
// GLOBAL: STATUS 0x10022fbc
char g_strSkillsRect[12];
// GLOBAL: STATUS 0x10022fc8
char g_strSStuff_74[7];
// GLOBAL: STATUS 0x10022fd0
char g_strSkillDxdy[11];
// GLOBAL: STATUS 0x10022fdc
char g_strSStuff_75[7];
// GLOBAL: STATUS 0x10022fe4
char g_strSkillStart[12];
// GLOBAL: STATUS 0x10022ff0
char g_strSStuff_76[7];
// GLOBAL: STATUS 0x10022ff8
char g_strSkillEstart[13];
// GLOBAL: STATUS 0x10023008
char g_strSStuff_77[7];
// GLOBAL: STATUS 0x10023010
char g_strSkillBstart[13];
// GLOBAL: STATUS 0x10023020
char g_strSStuff_78[7];
// GLOBAL: STATUS 0x10023028
char g_strLbSkillAdd[12];
// GLOBAL: STATUS 0x10023034
char g_strSStuff_79[7];
// GLOBAL: STATUS 0x1002303c
char g_strLbSkillDel[12];
// GLOBAL: STATUS 0x10023048
char g_strSStuff_80[7];
// GLOBAL: STATUS 0x10023050
char g_strWhiteRect[11];
// GLOBAL: STATUS 0x1002305c
char g_strSStuff_81[7];
// GLOBAL: STATUS 0x10023064
char g_strPositionSkillAdd[11];
// GLOBAL: STATUS 0x10023070
char g_strSStuff_82[7];
// GLOBAL: STATUS 0x10023078
char g_strPositionSkillDel[11];
// GLOBAL: STATUS 0x10023084
char g_strSStuff_83[7];
// GLOBAL: STATUS 0x1002308c
char g_strKeySkillName[12];
// GLOBAL: STATUS 0x10023098
char g_strSStuff_84[7];
// GLOBAL: STATUS 0x100230a0
char g_strKeySkillPoints[14];
// GLOBAL: STATUS 0x100230b0
char g_strSStuff_85[7];
// GLOBAL: STATUS 0x100230b8
char g_strSkillsOrder[13];
// GLOBAL: STATUS 0x100230c8
char g_strSStuff_86[7];
// GLOBAL: STATUS 0x100230d4
char g_strGoodsSkillsS1Tga[21];
// GLOBAL: STATUS 0x100230ec
char g_strGoodsSkillsS2Tga[21];
// GLOBAL: STATUS 0x10023104
char g_strResourceTextsGoodsSkillsTxt[38];
// GLOBAL: STATUS 0x1002312c
char g_strResourceTextsGoodsSkillsNme[38];
// GLOBAL: STATUS 0x10023154
char g_strTextReputation[13];
// GLOBAL: STATUS 0x10023164
char g_strSStuff_87[7];
// GLOBAL: STATUS 0x10023170
char g_strKeyStaffCanHireOnTavern[23];
// GLOBAL: STATUS 0x10023188
char g_strSailing[8];
// GLOBAL: STATUS 0x10023190
char g_strCommerce[9];
// GLOBAL: STATUS 0x1002319c
char g_strRepair[7];
// GLOBAL: STATUS 0x100231a4
char g_strAccuracy[9];
// GLOBAL: STATUS 0x100231b0
char g_strReloadspeed[12];
// GLOBAL: STATUS 0x100231bc
char g_strHooking[8];
// GLOBAL: STATUS 0x100231c4
char g_strShielding[10];
// GLOBAL: STATUS 0x100231d0
char g_strCombat[7];
// GLOBAL: STATUS 0x100231d8
char g_strCoordination[13];
// GLOBAL: STATUS 0x100231f0
char g_strFormatIntStrInt[7];
// GLOBAL: STATUS 0x100231f8
char g_strFormatInt_65[3];
// GLOBAL: STATUS 0x100231fc
char g_strOfficerRect[13];
// GLOBAL: STATUS 0x1002320c
char g_strSStuff_97[7];
// GLOBAL: STATUS 0x10023214
char g_strFormatInt_66[3];
// GLOBAL: STATUS 0x10023218
char g_strDyOfficer[11];
// GLOBAL: STATUS 0x10023224
char g_strSStuff_98[7];
// GLOBAL: STATUS 0x1002322c
char g_strRamkaOfficer[14];
// GLOBAL: STATUS 0x1002323c
char g_strSStuff_99[7];
// GLOBAL: STATUS 0x10023244
char g_strFormatInt_67[3];
// GLOBAL: STATUS 0x10023248
char g_strFormatInt_68[3];
// GLOBAL: STATUS 0x1002324c
char g_strSampleAaa[4];
// GLOBAL: STATUS 0x10023254
char g_strFormatStrIntStrLine[9];
// GLOBAL: STATUS 0x10023260
char g_strKeyCaptain[10];
// GLOBAL: STATUS 0x1002326c
char g_strSStuff_88[7];
// GLOBAL: STATUS 0x10023274
char g_strKeyRank[7];
// GLOBAL: STATUS 0x1002327c
char g_strSStuff_89[7];
// GLOBAL: STATUS 0x10023284
char g_strKeyMoney[8];
// GLOBAL: STATUS 0x1002328c
char g_strSStuff_90[7];
// GLOBAL: STATUS 0x10023294
char g_strKeyFreeSkillPoints[18];
// GLOBAL: STATUS 0x100232a8
char g_strSStuff_91[7];
// GLOBAL: STATUS 0x100232b0
char g_strKeyExperience[13];
// GLOBAL: STATUS 0x100232c0
char g_strSStuff_92[7];
// GLOBAL: STATUS 0x100232c8
char g_strKeyNextRank[11];
// GLOBAL: STATUS 0x100232d4
char g_strSStuff_93[7];
// GLOBAL: STATUS 0x100232dc
char g_strKeyCrewNum_0[10];
// GLOBAL: STATUS 0x100232e8
char g_strSStuff_94[7];
// GLOBAL: STATUS 0x100232f0
char g_strKeyCrewSalary[13];
// GLOBAL: STATUS 0x10023300
char g_strSStuff_95[7];
// GLOBAL: STATUS 0x10023308
char g_strKeyReputation[13];
// GLOBAL: STATUS 0x10023318
char g_strSStuff_96[7];
// GLOBAL: STATUS 0x10023320
char g_strFormatStr_9[3];
// GLOBAL: STATUS 0x10023324
char g_strCharS[2];
// GLOBAL: STATUS 0x10023328
char g_strFormatStr_11[3];
// GLOBAL: STATUS 0x1002332c
char g_strFormatStr_12[3];
// GLOBAL: STATUS 0x10023330
char g_strSampleAbcd_0[5];
// GLOBAL: STATUS 0x10023338
char g_strFormatStr_15[3];
// GLOBAL: STATUS 0x1002333c
char g_strSampleAbcd_1[5];
// GLOBAL: STATUS 0x10023344
char g_strFormatStr_16[3];
// GLOBAL: STATUS 0x10023348
char g_strDefaultTitleClick[6];
// GLOBAL: STATUS 0x10023350
char g_strSampleAbcd[5];
// GLOBAL: STATUS 0x10023358
char g_strTokenDelimiters[17];
// GLOBAL: STATUS 0x1002336c
char g_strFormatInt_69[3];
// GLOBAL: STATUS 0x10023374
char g_strResourceTextsIniInterfaceIni[36];
// GLOBAL: STATUS 0x100233a0
char g_strIniMainSection[5];
// GLOBAL: STATUS 0x100233ac
char g_strFormatHashTag_20[5];
// GLOBAL: STATUS 0x100233b4
char g_strFormatHashTag_13[5];
// GLOBAL: STATUS 0x100233c8
char g_strFormatInt4[12];
// GLOBAL: STATUS 0x100233d4
char g_strFormatInt4Str_0[15];
// GLOBAL: STATUS 0x100233e4
char g_strFormatInt4_0[12];
// GLOBAL: STATUS 0x100233f0
char g_strFormatInt4Str[15];
// GLOBAL: STATUS 0x10023400
char g_strFormatInt2_5[6];
// GLOBAL: STATUS 0x10023408
char g_strErrorNewFontNoApi[39];
// GLOBAL: STATUS 0x10023430
char g_strResourceIniDir[14];
// GLOBAL: STATUS 0x10023440
char g_strFontsIni[10];
// GLOBAL: STATUS 0x1002344c
char g_strFormatFontConfig[12];
// GLOBAL: STATUS 0x10023458
char g_strAppNameSeaDogs[8];
// GLOBAL: STATUS 0x1002348c
char g_strReadMode[2];
// GLOBAL: STATUS 0x10023494
char g_strFormatStrStr[5];
// GLOBAL: STATUS 0x1002349c
char g_strFormatStrStr_0[5];
// GLOBAL: STATUS 0x100234a4
char g_strReadBinaryMode[3];
// GLOBAL: STATUS 0x100234a8
char g_strWriteBinaryMode[4];
// GLOBAL: STATUS 0x100213ac
char g_fmtSpeedrate[3];
// GLOBAL: STATUS 0x100213bc
char g_fmtTurnrate[3];
// GLOBAL: STATUS 0x100214d0
char g_fmtDamage[3];
// GLOBAL: STATUS 0x10021b38
char g_xoDelim[2];
// GLOBAL: STATUS 0x10021b44
char g_yoDelim[2];
// GLOBAL: STATUS 0x10021b50
char g_xlDelim[2];
// GLOBAL: STATUS 0x10021b5c
char g_ylDelim[2];
// GLOBAL: STATUS 0x10021b68
char g_xrDelim[2];
// GLOBAL: STATUS 0x10021b74
char g_yrDelim[2];
// GLOBAL: STATUS 0x10021b84
char g_textFontDelim[2];
// GLOBAL: STATUS 0x10021b98
char g_textFileQuote[2];
// GLOBAL: STATUS 0x10021bb8
char g_textTextQuote[2];
// GLOBAL: STATUS 0x10021bc4
char g_textRunQuote[2];
// GLOBAL: STATUS 0x10021be8
char g_editFontDelim[2];
// GLOBAL: STATUS 0x10021bfc
char g_editTypeDelim[2];
// GLOBAL: STATUS 0x10021c0c
char g_editShadowDelim[2];
// GLOBAL: STATUS 0x10021c18
char g_editDxQuote[2];
// GLOBAL: STATUS 0x10021c24
char g_editDyQuote[2];
// GLOBAL: STATUS 0x10021c5c
char g_labelFontDelim[2];
// GLOBAL: STATUS 0x10021c70
char g_labelTextQuote[2];
// GLOBAL: STATUS 0x10021c78
char g_labelDxQuote[2];
// GLOBAL: STATUS 0x10021c84
char g_labelDyQuote[2];
// GLOBAL: STATUS 0x10021ce0
char g_buttonFontDelim[2];
// GLOBAL: STATUS 0x10021cf4
char g_buttonFileQuote[2];
// GLOBAL: STATUS 0x10021d0c
char g_buttonTypeDelim[2];
// GLOBAL: STATUS 0x10021d1c
char g_buttonAltTextQuote[2];
// GLOBAL: STATUS 0x10021d28
char g_buttonTextQuote[2];
// GLOBAL: STATUS 0x10021d50
char g_buttonRunQuote[2];
// GLOBAL: STATUS 0x10022b30
char g_pipeSpace[3];
// GLOBAL: STATUS 0x100230d0
char g_skillOrderDelim[2];
// GLOBAL: STATUS 0x1002316c
char g_reputationDelim[2];
// GLOBAL: STATUS 0x100231e8
char g_skillPointsPlus[2];
// GLOBAL: STATUS 0x100231ec
char g_skillPointsMinus[2];
// GLOBAL: STATUS 0x10023250
char g_officerSkillPlus[2];
// STRING: STATUS 0x10023370
// "\\"
// GLOBAL: STATUS 0x10023398
char g_iniHashMarker[2];
// GLOBAL: STATUS 0x1002339c
char g_iniKeyDelim[2];
// GLOBAL: STATUS 0x100233a8
char g_iniNextMarker[2];
// GLOBAL: STATUS 0x100233bc
char g_atMarker[2];
// GLOBAL: STATUS 0x100233c0
char g_atKeyDelim[2];
// GLOBAL: STATUS 0x100233c4
char g_atNextMarker[2];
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
STATUS_API * g_api;
// GLOBAL: STATUS 0x10025ec4
VAPI_DISPATCH_OBJECT * g_dispatch;
// GLOBAL: STATUS 0x10025ec8
API2D * g_api2d;
// GLOBAL: STATUS 0x10025638
LOG * g_log;
// GLOBAL: STATUS 0x10025edc
STATUS_FONT * g_uiFont;
// GLOBAL: STATUS 0x10025ebc
STATUS_PATH * g_path;
// GLOBAL: STATUS 0x1002451c
STATUS_DATA * g_data;
// GLOBAL: STATUS 0x10025ef4
STATUS_PLAYER * g_player;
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
dword g_currentSurface;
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
STATUS_PLAYER * g_partyPlayer;
// GLOBAL: STATUS 0x10025efc
int g_partyShipIndex;
// GLOBAL: STATUS 0x10024520
int g_partyIndex;
// GLOBAL: STATUS 0x10025528
int g_partyCount;
// GLOBAL: STATUS 0x1002408c
STATUS_PLAYER * g_party[8];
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
STATUS_API * g_uiApi;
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
int g_blendWidth;
// GLOBAL: STATUS 0x10025f9c
int g_blendHeight;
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
// ?Init@Entity@@UAEKPAX@Z

// FUNCTION: STATUS 0x10001030 SYMBOL
// ?ProcessMessage@Entity@@UAEKKKK@Z

// FUNCTION: STATUS 0x10001040 SYMBOL
// ??_GEntity@@UAEPAXI@Z

// FUNCTION: STATUS 0x10001060 SYMBOL
// ??0STATUS_IDF@@QAE@XZ

// FUNCTION: STATUS 0x100010b0 SYMBOL
// ??_ESTATUS_IDF@@UAEPAXI@Z

// FUNCTION: STATUS 0x10001130 SYMBOL
// ??1STATUS_IDF@@UAE@XZ

// FUNCTION: STATUS 0x100011a0 SYMBOL
// ?Open@STATUS_IDF@@UAEHPBD@Z

// FUNCTION: STATUS 0x10001270 SYMBOL
// ?Close@STATUS_IDF@@QAEXXZ

// FUNCTION: STATUS 0x100012d0 SYMBOL
// ?LoadIndex@STATUS_IDF@@QAEHXZ

// FUNCTION: STATUS 0x100013a0 SYMBOL
// ?LoadRecord@STATUS_IDF@@QAEHH@Z

// FUNCTION: STATUS 0x10001580 SYMBOL
// ?FindField@STATUS_IDF@@QAEPBDHPBD@Z

// FUNCTION: STATUS 0x100015f0 SYMBOL
// ??0CLogBook@@QAE@XZ

// FUNCTION: STATUS 0x10001640 SYMBOL
// ?Stop@UI_PANEL@@UAEKXZ

// FUNCTION: STATUS 0x10001650 SYMBOL
// ?Ready@UI_PANEL@@UAEKXZ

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
// ?Realize@CLogBook@@UAEKXZ

// FUNCTION: STATUS 0x10002280 SYMBOL
// ?Execute@CLogBook@@UAEKK@Z

// FUNCTION: STATUS 0x10002360 SYMBOL
// ?ProcessMessage@UI_PANEL@@UAEKPAE@Z

// FUNCTION: STATUS 0x10002370 SYMBOL
// ?ProcessMessage@CLogBook@@UAEKKKK@Z

// FUNCTION: STATUS 0x10002440 SYMBOL
// ?NewPage@CLogBook@@QAEXJ@Z

// FUNCTION: STATUS 0x10002650 SYMBOL
// ?ButtonCallback@CLogBook@@SIXPAVCButton@@PAV1@@Z

// FUNCTION: STATUS 0x100027b0 SYMBOL
// ?EditHelpCallback@CLogBook@@SIXPAVCEdit@@PAV1@@Z

// FUNCTION: STATUS 0x10002970 SYMBOL
// ?UpdateExperience@STATUS_PLAYER@@QAEHH@Z

// FUNCTION: STATUS 0x10002ad0 SYMBOL
// ?FireSlot@STATUS_PLAYER@@QAEHPAU1@@Z

// FUNCTION: STATUS 0x10002b20 SYMBOL
// ??0STATUS_DATA@@QAE@XZ

// FUNCTION: STATUS 0x10002b60 SYMBOL
// ??1STATUS_DATA@@QAE@XZ

// FUNCTION: STATUS 0x10002b70 SYMBOL
// ?LoadShips@STATUS_DATA@@QAEHXZ

// FUNCTION: STATUS 0x100032d0 SYMBOL
// ?LoadCannons@STATUS_DATA@@QAEHXZ

// FUNCTION: STATUS 0x10003630 SYMBOL
// ?LoadNations@STATUS_DATA@@QAEHXZ

// FUNCTION: STATUS 0x100037b0 SYMBOL
// ?LoadOfficers@STATUS_DATA@@QAEHXZ

// FUNCTION: STATUS 0x10003b30 SYMBOL
// ?LoadItems@STATUS_DATA@@QAEHXZ

// FUNCTION: STATUS 0x10003ca0 SYMBOL
// ?FindSkill@STATUS_DATA@@QAEHPBD@Z

// FUNCTION: STATUS 0x10003d00 SYMBOL
// ?FindIsland@STATUS_DATA@@QAEHPBD@Z

// FUNCTION: STATUS 0x10003d60 SYMBOL
// ?LoadSkills@STATUS_DATA@@QAEHXZ

// FUNCTION: STATUS 0x10003fa0 SYMBOL
// ?LoadIslands@STATUS_DATA@@QAEHXZ

// FUNCTION: STATUS 0x100042d0 SYMBOL
// ?CheckAll@STATUS_DATA@@QAEXXZ

// FUNCTION: STATUS 0x10004360 SYMBOL
// ?CreateEntity@@YAPAVEntity@@PAD@Z

// FUNCTION: STATUS 0x10004380 SYMBOL
// ??_ESTATUS@@UAEPAXI@Z

// FUNCTION: STATUS 0x100043d0 SYMBOL
// ??1STATUS@@UAE@XZ

// FUNCTION: STATUS 0x100044f0 SYMBOL
// ??1Entity@@UAE@XZ

// FUNCTION: STATUS 0x10004500 SYMBOL
// ?Init@STATUS@@UAEKPAX@Z

// FUNCTION: STATUS 0x100049d0 SYMBOL
// ?STATUS_GetIniRect@@YIXPBD0HHHHPAUtagRECT@@@Z

// FUNCTION: STATUS 0x10004ab0 SYMBOL
// ?STATUS_SwitchScreen@@YIXH@Z

// FUNCTION: STATUS 0x10004ae0 SYMBOL
// ?Execute@STATUS@@UAEKK@Z

// FUNCTION: STATUS 0x10005000 SYMBOL
// ?Realize@STATUS@@UAEJKJ@Z

// FUNCTION: STATUS 0x100050f0 SYMBOL
// ?ProcessMessage@STATUS@@UAEKPAE@Z

// FUNCTION: STATUS 0x10005200 SYMBOL
// ?ProcessMessage@STATUS@@UAEKKKK@Z

// FUNCTION: STATUS 0x100052b0 SYMBOL
// ?STATUS_ParseRect@@YIXPBDPAUtagRECT@@PAH2@Z

// FUNCTION: STATUS 0x100054e0 SYMBOL
// ?STATUS_CreateText@@YIHPBD0HPAUSTATUS_ITEM_DESC@@@Z

// FUNCTION: STATUS 0x100058f0 SYMBOL
// ?STATUS_CreateEdit@@YIPAVCEdit@@PBD0HHHPAXPAVSTATUS_UI_WRAPPER@@@Z

// FUNCTION: STATUS 0x10005c40 SYMBOL
// ?STATUS_CreateLabel@@YIHPBD0HPAUSTATUS_LABEL_DESC@@HHHH@Z

// FUNCTION: STATUS 0x10006110 SYMBOL
// ?STATUS_CreateButton@@YIHPBD0HHHHHPAXPAUSTATUS_ITEM_DESC@@PAVSTATUS_UI_WRAPPER@@@Z

// FUNCTION: STATUS 0x100068c0 SYMBOL
// ?STATUS_EditTextCallback@@YIXPAVCEdit@@PAVUI_PANEL@@@Z

// FUNCTION: STATUS 0x10006c90 SYMBOL
// ?STATUS_CreateScroll@@YIPAVCScroll@@PBD0HPAVSTATUS_UI_WRAPPER@@HPAXH2@Z

// FUNCTION: STATUS 0x10006cf0 SYMBOL
// ?STATUS_FindShipIndex@@YIHPAUSTATUS_PLAYER@@@Z

// FUNCTION: STATUS 0x10006d50 SYMBOL
// ?STATUS_LoadGoods@@YIXXZ

// FUNCTION: STATUS 0x10006e80 SYMBOL
// ?STATUS_CalcCargoWeight@@YIHPAUSTATUS_PLAYER@@@Z

// FUNCTION: STATUS 0x10006ee0 SYMBOL
// ??0CSChest@@QAE@XZ

// FUNCTION: STATUS 0x10006f20 SYMBOL
// ??1CSChest@@QAE@XZ

// FUNCTION: STATUS 0x10006fd0 SYMBOL
// ?Init@CSChest@@UAEXXZ

// FUNCTION: STATUS 0x10007470 SYMBOL
// ?Start@CSChest@@UAEXXZ

// FUNCTION: STATUS 0x100075a0 SYMBOL
// ?Stop@CSChest@@UAEKXZ

// FUNCTION: STATUS 0x100075b0 SYMBOL
// ?Realize@CSChest@@UAEKXZ

// FUNCTION: STATUS 0x10007690 SYMBOL
// ?Execute@CSChest@@UAEKK@Z

// FUNCTION: STATUS 0x10007790 SYMBOL
// ?DrawInventory@CSChest@@QAEXXZ

// FUNCTION: STATUS 0x100079b0 SYMBOL
// ?ProcessMessage@CSChest@@UAEKKKK@Z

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
// ?Realize@CSGoods@@UAEKXZ

// FUNCTION: STATUS 0x10008d30 SYMBOL
// ?CalculateVirtualWeight@CSGoods@@QAEJXZ

// FUNCTION: STATUS 0x10008dc0 SYMBOL
// ?DrawTovars@CSGoods@@QAEXXZ

// FUNCTION: STATUS 0x100090c0 SYMBOL
// ?Execute@CSGoods@@UAEKK@Z

// FUNCTION: STATUS 0x10009190 SYMBOL
// ?ProcessMessage@CSGoods@@UAEKPAE@Z

// FUNCTION: STATUS 0x100091d0 SYMBOL
// ?ProcessMessage@CSGoods@@UAEKKKK@Z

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
// ?Stop@CSShip@@UAEKXZ

// FUNCTION: STATUS 0x1000a900 SYMBOL
// ?Start@CSShip@@UAEXXZ

// FUNCTION: STATUS 0x1000abb0 SYMBOL
// ?DrawInfo@CSShip@@QAEXXZ

// FUNCTION: STATUS 0x1000b370 SYMBOL
// ?Realize@CSShip@@UAEKXZ

// FUNCTION: STATUS 0x1000b450 SYMBOL
// ?Execute@CSShip@@UAEKK@Z

// FUNCTION: STATUS 0x1000b510 SYMBOL
// ?ProcessMessage@CSShip@@UAEKKKK@Z

// FUNCTION: STATUS 0x1000b5e0 SYMBOL
// ?ButtonCallback@CSShip@@SIXPAVCButton@@PAV1@@Z

// FUNCTION: STATUS 0x1000b7d0 SYMBOL
// ?EditHelpCallback@CSShip@@SIXPAVCEdit@@PAV1@@Z

// FUNCTION: STATUS 0x1000b970 SYMBOL
// ?EditShipNameCallback@CSShip@@SIXPAVCEdit@@PAV1@@Z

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
// ?Realize@CSStuff@@UAEKXZ

// FUNCTION: STATUS 0x1000dca0 SYMBOL
// ?Execute@CSStuff@@UAEKK@Z

// FUNCTION: STATUS 0x1000dd70 SYMBOL
// ?FireCurrentOfficer@CSStuff@@QAEXXZ

// FUNCTION: STATUS 0x1000dea0 SYMBOL
// ?ProcessMessage@CSStuff@@UAEKKKK@Z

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
// ?Setup@CButton@@QAEHKPAUtagRECT@@KKKK@Z

// FUNCTION: STATUS 0x1000eed0 SYMBOL
// ?Update@CButton@@UAEXXZ

// FUNCTION: STATUS 0x1000ef10 SYMBOL
// ?SetState@CButton@@QAEXH@Z

// FUNCTION: STATUS 0x1000ef60 SYMBOL
// ?SetEnabled@CButton@@UAEXK@Z

// FUNCTION: STATUS 0x1000ef90 SYMBOL
// ?PointInRect@CButton@@UAEKPAH0@Z

// FUNCTION: STATUS 0x1000efa0 SYMBOL
// ?ProcessMessage@CButton@@UAEKPAHKKK@Z

// FUNCTION: STATUS 0x1000f2f0 SYMBOL
// ??0CEdit@@QAE@XZ

// FUNCTION: STATUS 0x1000f320 SYMBOL
// ?Setup@CEdit@@QAEHKPAUtagRECT@@PBDHKPAX2@Z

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
// ??0STATUS_PATH@@QAE@PBD00@Z

// FUNCTION: STATUS 0x10010090 SYMBOL
// ?ResolveIni@STATUS_PATH@@QAEPBDPAD@Z

// FUNCTION: STATUS 0x10010210 SYMBOL
// ?ResolveHashString@STATUS_PATH@@QAEPBDPADPBD@Z

// FUNCTION: STATUS 0x10010240 SYMBOL
// ?ResolveAt@STATUS_PATH@@QAEPBDPBDPAD@Z

// FUNCTION: STATUS 0x100104b0 SYMBOL
// ?GetValue@STATUS_PATH@@QAEXPBD0PAD@Z

// FUNCTION: STATUS 0x100105c0 SYMBOL
// ?GetString@STATUS_PATH@@QAEPADPBD0@Z

// FUNCTION: STATUS 0x100106e0 SYMBOL
// ?GetText@STATUS_PATH@@QAEPBDPBD0PAD@Z

// FUNCTION: STATUS 0x10010840 SYMBOL
// ?ExpandText@STATUS_PATH@@QAEXPAD@Z

// FUNCTION: STATUS 0x100108d0 SYMBOL
// ?GetRectScaled@STATUS_PATH@@QAEXPBD0PAHMM@Z

// FUNCTION: STATUS 0x10010a40 SYMBOL
// ?GetRect@STATUS_PATH@@QAEXPBD0PAH@Z

// FUNCTION: STATUS 0x10010b90 SYMBOL
// ?GetRectEx@STATUS_PATH@@QAEXPBD0PAHMM@Z

// FUNCTION: STATUS 0x10010d30 SYMBOL
// ?GetRectWithText@STATUS_PATH@@QAEXPBD0PAHPAD@Z

// FUNCTION: STATUS 0x10010e90 SYMBOL
// ?GetPair@STATUS_PATH@@QAEHPBD0PAH@Z

// FUNCTION: STATUS 0x10010fb0 SYMBOL
// ?GetPairScaled@STATUS_PATH@@QAEXPBD0PAHMM@Z

// FUNCTION: STATUS 0x100110f0 SYMBOL
// ??0STATUS_UI_WRAPPER@@QAE@PAVVAPI@@K@Z

// FUNCTION: STATUS 0x10011190 SYMBOL
// ?ReleaseWidgets@STATUS_UI_WRAPPER@@QAEXXZ

// FUNCTION: STATUS 0x100111f0 SYMBOL
// ?SetMousePosition@STATUS_UI_WRAPPER@@QAEXKK@Z

// FUNCTION: STATUS 0x10011210 SYMBOL
// ?CreateButton@STATUS_UI_WRAPPER@@QAEPAVCButton@@KPAUtagRECT@@HHKK@Z

// FUNCTION: STATUS 0x10011300 SYMBOL
// ?CreateEdit@STATUS_UI_WRAPPER@@QAEPAVCEdit@@KPAUtagRECT@@PAVSTATUS_FONT@@PBDHKHH@Z

// FUNCTION: STATUS 0x10011400 SYMBOL
// ?CreateCustomControl@STATUS_UI_WRAPPER@@QAEPAVCScroll@@KPAUtagRECT@@HHH@Z

// FUNCTION: STATUS 0x100114f0 SYMBOL
// ?RemoveWidget@STATUS_UI_WRAPPER@@QAEHPAVCControl@@@Z

// FUNCTION: STATUS 0x10011550 SYMBOL
// ?UpdateAll@STATUS_UI_WRAPPER@@QAEXXZ

// FUNCTION: STATUS 0x100115b0 SYMBOL
// ?SetModal@STATUS_UI_WRAPPER@@QAEKK@Z

// FUNCTION: STATUS 0x10011670 SYMBOL
// ?ProcessMessage@STATUS_UI_WRAPPER@@QAEKPAUtagPOINT@@KKK@Z

// FUNCTION: STATUS 0x10011ab0 SYMBOL
// ?BlendSurfaces@STATUS_FONT@@QAEXHH@Z

// FUNCTION: STATUS 0x10011d50 SYMBOL
// ?ClipBlit@STATUS_FONT@@QAEXKPAUtagRECT@@0@Z

// FUNCTION: STATUS 0x10011e90 SYMBOL
// ??0STATUS_FONT@@QAE@PAVVAPI@@PAVAPI2D@@@Z

// FUNCTION: STATUS 0x10011fa0 SYMBOL
// ??1STATUS_FONT@@QAE@XZ

// FUNCTION: STATUS 0x10012020 SYMBOL
// ?GetFont@STATUS_FONT@@QAEHPADH@Z

// FUNCTION: STATUS 0x10012280 SYMBOL
// ?STATUS_DrawText@@YAJPAVSTATUS_FONT@@PADHHHHHHK1ZZ

// FUNCTION: STATUS 0x10012680 SYMBOL
// ?Measure@STATUS_FONT@@QAEXPBDHH0PAH1@Z

// FUNCTION: STATUS 0x10012740 SYMBOL
// ?GetFontId@STATUS_FONT@@QAEHPBDH@Z

// FUNCTION: STATUS 0x10012760 SYMBOL
// ?MeasureFont@STATUS_FONT@@QAEXHPBDPAH1@Z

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
// ?STATUS_LoadTextFromFile@@YIXPADPAXI@Z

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
class STATUS_IDF {};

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
