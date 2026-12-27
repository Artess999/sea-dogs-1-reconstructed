// reccmp catalogue for TOWN (first pass, in progress).
// Nameref markers only: not compiled and in no project.
// Addresses are the reference image's.
//
// Audit documentation (non-marker evidence; see notes/town.md):
// UNCOVERED: 0x10001c18 is the 40-byte switch case map of TWN_WINDOW::Input;
// table data, not a game body.
// UNCOVERED: 0x1000cc60 is the 80-byte switch case map of TWN_TRADE::Input;
// table data, not a game body.
// UNCOVERED: 0x1000dd64 is the 252-byte switch case map of TWN_BUTTON::Process;
// table data, not a game body.
// UNCOVERED: 0x1000e6dc is the 58-byte switch case map of TWN_TEXTPANEL::Process
// (its last bytes overlap the 0x1000e710 OnEvent start); table data, not a game body.
// UNCOVERED: 0x1000e716 (sub_1000E716) is an interior split of TWN_TEXTPANEL::OnEvent
// that starts at 0x1000e710 (marked below).
// UNCOVERED: 0x10001c01 is 3-byte 8d 49 00 alignment padding after TWN_WINDOW::Input;
// the 5-dword switch jump table follows at 0x10001c04..0x10001c17 and its trailing
// high byte 0x10001c17 is table data (structure audit unclassified only because it
// cannot begin an instruction); the case map starts at 0x10001c18.
// UNCOVERED: 0x100010a3 and 0x1000172d are alignment/gap boundaries before the
// already marked bodies 0x100010b0 (TWN_IDF scalar destructor) and 0x10001730
// (TWN_WINDOW::Create).
// UNCOVERED: 0x10007bab is padding after CreateEntity (0x10007b90) before the
// TOWN scalar destructor (0x10007bb0); 0x1000a04f is the gap before
// TWN_DrawTextBlock (0x1000a050).
// UNCOVERED: 0x1000cc38 is the gap after TWN_TRADE::Input containing the
// ResetTradeMode body 0x1000ccb0 (marked) and the case-map table at 0x1000cc60.
// UNCOVERED: 0x1000d86c is the alignment gap after TWN_CONTROL::TWN_CONTROL
// before TWN_CONTROL::SetText (0x1000d870).
// UNCOVERED: 0x1000dd50 is the gap after TWN_BUTTON::Process: its 5-dword switch
// jump table is 0x1000dd50..0x1000dd63 (0x1000dd63 is the trailing high byte of the
// last pointer, unclassified table data), the case map starts at 0x1000dd64, and
// the TWN_TEXTPANEL constructor/destructor at 0x1000de60/0x1000de90 are marked.
// UNCOVERED: 0x1000e6bd is the gap after TWN_TEXTPANEL::HandleKey: its 7-dword
// pointer table is 0x1000e6c0..0x1000e6db, the case map starts at 0x1000e6dc,
// TWN_TEXTPANEL::OnEvent is at 0x1000e710 (marked) and Process is 0x1000e740.
// UNCOVERED: 0x100125ad is CRT/library alignment padding before 0x100125b0,
// beyond the module range and not game code.
// UNCOVERED: 0x100129ea (DllEntryPoint, CRT __DllMainCRTStartup@12) is the
// library entry point; reccmp pairs the module entry point automatically, so
// it is deliberately not given a LIBRARY marker here.

