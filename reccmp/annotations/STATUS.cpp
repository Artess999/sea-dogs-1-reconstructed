// reccmp catalogue for STATUS (first pass, in progress).
// Nameref markers only: not compiled and in no project.
// Addresses are the reference image's.
//
// Audit documentation (non-marker evidence; see notes/status.md):
// UNCOVERED: 0x1000e11c is the byte lookup table of CSStuff::ProcessMessage;
// its jump pointer table starts at 0x1000e10c (padding/table byte 0x1000e10b);
// data, not a game body.  It is recorded as LIBRARY below only so
// ref_inventory --check-catalogue does not lose the body class.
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
char aClogbookInit[17];
// GLOBAL: STATUS 0x1001d160
char aClogbookStart[18];
// GLOBAL: STATUS 0x1001d174
char aVoidClogbookSe[39];
// GLOBAL: STATUS 0x1001d19c
char aClogbookLoadfi[35];
// GLOBAL: STATUS 0x1001d1c0
char aClogbookListpa[29];
// GLOBAL: STATUS 0x1001d1e0
char aClogbookRealiz[20];
// GLOBAL: STATUS 0x1001d1f4
char aClogbookExecut[20];
// GLOBAL: STATUS 0x1001d208
char aClogbookProces_0[40];
// GLOBAL: STATUS 0x1001d230
char aClogbookProces[63];
// GLOBAL: STATUS 0x1001d270
char aClogbookNewpag[30];
// GLOBAL: STATUS 0x1001d290
char aClogbookButton[49];
// GLOBAL: STATUS 0x1001d2c4
char aClogbookEdithe[49];
// GLOBAL: STATUS 0x1001d32c
char aBoolStatusInit[32];
// GLOBAL: STATUS 0x1001d34c
char aStatusExecuteD[33];
// GLOBAL: STATUS 0x1001d370
char aStatusGetPlaye[20];
// GLOBAL: STATUS 0x1001d384
char aStatusGetIslan[25];
// GLOBAL: STATUS 0x1001d3a0
char aStatusFillPart[25];
// GLOBAL: STATUS 0x1001d3bc
char aStatusRealizeD[53];
// GLOBAL: STATUS 0x1001d3f4
char aStatusProcessm[38];
// GLOBAL: STATUS 0x1001d41c
char aStatusProcessm_0[61];
// GLOBAL: STATUS 0x1001d4a4
char aCschestCschest_0[19];
// GLOBAL: STATUS 0x1001d4b8
char aCschestCschest[20];
// GLOBAL: STATUS 0x1001d4cc
char aVoidCschestIni[21];
// GLOBAL: STATUS 0x1001d4e4
char aVoidCschestSta[22];
// GLOBAL: STATUS 0x1001d4fc
char aBoolCschestSto[21];
// GLOBAL: STATUS 0x1001d514
char aBoolCschestRea[24];
// GLOBAL: STATUS 0x1001d52c
char aBoolCschestExe[39];
// GLOBAL: STATUS 0x1001d554
char aVoidCschestDra[30];
// GLOBAL: STATUS 0x1001d574
char aBoolCschestPro_0[44];
// GLOBAL: STATUS 0x1001d5a0
char aBoolCschestPro[67];
// GLOBAL: STATUS 0x1001d5e4
char aVoidCschestBut[53];
// GLOBAL: STATUS 0x1001d61c
char aVoidCschestEdi_0[53];
// GLOBAL: STATUS 0x1001d654
char aVoidCschestEdi_1[55];
// GLOBAL: STATUS 0x1001d68c
char aVoidCschestNew[47];
// GLOBAL: STATUS 0x1001d6bc
char aSprintf[8];
// GLOBAL: STATUS 0x1001d6c4
char aLoadtextfromfi[41];
// GLOBAL: STATUS 0x1001d6f0
char aEditinvtextSet[28];
// GLOBAL: STATUS 0x1001d70c
char aEditinvtextCur[27];
// GLOBAL: STATUS 0x1001d728
char aVoidCschestEdi[58];
// GLOBAL: STATUS 0x1001d764
char aVoidCschestScr[51];
// GLOBAL: STATUS 0x1001d7c4
char aCsgoodsCsgoods_0[19];
// GLOBAL: STATUS 0x1001d7d8
char aCsgoodsCsgoods[20];
// GLOBAL: STATUS 0x1001d7ec
char aVoidCsgoodsIni[21];
// GLOBAL: STATUS 0x1001d804
char aVoidCsgoodsSta[22];
// GLOBAL: STATUS 0x1001d81c
char aBoolCsgoodsRea[24];
// GLOBAL: STATUS 0x1001d834
char aLongCsgoodsCal[39];
// GLOBAL: STATUS 0x1001d85c
char aVoidCsgoodsDra[27];
// GLOBAL: STATUS 0x1001d878
char aBoolCsgoodsExe[39];
// GLOBAL: STATUS 0x1001d8a0
char aBoolCsgoodsPro_0[44];
// GLOBAL: STATUS 0x1001d8cc
char aBoolCsgoodsPro[67];
// GLOBAL: STATUS 0x1001d910
char aVoidCsgoodsBut[53];
// GLOBAL: STATUS 0x1001d948
char aVoidCsgoodsEdi[53];
// GLOBAL: STATUS 0x1001d980
char aVoidCsgoodsScr[51];
// GLOBAL: STATUS 0x1001d9b4
char aVoidCsgoodsNew[44];
// GLOBAL: STATUS 0x1001d9e0
char aVoidCsgoodsIsd[29];
// GLOBAL: STATUS 0x1001da00
char aVoidCsgoodsEdi_0[58];
// GLOBAL: STATUS 0x1001da64
char aCsshipCsship_0[17];
// GLOBAL: STATUS 0x1001da78
char aCsshipCsship[18];
// GLOBAL: STATUS 0x1001da8c
char aVoidCsshipInit[20];
// GLOBAL: STATUS 0x1001daa0
char aBoolCsshipStop[20];
// GLOBAL: STATUS 0x1001dab4
char aVoidCsshipStar[21];
// GLOBAL: STATUS 0x1001dacc
char aVoidCsshipDraw[24];
// GLOBAL: STATUS 0x1001dae4
char aBoolCsshipReal[23];
// GLOBAL: STATUS 0x1001dafc
char aBoolCsshipExec[38];
// GLOBAL: STATUS 0x1001db24
char aBoolCsshipProc_0[43];
// GLOBAL: STATUS 0x1001db50
char aBoolCsshipProc[66];
// GLOBAL: STATUS 0x1001db94
char aVoidCsshipButt[52];
// GLOBAL: STATUS 0x1001dbc8
char aVoidCsshipEdit[52];
// GLOBAL: STATUS 0x1001dbfc
char aVoidCsshipEdit_0[56];
// GLOBAL: STATUS 0x1001dc68
char aCsstuffInit[16];
// GLOBAL: STATUS 0x1001dc78
char aCsstuffStart[17];
// GLOBAL: STATUS 0x1001dc8c
char aCsstuffGetskil[36];
// GLOBAL: STATUS 0x1001dcb0
char aCsstuffGetskil_0[70];
// GLOBAL: STATUS 0x1001dcf8
char aCsstuffDrawski[22];
// GLOBAL: STATUS 0x1001dd10
char aCsstuffAddones[28];
// GLOBAL: STATUS 0x1001dd2c
char aCsstuffDelones[28];
// GLOBAL: STATUS 0x1001dd48
char aCsstuffProcess_0[32];
// GLOBAL: STATUS 0x1001dd68
char aCsstuffRealize[19];
// GLOBAL: STATUS 0x1001dd7c
char aCsstuffExecute[34];
// GLOBAL: STATUS 0x1001dda0
char aCsstuffProcess_1[39];
// GLOBAL: STATUS 0x1001ddc8
char aCsstuffFirecur[30];
// GLOBAL: STATUS 0x1001dde8
char aCsstuffProcess[62];
// GLOBAL: STATUS 0x1001de28
char aCsstuffDrawcre[20];
// GLOBAL: STATUS 0x1001de3c
char aCsstuffCalcula[33];
// GLOBAL: STATUS 0x1001de60
char aCsstuffButtonc[48];
// GLOBAL: STATUS 0x1001de90
char aCsstuffEdithel[48];
// GLOBAL: STATUS 0x10021040
char aBackground[11];
// GLOBAL: STATUS 0x1002104c
char aLogbook[8];
// GLOBAL: STATUS 0x10021054
char aLbChest[9];
// GLOBAL: STATUS 0x10021060
char aSstuff[7];
// GLOBAL: STATUS 0x10021068
char aLbStuff[9];
// GLOBAL: STATUS 0x10021074
char aSstuff_0[7];
// GLOBAL: STATUS 0x1002107c
char aLbGoods[9];
// GLOBAL: STATUS 0x10021088
char aSstuff_1[7];
// GLOBAL: STATUS 0x10021090
char aLbShip[8];
// GLOBAL: STATUS 0x10021098
char aSstuff_2[7];
// GLOBAL: STATUS 0x100210a0
char aLbLogbook[11];
// GLOBAL: STATUS 0x100210ac
char aSstuff_3[7];
// GLOBAL: STATUS 0x100210b4
char aLbExit[8];
// GLOBAL: STATUS 0x100210bc
char aSstuff_4[7];
// GLOBAL: STATUS 0x100210c4
char aVignetteMain[14];
// GLOBAL: STATUS 0x100210d4
char aCommon[7];
// GLOBAL: STATUS 0x100210dc
char aLbNext[8];
// GLOBAL: STATUS 0x100210e4
char aLogbook_0[8];
// GLOBAL: STATUS 0x100210ec
char aLbPrev[8];
// GLOBAL: STATUS 0x100210f4
char aLogbook_1[8];
// GLOBAL: STATUS 0x100210fc
char aPage1[6];
// GLOBAL: STATUS 0x10021104
char aPage1_0[6];
// GLOBAL: STATUS 0x1002110c
char KeyName[8];
// GLOBAL: STATUS 0x10021114
char aSstuff_5[7];
// GLOBAL: STATUS 0x1002111c
char aSNeutral[10];
// GLOBAL: STATUS 0x10021128
char aSstuff_6[7];
// GLOBAL: STATUS 0x10021130
char aSHostile[10];
// GLOBAL: STATUS 0x1002113c
char aSstuff_7[7];
// GLOBAL: STATUS 0x10021144
char aSAccepted[11];
// GLOBAL: STATUS 0x10021150
char aSstuff_8[7];
// GLOBAL: STATUS 0x10021158
char aSNotaccepted[14];
// GLOBAL: STATUS 0x10021168
char aSstuff_9[7];
// GLOBAL: STATUS 0x10021170
char Format[11];
// GLOBAL: STATUS 0x1002117c
char aLogbook_2[8];
// GLOBAL: STATUS 0x10021184
char aEditpage1[10];
// GLOBAL: STATUS 0x10021190
char aLogbook_3[8];
// GLOBAL: STATUS 0x10021198
char aEditpage2[10];
// GLOBAL: STATUS 0x100211a4
char aLogbook_4[8];
// GLOBAL: STATUS 0x100211ac
char aTitle0[7];
// GLOBAL: STATUS 0x100211b4
char aLogbook_5[8];
// GLOBAL: STATUS 0x100211bc
char aTitleD[8];
// GLOBAL: STATUS 0x100211c4
char aLogbook_6[8];
// GLOBAL: STATUS 0x100211cc
char aRectSpanish[13];
// GLOBAL: STATUS 0x100211dc
char aLogbook_7[8];
// GLOBAL: STATUS 0x100211e4
char aRectEnglish[13];
// GLOBAL: STATUS 0x100211f4
char aLogbook_8[8];
// GLOBAL: STATUS 0x100211fc
char aRectFrance[12];
// GLOBAL: STATUS 0x10021208
char aLogbook_9[8];
// GLOBAL: STATUS 0x10021210
char aRectPirate[12];
// GLOBAL: STATUS 0x1002121c
char aLogbook_10[8];
// GLOBAL: STATUS 0x10021224
char aRectCivil[11];
// GLOBAL: STATUS 0x10021230
char aLogbook_11[8];
// GLOBAL: STATUS 0x10021238
char aRamka[6];
// GLOBAL: STATUS 0x10021240
char aLogbook_12[8];
// GLOBAL: STATUS 0x10021248
char aResourceQuests[28];
// GLOBAL: STATUS 0x10021264
char aS[3];
// GLOBAL: STATUS 0x100212b4
char aJanuary[8];
// GLOBAL: STATUS 0x100212bc
char aFebruary[9];
// GLOBAL: STATUS 0x100212c8
char aMarch[6];
// GLOBAL: STATUS 0x100212d0
char aApril[6];
// GLOBAL: STATUS 0x100212d8
char aMay[4];
// GLOBAL: STATUS 0x100212dc
char aJune[5];
// GLOBAL: STATUS 0x100212e4
char aJuly[5];
// GLOBAL: STATUS 0x100212ec
char aAugust[7];
// GLOBAL: STATUS 0x100212f4
char aSeptember[10];
// GLOBAL: STATUS 0x10021300
char aOctober[8];
// GLOBAL: STATUS 0x10021308
char aNovember[9];
// GLOBAL: STATUS 0x10021314
char aDecember[9];
// GLOBAL: STATUS 0x10021320
char aSDDDD[17];
// GLOBAL: STATUS 0x10021334
char aResourceWorlds[26];
// GLOBAL: STATUS 0x10021350
char String1[6];
// GLOBAL: STATUS 0x10021358
char aD[3];
// GLOBAL: STATUS 0x1002135c
char aClass_0[6];
// GLOBAL: STATUS 0x10021364
char aD_0[3];
// GLOBAL: STATUS 0x10021368
char aName[5];
// GLOBAL: STATUS 0x10021370
char aType[5];
// GLOBAL: STATUS 0x10021378
char aD_1[3];
// GLOBAL: STATUS 0x1002137c
char aCapacity[9];
// GLOBAL: STATUS 0x10021388
char aD_2[3];
// GLOBAL: STATUS 0x1002138c
char aMaxcrew[8];
// GLOBAL: STATUS 0x10021394
char aD_3[3];
// GLOBAL: STATUS 0x10021398
char aMincrew[8];
// GLOBAL: STATUS 0x100213a0
char aD_4[3];
// GLOBAL: STATUS 0x100213a4
char aLength[7];
// GLOBAL: STATUS 0x100213b0
char aSpeedrate[10];
// GLOBAL: STATUS 0x100213c0
char aTurnrate[9];
// GLOBAL: STATUS 0x100213cc
char aD_5[3];
// GLOBAL: STATUS 0x100213d0
char aHitpoint[9];
// GLOBAL: STATUS 0x100213dc
char aDD[6];
// GLOBAL: STATUS 0x100213e4
char aDraft[6];
// GLOBAL: STATUS 0x100213ec
char aD_6[3];
// GLOBAL: STATUS 0x100213f0
char aDamagemin[10];
// GLOBAL: STATUS 0x100213fc
char aDDD[9];
// GLOBAL: STATUS 0x10021408
char aCannonback[11];
// GLOBAL: STATUS 0x10021414
char aD_7[3];
// GLOBAL: STATUS 0x10021418
char aCannonforward[14];
// GLOBAL: STATUS 0x10021428
char aD_8[3];
// GLOBAL: STATUS 0x1002142c
char aCannonstotal[13];
// GLOBAL: STATUS 0x1002143c
char aD_9[3];
// GLOBAL: STATUS 0x10021440
char aBuyprice[9];
// GLOBAL: STATUS 0x1002144c
char aD_10[3];
// GLOBAL: STATUS 0x10021450
char aSellprice[10];
// GLOBAL: STATUS 0x1002145c
char aD_11[3];
// GLOBAL: STATUS 0x10021460
char aWeaponType[12];
// GLOBAL: STATUS 0x1002146c
char aDDD_0[9];
// GLOBAL: STATUS 0x10021478
char aDeckcannons[12];
// GLOBAL: STATUS 0x10021484
char aFilename[9];
// GLOBAL: STATUS 0x10021490
char aResourceWorlds_0[28];
// GLOBAL: STATUS 0x100214ac
char aName_0[5];
// GLOBAL: STATUS 0x100214b4
char aFilename_0[9];
// GLOBAL: STATUS 0x100214c0
char aD_12[3];
// GLOBAL: STATUS 0x100214c4
char aFirerange[10];
// GLOBAL: STATUS 0x100214d4
char aDamage[7];
// GLOBAL: STATUS 0x100214dc
char aD_13[3];
// GLOBAL: STATUS 0x100214e0
char aReloadtime[11];
// GLOBAL: STATUS 0x100214ec
char aD_14[3];
// GLOBAL: STATUS 0x100214f0
char aWeight[7];
// GLOBAL: STATUS 0x100214f8
char aD_15[3];
// GLOBAL: STATUS 0x100214fc
char aPrice[6];
// GLOBAL: STATUS 0x10021504
char aDDDDD[15];
// GLOBAL: STATUS 0x10021514
char aParams[7];
// GLOBAL: STATUS 0x1002151c
char aFilename_1[9];
// GLOBAL: STATUS 0x10021528
char aResourceWorlds_8[27];
// GLOBAL: STATUS 0x10021544
char aShelltypes[11];
// GLOBAL: STATUS 0x10021550
char aD_72[3];
// GLOBAL: STATUS 0x10021554
char aClass_3[6];
// GLOBAL: STATUS 0x1002155c
char aShellD[8];
// GLOBAL: STATUS 0x10021564
char aD_73[3];
// GLOBAL: STATUS 0x10021568
char aHull[5];
// GLOBAL: STATUS 0x10021570
char aD_74[3];
// GLOBAL: STATUS 0x10021574
char aRigging[8];
// GLOBAL: STATUS 0x1002157c
char aD_75[3];
// GLOBAL: STATUS 0x10021580
char aCrew[5];
// GLOBAL: STATUS 0x10021588
char aD_76[3];
// GLOBAL: STATUS 0x1002158c
char aWeight_2[7];
// GLOBAL: STATUS 0x10021594
char aD_77[3];
// GLOBAL: STATUS 0x10021598
char aBuy[4];
// GLOBAL: STATUS 0x1002159c
char aD_78[3];
// GLOBAL: STATUS 0x100215a0
char aSell[5];
// GLOBAL: STATUS 0x100215a8
char aD_79[3];
// GLOBAL: STATUS 0x100215ac
char aRangeadjust[12];
// GLOBAL: STATUS 0x100215b8
char aFilename_7[9];
// GLOBAL: STATUS 0x100215c4
char aResourceWorlds_1[28];
// GLOBAL: STATUS 0x100215e0
char aName_1[5];
// GLOBAL: STATUS 0x100215e8
char aFilename_2[9];
// GLOBAL: STATUS 0x100215f4
char aText[5];
// GLOBAL: STATUS 0x100215fc
char aMusic[6];
// GLOBAL: STATUS 0x10021604
char aResourceWorlds_9[25];
// GLOBAL: STATUS 0x10021620
char aCrewtypes[10];
// GLOBAL: STATUS 0x1002162c
char aD_80[3];
// GLOBAL: STATUS 0x10021630
char aClass_4[6];
// GLOBAL: STATUS 0x10021638
char aCrewD[7];
// GLOBAL: STATUS 0x10021640
char aD_81[3];
// GLOBAL: STATUS 0x10021644
char aBuy_0[4];
// GLOBAL: STATUS 0x10021648
char aResourceWorlds_2[28];
// GLOBAL: STATUS 0x10021664
char aName_2[5];
// GLOBAL: STATUS 0x1002166c
char aD_16[3];
// GLOBAL: STATUS 0x10021670
char aClass_1[6];
// GLOBAL: STATUS 0x10021678
char aD_17[3];
// GLOBAL: STATUS 0x1002167c
char aShipclass[10];
// GLOBAL: STATUS 0x10021688
char aD_18[3];
// GLOBAL: STATUS 0x1002168c
char aGradation[10];
// GLOBAL: STATUS 0x10021698
char aD_19[3];
// GLOBAL: STATUS 0x1002169c
char aMin[4];
// GLOBAL: STATUS 0x100216a0
char aD_70[3];
// GLOBAL: STATUS 0x100216a4
char aMax[4];
// GLOBAL: STATUS 0x100216a8
char aD_71[3];
// GLOBAL: STATUS 0x100216ac
char aSalary[7];
// GLOBAL: STATUS 0x100216b4
char aText_0[5];
// GLOBAL: STATUS 0x100216bc
char aNoExitsText[14];
// GLOBAL: STATUS 0x100216cc
char aS_0[3];
// GLOBAL: STATUS 0x100216d0
char aFilename_3[9];
// GLOBAL: STATUS 0x100216dc
char a0[2];
// GLOBAL: STATUS 0x100216e0
char aResourceWorlds_3[26];
// GLOBAL: STATUS 0x100216fc
char aName_3[5];
// GLOBAL: STATUS 0x10021704
char aFilename_4[9];
// GLOBAL: STATUS 0x10021710
char aS_1[3];
// GLOBAL: STATUS 0x10021714
char aDescription[12];
// GLOBAL: STATUS 0x10021720
char aS_2[3];
// GLOBAL: STATUS 0x10021724
char aResourceWorlds_4[27];
// GLOBAL: STATUS 0x10021740
char aName_4[5];
// GLOBAL: STATUS 0x10021748
char aS_3[3];
// GLOBAL: STATUS 0x1002174c
char aFilename_5[9];
// GLOBAL: STATUS 0x10021758
char aD_20[3];
// GLOBAL: STATUS 0x1002175c
char aUpgradePerPoin[18];
// GLOBAL: STATUS 0x10021770
char aD_21[3];
// GLOBAL: STATUS 0x10021774
char aMinValue[10];
// GLOBAL: STATUS 0x10021780
char aD_22[3];
// GLOBAL: STATUS 0x10021784
char aMaxValue[10];
// GLOBAL: STATUS 0x10021790
char aS_4[3];
// GLOBAL: STATUS 0x10021794
char aText_1[5];
// GLOBAL: STATUS 0x1002179c
char aResourceWorlds_5[30];
// GLOBAL: STATUS 0x100217bc
char aName_5[5];
// GLOBAL: STATUS 0x100217c4
char aClass_2[6];
// GLOBAL: STATUS 0x100217cc
char aD_23[3];
// GLOBAL: STATUS 0x100217d0
char aMapCell[9];
// GLOBAL: STATUS 0x100217dc
char aDDD_1[9];
// GLOBAL: STATUS 0x100217e8
char aType_0[5];
// GLOBAL: STATUS 0x100217f0
char aTradeName[11];
// GLOBAL: STATUS 0x100217fc
char aTown[5];
// GLOBAL: STATUS 0x10021804
char aD_24[3];
// GLOBAL: STATUS 0x10021808
char aNation[7];
// GLOBAL: STATUS 0x10021810
char OutputString[24];
// GLOBAL: STATUS 0x10021828
char aErrorCheckCann[26];
// GLOBAL: STATUS 0x10021844
char aErrorCheckNati[26];
// GLOBAL: STATUS 0x10021860
char aErrorCheckOffi[27];
// GLOBAL: STATUS 0x1002187c
char aErrorCheckItem[24];
// GLOBAL: STATUS 0x10021894
char aErrorCheckSkil[25];
// GLOBAL: STATUS 0x100218b0
char aErrorCheckIsla[28];
// GLOBAL: STATUS 0x10021938
char aJonhGorynuch[14];
// GLOBAL: STATUS 0x10021a50
char FileName[11];
// GLOBAL: STATUS 0x10021a5c
char aEnglish[8];
// GLOBAL: STATUS 0x10021a64
char aResourceIniSta[24];
// GLOBAL: STATUS 0x10021a7c
char aErrorNotFoundI[33];
// GLOBAL: STATUS 0x10021aa0
char aEnglish_0[8];
// GLOBAL: STATUS 0x10021aa8
char aPath[5];
// GLOBAL: STATUS 0x10021ab0
char aCommon_0[7];
// GLOBAL: STATUS 0x10021ab8
char aCursor[7];
// GLOBAL: STATUS 0x10021ac0
char aCommon_1[7];
// GLOBAL: STATUS 0x10021ac8
char aTrans137Tga[14];
// GLOBAL: STATUS 0x10021ad8
char aWhite137Tga[14];
// GLOBAL: STATUS 0x10021ae8
char aFramesSDTga[16];
// GLOBAL: STATUS 0x10021af8
char aFramesDecorSDT[22];
// GLOBAL: STATUS 0x10021b10
char aDDDDD_0[15];
// GLOBAL: STATUS 0x10021b20
char aFaces[7];
// GLOBAL: STATUS 0x10021b28
char aOurfaceTga[12];
// GLOBAL: STATUS 0x10021b34
char aXo[4];
// GLOBAL: STATUS 0x10021b3c
char aD_25[3];
// GLOBAL: STATUS 0x10021b40
char aYo[4];
// GLOBAL: STATUS 0x10021b48
char aD_26[3];
// GLOBAL: STATUS 0x10021b4c
char aXl[4];
// GLOBAL: STATUS 0x10021b54
char aD_27[3];
// GLOBAL: STATUS 0x10021b58
char aYl[4];
// GLOBAL: STATUS 0x10021b60
char aD_28[3];
// GLOBAL: STATUS 0x10021b64
char aXr[4];
// GLOBAL: STATUS 0x10021b6c
char aD_29[3];
// GLOBAL: STATUS 0x10021b70
char aYr[4];
// GLOBAL: STATUS 0x10021b78
char aD_30[3];
// GLOBAL: STATUS 0x10021b7c
char aFont[7];
// GLOBAL: STATUS 0x10021b88
char aDD_0[6];
// GLOBAL: STATUS 0x10021b90
char aFile[7];
// GLOBAL: STATUS 0x10021b9c
char aRgb[6];
// GLOBAL: STATUS 0x10021ba4
char aDDD_2[9];
// GLOBAL: STATUS 0x10021bb0
char aTxt[6];
// GLOBAL: STATUS 0x10021bbc
char aRun[6];
// GLOBAL: STATUS 0x10021bc8
char aRgbfont[10];
// GLOBAL: STATUS 0x10021bd4
char aDDD_3[9];
// GLOBAL: STATUS 0x10021be0
char aFont_0[7];
// GLOBAL: STATUS 0x10021bec
char aDD_1[6];
// GLOBAL: STATUS 0x10021bf4
char aType_1[6];
// GLOBAL: STATUS 0x10021c00
char aD_31[3];
// GLOBAL: STATUS 0x10021c04
char aShadow[8];
// GLOBAL: STATUS 0x10021c10
char aD_32[3];
// GLOBAL: STATUS 0x10021c14
char aDx[4];
// GLOBAL: STATUS 0x10021c1c
char aD_33[3];
// GLOBAL: STATUS 0x10021c20
char aDy[4];
// GLOBAL: STATUS 0x10021c28
char aD_34[3];
// GLOBAL: STATUS 0x10021c2c
char aRgb_0[6];
// GLOBAL: STATUS 0x10021c34
char aDDD_4[9];
// GLOBAL: STATUS 0x10021c40
char aRgb1[7];
// GLOBAL: STATUS 0x10021c48
char aDDD_5[9];
// GLOBAL: STATUS 0x10021c54
char aFont_1[7];
// GLOBAL: STATUS 0x10021c60
char aDD_2[6];
// GLOBAL: STATUS 0x10021c68
char aTxt_0[6];
// GLOBAL: STATUS 0x10021c74
char aDx_0[4];
// GLOBAL: STATUS 0x10021c7c
char aD_35[3];
// GLOBAL: STATUS 0x10021c80
char aDy_0[4];
// GLOBAL: STATUS 0x10021c88
char aD_36[3];
// GLOBAL: STATUS 0x10021c8c
char aXo_0[4];
// GLOBAL: STATUS 0x10021c90
char aYo_0[4];
// GLOBAL: STATUS 0x10021c94
char aXl_0[4];
// GLOBAL: STATUS 0x10021c98
char aYl_0[4];
// GLOBAL: STATUS 0x10021c9c
char aXr_0[4];
// GLOBAL: STATUS 0x10021ca0
char aYr_0[4];
// GLOBAL: STATUS 0x10021ca4
char aRgb_1[6];
// GLOBAL: STATUS 0x10021cac
char aDDD_6[9];
// GLOBAL: STATUS 0x10021cb8
char aRgbfont_0[10];
// GLOBAL: STATUS 0x10021cc4
char aDDD_7[9];
// GLOBAL: STATUS 0x10021cd0
char aD_37[3];
// GLOBAL: STATUS 0x10021cd4
char aD_38[3];
// GLOBAL: STATUS 0x10021cd8
char aFont_2[7];
// GLOBAL: STATUS 0x10021ce4
char aDD_3[6];
// GLOBAL: STATUS 0x10021cec
char aFile_0[7];
// GLOBAL: STATUS 0x10021cf8
char aSSTga[9];
// GLOBAL: STATUS 0x10021d04
char aType_2[6];
// GLOBAL: STATUS 0x10021d10
char aD_39[3];
// GLOBAL: STATUS 0x10021d14
char aTxt1[7];
// GLOBAL: STATUS 0x10021d20
char aTxt_1[6];
// GLOBAL: STATUS 0x10021d2c
char aASa[5];
// GLOBAL: STATUS 0x10021d34
char aS_5[3];
// GLOBAL: STATUS 0x10021d38
char aDx_1[4];
// GLOBAL: STATUS 0x10021d3c
char aD_40[3];
// GLOBAL: STATUS 0x10021d40
char aDy_1[4];
// GLOBAL: STATUS 0x10021d44
char aD_41[3];
// GLOBAL: STATUS 0x10021d48
char aRun_0[6];
// GLOBAL: STATUS 0x10021d54
char aRgbn[7];
// GLOBAL: STATUS 0x10021d5c
char aDDD_8[9];
// GLOBAL: STATUS 0x10021d68
char aRgba[7];
// GLOBAL: STATUS 0x10021d70
char aDDD_9[9];
// GLOBAL: STATUS 0x10021d7c
char aRgbd[7];
// GLOBAL: STATUS 0x10021d84
char aDDD_10[9];
// GLOBAL: STATUS 0x10021d90
char aRgbi[7];
// GLOBAL: STATUS 0x10021d98
char aDDD_11[9];
// GLOBAL: STATUS 0x10021da4
char aRgbfont_1[10];
// GLOBAL: STATUS 0x10021db0
char aDDD_12[9];
// GLOBAL: STATUS 0x10021dbc
char aS_14[3];
// GLOBAL: STATUS 0x10021dc0
char aS_17[3];
// GLOBAL: STATUS 0x10021dc4
char aDDDDDDDD[24];
// GLOBAL: STATUS 0x10021ddc
char aAbelard[8];
// GLOBAL: STATUS 0x10021de4
char aYon[4];
// GLOBAL: STATUS 0x10021de8
char aTancrede[9];
// GLOBAL: STATUS 0x10021df4
char aVarocher[9];
// GLOBAL: STATUS 0x10021e00
char aJean[5];
// GLOBAL: STATUS 0x10021e08
char aEustache[9];
// GLOBAL: STATUS 0x10021e14
char aBegon[6];
// GLOBAL: STATUS 0x10021e1c
char aFouqueret[10];
// GLOBAL: STATUS 0x10021e28
char aFromondin[10];
// GLOBAL: STATUS 0x10021e34
char aRichard[8];
// GLOBAL: STATUS 0x10021e3c
char aMainet[7];
// GLOBAL: STATUS 0x10021e44
char aBeaudonnier[12];
// GLOBAL: STATUS 0x10021e50
char aBrantome[9];
// GLOBAL: STATUS 0x10021e5c
char aHuidemar[9];
// GLOBAL: STATUS 0x10021e68
char aRichard_0[8];
// GLOBAL: STATUS 0x10021e70
char aRobert[7];
// GLOBAL: STATUS 0x10021e78
char aTurpin[7];
// GLOBAL: STATUS 0x10021e80
char aGalien[7];
// GLOBAL: STATUS 0x10021e88
char aGaidon[7];
// GLOBAL: STATUS 0x10021e90
char aFiebras[8];
// GLOBAL: STATUS 0x10021e98
char aAyol[5];
// GLOBAL: STATUS 0x10021ea0
char aBourbonne[11];
// GLOBAL: STATUS 0x10021eac
char aChoisi[8];
// GLOBAL: STATUS 0x10021eb4
char aColigny[9];
// GLOBAL: STATUS 0x10021ec0
char aIbelin[8];
// GLOBAL: STATUS 0x10021ec8
char aBracieux[10];
// GLOBAL: STATUS 0x10021ed4
char aBrienne[9];
// GLOBAL: STATUS 0x10021ee0
char aChoisi_0[8];
// GLOBAL: STATUS 0x10021ee8
char aColemi[8];
// GLOBAL: STATUS 0x10021ef0
char aColigny_0[9];
// GLOBAL: STATUS 0x10021efc
char aCornaut[9];
// GLOBAL: STATUS 0x10021f08
char aCressonsacq[13];
// GLOBAL: STATUS 0x10021f18
char aFontaines[11];
// GLOBAL: STATUS 0x10021f24
char aFrouville[11];
// GLOBAL: STATUS 0x10021f30
char aFuligny[9];
// GLOBAL: STATUS 0x10021f3c
char aHam[5];
// GLOBAL: STATUS 0x10021f44
char aHeumont[9];
// GLOBAL: STATUS 0x10021f50
char aHoudain[9];
// GLOBAL: STATUS 0x10021f5c
char aIbelin_0[8];
// GLOBAL: STATUS 0x10021f64
char aJenlain[9];
// GLOBAL: STATUS 0x10021f70
char aJoinville[11];
// GLOBAL: STATUS 0x10021f7c
char aJouy[6];
// GLOBAL: STATUS 0x10021f84
char aResourceWorlds_6[26];
// GLOBAL: STATUS 0x10021fa0
char aName_6[5];
// GLOBAL: STATUS 0x10021fa8
char aD_42[3];
// GLOBAL: STATUS 0x10021fac
char aType_3[5];
// GLOBAL: STATUS 0x10021fb4
char aD_43[3];
// GLOBAL: STATUS 0x10021fb8
char aWeight_0[7];
// GLOBAL: STATUS 0x10021fc0
char aBackground_0[11];
// GLOBAL: STATUS 0x10021fcc
char aSchest[7];
// GLOBAL: STATUS 0x10021fd4
char aTitle0_0[7];
// GLOBAL: STATUS 0x10021fdc
char aSchest_0[7];
// GLOBAL: STATUS 0x10021fe4
char aTitleD_0[8];
// GLOBAL: STATUS 0x10021fec
char aSchest_1[7];
// GLOBAL: STATUS 0x10021ff4
char aLbStuff_0[9];
// GLOBAL: STATUS 0x10022000
char aSstuff_10[7];
// GLOBAL: STATUS 0x10022008
char aLbGoods_0[9];
// GLOBAL: STATUS 0x10022014
char aSstuff_11[7];
// GLOBAL: STATUS 0x1002201c
char aLbShip_0[8];
// GLOBAL: STATUS 0x10022024
char aSstuff_12[7];
// GLOBAL: STATUS 0x1002202c
char aLbLogbook_0[11];
// GLOBAL: STATUS 0x10022038
char aSstuff_13[7];
// GLOBAL: STATUS 0x10022040
char aLbChest_0[9];
// GLOBAL: STATUS 0x1002204c
char aSstuff_14[7];
// GLOBAL: STATUS 0x10022054
char aLbExit_0[8];
// GLOBAL: STATUS 0x1002205c
char aSstuff_15[7];
// GLOBAL: STATUS 0x10022064
char aLbItemup[10];
// GLOBAL: STATUS 0x10022070
char aSchest_2[7];
// GLOBAL: STATUS 0x10022078
char aLbItemdown[12];
// GLOBAL: STATUS 0x10022084
char aSchest_3[7];
// GLOBAL: STATUS 0x1002208c
char aLbDescup[10];
// GLOBAL: STATUS 0x10022098
char aSchest_4[7];
// GLOBAL: STATUS 0x100220a0
char aLbDescdown[12];
// GLOBAL: STATUS 0x100220ac
char aSchest_5[7];
// GLOBAL: STATUS 0x100220b4
char aEditinventory[14];
// GLOBAL: STATUS 0x100220c4
char aSchest_6[7];
// GLOBAL: STATUS 0x100220cc
char aScrollInventor[17];
// GLOBAL: STATUS 0x100220e0
char aSchest_7[7];
// GLOBAL: STATUS 0x100220e8
char aEditinvtext[12];
// GLOBAL: STATUS 0x100220f4
char aSchest_8[7];
// GLOBAL: STATUS 0x100220fc
char aInvPictRect[14];
// GLOBAL: STATUS 0x1002210c
char aSchest_9[7];
// GLOBAL: STATUS 0x10022114
char aWicked[7];
// GLOBAL: STATUS 0x1002211c
char aResourceTextsS[37];
// GLOBAL: STATUS 0x10022144
char aS_6[3];
// GLOBAL: STATUS 0x10022148
char aS_18[3];
// GLOBAL: STATUS 0x1002214c
char aAbcd_2[5];
// GLOBAL: STATUS 0x10022154
char aS_19[3];
// GLOBAL: STATUS 0x10022158
char aGoodsItemsSTga[19];
// GLOBAL: STATUS 0x1002216c
char aResourceTextsS_0[37];
// GLOBAL: STATUS 0x10022194
char aBackground_1[11];
// GLOBAL: STATUS 0x100221a0
char aSgoods[7];
// GLOBAL: STATUS 0x100221a8
char aLbOk[6];
// GLOBAL: STATUS 0x100221b0
char aSgoods_0[7];
// GLOBAL: STATUS 0x100221b8
char aLbLeft[8];
// GLOBAL: STATUS 0x100221c0
char aSgoods_1[7];
// GLOBAL: STATUS 0x100221c8
char aLbRight[9];
// GLOBAL: STATUS 0x100221d4
char aSgoods_2[7];
// GLOBAL: STATUS 0x100221dc
char aLbChest_1[9];
// GLOBAL: STATUS 0x100221e8
char aSstuff_16[7];
// GLOBAL: STATUS 0x100221f0
char aLbStuff_1[9];
// GLOBAL: STATUS 0x100221fc
char aSstuff_17[7];
// GLOBAL: STATUS 0x10022204
char aLbShip_1[8];
// GLOBAL: STATUS 0x1002220c
char aSstuff_18[7];
// GLOBAL: STATUS 0x10022214
char aLbLogbook_1[11];
// GLOBAL: STATUS 0x10022220
char aSstuff_19[7];
// GLOBAL: STATUS 0x10022228
char aLbGoods_1[9];
// GLOBAL: STATUS 0x10022234
char aSstuff_20[7];
// GLOBAL: STATUS 0x1002223c
char aLbExit_1[8];
// GLOBAL: STATUS 0x10022244
char aSstuff_21[7];
// GLOBAL: STATUS 0x1002224c
char aLbItemup_0[10];
// GLOBAL: STATUS 0x10022258
char aSgoods_3[7];
// GLOBAL: STATUS 0x10022260
char aLbItemdown_0[12];
// GLOBAL: STATUS 0x1002226c
char aSgoods_4[7];
// GLOBAL: STATUS 0x10022274
char aTitle0_1[7];
// GLOBAL: STATUS 0x1002227c
char aSgoods_5[7];
// GLOBAL: STATUS 0x10022284
char aVignetteDesc[14];
// GLOBAL: STATUS 0x10022294
char aCommon_2[7];
// GLOBAL: STATUS 0x1002229c
char aVignette1[10];
// GLOBAL: STATUS 0x100222a8
char aSgoods_6[7];
// GLOBAL: STATUS 0x100222b0
char aVignette2[10];
// GLOBAL: STATUS 0x100222bc
char aSgoods_7[7];
// GLOBAL: STATUS 0x100222c4
char aTitleD_1[8];
// GLOBAL: STATUS 0x100222cc
char aSgoods_8[7];
// GLOBAL: STATUS 0x100222d4
char aEditinvchars[13];
// GLOBAL: STATUS 0x100222e4
char aSgoods_9[7];
// GLOBAL: STATUS 0x100222ec
char aEditinvtext_0[12];
// GLOBAL: STATUS 0x100222f8
char aSgoods_10[7];
// GLOBAL: STATUS 0x10022300
char aEdittovarname[14];
// GLOBAL: STATUS 0x10022310
char aSgoods_11[7];
// GLOBAL: STATUS 0x10022318
char aEditthrow[10];
// GLOBAL: STATUS 0x10022324
char aSgoods_12[7];
// GLOBAL: STATUS 0x1002232c
char aRamka_0[6];
// GLOBAL: STATUS 0x10022334
char aSgoods_13[7];
// GLOBAL: STATUS 0x1002233c
char aRamkaTavern[13];
// GLOBAL: STATUS 0x1002234c
char aSgoods_14[7];
// GLOBAL: STATUS 0x10022354
char aRamkaShip[11];
// GLOBAL: STATUS 0x10022360
char aSgoods_15[7];
// GLOBAL: STATUS 0x10022368
char aEditshiptovars[15];
// GLOBAL: STATUS 0x10022378
char aSgoods_16[7];
// GLOBAL: STATUS 0x10022380
char aD_44[3];
// GLOBAL: STATUS 0x10022384
char aPShiptovarname[16];
// GLOBAL: STATUS 0x10022394
char aSgoods_17[7];
// GLOBAL: STATUS 0x1002239c
char aD_45[3];
// GLOBAL: STATUS 0x100223a0
char aPShipprice[12];
// GLOBAL: STATUS 0x100223ac
char aSgoods_18[7];
// GLOBAL: STATUS 0x100223b4
char aD_46[3];
// GLOBAL: STATUS 0x100223b8
char aPShiponboard[14];
// GLOBAL: STATUS 0x100223c8
char aSgoods_19[7];
// GLOBAL: STATUS 0x100223d0
char aResourceWorlds_7[26];
// GLOBAL: STATUS 0x100223ec
char aName_7[5];
// GLOBAL: STATUS 0x100223f4
char aFilename_6[9];
// GLOBAL: STATUS 0x10022400
char aResourceTextsS_1[37];
// GLOBAL: STATUS 0x10022428
char aResourceTextsS_2[37];
// GLOBAL: STATUS 0x10022450
char aGoodsGoodsS138[22];
// GLOBAL: STATUS 0x10022468
char aD_47[3];
// GLOBAL: STATUS 0x1002246c
char aType_4[5];
// GLOBAL: STATUS 0x10022474
char aDDDDD_1[15];
// GLOBAL: STATUS 0x10022484
char aParams_0[7];
// GLOBAL: STATUS 0x1002248c
char aD_48[3];
// GLOBAL: STATUS 0x10022490
char aWeight_1[7];
// GLOBAL: STATUS 0x10022498
char aScrollTovar[13];
// GLOBAL: STATUS 0x100224a8
char aSgoods_20[7];
// GLOBAL: STATUS 0x100224b0
char aSMaxweight[12];
// GLOBAL: STATUS 0x100224bc
char aSgoods_21[7];
// GLOBAL: STATUS 0x100224c4
char aSTotalweight[14];
// GLOBAL: STATUS 0x100224d4
char aSgoods_22[7];
// GLOBAL: STATUS 0x100224dc
char aRect0[7];
// GLOBAL: STATUS 0x100224e4
char aSgoods_23[7];
// GLOBAL: STATUS 0x100224ec
char aRect1[7];
// GLOBAL: STATUS 0x100224f4
char aSgoods_24[7];
// GLOBAL: STATUS 0x100224fc
char aTDgoods[10];
// GLOBAL: STATUS 0x10022508
char aVignetteMain_0[14];
// GLOBAL: STATUS 0x10022518
char aCommon_3[7];
// GLOBAL: STATUS 0x10022520
char aWicked_0[7];
// GLOBAL: STATUS 0x10022528
char aD_49[3];
// GLOBAL: STATUS 0x1002252c
char aD_50[3];
// GLOBAL: STATUS 0x10022530
char aRectTovar[11];
// GLOBAL: STATUS 0x1002253c
char aSgoods_25[7];
// GLOBAL: STATUS 0x10022544
char aS_7[3];
// GLOBAL: STATUS 0x10022548
char aBackground_2[11];
// GLOBAL: STATUS 0x10022554
char aSship[6];
// GLOBAL: STATUS 0x1002255c
char aLbChest_2[9];
// GLOBAL: STATUS 0x10022568
char aSstuff_22[7];
// GLOBAL: STATUS 0x10022570
char aLbStuff_2[9];
// GLOBAL: STATUS 0x1002257c
char aSstuff_23[7];
// GLOBAL: STATUS 0x10022584
char aLbGoods_2[9];
// GLOBAL: STATUS 0x10022590
char aSstuff_24[7];
// GLOBAL: STATUS 0x10022598
char aLbLogbook_2[11];
// GLOBAL: STATUS 0x100225a4
char aSstuff_25[7];
// GLOBAL: STATUS 0x100225ac
char aLbShip_2[8];
// GLOBAL: STATUS 0x100225b4
char aSstuff_26[7];
// GLOBAL: STATUS 0x100225bc
char aLbExit_2[8];
// GLOBAL: STATUS 0x100225c4
char aSstuff_27[7];
// GLOBAL: STATUS 0x100225cc
char aLbPrevship[12];
// GLOBAL: STATUS 0x100225d8
char aSship_0[6];
// GLOBAL: STATUS 0x100225e0
char aLbNextship[12];
// GLOBAL: STATUS 0x100225ec
char aSship_1[6];
// GLOBAL: STATUS 0x100225f4
char aTitle0_2[7];
// GLOBAL: STATUS 0x100225fc
char aSship_2[6];
// GLOBAL: STATUS 0x10022604
char aVignette0[10];
// GLOBAL: STATUS 0x10022610
char aSship_3[6];
// GLOBAL: STATUS 0x10022618
char aVignette1_0[10];
// GLOBAL: STATUS 0x10022624
char aSship_4[6];
// GLOBAL: STATUS 0x1002262c
char aVignette2_0[10];
// GLOBAL: STATUS 0x10022638
char aSship_5[6];
// GLOBAL: STATUS 0x10022640
char aVignette3[10];
// GLOBAL: STATUS 0x1002264c
char aSship_6[6];
// GLOBAL: STATUS 0x10022654
char aVignetteDesc_0[14];
// GLOBAL: STATUS 0x10022664
char aCommon_4[7];
// GLOBAL: STATUS 0x1002266c
char aTitleD_2[8];
// GLOBAL: STATUS 0x10022674
char aSship_7[6];
// GLOBAL: STATUS 0x1002267c
char aRamka_1[6];
// GLOBAL: STATUS 0x10022684
char aSship_8[6];
// GLOBAL: STATUS 0x1002268c
char aEditchar[9];
// GLOBAL: STATUS 0x10022698
char aSship_9[6];
// GLOBAL: STATUS 0x100226a0
char aEdithullpercen[16];
// GLOBAL: STATUS 0x100226b0
char aSship_10[6];
// GLOBAL: STATUS 0x100226b8
char aEditrigpercent[15];
// GLOBAL: STATUS 0x100226c8
char aSship_11[6];
// GLOBAL: STATUS 0x100226d0
char aEdithullhp[11];
// GLOBAL: STATUS 0x100226dc
char aSship_12[6];
// GLOBAL: STATUS 0x100226e4
char aEditrighp[10];
// GLOBAL: STATUS 0x100226f0
char aSship_13[6];
// GLOBAL: STATUS 0x100226f8
char aEdithullrepair[15];
// GLOBAL: STATUS 0x10022708
char aSship_14[6];
// GLOBAL: STATUS 0x10022710
char aEditrigrepair[14];
// GLOBAL: STATUS 0x10022720
char aSship_15[6];
// GLOBAL: STATUS 0x10022728
char aEditleaking[12];
// GLOBAL: STATUS 0x10022734
char aSship_16[6];
// GLOBAL: STATUS 0x1002273c
char aEditmastbroken[15];
// GLOBAL: STATUS 0x1002274c
char aSship_17[6];
// GLOBAL: STATUS 0x10022754
char aSShipD[9];
// GLOBAL: STATUS 0x10022760
char aSship_18[6];
// GLOBAL: STATUS 0x10022768
char aSRect[7];
// GLOBAL: STATUS 0x10022770
char aSship_19[6];
// GLOBAL: STATUS 0x10022778
char aSLeaking[10];
// GLOBAL: STATUS 0x10022784
char aSship_20[6];
// GLOBAL: STATUS 0x1002278c
char aTHp[5];
// GLOBAL: STATUS 0x10022794
char aSship_21[6];
// GLOBAL: STATUS 0x1002279c
char aSClass[8];
// GLOBAL: STATUS 0x100227a4
char aSship_22[6];
// GLOBAL: STATUS 0x100227ac
char aSSpeedrate[12];
// GLOBAL: STATUS 0x100227b8
char aSship_23[6];
// GLOBAL: STATUS 0x100227c0
char aSTurnrate[11];
// GLOBAL: STATUS 0x100227cc
char aSship_24[6];
// GLOBAL: STATUS 0x100227d4
char aSMaxcrew[10];
// GLOBAL: STATUS 0x100227e0
char aSship_25[6];
// GLOBAL: STATUS 0x100227e8
char aSMincrew[10];
// GLOBAL: STATUS 0x100227f4
char aSship_26[6];
// GLOBAL: STATUS 0x100227fc
char aSCapacity[11];
// GLOBAL: STATUS 0x10022808
char aSship_27[6];
// GLOBAL: STATUS 0x10022810
char aSWeight[9];
// GLOBAL: STATUS 0x1002281c
char aSship_28[6];
// GLOBAL: STATUS 0x10022824
char aSHull[7];
// GLOBAL: STATUS 0x1002282c
char aSship_29[6];
// GLOBAL: STATUS 0x10022834
char aSRig[6];
// GLOBAL: STATUS 0x1002283c
char aSship_30[6];
// GLOBAL: STATUS 0x10022844
char aSShiptypename[15];
// GLOBAL: STATUS 0x10022854
char aSship_31[6];
// GLOBAL: STATUS 0x1002285c
char aSGunports[11];
// GLOBAL: STATUS 0x10022868
char aSship_32[6];
// GLOBAL: STATUS 0x10022870
char aSBoard[8];
// GLOBAL: STATUS 0x10022878
char aSship_33[6];
// GLOBAL: STATUS 0x10022880
char aSStern[8];
// GLOBAL: STATUS 0x10022888
char aSship_34[6];
// GLOBAL: STATUS 0x10022890
char aSCaliberset[13];
// GLOBAL: STATUS 0x100228a0
char aSship_35[6];
// GLOBAL: STATUS 0x100228a8
char aSCaliberallowe[17];
// GLOBAL: STATUS 0x100228bc
char aSship_36[6];
// GLOBAL: STATUS 0x100228c4
char aSShotweight[13];
// GLOBAL: STATUS 0x100228d4
char aSship_37[6];
// GLOBAL: STATUS 0x100228dc
char aSFirerange[12];
// GLOBAL: STATUS 0x100228e8
char aSship_38[6];
// GLOBAL: STATUS 0x100228f0
char aSReloadrate[13];
// GLOBAL: STATUS 0x10022900
char aSship_39[6];
// GLOBAL: STATUS 0x10022908
char aEditshiptypena[17];
// GLOBAL: STATUS 0x1002291c
char aSship_40[6];
// GLOBAL: STATUS 0x10022924
char aEditshipname[13];
// GLOBAL: STATUS 0x10022934
char aSship_41[6];
// GLOBAL: STATUS 0x1002293c
char aEditcannon[11];
// GLOBAL: STATUS 0x10022948
char aSship_42[6];
// GLOBAL: STATUS 0x10022950
char aEditshipdesc[13];
// GLOBAL: STATUS 0x10022960
char aSship_43[6];
// GLOBAL: STATUS 0x10022968
char aEBuybutclass[14];
// GLOBAL: STATUS 0x10022978
char aSship_44[6];
// GLOBAL: STATUS 0x10022980
char aTGold[7];
// GLOBAL: STATUS 0x10022988
char aSship_45[6];
// GLOBAL: STATUS 0x10022990
char aResourceTextsS_3[37];
// GLOBAL: STATUS 0x100229b8
char aResourceTextsS_4[37];
// GLOBAL: STATUS 0x100229e0
char aShipspriteRect[16];
// GLOBAL: STATUS 0x100229f0
char aSship_46[6];
// GLOBAL: STATUS 0x100229f8
char aRCannon[9];
// GLOBAL: STATUS 0x10022a04
char aSship_47[6];
// GLOBAL: STATUS 0x10022a0c
char aShipyardweapon[19];
// GLOBAL: STATUS 0x10022a20
char aGoodsGoodsS64T[21];
// GLOBAL: STATUS 0x10022a38
char aGoodsShipsSLgT[22];
// GLOBAL: STATUS 0x10022a50
char aD_51[3];
// GLOBAL: STATUS 0x10022a54
char a1f[5];
// GLOBAL: STATUS 0x10022a5c
char a1f_0[5];
// GLOBAL: STATUS 0x10022a64
char aD_52[3];
// GLOBAL: STATUS 0x10022a68
char aD_53[3];
// GLOBAL: STATUS 0x10022a6c
char aD_54[3];
// GLOBAL: STATUS 0x10022a70
char aD_55[3];
// GLOBAL: STATUS 0x10022a74
char aD_56[5];
// GLOBAL: STATUS 0x10022a7c
char aD_57[5];
// GLOBAL: STATUS 0x10022a84
char aDDS[11];
// GLOBAL: STATUS 0x10022a90
char aDDS_0[11];
// GLOBAL: STATUS 0x10022a9c
char aDDS_1[11];
// GLOBAL: STATUS 0x10022aa8
char aSHullrepair0[14];
// GLOBAL: STATUS 0x10022ab8
char aSship_48[6];
// GLOBAL: STATUS 0x10022ac0
char aSHullrepair1[14];
// GLOBAL: STATUS 0x10022ad0
char aSship_49[6];
// GLOBAL: STATUS 0x10022ad8
char aSRigrepair0[13];
// GLOBAL: STATUS 0x10022ae8
char aSship_50[6];
// GLOBAL: STATUS 0x10022af0
char aSRigrepair1[13];
// GLOBAL: STATUS 0x10022b00
char aSship_51[6];
// GLOBAL: STATUS 0x10022b08
char aD_58[3];
// GLOBAL: STATUS 0x10022b0c
char aDD_4[8];
// GLOBAL: STATUS 0x10022b14
char aD_59[3];
// GLOBAL: STATUS 0x10022b18
char aD_60[3];
// GLOBAL: STATUS 0x10022b1c
char aD_61[3];
// GLOBAL: STATUS 0x10022b20
char aD_62[3];
// GLOBAL: STATUS 0x10022b24
char aD_63[3];
// GLOBAL: STATUS 0x10022b28
char aD_64[3];
// GLOBAL: STATUS 0x10022b2c
char aS_8[3];
// GLOBAL: STATUS 0x10022b34
char aBackground_3[11];
// GLOBAL: STATUS 0x10022b40
char aSstuff_28[7];
// GLOBAL: STATUS 0x10022b48
char aLbChest_3[9];
// GLOBAL: STATUS 0x10022b54
char aSstuff_29[7];
// GLOBAL: STATUS 0x10022b5c
char aLbStuff_3[9];
// GLOBAL: STATUS 0x10022b68
char aSstuff_30[7];
// GLOBAL: STATUS 0x10022b70
char aLbGoods_3[9];
// GLOBAL: STATUS 0x10022b7c
char aSstuff_31[7];
// GLOBAL: STATUS 0x10022b84
char aLbShip_3[8];
// GLOBAL: STATUS 0x10022b8c
char aSstuff_32[7];
// GLOBAL: STATUS 0x10022b94
char aLbLogbook_3[11];
// GLOBAL: STATUS 0x10022ba0
char aSstuff_33[7];
// GLOBAL: STATUS 0x10022ba8
char aLbExit_3[8];
// GLOBAL: STATUS 0x10022bb0
char aSstuff_34[7];
// GLOBAL: STATUS 0x10022bb8
char aLbOfficerfire[15];
// GLOBAL: STATUS 0x10022bc8
char aSstuff_35[7];
// GLOBAL: STATUS 0x10022bd0
char aLbOfficerup[13];
// GLOBAL: STATUS 0x10022be0
char aSstuff_36[7];
// GLOBAL: STATUS 0x10022be8
char aLbOfficerdown[15];
// GLOBAL: STATUS 0x10022bf8
char aSstuff_37[7];
// GLOBAL: STATUS 0x10022c00
char aLbSkillup[11];
// GLOBAL: STATUS 0x10022c0c
char aSstuff_38[7];
// GLOBAL: STATUS 0x10022c14
char aLbSkilldown[13];
// GLOBAL: STATUS 0x10022c24
char aSstuff_39[7];
// GLOBAL: STATUS 0x10022c2c
char aTitle0_3[7];
// GLOBAL: STATUS 0x10022c34
char aSstuff_40[7];
// GLOBAL: STATUS 0x10022c3c
char aRamkaCaptain[14];
// GLOBAL: STATUS 0x10022c4c
char aSstuff_41[7];
// GLOBAL: STATUS 0x10022c54
char aSCrewnum[10];
// GLOBAL: STATUS 0x10022c60
char aSstuff_42[7];
// GLOBAL: STATUS 0x10022c68
char aRectCrew[10];
// GLOBAL: STATUS 0x10022c74
char aSstuff_43[7];
// GLOBAL: STATUS 0x10022c7c
char aCrewIconTga[14];
// GLOBAL: STATUS 0x10022c8c
char aTitleD_3[8];
// GLOBAL: STATUS 0x10022c94
char aSstuff_44[7];
// GLOBAL: STATUS 0x10022c9c
char aEditskilldesc[14];
// GLOBAL: STATUS 0x10022cac
char aSstuff_45[7];
// GLOBAL: STATUS 0x10022cb4
char aEditofficerdes[16];
// GLOBAL: STATUS 0x10022cc4
char aSstuff_46[7];
// GLOBAL: STATUS 0x10022ccc
char aEditcrewhireon[21];
// GLOBAL: STATUS 0x10022ce4
char aSstuff_47[7];
// GLOBAL: STATUS 0x10022cec
char aEditcrewavail[14];
// GLOBAL: STATUS 0x10022cfc
char aSstuff_48[7];
// GLOBAL: STATUS 0x10022d04
char aEditcrewhfire[14];
// GLOBAL: STATUS 0x10022d14
char aSstuff_49[7];
// GLOBAL: STATUS 0x10022d1c
char aEditcrewprice[14];
// GLOBAL: STATUS 0x10022d2c
char aSstuff_50[7];
// GLOBAL: STATUS 0x10022d34
char aEdithirefire[13];
// GLOBAL: STATUS 0x10022d44
char aSstuff_51[7];
// GLOBAL: STATUS 0x10022d4c
char aLbCrewhire[12];
// GLOBAL: STATUS 0x10022d58
char aSstuff_52[7];
// GLOBAL: STATUS 0x10022d60
char aLbCrewfire[12];
// GLOBAL: STATUS 0x10022d6c
char aSstuff_53[7];
// GLOBAL: STATUS 0x10022d74
char aLbCrewok[10];
// GLOBAL: STATUS 0x10022d80
char aSstuff_54[7];
// GLOBAL: STATUS 0x10022d88
char aLbCrewcancel[14];
// GLOBAL: STATUS 0x10022d98
char aSstuff_55[7];
// GLOBAL: STATUS 0x10022da0
char aLbCrewleft[12];
// GLOBAL: STATUS 0x10022dac
char aSstuff_56[7];
// GLOBAL: STATUS 0x10022db4
char aLbCrewright[13];
// GLOBAL: STATUS 0x10022dc4
char aSstuff_57[7];
// GLOBAL: STATUS 0x10022dcc
char aTCrewavailable[16];
// GLOBAL: STATUS 0x10022ddc
char aSstuff_58[7];
// GLOBAL: STATUS 0x10022de4
char aTCrewhire[11];
// GLOBAL: STATUS 0x10022df0
char aSstuff_59[7];
// GLOBAL: STATUS 0x10022df8
char aTCrewfire[11];
// GLOBAL: STATUS 0x10022e04
char aSstuff_60[7];
// GLOBAL: STATUS 0x10022e0c
char aTCrewprice[12];
// GLOBAL: STATUS 0x10022e18
char aSstuff_61[7];
// GLOBAL: STATUS 0x10022e20
char aOfficersRect[14];
// GLOBAL: STATUS 0x10022e30
char aSstuff_62[7];
// GLOBAL: STATUS 0x10022e38
char aSOfficername[14];
// GLOBAL: STATUS 0x10022e48
char aSstuff_63[7];
// GLOBAL: STATUS 0x10022e50
char aSOfficertype[14];
// GLOBAL: STATUS 0x10022e60
char aSstuff_64[7];
// GLOBAL: STATUS 0x10022e68
char aSOfficerrank[14];
// GLOBAL: STATUS 0x10022e78
char aSstuff_65[7];
// GLOBAL: STATUS 0x10022e80
char aSOfficerranknu[17];
// GLOBAL: STATUS 0x10022e94
char aSstuff_66[7];
// GLOBAL: STATUS 0x10022e9c
char aSOfficersalary[16];
// GLOBAL: STATUS 0x10022eac
char aSstuff_67[7];
// GLOBAL: STATUS 0x10022eb4
char aSOfficergold[14];
// GLOBAL: STATUS 0x10022ec4
char aSstuff_68[7];
// GLOBAL: STATUS 0x10022ecc
char aSOfficergoldnu[17];
// GLOBAL: STATUS 0x10022ee0
char aSstuff_69[7];
// GLOBAL: STATUS 0x10022ee8
char aSOfficerskill[15];
// GLOBAL: STATUS 0x10022ef8
char aSstuff_70[7];
// GLOBAL: STATUS 0x10022f00
char aGoodsOfficersS[23];
// GLOBAL: STATUS 0x10022f18
char aGoodsOfficersS_0[23];
// GLOBAL: STATUS 0x10022f30
char aResourceTextsS_5[40];
// GLOBAL: STATUS 0x10022f58
char aResourceTextsS_6[40];
// GLOBAL: STATUS 0x10022f80
char aGerbRect[10];
// GLOBAL: STATUS 0x10022f8c
char aSstuff_71[7];
// GLOBAL: STATUS 0x10022f94
char aSGerbname[11];
// GLOBAL: STATUS 0x10022fa0
char aSstuff_72[7];
// GLOBAL: STATUS 0x10022fa8
char aEditofficer[12];
// GLOBAL: STATUS 0x10022fb4
char aSstuff_73[7];
// GLOBAL: STATUS 0x10022fbc
char aSkillsRect[12];
// GLOBAL: STATUS 0x10022fc8
char aSstuff_74[7];
// GLOBAL: STATUS 0x10022fd0
char aSkillDxdy[11];
// GLOBAL: STATUS 0x10022fdc
char aSstuff_75[7];
// GLOBAL: STATUS 0x10022fe4
char aSkillStart[12];
// GLOBAL: STATUS 0x10022ff0
char aSstuff_76[7];
// GLOBAL: STATUS 0x10022ff8
char aSkillEstart[13];
// GLOBAL: STATUS 0x10023008
char aSstuff_77[7];
// GLOBAL: STATUS 0x10023010
char aSkillBstart[13];
// GLOBAL: STATUS 0x10023020
char aSstuff_78[7];
// GLOBAL: STATUS 0x10023028
char aLbSkilladd[12];
// GLOBAL: STATUS 0x10023034
char aSstuff_79[7];
// GLOBAL: STATUS 0x1002303c
char aLbSkilldel[12];
// GLOBAL: STATUS 0x10023048
char aSstuff_80[7];
// GLOBAL: STATUS 0x10023050
char aWhiteRect[11];
// GLOBAL: STATUS 0x1002305c
char aSstuff_81[7];
// GLOBAL: STATUS 0x10023064
char aPSkilladd[11];
// GLOBAL: STATUS 0x10023070
char aSstuff_82[7];
// GLOBAL: STATUS 0x10023078
char aPSkilldel[11];
// GLOBAL: STATUS 0x10023084
char aSstuff_83[7];
// GLOBAL: STATUS 0x1002308c
char aSSkillname[12];
// GLOBAL: STATUS 0x10023098
char aSstuff_84[7];
// GLOBAL: STATUS 0x100230a0
char aSSkillpoints[14];
// GLOBAL: STATUS 0x100230b0
char aSstuff_85[7];
// GLOBAL: STATUS 0x100230b8
char aSkillsOrder[13];
// GLOBAL: STATUS 0x100230c8
char aSstuff_86[7];
// GLOBAL: STATUS 0x100230d4
char aGoodsSkillsS1T[21];
// GLOBAL: STATUS 0x100230ec
char aGoodsSkillsS2T[21];
// GLOBAL: STATUS 0x10023104
char aResourceTextsS_7[38];
// GLOBAL: STATUS 0x1002312c
char aResourceTextsS_8[38];
// GLOBAL: STATUS 0x10023154
char aTReputation[13];
// GLOBAL: STATUS 0x10023164
char aSstuff_87[7];
// GLOBAL: STATUS 0x10023170
char aStaffcanhireon[23];
// GLOBAL: STATUS 0x10023188
char aSailing[8];
// GLOBAL: STATUS 0x10023190
char aCommerce[9];
// GLOBAL: STATUS 0x1002319c
char aRepair[7];
// GLOBAL: STATUS 0x100231a4
char aAccuracy[9];
// GLOBAL: STATUS 0x100231b0
char aReloadspeed[12];
// GLOBAL: STATUS 0x100231bc
char aHooking[8];
// GLOBAL: STATUS 0x100231c4
char aShielding[10];
// GLOBAL: STATUS 0x100231d0
char aCombat[7];
// GLOBAL: STATUS 0x100231d8
char aCoordination[13];
// GLOBAL: STATUS 0x100231f0
char aDSD[7];
// GLOBAL: STATUS 0x100231f8
char aD_65[3];
// GLOBAL: STATUS 0x100231fc
char aOfficerRect[13];
// GLOBAL: STATUS 0x1002320c
char aSstuff_97[7];
// GLOBAL: STATUS 0x10023214
char aD_66[3];
// GLOBAL: STATUS 0x10023218
char aDyOfficer[11];
// GLOBAL: STATUS 0x10023224
char aSstuff_98[7];
// GLOBAL: STATUS 0x1002322c
char aRamkaOfficer[14];
// GLOBAL: STATUS 0x1002323c
char aSstuff_99[7];
// GLOBAL: STATUS 0x10023244
char aD_67[3];
// GLOBAL: STATUS 0x10023248
char aD_68[3];
// GLOBAL: STATUS 0x1002324c
char aAaa[4];
// GLOBAL: STATUS 0x10023254
char aSDS[9];
// GLOBAL: STATUS 0x10023260
char aSCaptain[10];
// GLOBAL: STATUS 0x1002326c
char aSstuff_88[7];
// GLOBAL: STATUS 0x10023274
char aSRank[7];
// GLOBAL: STATUS 0x1002327c
char aSstuff_89[7];
// GLOBAL: STATUS 0x10023284
char aSMoney[8];
// GLOBAL: STATUS 0x1002328c
char aSstuff_90[7];
// GLOBAL: STATUS 0x10023294
char aSFreeskillpoin[18];
// GLOBAL: STATUS 0x100232a8
char aSstuff_91[7];
// GLOBAL: STATUS 0x100232b0
char aSExperience[13];
// GLOBAL: STATUS 0x100232c0
char aSstuff_92[7];
// GLOBAL: STATUS 0x100232c8
char aSNextrank[11];
// GLOBAL: STATUS 0x100232d4
char aSstuff_93[7];
// GLOBAL: STATUS 0x100232dc
char aSCrewnum_0[10];
// GLOBAL: STATUS 0x100232e8
char aSstuff_94[7];
// GLOBAL: STATUS 0x100232f0
char aSCrewsalary[13];
// GLOBAL: STATUS 0x10023300
char aSstuff_95[7];
// GLOBAL: STATUS 0x10023308
char aSReputation[13];
// GLOBAL: STATUS 0x10023318
char aSstuff_96[7];
// GLOBAL: STATUS 0x10023320
char aS_9[3];
// GLOBAL: STATUS 0x10023324
char aS_10[2];
// GLOBAL: STATUS 0x10023328
char aS_11[3];
// GLOBAL: STATUS 0x1002332c
char aS_12[3];
// GLOBAL: STATUS 0x10023330
char aAbcd_0[5];
// GLOBAL: STATUS 0x10023338
char aS_15[3];
// GLOBAL: STATUS 0x1002333c
char aAbcd_1[5];
// GLOBAL: STATUS 0x10023344
char aS_16[3];
// GLOBAL: STATUS 0x10023348
char aClick[6];
// GLOBAL: STATUS 0x10023350
char aAbcd[5];
// GLOBAL: STATUS 0x10023358
char Str[17];
// GLOBAL: STATUS 0x1002336c
char aD_69[3];
// GLOBAL: STATUS 0x10023374
char aResourceTextsS_9[36];
// GLOBAL: STATUS 0x100233a0
char AppName[5];
// GLOBAL: STATUS 0x100233ac
char aS_20[5];
// GLOBAL: STATUS 0x100233b4
char aS_13[5];
// GLOBAL: STATUS 0x100233c8
char aDDDD[12];
// GLOBAL: STATUS 0x100233d4
char aDDDDS_0[15];
// GLOBAL: STATUS 0x100233e4
char aDDDD_0[12];
// GLOBAL: STATUS 0x100233f0
char aDDDDS[15];
// GLOBAL: STATUS 0x10023400
char aDD_5[6];
// GLOBAL: STATUS 0x10023408
char aErrorNewfontAp[39];
// GLOBAL: STATUS 0x10023430
char aResourceIni[14];
// GLOBAL: STATUS 0x10023440
char aFontsIni[10];
// GLOBAL: STATUS 0x1002344c
char aFDDS[12];
// GLOBAL: STATUS 0x10023458
char String2[8];
// GLOBAL: STATUS 0x1002348c
char Mode[2];
// GLOBAL: STATUS 0x10023494
char aSS[5];
// GLOBAL: STATUS 0x1002349c
char aSS_0[5];
// GLOBAL: STATUS 0x100234a4
char aRb[3];
// GLOBAL: STATUS 0x100234a8
char aWB[4];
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
// GLOBAL: STATUS 0x10023370
char g_pathBackslash[2];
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
float g_unk_1d320;
// GLOBAL: STATUS 0x1001d328
float g_unk_1d328;
// GLOBAL: STATUS 0x1001d480
float g_scaleYBaseFactor;
// GLOBAL: STATUS 0x1001d484
float g_scaleXBaseFactor;
// GLOBAL: STATUS 0x1001d488
float g_unk_1d488;
// GLOBAL: STATUS 0x1001d48c
float g_oneFloat;
// GLOBAL: STATUS 0x1001d490
float g_half;
// GLOBAL: STATUS 0x1001d498
double g_unk_1d498;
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
float g_unk_1df68;
// GLOBAL: STATUS 0x1001df6c
float g_unk_1df6c;
// GLOBAL: STATUS 0x1001df70
float g_unk_1df70;
// GLOBAL: STATUS 0x1001df74
float g_unk_1df74;
// GLOBAL: STATUS 0x10025ec0
STATUS_API * g_api;
// GLOBAL: STATUS 0x10025ec4
VAPI_DISPATCH_OBJECT * g_dispatch;
// GLOBAL: STATUS 0x10025ec8
API2D * g_api2d;
// GLOBAL: STATUS 0x10025638
LOG * g_log;
// GLOBAL: STATUS 0x10025edc
STATUS_FONT * ArgList;
// GLOBAL: STATUS 0x10025ebc
STATUS_PATH * lpFileName;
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
char ReturnedString[0x1000];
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
int *g_playerMonthPtr;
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
char g_texturePrefixA[4];
// GLOBAL: STATUS 0x100486cc
char g_texturePrefixB[4];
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