// GLOBAL: TOWN 0x1001b040
char g_strBackground[11];
// GLOBAL: TOWN 0x1001b04c
char g_strMessageBox[11];
// GLOBAL: TOWN 0x1001b058
char g_strFonRect[9];
// GLOBAL: TOWN 0x1001b064
char g_strMessageBox_2[11];
// GLOBAL: TOWN 0x1001b070
char g_strEditText[9];
// GLOBAL: TOWN 0x1001b07c
char g_strMessageBox_3[11];
// GLOBAL: TOWN 0x1001b088
char g_strLbYes[7];
// GLOBAL: TOWN 0x1001b090
char g_strMessageBox_4[11];
// GLOBAL: TOWN 0x1001b09c
char g_strLbOk[6];
// GLOBAL: TOWN 0x1001b0a4
char g_strMessageBox_5[11];
// GLOBAL: TOWN 0x1001b0b0
char g_strLbNo[6];
// GLOBAL: TOWN 0x1001b0b8
char g_strMessageBox_6[11];
// GLOBAL: TOWN 0x1001b0c4
char g_strLbCancel[10];
// GLOBAL: TOWN 0x1001b0d0
char g_strMessageBox_7[11];
// GLOBAL: TOWN 0x1001b0dc
char g_strLbRetry[9];
// GLOBAL: TOWN 0x1001b0e8
char g_strMessageBox_8[11];
// GLOBAL: TOWN 0x1001b0f4
char g_strSampleText[5];
// GLOBAL: TOWN 0x1001b0fc
char g_strFormatStr[3];
// GLOBAL: TOWN 0x1001b130
char g_strJanuary[8];
// GLOBAL: TOWN 0x1001b138
char g_strFebruary[9];
// GLOBAL: TOWN 0x1001b144
char g_strMarch[6];
// GLOBAL: TOWN 0x1001b14c
char g_strApril[6];
// GLOBAL: TOWN 0x1001b154
char g_strMay[4];
// GLOBAL: TOWN 0x1001b158
char g_strJune[5];
// GLOBAL: TOWN 0x1001b160
char g_strJuly[5];
// GLOBAL: TOWN 0x1001b168
char g_strAugust[7];
// GLOBAL: TOWN 0x1001b170
char g_strSeptember[10];
// GLOBAL: TOWN 0x1001b17c
char g_strOctober[8];
// GLOBAL: TOWN 0x1001b184
char g_strNovember[9];
// GLOBAL: TOWN 0x1001b190
char g_strDecember[9];
// GLOBAL: TOWN 0x1001b19c
char g_strFormatDate[17];
// GLOBAL: TOWN 0x1001b1b0
char g_strResourceWorldsShipsIdf[26];
// GLOBAL: TOWN 0x1001b1cc
char g_strClass[6];
// GLOBAL: TOWN 0x1001b1d4
char g_strFormatInt[3];
// GLOBAL: TOWN 0x1001b1d8
char g_strClass_2[6];
// GLOBAL: TOWN 0x1001b1e0
char g_strFormatInt_2[3];
// GLOBAL: TOWN 0x1001b1e4
char g_strName[5];
// GLOBAL: TOWN 0x1001b1ec
char g_strType[5];
// GLOBAL: TOWN 0x1001b1f4
char g_strFormatInt_3[3];
// GLOBAL: TOWN 0x1001b1f8
char g_strCapacity[9];
// GLOBAL: TOWN 0x1001b204
char g_strFormatInt_4[3];
// GLOBAL: TOWN 0x1001b208
char g_strMaxcrew[8];
// GLOBAL: TOWN 0x1001b210
char g_strFormatInt_5[3];
// GLOBAL: TOWN 0x1001b214
char g_strMincrew[8];
// GLOBAL: TOWN 0x1001b21c
char g_strFormatInt_6[3];
// GLOBAL: TOWN 0x1001b220
char g_strLength[7];
// GLOBAL: TOWN 0x1001b22c
char g_strSpeedrate[10];
// GLOBAL: TOWN 0x1001b23c
char g_strTurnrate[9];
// GLOBAL: TOWN 0x1001b248
char g_strFormatInt_7[3];
// GLOBAL: TOWN 0x1001b24c
char g_strHitpoint[9];
// GLOBAL: TOWN 0x1001b258
char g_strFormatInt2[6];
// GLOBAL: TOWN 0x1001b260
char g_strDraft[6];
// GLOBAL: TOWN 0x1001b268
char g_strFormatInt_8[3];
// GLOBAL: TOWN 0x1001b26c
char g_strDamagemin[10];
// GLOBAL: TOWN 0x1001b278
char g_strFormatInt3[9];
// GLOBAL: TOWN 0x1001b284
char g_strCannonback[11];
// GLOBAL: TOWN 0x1001b290
char g_strFormatInt_9[3];
// GLOBAL: TOWN 0x1001b294
char g_strCannonforward[14];
// GLOBAL: TOWN 0x1001b2a4
char g_strFormatInt_10[3];
// GLOBAL: TOWN 0x1001b2a8
char g_strCannonstotal[13];
// GLOBAL: TOWN 0x1001b2b8
char g_strFormatInt_11[3];
// GLOBAL: TOWN 0x1001b2bc
char g_strBuyprice[9];
// GLOBAL: TOWN 0x1001b2c8
char g_strFormatInt_12[3];
// GLOBAL: TOWN 0x1001b2cc
char g_strSellprice[10];
// GLOBAL: TOWN 0x1001b2d8
char g_strFormatInt_13[3];
// GLOBAL: TOWN 0x1001b2dc
char g_strWeaponType[12];
// GLOBAL: TOWN 0x1001b2e8
char g_strFormatInt3_2[9];
// GLOBAL: TOWN 0x1001b2f4
char g_strDeckcannons[12];
// GLOBAL: TOWN 0x1001b300
char g_strFilename[9];
// GLOBAL: TOWN 0x1001b30c
char g_strResourceWorldsCannonsIdf[28];
// GLOBAL: TOWN 0x1001b328
char g_strName_2[5];
// GLOBAL: TOWN 0x1001b330
char g_strFilename_2[9];
// GLOBAL: TOWN 0x1001b33c
char g_strFormatInt_14[3];
// GLOBAL: TOWN 0x1001b340
char g_strFirerange[10];
// GLOBAL: TOWN 0x1001b350
char g_strDamage[7];
// GLOBAL: TOWN 0x1001b358
char g_strFormatInt_15[3];
// GLOBAL: TOWN 0x1001b35c
char g_strReloadtime[11];
// GLOBAL: TOWN 0x1001b368
char g_strFormatInt_16[3];
// GLOBAL: TOWN 0x1001b36c
char g_strWeight[7];
// GLOBAL: TOWN 0x1001b374
char g_strFormatInt_17[3];
// GLOBAL: TOWN 0x1001b378
char g_strPrice[6];
// GLOBAL: TOWN 0x1001b380
char g_strFormatInt5[15];
// GLOBAL: TOWN 0x1001b390
char g_strParams[7];
// GLOBAL: TOWN 0x1001b398
char g_strFilename_3[9];
// GLOBAL: TOWN 0x1001b3a4
char g_strResourceWorldsShellsIdf[27];
// GLOBAL: TOWN 0x1001b3c0
char g_strShelltypes[11];
// GLOBAL: TOWN 0x1001b3cc
char g_strFormatInt_18[3];
// GLOBAL: TOWN 0x1001b3d0
char g_strClass_3[6];
// GLOBAL: TOWN 0x1001b3d8
char g_strShellD[8];
// GLOBAL: TOWN 0x1001b3e0
char g_strFormatInt_19[3];
// GLOBAL: TOWN 0x1001b3e4
char g_strHull[5];
// GLOBAL: TOWN 0x1001b3ec
char g_strFormatInt_20[3];
// GLOBAL: TOWN 0x1001b3f0
char g_strRigging[8];
// GLOBAL: TOWN 0x1001b3f8
char g_strFormatInt_21[3];
// GLOBAL: TOWN 0x1001b3fc
char g_strCrew[5];
// GLOBAL: TOWN 0x1001b404
char g_strFormatInt_22[3];
// GLOBAL: TOWN 0x1001b408
char g_strWeight_2[7];
// GLOBAL: TOWN 0x1001b410
char g_strFormatInt_23[3];
// GLOBAL: TOWN 0x1001b414
char g_strBuy[4];
// GLOBAL: TOWN 0x1001b418
char g_strFormatInt_24[3];
// GLOBAL: TOWN 0x1001b41c
char g_strSell[5];
// GLOBAL: TOWN 0x1001b424
char g_strFormatInt_25[3];
// GLOBAL: TOWN 0x1001b428
char g_strRangeadjust[12];
// GLOBAL: TOWN 0x1001b434
char g_strFilename_4[9];
// GLOBAL: TOWN 0x1001b440
char g_strResourceWorldsNationsIdf[28];
// GLOBAL: TOWN 0x1001b45c
char g_strName_3[5];
// GLOBAL: TOWN 0x1001b464
char g_strFilename_5[9];
// GLOBAL: TOWN 0x1001b470
char g_strText[5];
// GLOBAL: TOWN 0x1001b478
char g_strMusic[6];
// GLOBAL: TOWN 0x1001b480
char g_strResourceWorldsCrewIdf[25];
// GLOBAL: TOWN 0x1001b49c
char g_strCrewtypes[10];
// GLOBAL: TOWN 0x1001b4a8
char g_strFormatInt_26[3];
// GLOBAL: TOWN 0x1001b4ac
char g_strClass_4[6];
// GLOBAL: TOWN 0x1001b4b4
char g_strCrewD[7];
// GLOBAL: TOWN 0x1001b4bc
char g_strFormatInt_27[3];
// GLOBAL: TOWN 0x1001b4c0
char g_strBuy_2[4];
// GLOBAL: TOWN 0x1001b4c4
char g_strResourceWorldsOfficerIdf[28];
// GLOBAL: TOWN 0x1001b4e0
char g_strName_4[5];
// GLOBAL: TOWN 0x1001b4e8
char g_strFormatInt_28[3];
// GLOBAL: TOWN 0x1001b4ec
char g_strClass_5[6];
// GLOBAL: TOWN 0x1001b4f4
char g_strFormatInt_29[3];
// GLOBAL: TOWN 0x1001b4f8
char g_strShipclass[10];
// GLOBAL: TOWN 0x1001b504
char g_strFormatInt_30[3];
// GLOBAL: TOWN 0x1001b508
char g_strGradation[10];
// GLOBAL: TOWN 0x1001b514
char g_strFormatInt_31[3];
// GLOBAL: TOWN 0x1001b518
char g_strMin[4];
// GLOBAL: TOWN 0x1001b51c
char g_strFormatInt_32[3];
// GLOBAL: TOWN 0x1001b520
char g_strMax[4];
// GLOBAL: TOWN 0x1001b524
char g_strFormatInt_33[3];
// GLOBAL: TOWN 0x1001b528
char g_strSalary[7];
// GLOBAL: TOWN 0x1001b530
char g_strText_2[5];
// GLOBAL: TOWN 0x1001b538
char g_strNoExitsText[14];
// GLOBAL: TOWN 0x1001b548
char g_strFormatStr_2[3];
// GLOBAL: TOWN 0x1001b54c
char g_strFilename_6[9];
// GLOBAL: TOWN 0x1001b558
char g_strZero[2];
// GLOBAL: TOWN 0x1001b55c
char g_strResourceWorldsItemsIdf[26];
// GLOBAL: TOWN 0x1001b578
char g_strName_5[5];
// GLOBAL: TOWN 0x1001b580
char g_strFilename_7[9];
// GLOBAL: TOWN 0x1001b58c
char g_strFormatStr_3[3];
// GLOBAL: TOWN 0x1001b590
char g_strDescription[12];
// GLOBAL: TOWN 0x1001b59c
char g_strFormatStr_4[3];
// GLOBAL: TOWN 0x1001b5a0
char g_strResourceWorldsSkillsIdf[27];
// GLOBAL: TOWN 0x1001b5bc
char g_strName_6[5];
// GLOBAL: TOWN 0x1001b5c4
char g_strFormatStr_5[3];
// GLOBAL: TOWN 0x1001b5c8
char g_strFilename_8[9];
// GLOBAL: TOWN 0x1001b5d4
char g_strFormatInt_34[3];
// GLOBAL: TOWN 0x1001b5d8
char g_strUpgradePerPoint[18];
// GLOBAL: TOWN 0x1001b5ec
char g_strFormatInt_35[3];
// GLOBAL: TOWN 0x1001b5f0
char g_strMinValue[10];
// GLOBAL: TOWN 0x1001b5fc
char g_strFormatInt_36[3];
// GLOBAL: TOWN 0x1001b600
char g_strMaxValue[10];
// GLOBAL: TOWN 0x1001b60c
char g_strFormatStr_6[3];
// GLOBAL: TOWN 0x1001b610
char g_strText_3[5];
// GLOBAL: TOWN 0x1001b618
char g_strResourceWorldsIslandsIdf[30];
// GLOBAL: TOWN 0x1001b638
char g_strName_7[5];
// GLOBAL: TOWN 0x1001b640
char g_strClass_6[6];
// GLOBAL: TOWN 0x1001b648
char g_strFormatInt_37[3];
// GLOBAL: TOWN 0x1001b64c
char g_strMapCell[9];
// GLOBAL: TOWN 0x1001b658
char g_strFormatInt3_3[9];
// GLOBAL: TOWN 0x1001b664
char g_strType_2[5];
// GLOBAL: TOWN 0x1001b66c
char g_strTradeName[11];
// GLOBAL: TOWN 0x1001b678
char g_strTown[5];
// GLOBAL: TOWN 0x1001b680
char g_strFormatInt_38[3];
// GLOBAL: TOWN 0x1001b684
char g_strNation[7];
// GLOBAL: TOWN 0x1001b68c
char g_strErrorCheckShipsIdf[24];
// GLOBAL: TOWN 0x1001b6a4
char g_strErrorCheckCannonsIdf[26];
// GLOBAL: TOWN 0x1001b6c0
char g_strErrorCheckNationsIdf[26];
// GLOBAL: TOWN 0x1001b6dc
char g_strErrorCheckOfficersIdf[27];
// GLOBAL: TOWN 0x1001b6f8
char g_strErrorCheckItemsIdf[24];
// GLOBAL: TOWN 0x1001b710
char g_strErrorCheckSkillsIdf[25];
// GLOBAL: TOWN 0x1001b72c
char g_strErrorCheckIslandsXIdf[28];
// GLOBAL: TOWN 0x1001b748
char g_strBackground_2[11];
// GLOBAL: TOWN 0x1001b754
char g_strShipYard[9];
// GLOBAL: TOWN 0x1001b760
char g_strVignette0[10];
// GLOBAL: TOWN 0x1001b76c
char g_strShipYard_2[9];
// GLOBAL: TOWN 0x1001b778
char g_strVignette1[10];
// GLOBAL: TOWN 0x1001b784
char g_strShipYard_3[9];
// GLOBAL: TOWN 0x1001b790
char g_strVignetteDesc[14];
// GLOBAL: TOWN 0x1001b7a0
char g_strCommon[7];
// GLOBAL: TOWN 0x1001b7a8
char g_strVignetteMain[14];
// GLOBAL: TOWN 0x1001b7b8
char g_strCommon_2[7];
// GLOBAL: TOWN 0x1001b7c0
char g_strEditHelp[9];
// GLOBAL: TOWN 0x1001b7cc
char g_strShipYard_4[9];
// GLOBAL: TOWN 0x1001b7d8
char g_strEditTitle[10];
// GLOBAL: TOWN 0x1001b7e4
char g_strCommon_3[7];
// GLOBAL: TOWN 0x1001b7ec
char g_strTitleTextKey[9];
// GLOBAL: TOWN 0x1001b7f8
char g_strShipYard_5[9];
// GLOBAL: TOWN 0x1001b804
char g_strLbExit[8];
// GLOBAL: TOWN 0x1001b80c
char g_strShipYard_6[9];
// GLOBAL: TOWN 0x1001b818
char g_strLbSell[8];
// GLOBAL: TOWN 0x1001b820
char g_strShipYard_7[9];
// GLOBAL: TOWN 0x1001b82c
char g_strLbRepair[10];
// GLOBAL: TOWN 0x1001b838
char g_strShipYard_8[9];
// GLOBAL: TOWN 0x1001b844
char g_strLbRepairAll[13];
// GLOBAL: TOWN 0x1001b854
char g_strShipYard_9[9];
// GLOBAL: TOWN 0x1001b860
char g_strLbBuy[7];
// GLOBAL: TOWN 0x1001b868
char g_strShipYard_10[9];
// GLOBAL: TOWN 0x1001b874
char g_strLbUpgrade[11];
// GLOBAL: TOWN 0x1001b880
char g_strShipYard_11[9];
// GLOBAL: TOWN 0x1001b88c
char g_strLbLeftHull[12];
// GLOBAL: TOWN 0x1001b898
char g_strShipYard_12[9];
// GLOBAL: TOWN 0x1001b8a4
char g_strLbRightHull[13];
// GLOBAL: TOWN 0x1001b8b4
char g_strShipYard_13[9];
// GLOBAL: TOWN 0x1001b8c0
char g_strLbLeftRig[11];
// GLOBAL: TOWN 0x1001b8cc
char g_strShipYard_14[9];
// GLOBAL: TOWN 0x1001b8d8
char g_strLbRightRig[12];
// GLOBAL: TOWN 0x1001b8e4
char g_strShipYard_15[9];
// GLOBAL: TOWN 0x1001b8f0
char g_strLbShipUp[10];
// GLOBAL: TOWN 0x1001b8fc
char g_strShipYard_16[9];
// GLOBAL: TOWN 0x1001b908
char g_strLbShipDown[12];
// GLOBAL: TOWN 0x1001b914
char g_strShipYard_17[9];
// GLOBAL: TOWN 0x1001b920
char g_strLbDescUp[10];
// GLOBAL: TOWN 0x1001b92c
char g_strShipYard_18[9];
// GLOBAL: TOWN 0x1001b938
char g_strLbDescDown[12];
// GLOBAL: TOWN 0x1001b944
char g_strShipYard_19[9];
// GLOBAL: TOWN 0x1001b950
char g_strLbPrevShip[12];
// GLOBAL: TOWN 0x1001b95c
char g_strShipYard_20[9];
// GLOBAL: TOWN 0x1001b968
char g_strLbNextShip[12];
// GLOBAL: TOWN 0x1001b974
char g_strShipYard_21[9];
// GLOBAL: TOWN 0x1001b980
char g_strLbRefit[9];
// GLOBAL: TOWN 0x1001b98c
char g_strShipYard_22[9];
// GLOBAL: TOWN 0x1001b998
char g_strTitle0[7];
// GLOBAL: TOWN 0x1001b9a0
char g_strShipYard_23[9];
// GLOBAL: TOWN 0x1001b9ac
char g_strTitleD[8];
// GLOBAL: TOWN 0x1001b9b4
char g_strShipYard_24[9];
// GLOBAL: TOWN 0x1001b9c0
char g_strRamka[6];
// GLOBAL: TOWN 0x1001b9c8
char g_strShipYard_25[9];
// GLOBAL: TOWN 0x1001b9d4
char g_strEditChar[9];
// GLOBAL: TOWN 0x1001b9e0
char g_strShipYard_26[9];
// GLOBAL: TOWN 0x1001b9ec
char g_strEditCannon[11];
// GLOBAL: TOWN 0x1001b9f8
char g_strShipYard_27[9];
// GLOBAL: TOWN 0x1001ba04
char g_strEditDesc[9];
// GLOBAL: TOWN 0x1001ba10
char g_strShipYard_28[9];
// GLOBAL: TOWN 0x1001ba1c
char g_strEditBuy[8];
// GLOBAL: TOWN 0x1001ba24
char g_strShipYard_29[9];
// GLOBAL: TOWN 0x1001ba30
char g_strEditShipType[13];
// GLOBAL: TOWN 0x1001ba40
char g_strShipYard_30[9];
// GLOBAL: TOWN 0x1001ba4c
char g_strEditShipName[13];
// GLOBAL: TOWN 0x1001ba5c
char g_strShipYard_31[9];
// GLOBAL: TOWN 0x1001ba68
char g_strSShipD[9];
// GLOBAL: TOWN 0x1001ba74
char g_strShipYard_32[9];
// GLOBAL: TOWN 0x1001ba80
char g_strRCannon[9];
// GLOBAL: TOWN 0x1001ba8c
char g_strShipYard_33[9];
// GLOBAL: TOWN 0x1001ba98
char g_strSRect[7];
// GLOBAL: TOWN 0x1001baa0
char g_strShipYard_34[9];
// GLOBAL: TOWN 0x1001baac
char g_strSClass[8];
// GLOBAL: TOWN 0x1001bab4
char g_strShipYard_35[9];
// GLOBAL: TOWN 0x1001bac0
char g_strSClassorder[13];
// GLOBAL: TOWN 0x1001bad0
char g_strShipYard_36[9];
// GLOBAL: TOWN 0x1001badc
char g_strSHitpoints[12];
// GLOBAL: TOWN 0x1001bae8
char g_strShipYard_37[9];
// GLOBAL: TOWN 0x1001baf4
char g_strSSpeedrate[12];
// GLOBAL: TOWN 0x1001bb00
char g_strShipYard_38[9];
// GLOBAL: TOWN 0x1001bb0c
char g_strSTurnrate[11];
// GLOBAL: TOWN 0x1001bb18
char g_strShipYard_39[9];
// GLOBAL: TOWN 0x1001bb24
char g_strSMaxcrew[10];
// GLOBAL: TOWN 0x1001bb30
char g_strShipYard_40[9];
// GLOBAL: TOWN 0x1001bb3c
char g_strSMincrew[10];
// GLOBAL: TOWN 0x1001bb48
char g_strShipYard_41[9];
// GLOBAL: TOWN 0x1001bb54
char g_strSCapacity[11];
// GLOBAL: TOWN 0x1001bb60
char g_strShipYard_42[9];
// GLOBAL: TOWN 0x1001bb6c
char g_strSGunports[11];
// GLOBAL: TOWN 0x1001bb78
char g_strShipYard_43[9];
// GLOBAL: TOWN 0x1001bb84
char g_strSBoard[8];
// GLOBAL: TOWN 0x1001bb8c
char g_strShipYard_44[9];
// GLOBAL: TOWN 0x1001bb98
char g_strSStern[8];
// GLOBAL: TOWN 0x1001bba0
char g_strShipYard_45[9];
// GLOBAL: TOWN 0x1001bbac
char g_strSCaliberSet[13];
// GLOBAL: TOWN 0x1001bbbc
char g_strShipYard_46[9];
// GLOBAL: TOWN 0x1001bbc8
char g_strSShotweight[13];
// GLOBAL: TOWN 0x1001bbd8
char g_strShipYard_47[9];
// GLOBAL: TOWN 0x1001bbe4
char g_strSFirerange[12];
// GLOBAL: TOWN 0x1001bbf0
char g_strShipYard_48[9];
// GLOBAL: TOWN 0x1001bbfc
char g_strSReloadrate[13];
// GLOBAL: TOWN 0x1001bc0c
char g_strShipYard_49[9];
// GLOBAL: TOWN 0x1001bc18
char g_strSLbsnum0[10];
// GLOBAL: TOWN 0x1001bc24
char g_strShipYard_50[9];
// GLOBAL: TOWN 0x1001bc30
char g_strSLbsnum1[10];
// GLOBAL: TOWN 0x1001bc3c
char g_strShipYard_51[9];
// GLOBAL: TOWN 0x1001bc48
char g_strSLbs0[7];
// GLOBAL: TOWN 0x1001bc50
char g_strShipYard_52[9];
// GLOBAL: TOWN 0x1001bc5c
char g_strSLbs1[7];
// GLOBAL: TOWN 0x1001bc64
char g_strShipYard_53[9];
// GLOBAL: TOWN 0x1001bc70
char g_strSGoldnum0[11];
// GLOBAL: TOWN 0x1001bc7c
char g_strShipYard_54[9];
// GLOBAL: TOWN 0x1001bc88
char g_strSGoldnum1[11];
// GLOBAL: TOWN 0x1001bc94
char g_strShipYard_55[9];
// GLOBAL: TOWN 0x1001bca0
char g_strSGold0[8];
// GLOBAL: TOWN 0x1001bca8
char g_strShipYard_56[9];
// GLOBAL: TOWN 0x1001bcb4
char g_strSGold1[8];
// GLOBAL: TOWN 0x1001bcbc
char g_strShipYard_57[9];
// GLOBAL: TOWN 0x1001bcc8
char g_strSShipcost[11];
// GLOBAL: TOWN 0x1001bcd4
char g_strShipYard_58[9];
// GLOBAL: TOWN 0x1001bce0
char g_strSShipdamages[14];
// GLOBAL: TOWN 0x1001bcf0
char g_strShipYard_59[9];
// GLOBAL: TOWN 0x1001bcfc
char g_strSMoney[8];
// GLOBAL: TOWN 0x1001bd04
char g_strShipYard_60[9];
// GLOBAL: TOWN 0x1001bd10
char g_strSHull[7];
// GLOBAL: TOWN 0x1001bd18
char g_strShipYard_61[9];
// GLOBAL: TOWN 0x1001bd24
char g_strSRig[6];
// GLOBAL: TOWN 0x1001bd2c
char g_strShipYard_62[9];
// GLOBAL: TOWN 0x1001bd38
char g_strSShipTypeName[15];
// GLOBAL: TOWN 0x1001bd48
char g_strShipYard_63[9];
// GLOBAL: TOWN 0x1001bd54
char g_strEditHullSum[12];
// GLOBAL: TOWN 0x1001bd60
char g_strShipYard_64[9];
// GLOBAL: TOWN 0x1001bd6c
char g_strEditRigSum[11];
// GLOBAL: TOWN 0x1001bd78
char g_strShipYard_65[9];
// GLOBAL: TOWN 0x1001bd84
char g_strEditShip[9];
// GLOBAL: TOWN 0x1001bd90
char g_strShipYard_66[9];
// GLOBAL: TOWN 0x1001bd9c
char g_strEditSumma[10];
// GLOBAL: TOWN 0x1001bda8
char g_strShipYard_67[9];
// GLOBAL: TOWN 0x1001bdb4
char g_strEditSummaNew[13];
// GLOBAL: TOWN 0x1001bdc4
char g_strShipYard_68[9];
// GLOBAL: TOWN 0x1001bdd0
char g_strEditDamages[12];
// GLOBAL: TOWN 0x1001bddc
char g_strShipYard_69[9];
// GLOBAL: TOWN 0x1001bde8
char g_strEditHull[9];
// GLOBAL: TOWN 0x1001bdf4
char g_strShipYard_70[9];
// GLOBAL: TOWN 0x1001be00
char g_strEditRig[8];
// GLOBAL: TOWN 0x1001be08
char g_strShipYard_71[9];
// GLOBAL: TOWN 0x1001be14
char g_strRWeaponD[11];
// GLOBAL: TOWN 0x1001be20
char g_strShipYard_72[9];
// GLOBAL: TOWN 0x1001be2c
char g_strShipYardWeaponD[19];
// GLOBAL: TOWN 0x1001be40
char g_strGoodsGoodsS64Tga[21];
// GLOBAL: TOWN 0x1001be58
char g_strEditHelp_2[9];
// GLOBAL: TOWN 0x1001be64
char g_strCommon_4[7];
// GLOBAL: TOWN 0x1001be6c
char g_strEBuyButClass[14];
// GLOBAL: TOWN 0x1001be7c
char g_strShipYard_73[9];
// GLOBAL: TOWN 0x1001be88
char g_strEBuyButSell[13];
// GLOBAL: TOWN 0x1001be98
char g_strShipYard_74[9];
// GLOBAL: TOWN 0x1001bea4
char g_strEBuyButMoney[14];
// GLOBAL: TOWN 0x1001beb4
char g_strShipYard_75[9];
// GLOBAL: TOWN 0x1001bec0
char g_strTGold[7];
// GLOBAL: TOWN 0x1001bec8
char g_strShipYard_76[9];
// GLOBAL: TOWN 0x1001bed4
char g_strShipYardYourShip[17];
// GLOBAL: TOWN 0x1001bee8
char g_strScrollShip[12];
// GLOBAL: TOWN 0x1001bef4
char g_strShipYard_77[9];
// GLOBAL: TOWN 0x1001bf00
char g_strShipspriteRect[16];
// GLOBAL: TOWN 0x1001bf10
char g_strShipYard_78[9];
// GLOBAL: TOWN 0x1001bf1c
char g_strShipYardBoatWelcome[20];
// GLOBAL: TOWN 0x1001bf30
char g_strShipYard_79[9];
// GLOBAL: TOWN 0x1001bf3c
char g_strResourceTextsGoodsShipsTxt[37];
// GLOBAL: TOWN 0x1001bf64
char g_strGoodsShipsSLgTga[22];
// GLOBAL: TOWN 0x1001bf7c
char g_strIslandsIdfPath[30];
// GLOBAL: TOWN 0x1001bf9c
char g_strNameField[5];
// GLOBAL: TOWN 0x1001bfa4
char g_strName_8[5];
// GLOBAL: TOWN 0x1001bfac
char g_strResourceTextsGoodsIslandsNme[39];
// GLOBAL: TOWN 0x1001bfd4
char g_strResourceImagesGoodsIslandsSht[37];
// GLOBAL: TOWN 0x1001bffc
char g_strReadMode[2];
// GLOBAL: TOWN 0x1001c000
char g_strResourceTextsGoodsShipsNme[37];
// GLOBAL: TOWN 0x1001c028
char g_strFormatIntPercent[5];
// GLOBAL: TOWN 0x1001c030
char g_strFormatIntPercent2[5];
// GLOBAL: TOWN 0x1001c038
char g_strFormatStr_7[3];
// GLOBAL: TOWN 0x1001c03c
char g_strFormatStr_8[3];
// GLOBAL: TOWN 0x1001c040
char g_strSheatheCostDGold[21];
// GLOBAL: TOWN 0x1001c058
char g_strFormatInt_39[3];
// GLOBAL: TOWN 0x1001c060
char g_strFormatStrInt[5];
// GLOBAL: TOWN 0x1001c068
char g_strWicked[7];
// GLOBAL: TOWN 0x1001c070
char g_strFormatStr_9[3];
// GLOBAL: TOWN 0x1001c074
char g_strFormatInt_40[3];
// GLOBAL: TOWN 0x1001c078
char g_strFormatInt_41[3];
// GLOBAL: TOWN 0x1001c07c
char g_strFormatFloat1Str[8];
// GLOBAL: TOWN 0x1001c084
char g_strFormatFloat1[5];
// GLOBAL: TOWN 0x1001c08c
char g_strFormatIntStr[6];
// GLOBAL: TOWN 0x1001c094
char g_strFormatIntStr2[6];
// GLOBAL: TOWN 0x1001c09c
char g_strFormatIntStr3[6];
// GLOBAL: TOWN 0x1001c0a4
char g_strFormatInt_42[3];
// GLOBAL: TOWN 0x1001c0a8
char g_strFormatIntPlusInt[8];
// GLOBAL: TOWN 0x1001c0b0
char g_strFormatInt_43[3];
// GLOBAL: TOWN 0x1001c0b4
char g_strFormatInt_44[3];
// GLOBAL: TOWN 0x1001c0b8
char g_strFormatInt_45[3];
// GLOBAL: TOWN 0x1001c0bc
char g_strFormatInt_46[3];
// GLOBAL: TOWN 0x1001c0c0
char g_strFormatInt_47[3];
// GLOBAL: TOWN 0x1001c0c8
char g_strFormatStr_10[3];
// GLOBAL: TOWN 0x1001c0cc
char g_strS[2];
// GLOBAL: TOWN 0x1001c0d0
char g_strAbcd[5];
// GLOBAL: TOWN 0x1001c0d8
char g_strFormatStr_11[3];
// GLOBAL: TOWN 0x1001c0dc
char g_strAbcd_2[5];
// GLOBAL: TOWN 0x1001c0e4
char g_strFormatStr_12[3];
// GLOBAL: TOWN 0x1001c0e8
char g_strAbcd_3[5];
// GLOBAL: TOWN 0x1001c0f0
char g_strFormatStr_13[3];
// GLOBAL: TOWN 0x1001c0f4
char g_strTartana[8];
// GLOBAL: TOWN 0x1001c110
char g_strButtonImageSuffixes[4][20];
// GLOBAL: TOWN 0x1001c16c
char g_strJonhGorynuch[14];
// GLOBAL: TOWN 0x1001c194
char g_frameLineNames[8][16];
// GLOBAL: TOWN 0x1001c214
char g_strDecorNames[7][16];
// GLOBAL: TOWN 0x1001c284
char g_strResourceIniTownIni[22];
// GLOBAL: TOWN 0x1001c29c
char g_strErrorNotFoundIniTownIni[31];
// GLOBAL: TOWN 0x1001c2bc
char g_strPath[5];
// GLOBAL: TOWN 0x1001c2c4
char g_strCommon_5[7];
// GLOBAL: TOWN 0x1001c2cc
char g_strCursor[7];
// GLOBAL: TOWN 0x1001c2d4
char g_strCommon_6[7];
// GLOBAL: TOWN 0x1001c2dc
char g_strTrans137Tga[14];
// GLOBAL: TOWN 0x1001c2ec
char g_strWhite137Tga[14];
// GLOBAL: TOWN 0x1001c2fc
char g_strScrollUp[10];
// GLOBAL: TOWN 0x1001c308
char g_strCommon_7[7];
// GLOBAL: TOWN 0x1001c310
char g_strNorTga[9];
// GLOBAL: TOWN 0x1001c31c
char g_strHiTga[8];
// GLOBAL: TOWN 0x1001c324
char g_strDownTga[10];
// GLOBAL: TOWN 0x1001c330
char g_strScrollDown[12];
// GLOBAL: TOWN 0x1001c33c
char g_strCommon_8[7];
// GLOBAL: TOWN 0x1001c344
char g_strNorTga_2[9];
// GLOBAL: TOWN 0x1001c350
char g_strHiTga_2[8];
// GLOBAL: TOWN 0x1001c358
char g_strDownTga_2[10];
// GLOBAL: TOWN 0x1001c364
char g_strScrollPolzunD[16];
// GLOBAL: TOWN 0x1001c374
char g_strCommon_9[7];
// GLOBAL: TOWN 0x1001c37c
char g_strFramesSDTga[16];
// GLOBAL: TOWN 0x1001c38c
char g_strFramesDecorSDTga[22];
// GLOBAL: TOWN 0x1001c3a4
char g_strFormatInt4[12];
// GLOBAL: TOWN 0x1001c3b0
char g_strFormatInt5_2[15];
// GLOBAL: TOWN 0x1001c3c0
char g_strFaces[7];
// GLOBAL: TOWN 0x1001c3c8
char g_strFace0Tga[10];
// GLOBAL: TOWN 0x1001c3d4
char g_strTrade[6];
// GLOBAL: TOWN 0x1001c3dc
char g_strShipyard[9];
// GLOBAL: TOWN 0x1001c3e8
char g_strXo[4];
// GLOBAL: TOWN 0x1001c3f0
char g_strFormatInt_48[3];
// GLOBAL: TOWN 0x1001c3f4
char g_strYo[4];
// GLOBAL: TOWN 0x1001c3fc
char g_strFormatInt_49[3];
// GLOBAL: TOWN 0x1001c400
char g_strXl[4];
// GLOBAL: TOWN 0x1001c408
char g_strFormatInt_50[3];
// GLOBAL: TOWN 0x1001c40c
char g_strYl[4];
// GLOBAL: TOWN 0x1001c414
char g_strFormatInt_51[3];
// GLOBAL: TOWN 0x1001c418
char g_strXr[4];
// GLOBAL: TOWN 0x1001c420
char g_strFormatInt_52[3];
// GLOBAL: TOWN 0x1001c424
char g_strYr[4];
// GLOBAL: TOWN 0x1001c42c
char g_strFormatInt_53[3];
// GLOBAL: TOWN 0x1001c430
char g_strFont[7];
// GLOBAL: TOWN 0x1001c43c
char g_strFormatInt2_2[6];
// GLOBAL: TOWN 0x1001c444
char g_strFile[7];
// GLOBAL: TOWN 0x1001c450
char g_strRgb[6];
// GLOBAL: TOWN 0x1001c458
char g_strFormatInt3_4[9];
// GLOBAL: TOWN 0x1001c464
char g_strTxt[6];
// GLOBAL: TOWN 0x1001c470
char g_strRun[6];
// GLOBAL: TOWN 0x1001c47c
char g_strRgbfont[10];
// GLOBAL: TOWN 0x1001c488
char g_strFormatInt3_5[9];
// GLOBAL: TOWN 0x1001c494
char g_strFont_2[7];
// GLOBAL: TOWN 0x1001c4a0
char g_strFormatInt2_3[6];
// GLOBAL: TOWN 0x1001c4a8
char g_strType_3[6];
// GLOBAL: TOWN 0x1001c4b4
char g_strFormatInt_54[3];
// GLOBAL: TOWN 0x1001c4b8
char g_strShadow[8];
// GLOBAL: TOWN 0x1001c4c4
char g_strFormatInt_55[3];
// GLOBAL: TOWN 0x1001c4c8
char g_strDx[4];
// GLOBAL: TOWN 0x1001c4d0
char g_strFormatInt_56[3];
// GLOBAL: TOWN 0x1001c4d4
char g_strDy[4];
// GLOBAL: TOWN 0x1001c4dc
char g_strFormatInt_57[3];
// GLOBAL: TOWN 0x1001c4e0
char g_strRgb_2[6];
// GLOBAL: TOWN 0x1001c4e8
char g_strFormatInt3_6[9];
// GLOBAL: TOWN 0x1001c4f4
char g_strRgb1[7];
// GLOBAL: TOWN 0x1001c4fc
char g_strFormatInt3_7[9];
// GLOBAL: TOWN 0x1001c508
char g_strFont_3[7];
// GLOBAL: TOWN 0x1001c514
char g_strFormatInt2_4[6];
// GLOBAL: TOWN 0x1001c51c
char g_strTxt_2[6];
// GLOBAL: TOWN 0x1001c528
char g_strDx_2[4];
// GLOBAL: TOWN 0x1001c530
char g_strFormatInt_58[3];
// GLOBAL: TOWN 0x1001c534
char g_strDy_2[4];
// GLOBAL: TOWN 0x1001c53c
char g_strFormatInt_59[3];
// GLOBAL: TOWN 0x1001c540
char g_strXo_2[4];
// GLOBAL: TOWN 0x1001c544
char g_strYo_2[4];
// GLOBAL: TOWN 0x1001c548
char g_strXl_2[4];
// GLOBAL: TOWN 0x1001c54c
char g_strYl_2[4];
// GLOBAL: TOWN 0x1001c550
char g_strXr_2[4];
// GLOBAL: TOWN 0x1001c554
char g_strYr_2[4];
// GLOBAL: TOWN 0x1001c558
char g_strRgb_3[6];
// GLOBAL: TOWN 0x1001c560
char g_strFormatInt3_8[9];
// GLOBAL: TOWN 0x1001c56c
char g_strRgbfont_2[10];
// GLOBAL: TOWN 0x1001c578
char g_strFormatInt3_9[9];
// GLOBAL: TOWN 0x1001c584
char g_strFormatInt_60[3];
// GLOBAL: TOWN 0x1001c588
char g_strFormatInt_61[3];
// GLOBAL: TOWN 0x1001c58c
char g_strFont_4[7];
// GLOBAL: TOWN 0x1001c598
char g_strFormatInt2_5[6];
// GLOBAL: TOWN 0x1001c5a0
char g_strFile_2[7];
// GLOBAL: TOWN 0x1001c5ac
char g_strFormatStrStrTga[9];
// GLOBAL: TOWN 0x1001c5b8
char g_strType_4[6];
// GLOBAL: TOWN 0x1001c5c4
char g_strFormatInt_62[3];
// GLOBAL: TOWN 0x1001c5c8
char g_strTxt1[7];
// GLOBAL: TOWN 0x1001c5d4
char g_strTxt_3[6];
// GLOBAL: TOWN 0x1001c5e0
char g_strFormatASA[5];
// GLOBAL: TOWN 0x1001c5e8
char g_strFormatStr_14[3];
// GLOBAL: TOWN 0x1001c5ec
char g_strDx_3[4];
// GLOBAL: TOWN 0x1001c5f0
char g_strFormatInt_63[3];
// GLOBAL: TOWN 0x1001c5f4
char g_strDy_3[4];
// GLOBAL: TOWN 0x1001c5f8
char g_strFormatInt_64[3];
// GLOBAL: TOWN 0x1001c5fc
char g_strRun_2[6];
// GLOBAL: TOWN 0x1001c608
char g_strRgbn[7];
// GLOBAL: TOWN 0x1001c610
char g_strFormatInt3_10[9];
// GLOBAL: TOWN 0x1001c61c
char g_strRgba[7];
// GLOBAL: TOWN 0x1001c624
char g_strFormatInt3_11[9];
// GLOBAL: TOWN 0x1001c630
char g_strRgbd[7];
// GLOBAL: TOWN 0x1001c638
char g_strFormatInt3_12[9];
// GLOBAL: TOWN 0x1001c644
char g_strRgbi[7];
// GLOBAL: TOWN 0x1001c64c
char g_strFormatInt3_13[9];
// GLOBAL: TOWN 0x1001c658
char g_strRgbfont_3[10];
// GLOBAL: TOWN 0x1001c664
char g_strFormatInt3_14[9];
// GLOBAL: TOWN 0x1001c670
char g_strFormatStr_15[3];
// GLOBAL: TOWN 0x1001c674
char g_strFormatStr_16[3];
// GLOBAL: TOWN 0x1001c678
char g_strFormatInt8[24];
// GLOBAL: TOWN 0x1001c690
char g_strAbelard[8];
// GLOBAL: TOWN 0x1001c698
char g_strYon[4];
// GLOBAL: TOWN 0x1001c69c
char g_strTancrede[9];
// GLOBAL: TOWN 0x1001c6a8
char g_strVarocher[9];
// GLOBAL: TOWN 0x1001c6b4
char g_strJean[5];
// GLOBAL: TOWN 0x1001c6bc
char g_strEustache[9];
// GLOBAL: TOWN 0x1001c6c8
char g_strBegon[6];
// GLOBAL: TOWN 0x1001c6d0
char g_strFouqueret[10];
// GLOBAL: TOWN 0x1001c6dc
char g_strFromondin[10];
// GLOBAL: TOWN 0x1001c6e8
char g_strRichard[8];
// GLOBAL: TOWN 0x1001c6f0
char g_strMainet[7];
// GLOBAL: TOWN 0x1001c6f8
char g_strBeaudonnier[12];
// GLOBAL: TOWN 0x1001c704
char g_strBrantome[9];
// GLOBAL: TOWN 0x1001c710
char g_strHuidemar[9];
// GLOBAL: TOWN 0x1001c71c
char g_strRichard_2[8];
// GLOBAL: TOWN 0x1001c724
char g_strRobert[7];
// GLOBAL: TOWN 0x1001c72c
char g_strTurpin[7];
// GLOBAL: TOWN 0x1001c734
char g_strGalien[7];
// GLOBAL: TOWN 0x1001c73c
char g_strGaidon[7];
// GLOBAL: TOWN 0x1001c744
char g_strFiebras[8];
// GLOBAL: TOWN 0x1001c74c
char g_strAyol[5];
// GLOBAL: TOWN 0x1001c754
char g_strBourbonne[11];
// GLOBAL: TOWN 0x1001c760
char g_strChoisi[8];
// GLOBAL: TOWN 0x1001c768
char g_strColigny[9];
// GLOBAL: TOWN 0x1001c774
char g_strIbelin[8];
// GLOBAL: TOWN 0x1001c77c
char g_strBracieux[10];
// GLOBAL: TOWN 0x1001c788
char g_strBrienne[9];
// GLOBAL: TOWN 0x1001c794
char g_strChoisi_2[8];
// GLOBAL: TOWN 0x1001c79c
char g_strColemi[8];
// GLOBAL: TOWN 0x1001c7a4
char g_strColigny_2[9];
// GLOBAL: TOWN 0x1001c7b0
char g_strCornaut[9];
// GLOBAL: TOWN 0x1001c7bc
char g_strCressonsacq[13];
// GLOBAL: TOWN 0x1001c7cc
char g_strFontaines[11];
// GLOBAL: TOWN 0x1001c7d8
char g_strFrouville[11];
// GLOBAL: TOWN 0x1001c7e4
char g_strFuligny[9];
// GLOBAL: TOWN 0x1001c7f0
char g_strHam[5];
// GLOBAL: TOWN 0x1001c7f8
char g_strHeumont[9];
// GLOBAL: TOWN 0x1001c804
char g_strHoudain[9];
// GLOBAL: TOWN 0x1001c810
char g_strIbelin_2[8];
// GLOBAL: TOWN 0x1001c818
char g_strJenlain[9];
// GLOBAL: TOWN 0x1001c824
char g_strJoinville[11];
// GLOBAL: TOWN 0x1001c830
char g_strJouy[6];
// GLOBAL: TOWN 0x1001c838
char g_strBackground_3[11];
// GLOBAL: TOWN 0x1001c844
char g_strTrade_2[6];
// GLOBAL: TOWN 0x1001c84c
char g_strVignetteDesc_2[14];
// GLOBAL: TOWN 0x1001c85c
char g_strCommon_10[7];
// GLOBAL: TOWN 0x1001c864
char g_strVignetteMain_2[14];
// GLOBAL: TOWN 0x1001c874
char g_strCommon_11[7];
// GLOBAL: TOWN 0x1001c87c
char g_strVignette2[10];
// GLOBAL: TOWN 0x1001c888
char g_strTrade_3[6];
// GLOBAL: TOWN 0x1001c890
char g_strVignette3[10];
// GLOBAL: TOWN 0x1001c89c
char g_strTrade_4[6];
// GLOBAL: TOWN 0x1001c8a4
char g_strLbWOnboard[12];
// GLOBAL: TOWN 0x1001c8b0
char g_strTrade_5[6];
// GLOBAL: TOWN 0x1001c8b8
char g_strLbWAllowed[12];
// GLOBAL: TOWN 0x1001c8c4
char g_strTrade_6[6];
// GLOBAL: TOWN 0x1001c8cc
char g_strLbExit_2[8];
// GLOBAL: TOWN 0x1001c8d4
char g_strTrade_7[6];
// GLOBAL: TOWN 0x1001c8dc
char g_strLbSell_2[8];
// GLOBAL: TOWN 0x1001c8e4
char g_strTrade_8[6];
// GLOBAL: TOWN 0x1001c8ec
char g_strLbAll[7];
// GLOBAL: TOWN 0x1001c8f4
char g_strTrade_9[6];
// GLOBAL: TOWN 0x1001c8fc
char g_strLbBuy_2[7];
// GLOBAL: TOWN 0x1001c904
char g_strTrade_10[6];
// GLOBAL: TOWN 0x1001c90c
char g_strLbSCancel[11];
// GLOBAL: TOWN 0x1001c918
char g_strTrade_11[6];
// GLOBAL: TOWN 0x1001c920
char g_strLbBCancel[11];
// GLOBAL: TOWN 0x1001c92c
char g_strTrade_12[6];
// GLOBAL: TOWN 0x1001c934
char g_strLbLeft[8];
// GLOBAL: TOWN 0x1001c93c
char g_strTrade_13[6];
// GLOBAL: TOWN 0x1001c944
char g_strLbRight[9];
// GLOBAL: TOWN 0x1001c950
char g_strTrade_14[6];
// GLOBAL: TOWN 0x1001c958
char g_strLbTovarUp[11];
// GLOBAL: TOWN 0x1001c964
char g_strTrade_15[6];
// GLOBAL: TOWN 0x1001c96c
char g_strLbTovarDown[13];
// GLOBAL: TOWN 0x1001c97c
char g_strTrade_16[6];
// GLOBAL: TOWN 0x1001c984
char g_strLbTovarUp1[12];
// GLOBAL: TOWN 0x1001c990
char g_strTrade_17[6];
// GLOBAL: TOWN 0x1001c998
char g_strLbTovarDown1[14];
// GLOBAL: TOWN 0x1001c9a8
char g_strTrade_18[6];
// GLOBAL: TOWN 0x1001c9b0
char g_strLbPrevShip_2[12];
// GLOBAL: TOWN 0x1001c9bc
char g_strTrade_19[6];
// GLOBAL: TOWN 0x1001c9c4
char g_strLbNextShip_2[12];
// GLOBAL: TOWN 0x1001c9d0
char g_strTrade_20[6];
// GLOBAL: TOWN 0x1001c9d8
char g_strLbDescUp_2[10];
// GLOBAL: TOWN 0x1001c9e4
char g_strTrade_21[6];
// GLOBAL: TOWN 0x1001c9ec
char g_strLbDescDown_2[12];
// GLOBAL: TOWN 0x1001c9f8
char g_strTrade_22[6];
// GLOBAL: TOWN 0x1001ca00
char g_strTitleD_2[8];
// GLOBAL: TOWN 0x1001ca08
char g_strTrade_23[6];
// GLOBAL: TOWN 0x1001ca10
char g_strEditTitle_2[10];
// GLOBAL: TOWN 0x1001ca1c
char g_strCommon_12[7];
// GLOBAL: TOWN 0x1001ca24
char g_strTitleTxt[9];
// GLOBAL: TOWN 0x1001ca30
char g_strTrade_24[6];
// GLOBAL: TOWN 0x1001ca38
char g_strEditHelp_3[9];
// GLOBAL: TOWN 0x1001ca44
char g_strCommon_13[7];
// GLOBAL: TOWN 0x1001ca4c
char g_strEditDesc_2[9];
// GLOBAL: TOWN 0x1001ca58
char g_strTrade_25[6];
// GLOBAL: TOWN 0x1001ca60
char g_strEditChars[10];
// GLOBAL: TOWN 0x1001ca6c
char g_strTrade_26[6];
// GLOBAL: TOWN 0x1001ca74
char g_strRamka_2[6];
// GLOBAL: TOWN 0x1001ca7c
char g_strTrade_27[6];
// GLOBAL: TOWN 0x1001ca84
char g_strRectTovar[11];
// GLOBAL: TOWN 0x1001ca90
char g_strTrade_28[6];
// GLOBAL: TOWN 0x1001ca98
char g_strRamkaTavern[13];
// GLOBAL: TOWN 0x1001caa8
char g_strTrade_29[6];
// GLOBAL: TOWN 0x1001cab0
char g_strRamkaShip[11];
// GLOBAL: TOWN 0x1001cabc
char g_strTrade_30[6];
// GLOBAL: TOWN 0x1001cac4
char g_strEditShipTovars[15];
// GLOBAL: TOWN 0x1001cad4
char g_strTrade_31[6];
// GLOBAL: TOWN 0x1001cadc
char g_strEditShopTovars[15];
// GLOBAL: TOWN 0x1001caec
char g_strTrade_32[6];
// GLOBAL: TOWN 0x1001caf4
char g_strFormatInt_65[3];
// GLOBAL: TOWN 0x1001caf8
char g_strPShipTovarName[16];
// GLOBAL: TOWN 0x1001cb08
char g_strTrade_33[6];
// GLOBAL: TOWN 0x1001cb10
char g_strFormatInt_66[3];
// GLOBAL: TOWN 0x1001cb14
char g_strPShipPrice[12];
// GLOBAL: TOWN 0x1001cb20
char g_strTrade_34[6];
// GLOBAL: TOWN 0x1001cb28
char g_strFormatInt_67[3];
// GLOBAL: TOWN 0x1001cb2c
char g_strPShipOnBoard[14];
// GLOBAL: TOWN 0x1001cb3c
char g_strTrade_35[6];
// GLOBAL: TOWN 0x1001cb44
char g_strFormatInt_68[3];
// GLOBAL: TOWN 0x1001cb48
char g_strPShopStore[12];
// GLOBAL: TOWN 0x1001cb54
char g_strTrade_36[6];
// GLOBAL: TOWN 0x1001cb5c
char g_strFormatInt_69[3];
// GLOBAL: TOWN 0x1001cb60
char g_strPShopBuyPrice[15];
// GLOBAL: TOWN 0x1001cb70
char g_strTrade_37[6];
// GLOBAL: TOWN 0x1001cb78
char g_strFormatInt_70[3];
// GLOBAL: TOWN 0x1001cb7c
char g_strPShopBalance[14];
// GLOBAL: TOWN 0x1001cb8c
char g_strTrade_38[6];
// GLOBAL: TOWN 0x1001cb94
char g_strTTradeMoney[15];
// GLOBAL: TOWN 0x1001cba4
char g_strScrollTovar[13];
// GLOBAL: TOWN 0x1001cbb4
char g_strTrade_39[6];
// GLOBAL: TOWN 0x1001cbbc
char g_strSWeight[9];
// GLOBAL: TOWN 0x1001cbc8
char g_strTrade_40[6];
// GLOBAL: TOWN 0x1001cbd0
char g_strSCapacity_2[11];
// GLOBAL: TOWN 0x1001cbdc
char g_strTrade_41[6];
// GLOBAL: TOWN 0x1001cbe4
char g_strSMoney_2[8];
// GLOBAL: TOWN 0x1001cbec
char g_strTrade_42[6];
// GLOBAL: TOWN 0x1001cbf4
char g_strSQuant[8];
// GLOBAL: TOWN 0x1001cbfc
char g_strTrade_43[6];
// GLOBAL: TOWN 0x1001cc04
char g_strSSum[6];
// GLOBAL: TOWN 0x1001cc0c
char g_strTrade_44[6];
// GLOBAL: TOWN 0x1001cc14
char g_strSCost[7];
// GLOBAL: TOWN 0x1001cc1c
char g_strTrade_45[6];
// GLOBAL: TOWN 0x1001cc24
char g_strSQuantity[11];
// GLOBAL: TOWN 0x1001cc30
char g_strTrade_46[6];
// GLOBAL: TOWN 0x1001cc38
char g_strEditShipName_2[13];
// GLOBAL: TOWN 0x1001cc48
char g_strTrade_47[6];
// GLOBAL: TOWN 0x1001cc50
char g_strEditShopName[13];
// GLOBAL: TOWN 0x1001cc60
char g_strTrade_48[6];
// GLOBAL: TOWN 0x1001cc68
char g_strRect0[7];
// GLOBAL: TOWN 0x1001cc70
char g_strTrade_49[6];
// GLOBAL: TOWN 0x1001cc78
char g_strRect1[7];
// GLOBAL: TOWN 0x1001cc80
char g_strTrade_50[6];
// GLOBAL: TOWN 0x1001cc88
char g_strRect2[7];
// GLOBAL: TOWN 0x1001cc90
char g_strTrade_51[6];
// GLOBAL: TOWN 0x1001cc98
char g_strFormatTInt[5];
// GLOBAL: TOWN 0x1001cca0
char g_strTrade_52[6];
// GLOBAL: TOWN 0x1001cca8
char g_strTradeExporting[17];
// GLOBAL: TOWN 0x1001ccbc
char g_strTradeImporting[17];
// GLOBAL: TOWN 0x1001ccd0
char g_strResourceImagesGoodsIslandsGst[37];
// GLOBAL: TOWN 0x1001ccf8
char g_strReadMode3[2];
// GLOBAL: TOWN 0x1001ccfc
char g_strResourceWorldsGoodsIdf[26];
// GLOBAL: TOWN 0x1001cd18
char g_strName_9[5];
// GLOBAL: TOWN 0x1001cd20
char g_strFilename_9[9];
// GLOBAL: TOWN 0x1001cd2c
char g_strResourceTextsGoodsGoodsTxt[37];
// GLOBAL: TOWN 0x1001cd54
char g_strGoodsGoodsS64Tga2[21];
// GLOBAL: TOWN 0x1001cd6c
char g_strFormatInt_71[3];
// GLOBAL: TOWN 0x1001cd70
char g_strClass_7[6];
// GLOBAL: TOWN 0x1001cd78
char g_strFormatInt_72[3];
// GLOBAL: TOWN 0x1001cd7c
char g_strType_5[5];
// GLOBAL: TOWN 0x1001cd84
char g_strFormatInt5_3[15];
// GLOBAL: TOWN 0x1001cd94
char g_strParams_2[7];
// GLOBAL: TOWN 0x1001cd9c
char g_strFormatInt_73[3];
// GLOBAL: TOWN 0x1001cda0
char g_strWeight_3[7];
// GLOBAL: TOWN 0x1001cda8
char g_strResourceTextsGoodsGoodsNme[37];
// GLOBAL: TOWN 0x1001cdd0
char g_strFormatInt_74[3];
// GLOBAL: TOWN 0x1001cdd4
char g_strPrice_2[6];
// GLOBAL: TOWN 0x1001cddc
char g_strResourceWorldsIslandsIdf2[30];
// GLOBAL: TOWN 0x1001cdfc
char g_strName_10[5];
// GLOBAL: TOWN 0x1001ce04
char g_strType_6[5];
// GLOBAL: TOWN 0x1001ce0c
char g_strName_11[5];
// GLOBAL: TOWN 0x1001ce14
char g_strResourceTextsGoodsIslandsNme2[39];
// GLOBAL: TOWN 0x1001ce3c
char g_strFormatStr_17[3];
// GLOBAL: TOWN 0x1001ce40
char g_strWicked_2[7];
// GLOBAL: TOWN 0x1001ce48
char g_strFormatInt_75[3];
// GLOBAL: TOWN 0x1001ce4c
char g_strFormatInt_76[3];
// GLOBAL: TOWN 0x1001ce50
char g_strFormatInt_77[3];
// GLOBAL: TOWN 0x1001ce54
char g_strFormatInt_78[3];
// GLOBAL: TOWN 0x1001ce58
char g_strDigits[7];
// GLOBAL: TOWN 0x1001ce60
char g_strFormatInt_79[3];
// GLOBAL: TOWN 0x1001ce64
char g_strFormatInt_80[3];
// GLOBAL: TOWN 0x1001ce68
char g_strFormatStr_18[3];
// GLOBAL: TOWN 0x1001ce6c
char g_strFormatInt_81[3];
// GLOBAL: TOWN 0x1001ce70
char g_strFormatInt_82[3];
// GLOBAL: TOWN 0x1001ce74
char g_strMoney[6];
// GLOBAL: TOWN 0x1001ce7c
char g_strClick[6];
// GLOBAL: TOWN 0x1001ce84
char g_strMoney_2[6];
// GLOBAL: TOWN 0x1001ce8c
char g_strClick_2[6];
// GLOBAL: TOWN 0x1001ce94
char g_strSell_2[5];
// GLOBAL: TOWN 0x1001ce9c
char g_strBuy_3[4];
// GLOBAL: TOWN 0x1001cea0
char g_strFormatStr_19[3];
// GLOBAL: TOWN 0x1001cea4
char g_strAbcd_4[5];
// GLOBAL: TOWN 0x1001ceac
char g_strFormatStr_20[3];
// GLOBAL: TOWN 0x1001ceb0
char g_strClick_3[6];
// GLOBAL: TOWN 0x1001ceb8
char g_strAbcd_5[5];
// GLOBAL: TOWN 0x1001cec0
char g_strPunctuationChars[17];
// GLOBAL: TOWN 0x1001ced4
char g_strFormatInt_83[3];
// GLOBAL: TOWN 0x1001cedc
char g_strResourceTextsIniInterfaceIni[36];
// GLOBAL: TOWN 0x1001cf08
char g_strIniAppName[5];
// GLOBAL: TOWN 0x1001cf14
char g_strFormatHashStrHash2[5];
// GLOBAL: TOWN 0x1001cf1c
char g_strFormatHashStrHash[5];
// GLOBAL: TOWN 0x1001cf4c
char g_strFormatInt4_2[12];
// GLOBAL: TOWN 0x1001cf58
char g_strFormatInt4Str[15];
// GLOBAL: TOWN 0x1001cf68
char g_strFormatInt2_6[6];
// GLOBAL: TOWN 0x1001cf70
char g_strErrorNewfontApiApi2dNull[39];
// GLOBAL: TOWN 0x1001cf98
char g_strResourceIni[14];
// GLOBAL: TOWN 0x1001cfa8
char g_strFontsIni[10];
// GLOBAL: TOWN 0x1001cfb4
char g_strFormatFontSpec[12];
// GLOBAL: TOWN 0x1001cfc0
char g_strBoldFontName[8];
// GLOBAL: TOWN 0x1001cff4
char g_strReadMode2[2];
// GLOBAL: TOWN 0x1001cffc
char g_strFormatStr2[5];
// GLOBAL: TOWN 0x1001d004
char g_strFormatStr2_2[5];
// GLOBAL: TOWN 0x1001d00c
char g_strReadBinaryMode[3];
// GLOBAL: TOWN 0x1001d010
char g_strWriteBinaryMode[4];