// Module functions.
// FUNCTION: STATUS 0x10001000 SYMBOL
// ?Execute@Entity@@UAEKK@Z

// FUNCTION: STATUS 0x10001010 SYMBOL
// ?CreateState@Entity@@UAEKKK@Z

// FUNCTION: STATUS 0x10001020 SYMBOL
// ?Init@Entity@@UAEKPAX@Z

// FUNCTION: STATUS 0x10001030 SYMBOL
// ?f5@Entity@@UAEKKKK@Z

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
// ?v9@UI_PANEL@@UAEXXZ

// FUNCTION: STATUS 0x10001680 SYMBOL
// ??1CLogBook@@QAE@XZ

// FUNCTION: STATUS 0x100016c0 SYMBOL
// ?Init@CLogBook@@UAEKXZ

// FUNCTION: STATUS 0x10001c90 SYMBOL
// ?Start@CLogBook@@UAEKXZ

// FUNCTION: STATUS 0x10001db0 SYMBOL
// ?SetCurrentQuest@CLogBook@@QAEKJ@Z

// FUNCTION: STATUS 0x10001e50 SYMBOL
// ?LoadQuestText@CLogBook@@QAEPADPBD@Z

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
// ?NewPage@CLogBook@@QAEKJ@Z

// FUNCTION: STATUS 0x10002650 SYMBOL
// ?ButtonCallback@CLogBook@@SIKPAVCButton@@PAV1@@Z