// Module globals.
// GLOBAL: TOWN 0x1001b228
char g_fmtSpeedrate[3];
// GLOBAL: TOWN 0x1001b238
char g_fmtTurnrate[3];
// GLOBAL: TOWN 0x1001b34c
char g_fmtDamage[3];
// GLOBAL: TOWN 0x1001c05c
char g_plusSign[2];
// GLOBAL: TOWN 0x1001c0c4
char g_spaceChar[2];
// GLOBAL: TOWN 0x1001c160
dword g_requestedScreen;
// GLOBAL: TOWN 0x1001c164
dword g_faceImage;
// GLOBAL: TOWN 0x1001c168
dword g_shipIndex;
// GLOBAL: TOWN 0x1001c3ec
char g_xoDelim[2];
// GLOBAL: TOWN 0x1001c3f8
char g_yoDelim[2];
// GLOBAL: TOWN 0x1001c404
char g_xlDelim[2];
// GLOBAL: TOWN 0x1001c410
char g_ylDelim[2];
// GLOBAL: TOWN 0x1001c41c
char g_xrDelim[2];
// GLOBAL: TOWN 0x1001c428
char g_yrDelim[2];
// GLOBAL: TOWN 0x1001c438
char g_textFontDelim[2];
// GLOBAL: TOWN 0x1001c44c
char g_textFileQuote[2];
// GLOBAL: TOWN 0x1001c46c
char g_textTextQuote[2];
// GLOBAL: TOWN 0x1001c478
char g_textRunQuote[2];
// GLOBAL: TOWN 0x1001c49c
char g_controlFontDelim[2];
// GLOBAL: TOWN 0x1001c4b0
char g_controlTypeDelim[2];
// GLOBAL: TOWN 0x1001c4c0
char g_controlShadowDelim[2];
// GLOBAL: TOWN 0x1001c4cc
char g_controlDxQuote[2];
// GLOBAL: TOWN 0x1001c4d8
char g_controlDyQuote[2];
// GLOBAL: TOWN 0x1001c510
char g_formatFontDelim[2];
// GLOBAL: TOWN 0x1001c524
char g_formatTextQuote[2];
// GLOBAL: TOWN 0x1001c52c
char g_formatDxQuote[2];
// GLOBAL: TOWN 0x1001c538
char g_formatDyQuote[2];
// GLOBAL: TOWN 0x1001c594
char g_buttonFontDelim[2];
// GLOBAL: TOWN 0x1001c5a8
char g_buttonFileQuote[2];
// GLOBAL: TOWN 0x1001c5c0
char g_buttonTypeDelim[2];
// GLOBAL: TOWN 0x1001c5d0
char g_buttonAltTextQuote[2];
// GLOBAL: TOWN 0x1001c5dc
char g_buttonTextQuote[2];
// GLOBAL: TOWN 0x1001c604
char g_buttonRunQuote[2];
// GLOBAL: TOWN 0x1001cf00
char g_templateOpenMarker[4];
// GLOBAL: TOWN 0x1001cf04
char g_templateDelimiter;
// GLOBAL: TOWN 0x1001cf10
char g_templateCloseMarker[4];
// GLOBAL: TOWN 0x1001cf24
char g_appOpenMarker[4];
// GLOBAL: TOWN 0x1001cf28
char g_appDelimiter;
// GLOBAL: TOWN 0x1001cf2c
char g_appCloseMarker[4];
// GLOBAL: TOWN 0x1001cfc8
dword g_draggedSurface;
// GLOBAL: TOWN 0x1001cfcc
dword g_dragOffsetX;
// GLOBAL: TOWN 0x1001cfd0
dword g_dragOffsetY;
// GLOBAL: TOWN 0x1001cfd4
float g_scaleX;
// GLOBAL: TOWN 0x1001cfd8
float g_scaleY;
// GLOBAL: TOWN 0x1001cfdc
dword g_currentSurface;
// GLOBAL: TOWN 0x1001cff8
char g_assetDelimiter;
// GLOBAL: TOWN 0x1001d030
dword dword_1001D030;
// GLOBAL: TOWN 0x1001dbc0
char g_emptyWeaponPrefix[4];
// GLOBAL: TOWN 0x1001dbc4
char g_emptyShipName[4];
// GLOBAL: TOWN 0x1001dbc8
char g_emptyShipImagePrefix[4];
// GLOBAL: TOWN 0x1001dbcc
char g_emptyIslandTitle[4];
// GLOBAL: TOWN 0x1001dbd0
char g_emptyHullText[4];
// GLOBAL: TOWN 0x1001dbd4
char g_emptyRigText[4];
// GLOBAL: TOWN 0x1001dbd8
char g_emptyBuyText[4];
// GLOBAL: TOWN 0x1001dbdc
char g_emptyHullSumText[4];
// GLOBAL: TOWN 0x1001dbe0
char g_emptyRigSumText[4];
// GLOBAL: TOWN 0x1001dbe4
char g_minusSign[4];
// GLOBAL: TOWN 0x1001dbe8
void * g_fleetShips[8];
// GLOBAL: TOWN 0x1001dc08
dword g_screenLeft;
// GLOBAL: TOWN 0x1001dc0c
dword g_screenTop;
// GLOBAL: TOWN 0x1001dc10
dword g_screenRight;
// GLOBAL: TOWN 0x1001dc14
dword g_screenBottom;
// GLOBAL: TOWN 0x1001dc18
dword g_priceModifier;
// GLOBAL: TOWN 0x1001dc1c
dword g_transparentOverlay;
// GLOBAL: TOWN 0x1001dc20
TWN_UI_MANAGER g_uiManager;
// GLOBAL: TOWN 0x1001dc70
dword g_whiteOverlayImage;
// GLOBAL: TOWN 0x1001dc74
dword g_tradeSkillBonus;
// GLOBAL: TOWN 0x1001dc78
TWN_DATA * g_worldData;
// GLOBAL: TOWN 0x1001dc7c
char g_pathPrefix[4096];
// GLOBAL: TOWN 0x1001ec7c
dword g_fleetCount;
// GLOBAL: TOWN 0x1001ed90
dword g_activeScreen;
// GLOBAL: TOWN 0x1001ed94
dword g_frameImages[32][8];
// GLOBAL: TOWN 0x1001f194
float g_uiScaleX;
// GLOBAL: TOWN 0x1001f1d8
float g_uiScaleY;
// GLOBAL: TOWN 0x1001f1dc
dword g_decorImages[10][8];
// GLOBAL: TOWN 0x1001f31c
dword g_mainSurface;
// GLOBAL: TOWN 0x1001f320
dword g_sliderImages[3];
// GLOBAL: TOWN 0x1001f32c
dword g_unk_1F32C[2];
// GLOBAL: TOWN 0x1001f334
dword g_scrollUpNormal;
// GLOBAL: TOWN 0x1001f338
dword g_scrollUpHot;
// GLOBAL: TOWN 0x1001f33c
dword g_scrollUpDown;
// GLOBAL: TOWN 0x1001f348
dword g_scrollDownNormal;
// GLOBAL: TOWN 0x1001f34c
dword g_scrollDownHot;
// GLOBAL: TOWN 0x1001f350
dword g_scrollDownDown;
// GLOBAL: TOWN 0x1001f35c
dword g_gameInfo;
// GLOBAL: TOWN 0x1001f360
TWN_WINDOW_BASE * g_screenWindows[32];
// GLOBAL: TOWN 0x1001f504
LOCALIZED_PATH * g_townPath;
// GLOBAL: TOWN 0x1001f508
TOWN_API * g_api;
// GLOBAL: TOWN 0x1001f50c
VAPI_DISPATCH_OBJECT * g_dispatch;
// GLOBAL: TOWN 0x1001f510
API2D * g_api2d;
// GLOBAL: TOWN 0x1001f514
SOUND_API * g_soundApi;
// GLOBAL: TOWN 0x1001f518
dword g_screenSwitchPending;
// GLOBAL: TOWN 0x1001f51c
dword g_regionFlags;
// GLOBAL: TOWN 0x1001f524
dword g_lastFrameDelta;
// GLOBAL: TOWN 0x1001f528
dword g_regionEntry;
// GLOBAL: TOWN 0x1001f52c
void * g_tradeWindow;
// GLOBAL: TOWN 0x1001f530
FONT * g_townFont;
// GLOBAL: TOWN 0x1001f534
void * g_shipyardWindow;
// GLOBAL: TOWN 0x1001f538
void * g_dialogWindow;
// GLOBAL: TOWN 0x1001f53c
void * g_playerShip;
// GLOBAL: TOWN 0x1001f540
void * g_selectedShip;
// GLOBAL: TOWN 0x1001f544
dword g_goldPtr;
// GLOBAL: TOWN 0x1001f548
int * g_shipRankNumPtr;
// GLOBAL: TOWN 0x1001f54c
void * g_crewCurPtr;
// GLOBAL: TOWN 0x1001f550
dword g_unk_1F550;
// GLOBAL: TOWN 0x1001f554
dword g_framesPerSecond;
// GLOBAL: TOWN 0x1001f558
dword g_secondAccumulator;
// GLOBAL: TOWN 0x1001f55c
dword g_frameCounter;
// GLOBAL: TOWN 0x1001f560
char g_emptyPathDir[4];
// GLOBAL: TOWN 0x1001f564
char g_emptyFramePrefix[4];
// GLOBAL: TOWN 0x1001f568
char g_emptyDecorPrefix[4];
// GLOBAL: TOWN 0x1001f56c
char g_emptyCharsText[4];
// GLOBAL: TOWN 0x1001f570
char g_emptyGoodsPrefix[4];
// GLOBAL: TOWN 0x1001f574
char g_emptyTitleText[4];
// GLOBAL: TOWN 0x1001f578
char g_emptyShipNameText[4];
// GLOBAL: TOWN 0x1001f57c
char g_emptyShopNameText[4];
// GLOBAL: TOWN 0x1001f580
dword g_twn2dDispatch;
// GLOBAL: TOWN 0x1001f584
dword g_twn2dApi;
// GLOBAL: TOWN 0x1001f588
dword g_twn2dApi2d;
// GLOBAL: TOWN 0x1001f58c
dword g_twn2dSound;
// GLOBAL: TOWN 0x1001f594
char g_templateDefault[4];
// GLOBAL: TOWN 0x1001f598
char g_readKeyDefault[4];
// GLOBAL: TOWN 0x1001f59c
char g_getKeyDefault[4];
// GLOBAL: TOWN 0x1001f5a0
dword g_blendPixel0;
// GLOBAL: TOWN 0x1001f5a4
dword g_srcPitch;
// GLOBAL: TOWN 0x1001f5a8
dword g_blendGreenMask;
// GLOBAL: TOWN 0x1001f5ac
dword g_dstPitch;
// GLOBAL: TOWN 0x1001f5b0
dword g_blendWidth;
// GLOBAL: TOWN 0x1001f5c8
dword g_blendPixel1;
// GLOBAL: TOWN 0x1001f5d0
dword g_blendHeight;
// GLOBAL: TOWN 0x1001f5d4
dword g_blendCol;
// GLOBAL: TOWN 0x1001f5d8
byte g_blendShift[4];
// GLOBAL: TOWN 0x1001f5dc
dword g_blendRow;
// GLOBAL: TOWN 0x1001f5e0
dword g_blendFillColor;
// GLOBAL: TOWN 0x1001f5e4
char g_fontLanguage[4];
// GLOBAL: TOWN 0x1001f5e8
char g_surfacePathCache[0x400][128];
// GLOBAL: TOWN 0x1003f5e8
dword g_trackedSurfaces[0x400];
// GLOBAL: TOWN 0x100405e8
dword g_trackedSurfaceCount;
// GLOBAL: TOWN 0x10041cf4
API2D * g_renderer;
// GLOBAL: TOWN 0x10041cf8
word g_pathPrefixWordA;
// GLOBAL: TOWN 0x10041cfc
word g_pathPrefixWordB;
// GLOBAL: TOWN 0x100432B4
void * __pRawDllMain;

// Module functions.

// FUNCTION: TOWN 0x10001000 SYMBOL
// ?Init@Entity@@UAEKPAX@Z

// FUNCTION: TOWN 0x10001010 SYMBOL
// ?CreateState@Entity@@UAEKKK@Z

// FUNCTION: TOWN 0x10001020 SYMBOL
// ?LoadState@Entity@@UAEKK@Z

// FUNCTION: TOWN 0x10001030 SYMBOL
// ?ProcessMessage@Entity@@UAEKKKK@Z

// FUNCTION: TOWN 0x10001040 SYMBOL
// ??_GEntity@@UAEPAXI@Z

// FUNCTION: TOWN 0x10001060 SYMBOL
// ??0TWN_IDF@@QAE@XZ

// FUNCTION: TOWN 0x100010b0 SYMBOL
// ??_GTWN_IDF@@UAEPAXI@Z

// FUNCTION: TOWN 0x10001130 SYMBOL
// ??1TWN_IDF@@UAE@XZ

// FUNCTION: TOWN 0x100011a0 SYMBOL
// ?Open@TWN_IDF@@UAEHPBD@Z

// FUNCTION: TOWN 0x10001270 SYMBOL
// ?Close@TWN_IDF@@QAEXXZ

// FUNCTION: TOWN 0x100012d0 SYMBOL
// ?LoadIndex@TWN_IDF@@QAEHXZ