// FUNCTION: STATUS 0x100027b0 SYMBOL
// ?EditHelpCallback@CLogBook@@SIKPAVCEdit@@PAV1@@Z

// FUNCTION: STATUS 0x10002970 SYMBOL
// ?AdvanceTime@STATUS_PLAYER@@QAEHH@Z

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
// ?STATUS_GetIniRect@@YIHPBD0HHHHPAUtagRECT@@@Z

// FUNCTION: STATUS 0x10004ab0 SYMBOL
// ?STATUS_SwitchScreen@@YIXH@Z

// FUNCTION: STATUS 0x10004ae0 SYMBOL
// ?Realize@STATUS@@UAEKK@Z

// FUNCTION: STATUS 0x10005000 SYMBOL
// ?f4@STATUS@@UAEKKK@Z

// FUNCTION: STATUS 0x100050f0 SYMBOL
// ?ProcessMessage@STATUS@@UAEKPAUMESSAGE@@@Z

// FUNCTION: STATUS 0x10005200 SYMBOL
// ?f5@STATUS@@UAEKKKK@Z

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
// ?STATUS_CreateScroll@@YIPAVCCustomControl@@PBD0HPAVSTATUS_UI_WRAPPER@@HPAXH2@Z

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
// ?Init@CSChest@@UAEKXZ