// FUNCTION: TOWN 0x100013a0 SYMBOL
// ?LoadRecord@TWN_IDF@@QAEHH@Z

// FUNCTION: TOWN 0x10001580 SYMBOL
// ?FindRecord@TWN_IDF@@QAEHPBD0@Z

// FUNCTION: TOWN 0x10001600 SYMBOL
// ?GetField@TWN_IDF@@QAEPBDHPBD@Z

// FUNCTION: TOWN 0x10001670 SYMBOL
// ??0TWN_WINDOW@@QAE@XZ

// FUNCTION: TOWN 0x100016c0 SYMBOL
// ?AlwaysOne@TWN_WINDOW_BASE@@UAEHXZ

// FUNCTION: TOWN 0x100016d0 SYMBOL
// ?NoopArg@TWN_WINDOW_BASE@@UAEXH@Z

// FUNCTION: TOWN 0x100016e0 SYMBOL
// ?Noop@TWN_WINDOW_BASE@@UAEXXZ

// FUNCTION: TOWN 0x100016f0 SYMBOL
// ??1TWN_WINDOW@@QAE@XZ

// FUNCTION: TOWN 0x10001730 SYMBOL
// ?Create@TWN_WINDOW@@UAEXXZ

// FUNCTION: TOWN 0x10001920 SYMBOL
// ?Show@TWN_WINDOW@@UAEXXZ