// FUNCTION: STATUS 0x10007470 SYMBOL
// ?Start@CSChest@@UAEKXZ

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
// ?Init@CSGoods@@UAEKXZ

// FUNCTION: STATUS 0x10008a80 SYMBOL
// ?Start@CSGoods@@UAEKXZ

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
// ?Scroll_Tovar@CSGoods@@SIXPAVCCustomControl@@PAD@Z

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
// ?Init@CSShip@@UAEKXZ

// FUNCTION: STATUS 0x1000a8f0 SYMBOL
// ?Stop@CSShip@@UAEKXZ

// FUNCTION: STATUS 0x1000a900 SYMBOL
// ?Start@CSShip@@UAEKXZ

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
// ?Init@CSStuff@@UAEKXZ

// FUNCTION: STATUS 0x1000cab0 SYMBOL
// ?Start@CSStuff@@UAEKXZ

// FUNCTION: STATUS 0x1000cc70 SYMBOL
// ?GetSkills@CSStuff@@SGXIPAJ0@Z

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
// ?SetIntText@CEdit@@QAEHH@Z

// FUNCTION: STATUS 0x1000f850 SYMBOL
// ?SetScrollOffset@CEdit@@QAEHH@Z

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
// ?GetValue@STATUS_PATH@@QAEPBDPBD0PAD@Z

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
// ?GetPairScaled@STATUS_PATH@@QAEXPBD0PAHM@Z