// FUNCTION: TOWN 0x10001980 SYMBOL
// ?Activate@TWN_WINDOW@@UAEHXZ

// FUNCTION: TOWN 0x10001990 SYMBOL
// ?Update@TWN_WINDOW@@UAEHXZ

// FUNCTION: TOWN 0x10001a20 SYMBOL
// ?MouseMove@TWN_WINDOW@@UAEHH@Z

// FUNCTION: TOWN 0x10001a60 SYMBOL
// ?OnNotify@TWN_WINDOW@@UAEHPAX@Z

// FUNCTION: TOWN 0x10001a70 SYMBOL
// ?Input@TWN_WINDOW@@UAEHHHH@Z

// FUNCTION: TOWN 0x10001c40 SYMBOL
// ?OpenDialog@TWN_WINDOW@@QAEXHPADHHH@Z

// FUNCTION: TOWN 0x10001f50 SYMBOL
// ?TWN_WindowButtonNotify@@YIXPAVTWN_BUTTON@@PAVTWN_WINDOW@@@Z

// FUNCTION: TOWN 0x10002070 SYMBOL
// ?TWN_WindowEditNotify@@YIXPAVTWN_TEXTPANEL@@PAVTWN_WINDOW@@@Z

// FUNCTION: TOWN 0x100021c0 SYMBOL
// ?FleetRemove@TWN_GAME_SHIP@@QAEHPAU1@@Z

// FUNCTION: TOWN 0x10002220 SYMBOL
// ?UpdateExperience@TWN_GAME_SHIP@@QAEHH@Z

// FUNCTION: TOWN 0x10002380 SYMBOL
// ?FleetAssign@TWN_GAME_SHIP@@QAEHPAU1@@Z

// FUNCTION: TOWN 0x10002400 SYMBOL
// ?GetSkill@TWN_GAME_SHIP@@QAEHH@Z

// FUNCTION: TOWN 0x10002460 SYMBOL
// ??0TWN_DATA@@QAE@XZ

// FUNCTION: TOWN 0x100024a0 SYMBOL
// ??1TWN_DATA@@QAE@XZ

// FUNCTION: TOWN 0x100024b0 SYMBOL
// ?LoadShips@TWN_DATA@@QAEHXZ

// FUNCTION: TOWN 0x10002c10 SYMBOL
// ?LoadCannons@TWN_DATA@@QAEHXZ

// FUNCTION: TOWN 0x10002f70 SYMBOL
// ?LoadNations@TWN_DATA@@QAEHXZ

// FUNCTION: TOWN 0x100030f0 SYMBOL
// ?LoadOfficers@TWN_DATA@@QAEHXZ

// FUNCTION: TOWN 0x10003470 SYMBOL
// ?LoadItems@TWN_DATA@@QAEHXZ

// FUNCTION: TOWN 0x100035e0 SYMBOL
// ?FindShip@TWN_DATA@@QAEHPBD@Z

// FUNCTION: TOWN 0x10003640 SYMBOL
// ?FindIsland@TWN_DATA@@QAEHPBD@Z

// FUNCTION: TOWN 0x100036a0 SYMBOL
// ?LoadSkills@TWN_DATA@@QAEHXZ

// FUNCTION: TOWN 0x100038e0 SYMBOL
// ?LoadIslands@TWN_DATA@@QAEHXZ

// FUNCTION: TOWN 0x10003c10 SYMBOL
// ?CheckAll@TWN_DATA@@QAEXXZ

// FUNCTION: TOWN 0x10003ca0 SYMBOL
// ??0TWN_SHIPYARD@@QAE@XZ

// FUNCTION: TOWN 0x10003ce0 SYMBOL
// ??1TWN_SHIPYARD@@QAE@XZ

// FUNCTION: TOWN 0x10003d10 SYMBOL
// ?Create@TWN_SHIPYARD@@UAEXXZ

// FUNCTION: TOWN 0x10004cb0 SYMBOL
// ?Activate@TWN_SHIPYARD@@UAEHXZ

// FUNCTION: TOWN 0x10004cc0 SYMBOL
// ?Show@TWN_SHIPYARD@@UAEXXZ

// FUNCTION: TOWN 0x10005270 SYMBOL
// ?GetRigPercent@TWN_SHIPYARD@@QAEMXZ

// FUNCTION: TOWN 0x10005310 SYMBOL
// ?UpdateCost@TWN_SHIPYARD@@QAEXXZ

// FUNCTION: TOWN 0x10005600 SYMBOL
// ?Update@TWN_SHIPYARD@@UAEHXZ

// FUNCTION: TOWN 0x100056c0 SYMBOL
// ?UpdateMode@TWN_SHIPYARD@@QAEXH@Z

// FUNCTION: TOWN 0x10005c00 SYMBOL
// ?SelectItem@TWN_SHIPYARD@@QAEXH@Z

// FUNCTION: TOWN 0x10005f10 SYMBOL
// ?UpdateWeaponDisplay@TWN_SHIPYARD@@QAEXXZ

// FUNCTION: TOWN 0x10006120 SYMBOL
// ?UpdateInfo@TWN_SHIPYARD@@QAEXXZ

// FUNCTION: TOWN 0x10006830 SYMBOL
// ?MouseMove@TWN_SHIPYARD@@UAEHH@Z

// FUNCTION: TOWN 0x100068f0 SYMBOL
// ?OnNotify@TWN_SHIPYARD@@UAEHPAX@Z

// FUNCTION: TOWN 0x10006940 SYMBOL
// ?Input@TWN_SHIPYARD@@UAEHHHH@Z

// FUNCTION: TOWN 0x10006ba0 SYMBOL
// ?ApplyRepair@TWN_SHIPYARD@@QAEXXZ

// FUNCTION: TOWN 0x10006e10 SYMBOL
// ?SelectShip@TWN_SHIPYARD@@QAEHH@Z

// FUNCTION: TOWN 0x10006fa0 SYMBOL
// ?TWN_ShipyardButtonNotify@@YIXPAVTWN_BUTTON@@PAVTWN_SHIPYARD@@@Z

// FUNCTION: TOWN 0x10007710 SYMBOL
// ?TWN_ShipyardEditNotify@@YIXPAVTWN_TEXTPANEL@@PAVTWN_SHIPYARD@@@Z

// FUNCTION: TOWN 0x10007860 SYMBOL
// ?TWN_ShipyardEditBuyNotify@@YIXPAVTWN_TEXTPANEL@@PAVTWN_SHIPYARD@@@Z

// FUNCTION: TOWN 0x100079a0 SYMBOL
// ?TWN_ShipyardShipSelectNotify@@YIXPAVTWN_TEXTPANEL@@PAVTWN_SHIPYARD@@@Z

// FUNCTION: TOWN 0x10007a00 SYMBOL
// ?TWN_ShipyardSumNotify@@YIXPAVTWN_TEXTPANEL@@PAVTWN_SHIPYARD@@@Z

// FUNCTION: TOWN 0x10007b00 SYMBOL
// ?TWN_ShipyardDialogCallback@@YIHHH@Z

// FUNCTION: TOWN 0x10007b90 SYMBOL
// ?CreateEntity@@YAPAVEntity@@PAD@Z

// FUNCTION: TOWN 0x10007bb0 SYMBOL
// ??_GTOWN@@UAEPAXI@Z

// FUNCTION: TOWN 0x10007bd0
// $E4

// FUNCTION: TOWN 0x10007bf0
// $E2

// FUNCTION: TOWN 0x10007c00 SYMBOL
// ??1TOWN@@UAE@XZ

// FUNCTION: TOWN 0x10007cc0 SYMBOL
// ?Init@TOWN@@UAEKPAX@Z

// FUNCTION: TOWN 0x10008220 SYMBOL
// ?TWN_SyncLayoutRect@@YIHPBD0H@Z

// FUNCTION: TOWN 0x100082c0 SYMBOL
// ?TWN_FillRect@@YIXHHHHHHPAUtagRECT@@@Z

// FUNCTION: TOWN 0x10008320 SYMBOL
// ?TWN_LoadLayoutRect@@YIXPBD0HHHHPAUtagRECT@@@Z

// FUNCTION: TOWN 0x10008410 SYMBOL
// ?TWN_SwitchScreen@@YIHH@Z

// FUNCTION: TOWN 0x10008460 SYMBOL
// ?Execute@TOWN@@UAEKK@Z

// FUNCTION: TOWN 0x100087d0 SYMBOL
// ?Realize@TOWN@@UAEJKJ@Z

// FUNCTION: TOWN 0x10008850 SYMBOL
// ?ProcessMessage@TOWN@@UAEKPAE@Z

// FUNCTION: TOWN 0x100089c0 SYMBOL
// ?ProcessMessage@TOWN@@UAEKKKK@Z

// FUNCTION: TOWN 0x100089f0 SYMBOL
// ?TWN_LayoutPositions@@YIHPBDPAUtagRECT@@PAH2@Z

// FUNCTION: TOWN 0x10008c20 SYMBOL
// ?TWN_ParseFormat@@YIHPBD0HPAX@Z

// FUNCTION: TOWN 0x10009030 SYMBOL
// ?TWN_CreateText@@YIHPBD0HHHHPAVTWN_2D@@@Z

// FUNCTION: TOWN 0x100093b0 SYMBOL
// ?TWN_ParseFormatEx@@YIHPBD0HPAXHHHH@Z

// FUNCTION: TOWN 0x10009880 SYMBOL
// ?TWN_CreateButton@@YIHPBD0HHHHHHPAXPAVTWN_2D@@@Z

// FUNCTION: TOWN 0x1000a050 SYMBOL
// ?TWN_DrawTextBlock@@YIHPAVTWN_TEXTPANEL@@PAVTWN_WINDOW@@@Z

// FUNCTION: TOWN 0x1000a420 SYMBOL
// ?TWN_CreateTextBox@@YIHPBD0PAXPAVTWN_2D@@H1HH@Z

// FUNCTION: TOWN 0x1000a6c0 SYMBOL
// ?TWN_FindShipIndex@@YIHPBX@Z

// FUNCTION: TOWN 0x1000a720 SYMBOL
// ??0TWN_TRADE@@QAE@XZ

// FUNCTION: TOWN 0x1000a770 SYMBOL
// ?Activate@TWN_TRADE@@UAEHXZ

// FUNCTION: TOWN 0x1000a780 SYMBOL
// ??1TWN_TRADE@@QAE@XZ

// FUNCTION: TOWN 0x1000a7c0 SYMBOL
// ?Create@TWN_TRADE@@UAEXXZ

// FUNCTION: TOWN 0x1000b2e0 SYMBOL
// ?GenerateGoods@TWN_TRADE@@QAEXHHHH@Z

// FUNCTION: TOWN 0x1000bb60 SYMBOL
// ?Show@TWN_TRADE@@UAEXXZ

// FUNCTION: TOWN 0x1000bdb0 SYMBOL
// ?Update@TWN_TRADE@@UAEHXZ

// FUNCTION: TOWN 0x1000be20 SYMBOL
// ?BuildGoodsOverlay@TWN_TRADE@@QAEXXZ

// FUNCTION: TOWN 0x1000c070 SYMBOL
// ?DrawRowAdjust@TWN_TRADE@@QAEXHH@Z

// FUNCTION: TOWN 0x1000c270 SYMBOL
// ?CalcShipWeight@TWN_TRADE@@QAEHXZ

// FUNCTION: TOWN 0x1000c350 SYMBOL
// ?DrawGoodsRows@TWN_TRADE@@QAEXXZ

// FUNCTION: TOWN 0x1000c5b0 SYMBOL
// ?DrawTradeInfo@TWN_TRADE@@QAEXXZ

// FUNCTION: TOWN 0x1000c7f0 SYMBOL
// ?MouseMove@TWN_TRADE@@UAEHH@Z

// FUNCTION: TOWN 0x1000c960 SYMBOL
// ?OnNotify@TWN_TRADE@@UAEHPAX@Z

// FUNCTION: TOWN 0x1000c9b0 SYMBOL
// ?Input@TWN_TRADE@@UAEHHHH@Z

// FUNCTION: TOWN 0x1000ccb0 SYMBOL
// ?ResetTradeMode@TWN_TRADE@@QAEXH@Z

// FUNCTION: TOWN 0x1000cdb0 SYMBOL
// ?ChangeQuantity@TWN_TRADE@@QAEXH@Z

// FUNCTION: TOWN 0x1000cfc0 SYMBOL
// ?TwnTradeButtonNotify@@YIXPAVTWN_BUTTON@@PAVTWN_TRADE@@@Z

// FUNCTION: TOWN 0x1000d5c0 SYMBOL
// ?TwnTradeTextDraw@@YIXPAVTWN_TEXTPANEL@@PAVTWN_TRADE@@@Z