// FUNCTION: STATUS 0x100110f0 SYMBOL
// ??0STATUS_UI_WRAPPER@@QAE@PAVVAPI@@K@Z

// FUNCTION: STATUS 0x10011190 SYMBOL
// ?ReleaseWidgets@STATUS_UI_WRAPPER@@QAEXXZ

// FUNCTION: STATUS 0x100111f0 SYMBOL
// ?SetCallback@STATUS_UI_WRAPPER@@QAEXKK@Z

// FUNCTION: STATUS 0x10011210 SYMBOL
// ?CreateButton@STATUS_UI_WRAPPER@@QAEPAVCButton@@KPAUtagRECT@@HHKK@Z

// FUNCTION: STATUS 0x10011300 SYMBOL
// ?CreateEdit@STATUS_UI_WRAPPER@@QAEPAVCEdit@@KPAUtagRECT@@PAVSTATUS_FONT@@PBDHKHH@Z

// FUNCTION: STATUS 0x10011400 SYMBOL
// ?CreateCustomControl@STATUS_UI_WRAPPER@@QAEPAVCCustomControl@@KPAUtagRECT@@HHH@Z

// FUNCTION: STATUS 0x100114f0 SYMBOL
// ?RemoveWidget@STATUS_UI_WRAPPER@@QAEHPAVCControl@@@Z