// FUNCTION: TOWN 0x1000d720 SYMBOL
// ?SelectGoodsRow@TWN_TRADE@@QAEHH@Z

// FUNCTION: TOWN 0x1000d7d0 SYMBOL
// ?TwnTradeEditNotify@@YIHPAVTWN_TEXTPANEL@@PAVTWN_TRADE@@@Z

// FUNCTION: TOWN 0x1000d820 SYMBOL
// ??0TWN_CONTROL@@QAE@XZ

// FUNCTION: TOWN 0x1000d870 SYMBOL
// ?SetText@TWN_CONTROL@@UAEXPBD@Z

// FUNCTION: TOWN 0x1000d8b0 SYMBOL
// ?Process@TWN_CONTROL@@UAEHPAUtagPOINT@@HHH@Z

// FUNCTION: TOWN 0x1000d8c0 SYMBOL
// ?SetActive@TWN_CONTROL@@UAEXH@Z

// FUNCTION: TOWN 0x1000d8d0 SYMBOL
// ?PointInRect@TWN_CONTROL@@UAEHPAUtagRECT@@0@Z

// FUNCTION: TOWN 0x1000d910 SYMBOL
// ?SetSize@TWN_CONTROL@@UAEHH@Z

// FUNCTION: TOWN 0x1000d920 SYMBOL
// ?OffsetPosition@TWN_CONTROL@@UAEHHH@Z

// FUNCTION: TOWN 0x1000d960 SYMBOL
// ??0TWN_BUTTON@@QAE@PAX@Z

// FUNCTION: TOWN 0x1000d9d0 SYMBOL
// ?Setup@TWN_BUTTON@@QAEHHPAUtagRECT@@HHHH@Z

// FUNCTION: TOWN 0x1000da20 SYMBOL
// ?Update@TWN_BUTTON@@UAEXXZ

// FUNCTION: TOWN 0x1000da60 SYMBOL
// ?SetState@TWN_BUTTON@@QAEXH@Z

// FUNCTION: TOWN 0x1000da80 SYMBOL
// ?SetEnabledState@TWN_BUTTON@@QAEXH@Z

// FUNCTION: TOWN 0x1000dad0 SYMBOL
// ?SetActive@TWN_BUTTON@@UAEXH@Z

// FUNCTION: TOWN 0x1000db00 SYMBOL
// ?PointInRect@TWN_BUTTON@@UAEHPAUtagRECT@@0@Z

// FUNCTION: TOWN 0x1000db10 SYMBOL
// ?Process@TWN_BUTTON@@UAEHPAUtagPOINT@@HHH@Z

// FUNCTION: TOWN 0x1000de60 SYMBOL
// ??0TWN_TEXTPANEL@@QAE@XZ

// FUNCTION: TOWN 0x1000de90 SYMBOL
// ??1TWN_CONTROL@@QAE@XZ

// FUNCTION: TOWN 0x1000dea0 SYMBOL
// ?Setup@TWN_TEXTPANEL@@QAEHHPAUtagRECT@@PBDHHHH@Z

// FUNCTION: TOWN 0x1000dff0 SYMBOL
// ?SetLineHeight@TWN_TEXTPANEL@@QAEXH@Z

// FUNCTION: TOWN 0x1000e010 SYMBOL
// ?Layout@TWN_TEXTPANEL@@QAEHHPBDH@Z

// FUNCTION: TOWN 0x1000e200 SYMBOL
// ?SetText@TWN_TEXTPANEL@@QAEXPAD@Z

// FUNCTION: TOWN 0x1000e280 SYMBOL
// ?Update@TWN_TEXTPANEL@@UAEXXZ

// FUNCTION: TOWN 0x1000e3d0 SYMBOL
// ?SetActive@TWN_TEXTPANEL@@UAEXH@Z

// FUNCTION: TOWN 0x1000e3f0 SYMBOL
// ?InputChar@TWN_TEXTPANEL@@QAEHI@Z

// FUNCTION: TOWN 0x1000e4f0 SYMBOL
// ?HandleKey@TWN_TEXTPANEL@@QAEXH@Z

// FUNCTION: TOWN 0x1000e710 SYMBOL
// ?OnEvent@TWN_TEXTPANEL@@UAEXXZ

// FUNCTION: TOWN 0x1000e740 SYMBOL
// ?Process@TWN_TEXTPANEL@@UAEHPAUtagPOINT@@HHH@Z

// FUNCTION: TOWN 0x1000e910 SYMBOL
// ?TWN_FindToken@@YIPBDPBD0@Z

// FUNCTION: TOWN 0x1000e9d0 SYMBOL
// ??1TWN_UI_MANAGER@@QAE@XZ

// FUNCTION: TOWN 0x1000e9e0 SYMBOL
// ??0LOCALIZED_PATH@@QAE@PBD00@Z

// FUNCTION: TOWN 0x1000eac0 SYMBOL
// ?ResolveTemplate@LOCALIZED_PATH@@QAEXPAD@Z

// FUNCTION: TOWN 0x1000ec40 SYMBOL
// ?ResolveKey@LOCALIZED_PATH@@QAEXPADPBD@Z

// FUNCTION: TOWN 0x1000ec70 SYMBOL
// ?ResolveApp@LOCALIZED_PATH@@QAEXPBDPAD@Z

// FUNCTION: TOWN 0x1000eee0 SYMBOL
// ?ReadKey@LOCALIZED_PATH@@QAEXPBD0PAD@Z

// FUNCTION: TOWN 0x1000eff0 SYMBOL
// ?GetKey@LOCALIZED_PATH@@QAEPADPBD0@Z

// FUNCTION: TOWN 0x1000f110 SYMBOL
// ?GetKey@LOCALIZED_PATH@@QAEXPBD0PAD@Z

// FUNCTION: TOWN 0x1000f270 SYMBOL
// ?GetText@LOCALIZED_PATH@@QAEXPAD@Z

// FUNCTION: TOWN 0x1000f300 SYMBOL
// ?GetRectKey@LOCALIZED_PATH@@QAEXPBD0PAHMM@Z

// FUNCTION: TOWN 0x1000f4a0 SYMBOL
// ?GetIntList@LOCALIZED_PATH@@QAEXPBD0PAHH@Z

// FUNCTION: TOWN 0x1000f600 SYMBOL
// ??0TWN_2D@@QAE@PAVVAPI@@PAX@Z

// FUNCTION: TOWN 0x1000f6a0 SYMBOL
// ??1TWN_2D@@QAE@XZ

// FUNCTION: TOWN 0x1000f700 SYMBOL
// ?SetViewport@TWN_2D@@QAEXHH@Z

// FUNCTION: TOWN 0x1000f720 SYMBOL
// ?CreateButton@TWN_2D@@QAEPAVTWN_BUTTON@@HPAUtagRECT@@HHHH@Z

// FUNCTION: TOWN 0x1000f7c0 SYMBOL
// ?CreateTextPanel@TWN_2D@@QAEPAVTWN_TEXTPANEL@@HPAUtagRECT@@PAVFONT@@PBDHHHH@Z

// FUNCTION: TOWN 0x1000f860 SYMBOL
// ?CreateEditBox@TWN_2D@@QAEPAVTWN_EDITBOX@@HPAUtagRECT@@HHH@Z

// FUNCTION: TOWN 0x1000f900 SYMBOL
// ?AttachEditBoxButtons@TWN_2D@@QAEXPAVTWN_EDITBOX@@PAUtagRECT@@1HH@Z

// FUNCTION: TOWN 0x1000fa80 SYMBOL
// ?Reset@TWN_2D@@QAEHXZ

// FUNCTION: TOWN 0x1000fae0 SYMBOL
// ?SetModal@TWN_2D@@QAEHH@Z

// FUNCTION: TOWN 0x1000fba0 SYMBOL
// ?ProcessEvent@TWN_2D@@QAEHPAUtagPOINT@@HHH@Z

// FUNCTION: TOWN 0x1000ffe0 SYMBOL
// ?BlendSurfaces@FONT@@QAEXHH@Z

// FUNCTION: TOWN 0x10010280 SYMBOL
// ?ClipBlit@FONT@@QAEXHPAUtagRECT@@0@Z

// FUNCTION: TOWN 0x100103c0 SYMBOL
// ??0FONT@@QAE@PAVVAPI@@PAVAPI2D@@@Z

// FUNCTION: TOWN 0x100104b0 SYMBOL
// ??1FONT@@QAE@XZ

// FUNCTION: TOWN 0x10010530 SYMBOL
// ?GetFont@FONT@@QAEHPADH@Z

// FUNCTION: TOWN 0x10010790 SYMBOL
// ?TWN_DrawText@@YAJPAVFONT@@PADHHHHHHKPBDZZ

// FUNCTION: TOWN 0x10010b90 SYMBOL
// ?MeasureText@FONT@@QAEPAHPADHHPBDPAH2@Z

// FUNCTION: TOWN 0x10010c50 SYMBOL
// ?GetFontId@FONT@@QAEHPBDH@Z

// FUNCTION: TOWN 0x10010c70 SYMBOL
// ?MeasureFont@FONT@@QAEPAHHPBDPAH1@Z

// FUNCTION: TOWN 0x10010d20 SYMBOL
// ?Reset@TWN_EDITBOX@@QAEHXZ

// FUNCTION: TOWN 0x10010d40 SYMBOL
// ??0TWN_EDITBOX@@QAE@XZ

// FUNCTION: TOWN 0x10010d60 SYMBOL
// ?Setup@TWN_EDITBOX@@QAEHHPAUtagRECT@@HHH@Z

// FUNCTION: TOWN 0x10010df0 SYMBOL
// ?SetActive@TWN_EDITBOX@@UAEXH@Z

// FUNCTION: TOWN 0x10010e00 SYMBOL
// ?UpdateScrollBar@TWN_EDITBOX@@QAEXXZ

// FUNCTION: TOWN 0x10010f20 SYMBOL
// ?SetPageSize@TWN_EDITBOX@@QAEXH@Z

// FUNCTION: TOWN 0x10010f40 SYMBOL
// ?SetScrollPos@TWN_EDITBOX@@QAEXH@Z

// FUNCTION: TOWN 0x10010fc0 SYMBOL
// ?SetScrollRange@TWN_EDITBOX@@QAEXHHH@Z

// FUNCTION: TOWN 0x10011020 SYMBOL
// ?Process@TWN_EDITBOX@@UAEHPAUtagPOINT@@HHH@Z

// FUNCTION: TOWN 0x10011030 SYMBOL
// ?TWN_RegisterApi2D@@YIHPAVAPI2D@@@Z

// FUNCTION: TOWN 0x10011050 SYMBOL
// ?TWN_SetCurrentSurface@@YIXK@Z

// FUNCTION: TOWN 0x10011060 SYMBOL
// ?TWN_SetScale@@YGXMM@Z

// FUNCTION: TOWN 0x10011080 SYMBOL
// ?TWN_FileExists@@YIHPBD@Z

// FUNCTION: TOWN 0x100110b0 SYMBOL
// ?TWN_BlitBackground@@YAHXZ

// FUNCTION: TOWN 0x10011140 SYMBOL
// ?TWN_ScaleRect@@YIXPAUtagRECT@@@Z

// FUNCTION: TOWN 0x10011190 SYMBOL
// ?TWN_GetCursor@@YIHPAUtagPOINT@@@Z

// FUNCTION: TOWN 0x100111a0 SYMBOL
// ?TWN_LoadImageVariant@@YIHPBD00@Z

// FUNCTION: TOWN 0x10011240 SYMBOL
// ?TWN_ReleaseSurfaces@@YAXXZ

// FUNCTION: TOWN 0x100112a0 SYMBOL
// ?TWN_CreateSurface@@YIHPAUtagRECT@@@Z

// FUNCTION: TOWN 0x100112d0 SYMBOL
// ?TWN_CreateImage@@YIHPBD0@Z

// FUNCTION: TOWN 0x10011380 SYMBOL
// ?TWN_LoadImage@@YIHPBD0@Z

// FUNCTION: TOWN 0x100114d0 SYMBOL
// ?TWN_ReadFile@@YIXPBDPAXI@Z

// FUNCTION: TOWN 0x10011520 SYMBOL
// ?TWN_SplitToken@@YIPBDPBDPAD0@Z

// FUNCTION: TOWN 0x10011580 SYMBOL
// ?TWN_ClipScreenRects@@YIXPAUtagRECT@@0@Z

// FUNCTION: TOWN 0x100116d0 SYMBOL
// ?TWN_ClipRects@@YIXPAUtagRECT@@00@Z

// FUNCTION: TOWN 0x10011850 SYMBOL
// ?TWN_Blit@@YIXHHHH@Z

// FUNCTION: TOWN 0x100118e0 SYMBOL
// ?TWN_BlitImage@@YIXHHHHH@Z

// FUNCTION: TOWN 0x10011970 SYMBOL
// ?TWN_BlitRect@@YIXHHPAUtagRECT@@H@Z

// FUNCTION: TOWN 0x100119d0 SYMBOL
// ?TWN_BlitRectOffset@@YIXHHPAUtagRECT@@HHH@Z

// FUNCTION: TOWN 0x10011a40 SYMBOL
// ?TWN_BlitImageRect@@YIXHHPAUtagRECT@@HHH@Z

// FUNCTION: TOWN 0x10011ac0 SYMBOL
// ?TWN_BlitScaled@@YIXHHPAUtagRECT@@HHH@Z

// FUNCTION: TOWN 0x10011b60 SYMBOL
// ?TWN_BlitRects@@YIXHHPAUtagRECT@@0H@Z

// FUNCTION: TOWN 0x10011ba0 SYMBOL
// ??0TWN_UI_MANAGER@@QAE@XZ

// FUNCTION: TOWN 0x10011bc0 SYMBOL
// ?UiAdd@TWN_UI_MANAGER@@QAEXPAX@Z

// FUNCTION: TOWN 0x10011c40 SYMBOL
// ?UiRemove@TWN_UI_MANAGER@@QAEHPAX@Z

// FUNCTION: TOWN 0x10011cc0 SYMBOL
// ?UiUpdate@TWN_UI_MANAGER@@QAEHXZ

// FUNCTION: TOWN 0x10011da0 SYMBOL
// ?UiMouseMove@TWN_UI_MANAGER@@QAEHH@Z

// FUNCTION: TOWN 0x10011e70 SYMBOL
// ?UiNotify@TWN_UI_MANAGER@@QAEHH@Z

// FUNCTION: TOWN 0x10011eb0 SYMBOL
// ?UiBringToFront@TWN_UI_MANAGER@@QAEXH@Z

// FUNCTION: TOWN 0x10011f20 SYMBOL
// ?UiDispatch@TWN_UI_MANAGER@@QAEHHHH@Z

// LIBRARY: TOWN 0x10012414 SYMBOL
// _srand

// Module vtables.

// VTABLE: TOWN 0x1001a100
class Entity {};

// VTABLE: TOWN 0x1001a124
class TWN_IDF {};

// VTABLE: TOWN 0x1001a12c
class TWN_WINDOW {};

// VTABLE: TOWN 0x1001a168
class TWN_SHIPYARD {};

// VTABLE: TOWN 0x1001a1cc
class TOWN {};

// VTABLE: TOWN 0x1001a214
class TWN_TRADE {};

// VTABLE: TOWN 0x1001a254
class TWN_CONTROL {};