// FUNCTION: STATUS 0x10011550 SYMBOL
// ?UpdateAll@STATUS_UI_WRAPPER@@QAEKXZ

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
// ?STATUS_DrawText@@YAJPAVSTATUS_FONT@@PADHHHHDDK1ZZ

// FUNCTION: STATUS 0x10012680 SYMBOL
// ?Measure@STATUS_FONT@@QAEXPBDHH0PAH1@Z

// FUNCTION: STATUS 0x10012740 SYMBOL
// ?GetFontId@STATUS_FONT@@QAEHPBDH@Z

// FUNCTION: STATUS 0x10012760 SYMBOL
// ?MeasureFont@STATUS_FONT@@QAEXHPBDPAH1@Z

// FUNCTION: STATUS 0x10012810 SYMBOL
// ??1CCustomControl@@QAE@XZ

// FUNCTION: STATUS 0x10012830 SYMBOL
// ??0CCustomControl@@QAE@XZ

// FUNCTION: STATUS 0x10012850 SYMBOL
// ?Setup@CCustomControl@@QAEHKPAUtagRECT@@KKK@Z

// FUNCTION: STATUS 0x100128e0 SYMBOL
// ?SetEnabled@CCustomControl@@UAEXK@Z

// FUNCTION: STATUS 0x100128f0 SYMBOL
// ?UpdateThumb@CCustomControl@@QAEXXZ

// FUNCTION: STATUS 0x10012a10 SYMBOL
// ?SetPageSize@CCustomControl@@QAEXH@Z

// FUNCTION: STATUS 0x10012a30 SYMBOL
// ?SetPos@CCustomControl@@QAEXH@Z

// FUNCTION: STATUS 0x10012ab0 SYMBOL
// ?SetRange@CCustomControl@@QAEXHHH@Z

// FUNCTION: STATUS 0x10012b10 SYMBOL
// ?ProcessMessage@CCustomControl@@UAEKPAHKKK@Z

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
// ?Update@CCustomControl@@UAEXXZ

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

// LIBRARY: STATUS 0x1000e11c SYMBOL
// sub_1000E11C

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
class CCustomControl {};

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
// __alloca_probe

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