// VTABLE: TOWN 0x1001a274
class TWN_BUTTON {};

// VTABLE: TOWN 0x1001a294
class TWN_TEXTPANEL {};

// VTABLE: TOWN 0x1001a2b4
class TWN_EDITBOX {};

// Library (CRT) functions after the module code range.

// LIBRARY: TOWN 0x10012150 SYMBOL
// ??3@YAXPAX@Z

// LIBRARY: TOWN 0x1001215b SYMBOL
// __fpmath

// LIBRARY: TOWN 0x10012172 SYMBOL
// nullsub_5

// LIBRARY: TOWN 0x10012173 SYMBOL
// __cfltcvt_init

// LIBRARY: TOWN 0x100121ab SYMBOL
// _free

// LIBRARY: TOWN 0x100121da SYMBOL
// _malloc

// LIBRARY: TOWN 0x100121ec SYMBOL
// __nh_malloc

// LIBRARY: TOWN 0x10012218 SYMBOL
// __heap_alloc

// LIBRARY: TOWN 0x1001224e SYMBOL
// ??2@YAPAXI@Z

// LIBRARY: TOWN 0x1001225c SYMBOL
// __ftol

// LIBRARY: TOWN 0x10012290 SYMBOL
// _strncpy

// LIBRARY: TOWN 0x1001238e SYMBOL
// _sscanf

// LIBRARY: TOWN 0x100123c2 SYMBOL
// _sprintf

// LIBRARY: TOWN 0x1001241e SYMBOL
// _rand

// LIBRARY: TOWN 0x1001243c SYMBOL
// _fgets

// LIBRARY: TOWN 0x10012493 SYMBOL
// __fsopen

// LIBRARY: TOWN 0x100124b3 SYMBOL
// _fopen

// LIBRARY: TOWN 0x100124d0 SYMBOL
// __chkstk

// LIBRARY: TOWN 0x100124ff SYMBOL
// __onexit

// LIBRARY: TOWN 0x1001256c SYMBOL
// _atexit

// LIBRARY: TOWN 0x1001257e SYMBOL
// ___onexitinit

// LIBRARY: TOWN 0x100125b0 SYMBOL
// found_bx

// LIBRARY: TOWN 0x100125c0 SYMBOL
// _strchr

// LIBRARY: TOWN 0x100125c6 SYMBOL
// ___from_strstr_to_strchr

// LIBRARY: TOWN 0x10012680 SYMBOL
// _strncat

// LIBRARY: TOWN 0x100127a3 SYMBOL
// _vsprintf

// LIBRARY: TOWN 0x100127f4 SYMBOL
// _fclose

// LIBRARY: TOWN 0x1001284a SYMBOL
// _fread

// LIBRARY: TOWN 0x10012932 SYMBOL
// __CRT_INIT@12

// LIBRARY: TOWN 0x10012a87 SYMBOL
// __amsg_exit

// LIBRARY: TOWN 0x10012aba SYMBOL
// __setdefaultprecision

// LIBRARY: TOWN 0x10012acc SYMBOL
// __ms_p5_test_fdiv

// LIBRARY: TOWN 0x10012b0a SYMBOL
// __ms_p5_mp_test_fdiv

// LIBRARY: TOWN 0x10012b33 SYMBOL
// __forcdecpt

// LIBRARY: TOWN 0x10012b8d SYMBOL
// __cropzeros

// LIBRARY: TOWN 0x10012bdb SYMBOL
// __positive

// LIBRARY: TOWN 0x10012bf3 SYMBOL
// __fassign

// LIBRARY: TOWN 0x10012c31 SYMBOL
// __cftoe

// LIBRARY: TOWN 0x10012d35 SYMBOL
// __cftof

// LIBRARY: TOWN 0x10012e13 SYMBOL
// __cftog

// LIBRARY: TOWN 0x10012eae SYMBOL
// __cftoe_g

// LIBRARY: TOWN 0x10012ed5 SYMBOL
// __cftof_g

// LIBRARY: TOWN 0x10012ef8 SYMBOL
// __cfltcvt

// LIBRARY: TOWN 0x10012f49 SYMBOL
// __shift

// LIBRARY: TOWN 0x10012f6e SYMBOL
// __heap_init

// LIBRARY: TOWN 0x10012faa SYMBOL
// __heap_term

// LIBRARY: TOWN 0x1001301f SYMBOL
// ___sbh_heap_init

// LIBRARY: TOWN 0x1001305d SYMBOL
// ___sbh_find_block

// LIBRARY: TOWN 0x10013088 SYMBOL
// ___sbh_free_block

// LIBRARY: TOWN 0x100133b3 SYMBOL
// ___sbh_alloc_block

// LIBRARY: TOWN 0x100136bc SYMBOL
// ___sbh_alloc_new_region

// LIBRARY: TOWN 0x1001376d SYMBOL
// ___sbh_alloc_new_group

// LIBRARY: TOWN 0x10013868 SYMBOL
// ___sbh_resize_block

// LIBRARY: TOWN 0x10013b5e SYMBOL
// __callnewh

// LIBRARY: TOWN 0x10013b79 SYMBOL
// __isctype

// LIBRARY: TOWN 0x10013bf0 SYMBOL
// __allmul

// LIBRARY: TOWN 0x10013c30 SYMBOL
// _strlen

// LIBRARY: TOWN 0x10013cab SYMBOL
// __input

// LIBRARY: TOWN 0x100146d0 SYMBOL
// __hextodec

// LIBRARY: TOWN 0x10014707 SYMBOL
// _fgetc

// LIBRARY: TOWN 0x10014721 SYMBOL
// __un_inc

// LIBRARY: TOWN 0x10014738 SYMBOL
// __whiteout

// LIBRARY: TOWN 0x1001475c SYMBOL
// __flsbuf

// LIBRARY: TOWN 0x10014871 SYMBOL
// __output

// LIBRARY: TOWN 0x10014fb2 SYMBOL
// _write_char

// LIBRARY: TOWN 0x10014fe7 SYMBOL
// _write_multi_char

// LIBRARY: TOWN 0x10015018 SYMBOL
// _write_string

// LIBRARY: TOWN 0x10015050 SYMBOL
// _get_int_arg

// LIBRARY: TOWN 0x1001505d SYMBOL
// _get_int64_arg

// LIBRARY: TOWN 0x1001506d SYMBOL
// _get_short_arg

// LIBRARY: TOWN 0x1001507b SYMBOL
// __filbuf

// LIBRARY: TOWN 0x10015154 SYMBOL
// __openfile

// LIBRARY: TOWN 0x100152c4 SYMBOL
// __getstream

// LIBRARY: TOWN 0x1001533c SYMBOL
// _realloc

// LIBRARY: TOWN 0x1001545c SYMBOL
// __cinit

// LIBRARY: TOWN 0x10015489 SYMBOL
// __exit

// LIBRARY: TOWN 0x1001549a SYMBOL
// __cexit

// LIBRARY: TOWN 0x100154a9 SYMBOL
// _doexit

// LIBRARY: TOWN 0x10015542 SYMBOL
// __initterm

// LIBRARY: TOWN 0x1001555c SYMBOL
// __msize

// LIBRARY: TOWN 0x10015585 SYMBOL
// __close

// LIBRARY: TOWN 0x10015638 SYMBOL
// __freebuf

// LIBRARY: TOWN 0x10015663 SYMBOL
// _fflush

// LIBRARY: TOWN 0x1001569e SYMBOL
// __flush

// LIBRARY: TOWN 0x100156fa SYMBOL
// sub_100156FA

// LIBRARY: TOWN 0x10015703 SYMBOL
// _flsall

// LIBRARY: TOWN 0x10015770 SYMBOL
// __read

// LIBRARY: TOWN 0x10015970 SYMBOL
// _memcpy

// LIBRARY: TOWN 0x10015ca5 SYMBOL
// __write

// LIBRARY: TOWN 0x10015e52 SYMBOL
// __ioinit

// LIBRARY: TOWN 0x10015ffd SYMBOL
// __ioterm

// LIBRARY: TOWN 0x10016020 SYMBOL
// __setenvp

// LIBRARY: TOWN 0x100160d9 SYMBOL
// __setargv

// LIBRARY: TOWN 0x10016172 SYMBOL
// _parse_cmdline

// LIBRARY: TOWN 0x10016326 SYMBOL
// ___crtGetEnvironmentStringsA

// LIBRARY: TOWN 0x10016458 SYMBOL
// _DllMain@12

// LIBRARY: TOWN 0x10016478 SYMBOL
// __FF_MSGBANNER

// LIBRARY: TOWN 0x100164b1 SYMBOL
// __NMSG_WRITE

// LIBRARY: TOWN 0x10016604 SYMBOL
// __control87

// LIBRARY: TOWN 0x10016639 SYMBOL
// __controlfp

// LIBRARY: TOWN 0x1001664f SYMBOL
// __abstract_cw

// LIBRARY: TOWN 0x100166e1 SYMBOL
// __hw_cw

// LIBRARY: TOWN 0x1001676a SYMBOL
// _tolower

// LIBRARY: TOWN 0x10016835 SYMBOL
// __ZeroTail

// LIBRARY: TOWN 0x1001687e SYMBOL
// __IncMan

// LIBRARY: TOWN 0x100168d4 SYMBOL
// __RoundMan

// LIBRARY: TOWN 0x10016960 SYMBOL
// __CopyMan

// LIBRARY: TOWN 0x1001697b SYMBOL
// __FillZeroMan

// LIBRARY: TOWN 0x10016987 SYMBOL
// __IsZeroMan

// LIBRARY: TOWN 0x100169a2 SYMBOL
// __ShrMan

// LIBRARY: TOWN 0x10016a2f SYMBOL
// __ld12cvt

// LIBRARY: TOWN 0x10016b9b SYMBOL
// sub_10016B9B

// LIBRARY: TOWN 0x10016bb1 SYMBOL
// sub_10016BB1

// LIBRARY: TOWN 0x10016bc7 SYMBOL
// sub_10016BC7

// LIBRARY: TOWN 0x10016bf4 SYMBOL
// sub_10016BF4

// LIBRARY: TOWN 0x10016c30 SYMBOL
// _strcpy

// LIBRARY: TOWN 0x10016c40 SYMBOL
// _strcat

// LIBRARY: TOWN 0x10016d20 SYMBOL
// __fptostr

// LIBRARY: TOWN 0x10016d97 SYMBOL
// __fltout

// LIBRARY: TOWN 0x10016dfb SYMBOL
// ___dtold

// LIBRARY: TOWN 0x10016ec0 SYMBOL
// _memset

// LIBRARY: TOWN 0x10016f20 SYMBOL
// _memcpy_0

// LIBRARY: TOWN 0x10017255 SYMBOL
// __fptrap

// LIBRARY: TOWN 0x1001725c SYMBOL
// sub_1001725C

// LIBRARY: TOWN 0x1001725e SYMBOL
// ___crtGetStringTypeA

// LIBRARY: TOWN 0x100173a7 SYMBOL
// ___strgtold12

// LIBRARY: TOWN 0x10017878 SYMBOL
// _mbtowc

// LIBRARY: TOWN 0x10017940 SYMBOL
// _isspace

// LIBRARY: TOWN 0x10017970 SYMBOL
// __allshl

// LIBRARY: TOWN 0x1001798f SYMBOL
// _ungetc

// LIBRARY: TOWN 0x100179fd SYMBOL
// __lseek

// LIBRARY: TOWN 0x10017a97 SYMBOL
// __getbuf

// LIBRARY: TOWN 0x10017adb SYMBOL
// __isatty

// LIBRARY: TOWN 0x10017b01 SYMBOL
// ___initstdio

// LIBRARY: TOWN 0x10017ba6 SYMBOL
// ___endstdio

// LIBRARY: TOWN 0x10017bba SYMBOL
// _wctomb

// LIBRARY: TOWN 0x10017c30 SYMBOL
// __aulldiv

// LIBRARY: TOWN 0x10017ca0 SYMBOL
// __aullrem

// LIBRARY: TOWN 0x10017d15 SYMBOL
// __sopen

// LIBRARY: TOWN 0x10017fce SYMBOL
// __dosmaperr

// LIBRARY: TOWN 0x10018035 SYMBOL
// __alloc_osfhnd

// LIBRARY: TOWN 0x100180ca SYMBOL
// __set_osfhnd

// LIBRARY: TOWN 0x10018141 SYMBOL
// __free_osfhnd

// LIBRARY: TOWN 0x100181bb SYMBOL
// __get_osfhandle

// LIBRARY: TOWN 0x100181f8 SYMBOL
// __commit

// LIBRARY: TOWN 0x1001824f SYMBOL
// __setmbcp

// LIBRARY: TOWN 0x100183e8 SYMBOL
// _getSystemCP

// LIBRARY: TOWN 0x10018432 SYMBOL
// _CPtoLCID

// LIBRARY: TOWN 0x10018465 SYMBOL
// _setSBCS

// LIBRARY: TOWN 0x1001848e SYMBOL
// _setSBUpLow

// LIBRARY: TOWN 0x10018613 SYMBOL
// ___initmbctable

// LIBRARY: TOWN 0x1001862f SYMBOL
// ___crtMessageBoxA

// LIBRARY: TOWN 0x100186b8 SYMBOL
// ___crtLCMapStringA

// LIBRARY: TOWN 0x100188dc SYMBOL
// _strncnt

// LIBRARY: TOWN 0x10018907 SYMBOL
// ___addl

// LIBRARY: TOWN 0x10018928 SYMBOL
// ___add_12

// LIBRARY: TOWN 0x10018986 SYMBOL
// ___shl_12

// LIBRARY: TOWN 0x100189b4 SYMBOL
// ___shr_12

// LIBRARY: TOWN 0x100189e1 SYMBOL
// ___mtold12

// LIBRARY: TOWN 0x10018aa8 SYMBOL
// _$I10_OUTPUT

// LIBRARY: TOWN 0x10018d3c SYMBOL
// __global_unwind2

// LIBRARY: TOWN 0x10018d5c SYMBOL
// __unwind_handler

// LIBRARY: TOWN 0x10018d7e SYMBOL
// __local_unwind2

// LIBRARY: TOWN 0x10018de6 SYMBOL
// __abnormal_termination

// LIBRARY: TOWN 0x10018e09 SYMBOL
// __NLG_Notify1

// LIBRARY: TOWN 0x10018e12 SYMBOL
// __NLG_Notify

// LIBRARY: TOWN 0x10018e34 SYMBOL
// __except_handler3

// LIBRARY: TOWN 0x10018ef1 SYMBOL
// __seh_longjmp_unwind@4

// LIBRARY: TOWN 0x10018f0c SYMBOL
// ___ld12mul

// LIBRARY: TOWN 0x1001912c SYMBOL
// ___multtenpow12

// LIBRARY: TOWN 0x100191a8 SYMBOL
// _calloc

// LIBRARY: TOWN 0x10019225 SYMBOL
// __fcloseall

// LIBRARY: TOWN 0x1001927d SYMBOL
// __chsize

// LIBRARY: TOWN 0x100193c3 SYMBOL
// __setmode

// LIBRARY: TOWN 0x10019440 SYMBOL
// RtlUnwind

// LIBRARY: TOWN 0x10019450 SYMBOL
// __strcmpi

// LIBRARY: TOWN 0x100194dc SYMBOL
// __strlwr

