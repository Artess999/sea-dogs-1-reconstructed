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
// TWN_CreateTextBox (0x1000a050).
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
char aBackground[11];
// GLOBAL: TOWN 0x1001b04c
char aMessagebox[11];
// GLOBAL: TOWN 0x1001b058
char aFonRect[9];
// GLOBAL: TOWN 0x1001b064
char aMessagebox_0[11];
// GLOBAL: TOWN 0x1001b070
char aEdittext[9];
// GLOBAL: TOWN 0x1001b07c
char aMessagebox_1[11];
// GLOBAL: TOWN 0x1001b088
char aLbYes[7];
// GLOBAL: TOWN 0x1001b090
char aMessagebox_2[11];
// GLOBAL: TOWN 0x1001b09c
char aLbOk[6];
// GLOBAL: TOWN 0x1001b0a4
char aMessagebox_3[11];
// GLOBAL: TOWN 0x1001b0b0
char aLbNo[6];
// GLOBAL: TOWN 0x1001b0b8
char aMessagebox_4[11];
// GLOBAL: TOWN 0x1001b0c4
char aLbCancel[10];
// GLOBAL: TOWN 0x1001b0d0
char aMessagebox_5[11];
// GLOBAL: TOWN 0x1001b0dc
char aLbRetry[9];
// GLOBAL: TOWN 0x1001b0e8
char aMessagebox_6[11];
// GLOBAL: TOWN 0x1001b0f4
char aAbcd[5];
// GLOBAL: TOWN 0x1001b0fc
char aS[3];
// GLOBAL: TOWN 0x1001b130
char aJanuary[8];
// GLOBAL: TOWN 0x1001b138
char aFebruary[9];
// GLOBAL: TOWN 0x1001b144
char aMarch[6];
// GLOBAL: TOWN 0x1001b14c
char aApril[6];
// GLOBAL: TOWN 0x1001b154
char aMay[4];
// GLOBAL: TOWN 0x1001b158
char aJune[5];
// GLOBAL: TOWN 0x1001b160
char aJuly[5];
// GLOBAL: TOWN 0x1001b168
char aAugust[7];
// GLOBAL: TOWN 0x1001b170
char aSeptember[10];
// GLOBAL: TOWN 0x1001b17c
char aOctober[8];
// GLOBAL: TOWN 0x1001b184
char aNovember[9];
// GLOBAL: TOWN 0x1001b190
char aDecember[9];
// GLOBAL: TOWN 0x1001b19c
char aSDDDD[17];
// GLOBAL: TOWN 0x1001b1b0
char aResourceWorlds[26];
// GLOBAL: TOWN 0x1001b1cc
char aClass[6];
// GLOBAL: TOWN 0x1001b1d4
char aD_26[3];
// GLOBAL: TOWN 0x1001b1d8
char aClass_0[6];
// GLOBAL: TOWN 0x1001b1e0
char aD_27[3];
// GLOBAL: TOWN 0x1001b1e4
char aName[5];
// GLOBAL: TOWN 0x1001b1ec
char aType_1[5];
// GLOBAL: TOWN 0x1001b1f4
char aD_28[3];
// GLOBAL: TOWN 0x1001b1f8
char aCapacity[9];
// GLOBAL: TOWN 0x1001b204
char aD_29[3];
// GLOBAL: TOWN 0x1001b208
char aMaxcrew[8];
// GLOBAL: TOWN 0x1001b210
char aD_30[3];
// GLOBAL: TOWN 0x1001b214
char aMincrew[8];
// GLOBAL: TOWN 0x1001b21c
char aD_31[3];
// GLOBAL: TOWN 0x1001b220
char aLength[7];
// GLOBAL: TOWN 0x1001b22c
char aSpeedrate[10];
// GLOBAL: TOWN 0x1001b23c
char aTurnrate[9];
// GLOBAL: TOWN 0x1001b248
char aD_32[3];
// GLOBAL: TOWN 0x1001b24c
char aHitpoint[9];
// GLOBAL: TOWN 0x1001b258
char aDD_3[6];
// GLOBAL: TOWN 0x1001b260
char aDraft[6];
// GLOBAL: TOWN 0x1001b268
char aD_33[3];
// GLOBAL: TOWN 0x1001b26c
char aDamagemin[10];
// GLOBAL: TOWN 0x1001b278
char aDDD_10[9];
// GLOBAL: TOWN 0x1001b284
char aCannonback[11];
// GLOBAL: TOWN 0x1001b290
char aD_34[3];
// GLOBAL: TOWN 0x1001b294
char aCannonforward[14];
// GLOBAL: TOWN 0x1001b2a4
char aD_35[3];
// GLOBAL: TOWN 0x1001b2a8
char aCannonstotal[13];
// GLOBAL: TOWN 0x1001b2b8
char aD_36[3];
// GLOBAL: TOWN 0x1001b2bc
char aBuyprice[9];
// GLOBAL: TOWN 0x1001b2c8
char aD_37[3];
// GLOBAL: TOWN 0x1001b2cc
char aSellprice[10];
// GLOBAL: TOWN 0x1001b2d8
char aD_38[3];
// GLOBAL: TOWN 0x1001b2dc
char aWeaponType[12];
// GLOBAL: TOWN 0x1001b2e8
char aDDD_11[9];
// GLOBAL: TOWN 0x1001b2f4
char aDeckcannons[12];
// GLOBAL: TOWN 0x1001b300
char aFilename[9];
// GLOBAL: TOWN 0x1001b30c
char aResourceWorlds_0[28];
// GLOBAL: TOWN 0x1001b328
char aName_0[5];
// GLOBAL: TOWN 0x1001b330
char aFilename_0[9];
// GLOBAL: TOWN 0x1001b33c
char aD_39[3];
// GLOBAL: TOWN 0x1001b340
char aFirerange[10];
// GLOBAL: TOWN 0x1001b350
char aDamage[7];
// GLOBAL: TOWN 0x1001b358
char aD_40[3];
// GLOBAL: TOWN 0x1001b35c
char aReloadtime[11];
// GLOBAL: TOWN 0x1001b368
char aD_41[3];
// GLOBAL: TOWN 0x1001b36c
char aWeight[7];
// GLOBAL: TOWN 0x1001b374
char aD_42[3];
// GLOBAL: TOWN 0x1001b378
char aPrice[6];
// GLOBAL: TOWN 0x1001b380
char aDDDDD_0[15];
// GLOBAL: TOWN 0x1001b390
char aParams[7];
// GLOBAL: TOWN 0x1001b398
char aFilename_1[9];
// GLOBAL: TOWN 0x1001b3a4
char aResourceWorlds_9[27];
// GLOBAL: TOWN 0x1001b3c0
char aShelltypes[11];
// GLOBAL: TOWN 0x1001b3cc
char aD_71[3];
// GLOBAL: TOWN 0x1001b3d0
char aClass_4[6];
// GLOBAL: TOWN 0x1001b3d8
char aShellD[8];
// GLOBAL: TOWN 0x1001b3e0
char aD_72[3];
// GLOBAL: TOWN 0x1001b3e4
char aHull[5];
// GLOBAL: TOWN 0x1001b3ec
char aD_73[3];
// GLOBAL: TOWN 0x1001b3f0
char aRigging[8];
// GLOBAL: TOWN 0x1001b3f8
char aD_74[3];
// GLOBAL: TOWN 0x1001b3fc
char aCrew[5];
// GLOBAL: TOWN 0x1001b404
char aD_75[3];
// GLOBAL: TOWN 0x1001b408
char aWeight_1[7];
// GLOBAL: TOWN 0x1001b410
char aD_76[3];
// GLOBAL: TOWN 0x1001b414
char aBuy_0[4];
// GLOBAL: TOWN 0x1001b418
char aD_77[3];
// GLOBAL: TOWN 0x1001b41c
char aSell_0[5];
// GLOBAL: TOWN 0x1001b424
char aD_78[3];
// GLOBAL: TOWN 0x1001b428
char aRangeadjust[12];
// GLOBAL: TOWN 0x1001b434
char aFilename_7[9];
// GLOBAL: TOWN 0x1001b440
char aResourceWorlds_1[28];
// GLOBAL: TOWN 0x1001b45c
char aName_1[5];
// GLOBAL: TOWN 0x1001b464
char aFilename_2[9];
// GLOBAL: TOWN 0x1001b470
char aText[5];
// GLOBAL: TOWN 0x1001b478
char aMusic[6];
// GLOBAL: TOWN 0x1001b480
char aResourceWorlds_10[25];
// GLOBAL: TOWN 0x1001b49c
char aCrewtypes[10];
// GLOBAL: TOWN 0x1001b4a8
char aD_79[3];
// GLOBAL: TOWN 0x1001b4ac
char aClass_5[6];
// GLOBAL: TOWN 0x1001b4b4
char aCrewD[7];
// GLOBAL: TOWN 0x1001b4bc
char aD_80[3];
// GLOBAL: TOWN 0x1001b4c0
char aBuy_1[4];
// GLOBAL: TOWN 0x1001b4c4
char aResourceWorlds_2[28];
// GLOBAL: TOWN 0x1001b4e0
char aName_2[5];
// GLOBAL: TOWN 0x1001b4e8
char aD_43[3];
// GLOBAL: TOWN 0x1001b4ec
char aClass_1[6];
// GLOBAL: TOWN 0x1001b4f4
char aD_44[3];
// GLOBAL: TOWN 0x1001b4f8
char aShipclass[10];
// GLOBAL: TOWN 0x1001b504
char aD_45[3];
// GLOBAL: TOWN 0x1001b508
char aGradation[10];
// GLOBAL: TOWN 0x1001b514
char aD_46[3];
// GLOBAL: TOWN 0x1001b518
char aMin[4];
// GLOBAL: TOWN 0x1001b51c
char aD_47[3];
// GLOBAL: TOWN 0x1001b520
char aMax[4];
// GLOBAL: TOWN 0x1001b524
char aD_53[3];
// GLOBAL: TOWN 0x1001b528
char aSalary[7];
// GLOBAL: TOWN 0x1001b530
char aText_0[5];
// GLOBAL: TOWN 0x1001b538
char aNoExitsText[14];
// GLOBAL: TOWN 0x1001b548
char aS_9[3];
// GLOBAL: TOWN 0x1001b54c
char aFilename_3[9];
// GLOBAL: TOWN 0x1001b558
char a0[2];
// GLOBAL: TOWN 0x1001b55c
char aResourceWorlds_3[26];
// GLOBAL: TOWN 0x1001b578
char aName_3[5];
// GLOBAL: TOWN 0x1001b580
char aFilename_4[9];
// GLOBAL: TOWN 0x1001b58c
char aS_10[3];
// GLOBAL: TOWN 0x1001b590
char aDescription[12];
// GLOBAL: TOWN 0x1001b59c
char aS_11[3];
// GLOBAL: TOWN 0x1001b5a0
char aResourceWorlds_4[27];
// GLOBAL: TOWN 0x1001b5bc
char aName_4[5];
// GLOBAL: TOWN 0x1001b5c4
char aS_12[3];
// GLOBAL: TOWN 0x1001b5c8
char aFilename_5[9];
// GLOBAL: TOWN 0x1001b5d4
char aD_48[3];
// GLOBAL: TOWN 0x1001b5d8
char aUpgradePerPoin[18];
// GLOBAL: TOWN 0x1001b5ec
char aD_49[3];
// GLOBAL: TOWN 0x1001b5f0
char aMinValue[10];
// GLOBAL: TOWN 0x1001b5fc
char aD_50[3];
// GLOBAL: TOWN 0x1001b600
char aMaxValue[10];
// GLOBAL: TOWN 0x1001b60c
char aS_13[3];
// GLOBAL: TOWN 0x1001b610
char aText_1[5];
// GLOBAL: TOWN 0x1001b618
char aResourceWorlds_5[30];
// GLOBAL: TOWN 0x1001b638
char aName_5[5];
// GLOBAL: TOWN 0x1001b640
char aClass_2[6];
// GLOBAL: TOWN 0x1001b648
char aD_51[3];
// GLOBAL: TOWN 0x1001b64c
char aMapCell[9];
// GLOBAL: TOWN 0x1001b658
char aDDD_12[9];
// GLOBAL: TOWN 0x1001b664
char aType_2[5];
// GLOBAL: TOWN 0x1001b66c
char aTradeName[11];
// GLOBAL: TOWN 0x1001b678
char aTown[5];
// GLOBAL: TOWN 0x1001b680
char aD_52[3];
// GLOBAL: TOWN 0x1001b684
char aNation[7];
// GLOBAL: TOWN 0x1001b68c
char OutputString[24];
// GLOBAL: TOWN 0x1001b6a4
char aErrorCheckCann[26];
// GLOBAL: TOWN 0x1001b6c0
char aErrorCheckNati[26];
// GLOBAL: TOWN 0x1001b6dc
char aErrorCheckOffi[27];
// GLOBAL: TOWN 0x1001b6f8
char aErrorCheckItem[24];
// GLOBAL: TOWN 0x1001b710
char aErrorCheckSkil[25];
// GLOBAL: TOWN 0x1001b72c
char aErrorCheckIsla[28];
// GLOBAL: TOWN 0x1001b748
char aBackground_0[11];
// GLOBAL: TOWN 0x1001b754
char aShipyard[9];
// GLOBAL: TOWN 0x1001b760
char aVignette0[10];
// GLOBAL: TOWN 0x1001b76c
char aShipyard_0[9];
// GLOBAL: TOWN 0x1001b778
char aVignette1[10];
// GLOBAL: TOWN 0x1001b784
char aShipyard_1[9];
// GLOBAL: TOWN 0x1001b790
char aVignetteDesc[14];
// GLOBAL: TOWN 0x1001b7a0
char aCommon[7];
// GLOBAL: TOWN 0x1001b7a8
char aVignetteMain[14];
// GLOBAL: TOWN 0x1001b7b8
char aCommon_0[7];
// GLOBAL: TOWN 0x1001b7c0
char aEdithelp[9];
// GLOBAL: TOWN 0x1001b7cc
char aShipyard_2[9];
// GLOBAL: TOWN 0x1001b7d8
char aEdittitle[10];
// GLOBAL: TOWN 0x1001b7e4
char aCommon_1[7];
// GLOBAL: TOWN 0x1001b7ec
char KeyName[9];
// GLOBAL: TOWN 0x1001b7f8
char aShipyard_3[9];
// GLOBAL: TOWN 0x1001b804
char aLbExit[8];
// GLOBAL: TOWN 0x1001b80c
char aShipyard_4[9];
// GLOBAL: TOWN 0x1001b818
char aLbSell[8];
// GLOBAL: TOWN 0x1001b820
char aShipyard_5[9];
// GLOBAL: TOWN 0x1001b82c
char aLbRepair[10];
// GLOBAL: TOWN 0x1001b838
char aShipyard_6[9];
// GLOBAL: TOWN 0x1001b844
char aLbRepairall[13];
// GLOBAL: TOWN 0x1001b854
char aShipyard_7[9];
// GLOBAL: TOWN 0x1001b860
char aLbBuy[7];
// GLOBAL: TOWN 0x1001b868
char aShipyard_8[9];
// GLOBAL: TOWN 0x1001b874
char aLbUpgrade[11];
// GLOBAL: TOWN 0x1001b880
char aShipyard_9[9];
// GLOBAL: TOWN 0x1001b88c
char aLbLefthull[12];
// GLOBAL: TOWN 0x1001b898
char aShipyard_10[9];
// GLOBAL: TOWN 0x1001b8a4
char aLbRighthull[13];
// GLOBAL: TOWN 0x1001b8b4
char aShipyard_11[9];
// GLOBAL: TOWN 0x1001b8c0
char aLbLeftrig[11];
// GLOBAL: TOWN 0x1001b8cc
char aShipyard_12[9];
// GLOBAL: TOWN 0x1001b8d8
char aLbRightrig[12];
// GLOBAL: TOWN 0x1001b8e4
char aShipyard_13[9];
// GLOBAL: TOWN 0x1001b8f0
char aLbShipup[10];
// GLOBAL: TOWN 0x1001b8fc
char aShipyard_14[9];
// GLOBAL: TOWN 0x1001b908
char aLbShipdown[12];
// GLOBAL: TOWN 0x1001b914
char aShipyard_15[9];
// GLOBAL: TOWN 0x1001b920
char aLbDescup[10];
// GLOBAL: TOWN 0x1001b92c
char aShipyard_16[9];
// GLOBAL: TOWN 0x1001b938
char aLbDescdown[12];
// GLOBAL: TOWN 0x1001b944
char aShipyard_17[9];
// GLOBAL: TOWN 0x1001b950
char aLbPrevship[12];
// GLOBAL: TOWN 0x1001b95c
char aShipyard_18[9];
// GLOBAL: TOWN 0x1001b968
char aLbNextship[12];
// GLOBAL: TOWN 0x1001b974
char aShipyard_19[9];
// GLOBAL: TOWN 0x1001b980
char aLbRefit[9];
// GLOBAL: TOWN 0x1001b98c
char aShipyard_20[9];
// GLOBAL: TOWN 0x1001b998
char aTitle0[7];
// GLOBAL: TOWN 0x1001b9a0
char aShipyard_21[9];
// GLOBAL: TOWN 0x1001b9ac
char aTitleD[8];
// GLOBAL: TOWN 0x1001b9b4
char aShipyard_22[9];
// GLOBAL: TOWN 0x1001b9c0
char aRamka[6];
// GLOBAL: TOWN 0x1001b9c8
char aShipyard_23[9];
// GLOBAL: TOWN 0x1001b9d4
char aEditchar[9];
// GLOBAL: TOWN 0x1001b9e0
char aShipyard_24[9];
// GLOBAL: TOWN 0x1001b9ec
char aEditcannon[11];
// GLOBAL: TOWN 0x1001b9f8
char aShipyard_25[9];
// GLOBAL: TOWN 0x1001ba04
char aEditdesc[9];
// GLOBAL: TOWN 0x1001ba10
char aShipyard_26[9];
// GLOBAL: TOWN 0x1001ba1c
char aEditbuy[8];
// GLOBAL: TOWN 0x1001ba24
char aShipyard_27[9];
// GLOBAL: TOWN 0x1001ba30
char aEditshiptype[13];
// GLOBAL: TOWN 0x1001ba40
char aShipyard_28[9];
// GLOBAL: TOWN 0x1001ba4c
char aEditshipname[13];
// GLOBAL: TOWN 0x1001ba5c
char aShipyard_29[9];
// GLOBAL: TOWN 0x1001ba68
char aSShipD[9];
// GLOBAL: TOWN 0x1001ba74
char aShipyard_30[9];
// GLOBAL: TOWN 0x1001ba80
char aRCannon[9];
// GLOBAL: TOWN 0x1001ba8c
char aShipyard_31[9];
// GLOBAL: TOWN 0x1001ba98
char aSRect[7];
// GLOBAL: TOWN 0x1001baa0
char aShipyard_32[9];
// GLOBAL: TOWN 0x1001baac
char aSClass[8];
// GLOBAL: TOWN 0x1001bab4
char aShipyard_33[9];
// GLOBAL: TOWN 0x1001bac0
char aSClassorder[13];
// GLOBAL: TOWN 0x1001bad0
char aShipyard_34[9];
// GLOBAL: TOWN 0x1001badc
char aSHitpoints[12];
// GLOBAL: TOWN 0x1001bae8
char aShipyard_35[9];
// GLOBAL: TOWN 0x1001baf4
char aSSpeedrate[12];
// GLOBAL: TOWN 0x1001bb00
char aShipyard_36[9];
// GLOBAL: TOWN 0x1001bb0c
char aSTurnrate[11];
// GLOBAL: TOWN 0x1001bb18
char aShipyard_37[9];
// GLOBAL: TOWN 0x1001bb24
char aSMaxcrew[10];
// GLOBAL: TOWN 0x1001bb30
char aShipyard_38[9];
// GLOBAL: TOWN 0x1001bb3c
char aSMincrew[10];
// GLOBAL: TOWN 0x1001bb48
char aShipyard_39[9];
// GLOBAL: TOWN 0x1001bb54
char aSCapacity[11];
// GLOBAL: TOWN 0x1001bb60
char aShipyard_40[9];
// GLOBAL: TOWN 0x1001bb6c
char aSGunports[11];
// GLOBAL: TOWN 0x1001bb78
char aShipyard_41[9];
// GLOBAL: TOWN 0x1001bb84
char aSBoard[8];
// GLOBAL: TOWN 0x1001bb8c
char aShipyard_42[9];
// GLOBAL: TOWN 0x1001bb98
char aSStern[8];
// GLOBAL: TOWN 0x1001bba0
char aShipyard_43[9];
// GLOBAL: TOWN 0x1001bbac
char aSCaliberset[13];
// GLOBAL: TOWN 0x1001bbbc
char aShipyard_44[9];
// GLOBAL: TOWN 0x1001bbc8
char aSShotweight[13];
// GLOBAL: TOWN 0x1001bbd8
char aShipyard_45[9];
// GLOBAL: TOWN 0x1001bbe4
char aSFirerange[12];
// GLOBAL: TOWN 0x1001bbf0
char aShipyard_46[9];
// GLOBAL: TOWN 0x1001bbfc
char aSReloadrate[13];
// GLOBAL: TOWN 0x1001bc0c
char aShipyard_47[9];
// GLOBAL: TOWN 0x1001bc18
char aSLbsnum0[10];
// GLOBAL: TOWN 0x1001bc24
char aShipyard_48[9];
// GLOBAL: TOWN 0x1001bc30
char aSLbsnum1[10];
// GLOBAL: TOWN 0x1001bc3c
char aShipyard_49[9];
// GLOBAL: TOWN 0x1001bc48
char aSLbs0[7];
// GLOBAL: TOWN 0x1001bc50
char aShipyard_50[9];
// GLOBAL: TOWN 0x1001bc5c
char aSLbs1[7];
// GLOBAL: TOWN 0x1001bc64
char aShipyard_51[9];
// GLOBAL: TOWN 0x1001bc70
char aSGoldnum0[11];
// GLOBAL: TOWN 0x1001bc7c
char aShipyard_52[9];
// GLOBAL: TOWN 0x1001bc88
char aSGoldnum1[11];
// GLOBAL: TOWN 0x1001bc94
char aShipyard_53[9];
// GLOBAL: TOWN 0x1001bca0
char aSGold0[8];
// GLOBAL: TOWN 0x1001bca8
char aShipyard_54[9];
// GLOBAL: TOWN 0x1001bcb4
char aSGold1[8];
// GLOBAL: TOWN 0x1001bcbc
char aShipyard_55[9];
// GLOBAL: TOWN 0x1001bcc8
char aSShipcost[11];
// GLOBAL: TOWN 0x1001bcd4
char aShipyard_56[9];
// GLOBAL: TOWN 0x1001bce0
char aSShipdamages[14];
// GLOBAL: TOWN 0x1001bcf0
char aShipyard_57[9];
// GLOBAL: TOWN 0x1001bcfc
char aSMoney[8];
// GLOBAL: TOWN 0x1001bd04
char aShipyard_58[9];
// GLOBAL: TOWN 0x1001bd10
char aSHull[7];
// GLOBAL: TOWN 0x1001bd18
char aShipyard_59[9];
// GLOBAL: TOWN 0x1001bd24
char aSRig[6];
// GLOBAL: TOWN 0x1001bd2c
char aShipyard_60[9];
// GLOBAL: TOWN 0x1001bd38
char aSShiptypename[15];
// GLOBAL: TOWN 0x1001bd48
char aShipyard_61[9];
// GLOBAL: TOWN 0x1001bd54
char aEdithullsum[12];
// GLOBAL: TOWN 0x1001bd60
char aShipyard_62[9];
// GLOBAL: TOWN 0x1001bd6c
char aEditrigsum[11];
// GLOBAL: TOWN 0x1001bd78
char aShipyard_63[9];
// GLOBAL: TOWN 0x1001bd84
char aEditship[9];
// GLOBAL: TOWN 0x1001bd90
char aShipyard_64[9];
// GLOBAL: TOWN 0x1001bd9c
char aEditsumma[10];
// GLOBAL: TOWN 0x1001bda8
char aShipyard_65[9];
// GLOBAL: TOWN 0x1001bdb4
char aEditsummanew[13];
// GLOBAL: TOWN 0x1001bdc4
char aShipyard_66[9];
// GLOBAL: TOWN 0x1001bdd0
char aEditdamages[12];
// GLOBAL: TOWN 0x1001bddc
char aShipyard_67[9];
// GLOBAL: TOWN 0x1001bde8
char aEdithull[9];
// GLOBAL: TOWN 0x1001bdf4
char aShipyard_68[9];
// GLOBAL: TOWN 0x1001be00
char aEditrig[8];
// GLOBAL: TOWN 0x1001be08
char aShipyard_69[9];
// GLOBAL: TOWN 0x1001be14
char aRWeaponD[11];
// GLOBAL: TOWN 0x1001be20
char aShipyard_70[9];
// GLOBAL: TOWN 0x1001be2c
char aShipyardweapon[19];
// GLOBAL: TOWN 0x1001be40
char aGoodsGoodsS64T[21];
// GLOBAL: TOWN 0x1001be58
char aEdithelp_0[9];
// GLOBAL: TOWN 0x1001be64
char aCommon_2[7];
// GLOBAL: TOWN 0x1001be6c
char aEBuybutclass[14];
// GLOBAL: TOWN 0x1001be7c
char aShipyard_71[9];
// GLOBAL: TOWN 0x1001be88
char aEBuybutsell[13];
// GLOBAL: TOWN 0x1001be98
char aShipyard_72[9];
// GLOBAL: TOWN 0x1001bea4
char aEBuybutmoney[14];
// GLOBAL: TOWN 0x1001beb4
char aShipyard_73[9];
// GLOBAL: TOWN 0x1001bec0
char aTGold[7];
// GLOBAL: TOWN 0x1001bec8
char aShipyard_74[9];
// GLOBAL: TOWN 0x1001bed4
char aShipyardyoursh[17];
// GLOBAL: TOWN 0x1001bee8
char aScrollShip[12];
// GLOBAL: TOWN 0x1001bef4
char aShipyard_75[9];
// GLOBAL: TOWN 0x1001bf00
char aShipspriteRect[16];
// GLOBAL: TOWN 0x1001bf10
char aShipyard_76[9];
// GLOBAL: TOWN 0x1001bf1c
char aShipyardboatwe[20];
// GLOBAL: TOWN 0x1001bf30
char aShipyard_77[9];
// GLOBAL: TOWN 0x1001bf3c
char aResourceTextsS[37];
// GLOBAL: TOWN 0x1001bf64
char aGoodsShipsSLgT[22];
// GLOBAL: TOWN 0x1001bf7c
char FileName[30];
// GLOBAL: TOWN 0x1001bf9c
char String1[5];
// GLOBAL: TOWN 0x1001bfa4
char aName_7[5];
// GLOBAL: TOWN 0x1001bfac
char aResourceTextsS_0[39];
// GLOBAL: TOWN 0x1001bfd4
char aResourceImages[37];
// GLOBAL: TOWN 0x1001bffc
char aR[2];
// GLOBAL: TOWN 0x1001c000
char aResourceTextsS_1[37];
// GLOBAL: TOWN 0x1001c028
char aD_6[5];
// GLOBAL: TOWN 0x1001c030
char aD_7[5];
// GLOBAL: TOWN 0x1001c038
char aS_1[3];
// GLOBAL: TOWN 0x1001c03c
char aS_2[3];
// GLOBAL: TOWN 0x1001c040
char aSheatheCostDGo[21];
// GLOBAL: TOWN 0x1001c058
char aD_54[3];
// GLOBAL: TOWN 0x1001c060
char aSD[5];
// GLOBAL: TOWN 0x1001c068
char aWicked[7];
// GLOBAL: TOWN 0x1001c070
char aS_14[3];
// GLOBAL: TOWN 0x1001c074
char aD_55[3];
// GLOBAL: TOWN 0x1001c078
char aD_56[3];
// GLOBAL: TOWN 0x1001c07c
char a1fS[8];
// GLOBAL: TOWN 0x1001c084
char a1f[5];
// GLOBAL: TOWN 0x1001c08c
char aDS[6];
// GLOBAL: TOWN 0x1001c094
char aDS_0[6];
// GLOBAL: TOWN 0x1001c09c
char aDS_1[6];
// GLOBAL: TOWN 0x1001c0a4
char aD_57[3];
// GLOBAL: TOWN 0x1001c0a8
char aDD_4[8];
// GLOBAL: TOWN 0x1001c0b0
char aD_58[3];
// GLOBAL: TOWN 0x1001c0b4
char aD_59[3];
// GLOBAL: TOWN 0x1001c0b8
char aD_60[3];
// GLOBAL: TOWN 0x1001c0bc
char aD_61[3];
// GLOBAL: TOWN 0x1001c0c0
char aD_62[3];
// GLOBAL: TOWN 0x1001c0c8
char aS_8[3];
// GLOBAL: TOWN 0x1001c0cc
char aS_19[2];
// GLOBAL: TOWN 0x1001c0d0
char aAbcd_1[5];
// GLOBAL: TOWN 0x1001c0d8
char aS_3[3];
// GLOBAL: TOWN 0x1001c0dc
char aAbcd_2[5];
// GLOBAL: TOWN 0x1001c0e4
char aS_4[3];
// GLOBAL: TOWN 0x1001c0e8
char aAbcd_3[5];
// GLOBAL: TOWN 0x1001c0f0
char aS_5[3];
// GLOBAL: TOWN 0x1001c0f4
char aTartana[8];
// GLOBAL: TOWN 0x1001c110
char aNor[4][20];
// GLOBAL: TOWN 0x1001c16c
char aJonhGorynuch[14];
// GLOBAL: TOWN 0x1001c194
char aUpLine[8][16];
// GLOBAL: TOWN 0x1001c214
char aLeft[7][16];
// GLOBAL: TOWN 0x1001c284
char aResourceIniTow[22];
// GLOBAL: TOWN 0x1001c29c
char aErrorNotFoundI[31];
// GLOBAL: TOWN 0x1001c2bc
char aPath[5];
// GLOBAL: TOWN 0x1001c2c4
char aCommon_7[7];
// GLOBAL: TOWN 0x1001c2cc
char aCursor[7];
// GLOBAL: TOWN 0x1001c2d4
char aCommon_8[7];
// GLOBAL: TOWN 0x1001c2dc
char aTrans137Tga[14];
// GLOBAL: TOWN 0x1001c2ec
char aWhite137Tga[14];
// GLOBAL: TOWN 0x1001c2fc
char aScrollUp[10];
// GLOBAL: TOWN 0x1001c308
char aCommon_9[7];
// GLOBAL: TOWN 0x1001c310
char aNorTga[9];
// GLOBAL: TOWN 0x1001c31c
char aHiTga[8];
// GLOBAL: TOWN 0x1001c324
char aDownTga[10];
// GLOBAL: TOWN 0x1001c330
char aScrollDown[12];
// GLOBAL: TOWN 0x1001c33c
char aCommon_10[7];
// GLOBAL: TOWN 0x1001c344
char aNorTga_0[9];
// GLOBAL: TOWN 0x1001c350
char aHiTga_0[8];
// GLOBAL: TOWN 0x1001c358
char aDownTga_0[10];
// GLOBAL: TOWN 0x1001c364
char aScrollPolzunD[16];
// GLOBAL: TOWN 0x1001c374
char aCommon_11[7];
// GLOBAL: TOWN 0x1001c37c
char aFramesSDTga[16];
// GLOBAL: TOWN 0x1001c38c
char aFramesDecorSDT[22];
// GLOBAL: TOWN 0x1001c3a4
char Format[12];
// GLOBAL: TOWN 0x1001c3b0
char aDDDDD[15];
// GLOBAL: TOWN 0x1001c3c0
char aFaces[7];
// GLOBAL: TOWN 0x1001c3c8
char aFace0Tga[10];
// GLOBAL: TOWN 0x1001c3d4
char aTrade_50[6];
// GLOBAL: TOWN 0x1001c3dc
char aShipyard_78[9];
// GLOBAL: TOWN 0x1001c3e8
char aXo_0[4];
// GLOBAL: TOWN 0x1001c3f0
char aD_20[3];
// GLOBAL: TOWN 0x1001c3f4
char aYo_0[4];
// GLOBAL: TOWN 0x1001c3fc
char aD_21[3];
// GLOBAL: TOWN 0x1001c400
char aXl_0[4];
// GLOBAL: TOWN 0x1001c408
char aD_22[3];
// GLOBAL: TOWN 0x1001c40c
char aYl_0[4];
// GLOBAL: TOWN 0x1001c414
char aD_23[3];
// GLOBAL: TOWN 0x1001c418
char aXr_0[4];
// GLOBAL: TOWN 0x1001c420
char aD_24[3];
// GLOBAL: TOWN 0x1001c424
char aYr_0[4];
// GLOBAL: TOWN 0x1001c42c
char aD_25[3];
// GLOBAL: TOWN 0x1001c430
char aFont_1[7];
// GLOBAL: TOWN 0x1001c43c
char aDD_1[6];
// GLOBAL: TOWN 0x1001c444
char aFile_0[7];
// GLOBAL: TOWN 0x1001c450
char aRgb_0[6];
// GLOBAL: TOWN 0x1001c458
char aDDD_6[9];
// GLOBAL: TOWN 0x1001c464
char aTxt_0[6];
// GLOBAL: TOWN 0x1001c470
char aRun_0[6];
// GLOBAL: TOWN 0x1001c47c
char aRgbfont_0[10];
// GLOBAL: TOWN 0x1001c488
char aDDD_7[9];
// GLOBAL: TOWN 0x1001c494
char aFont[7];
// GLOBAL: TOWN 0x1001c4a0
char aDD[6];
// GLOBAL: TOWN 0x1001c4a8
char aType[6];
// GLOBAL: TOWN 0x1001c4b4
char aD[3];
// GLOBAL: TOWN 0x1001c4b8
char aShadow[8];
// GLOBAL: TOWN 0x1001c4c4
char aD_0[3];
// GLOBAL: TOWN 0x1001c4c8
char aDx[4];
// GLOBAL: TOWN 0x1001c4d0
char aD_1[3];
// GLOBAL: TOWN 0x1001c4d4
char aDy[4];
// GLOBAL: TOWN 0x1001c4dc
char aD_2[3];
// GLOBAL: TOWN 0x1001c4e0
char aRgb[6];
// GLOBAL: TOWN 0x1001c4e8
char aDDD[9];
// GLOBAL: TOWN 0x1001c4f4
char aRgb1[7];
// GLOBAL: TOWN 0x1001c4fc
char aDDD_0[9];
// GLOBAL: TOWN 0x1001c508
char aFont_2[7];
// GLOBAL: TOWN 0x1001c514
char aDD_2[6];
// GLOBAL: TOWN 0x1001c51c
char aTxt_1[6];
// GLOBAL: TOWN 0x1001c528
char aDx_1[4];
// GLOBAL: TOWN 0x1001c530
char aD_8[3];
// GLOBAL: TOWN 0x1001c534
char aDy_1[4];
// GLOBAL: TOWN 0x1001c53c
char aD_9[3];
// GLOBAL: TOWN 0x1001c540
char aXo[4];
// GLOBAL: TOWN 0x1001c544
char aYo[4];
// GLOBAL: TOWN 0x1001c548
char aXl[4];
// GLOBAL: TOWN 0x1001c54c
char aYl[4];
// GLOBAL: TOWN 0x1001c550
char aXr[4];
// GLOBAL: TOWN 0x1001c554
char aYr[4];
// GLOBAL: TOWN 0x1001c558
char aRgb_1[6];
// GLOBAL: TOWN 0x1001c560
char aDDD_8[9];
// GLOBAL: TOWN 0x1001c56c
char aRgbfont_1[10];
// GLOBAL: TOWN 0x1001c578
char aDDD_9[9];
// GLOBAL: TOWN 0x1001c584
char aD_10[3];
// GLOBAL: TOWN 0x1001c588
char aD_11[3];
// GLOBAL: TOWN 0x1001c58c
char aFont_0[7];
// GLOBAL: TOWN 0x1001c598
char aDD_0[6];
// GLOBAL: TOWN 0x1001c5a0
char aFile[7];
// GLOBAL: TOWN 0x1001c5ac
char aSSTga[9];
// GLOBAL: TOWN 0x1001c5b8
char aType_0[6];
// GLOBAL: TOWN 0x1001c5c4
char aD_3[3];
// GLOBAL: TOWN 0x1001c5c8
char aTxt1[7];
// GLOBAL: TOWN 0x1001c5d4
char aTxt[6];
// GLOBAL: TOWN 0x1001c5e0
char aASa[5];
// GLOBAL: TOWN 0x1001c5e8
char aS_0[3];
// GLOBAL: TOWN 0x1001c5ec
char aDx_0[4];
// GLOBAL: TOWN 0x1001c5f0
char aD_4[3];
// GLOBAL: TOWN 0x1001c5f4
char aDy_0[4];
// GLOBAL: TOWN 0x1001c5f8
char aD_5[3];
// GLOBAL: TOWN 0x1001c5fc
char aRun[6];
// GLOBAL: TOWN 0x1001c608
char aRgbn[7];
// GLOBAL: TOWN 0x1001c610
char aDDD_1[9];
// GLOBAL: TOWN 0x1001c61c
char aRgba[7];
// GLOBAL: TOWN 0x1001c624
char aDDD_2[9];
// GLOBAL: TOWN 0x1001c630
char aRgbd[7];
// GLOBAL: TOWN 0x1001c638
char aDDD_3[9];
// GLOBAL: TOWN 0x1001c644
char aRgbi[7];
// GLOBAL: TOWN 0x1001c64c
char aDDD_4[9];
// GLOBAL: TOWN 0x1001c658
char aRgbfont[10];
// GLOBAL: TOWN 0x1001c664
char aDDD_5[9];
// GLOBAL: TOWN 0x1001c670
char aS_15[3];
// GLOBAL: TOWN 0x1001c674
char aS_16[3];
// GLOBAL: TOWN 0x1001c678
char aDDDDDDDD[24];
// GLOBAL: TOWN 0x1001c690
char aAbelard[8];
// GLOBAL: TOWN 0x1001c698
char aYon[4];
// GLOBAL: TOWN 0x1001c69c
char aTancrede[9];
// GLOBAL: TOWN 0x1001c6a8
char aVarocher[9];
// GLOBAL: TOWN 0x1001c6b4
char aJean[5];
// GLOBAL: TOWN 0x1001c6bc
char aEustache[9];
// GLOBAL: TOWN 0x1001c6c8
char aBegon[6];
// GLOBAL: TOWN 0x1001c6d0
char aFouqueret[10];
// GLOBAL: TOWN 0x1001c6dc
char aFromondin[10];
// GLOBAL: TOWN 0x1001c6e8
char aRichard[8];
// GLOBAL: TOWN 0x1001c6f0
char aMainet[7];
// GLOBAL: TOWN 0x1001c6f8
char aBeaudonnier[12];
// GLOBAL: TOWN 0x1001c704
char aBrantome[9];
// GLOBAL: TOWN 0x1001c710
char aHuidemar[9];
// GLOBAL: TOWN 0x1001c71c
char aRichard_0[8];
// GLOBAL: TOWN 0x1001c724
char aRobert[7];
// GLOBAL: TOWN 0x1001c72c
char aTurpin[7];
// GLOBAL: TOWN 0x1001c734
char aGalien[7];
// GLOBAL: TOWN 0x1001c73c
char aGaidon[7];
// GLOBAL: TOWN 0x1001c744
char aFiebras[8];
// GLOBAL: TOWN 0x1001c74c
char aAyol[5];
// GLOBAL: TOWN 0x1001c754
char aBourbonne[11];
// GLOBAL: TOWN 0x1001c760
char aChoisi[8];
// GLOBAL: TOWN 0x1001c768
char aColigny[9];
// GLOBAL: TOWN 0x1001c774
char aIbelin[8];
// GLOBAL: TOWN 0x1001c77c
char aBracieux[10];
// GLOBAL: TOWN 0x1001c788
char aBrienne[9];
// GLOBAL: TOWN 0x1001c794
char aChoisi_0[8];
// GLOBAL: TOWN 0x1001c79c
char aColemi[8];
// GLOBAL: TOWN 0x1001c7a4
char aColigny_0[9];
// GLOBAL: TOWN 0x1001c7b0
char aCornaut[9];
// GLOBAL: TOWN 0x1001c7bc
char aCressonsacq[13];
// GLOBAL: TOWN 0x1001c7cc
char aFontaines[11];
// GLOBAL: TOWN 0x1001c7d8
char aFrouville[11];
// GLOBAL: TOWN 0x1001c7e4
char aFuligny[9];
// GLOBAL: TOWN 0x1001c7f0
char aHam[5];
// GLOBAL: TOWN 0x1001c7f8
char aHeumont[9];
// GLOBAL: TOWN 0x1001c804
char aHoudain[9];
// GLOBAL: TOWN 0x1001c810
char aIbelin_0[8];
// GLOBAL: TOWN 0x1001c818
char aJenlain[9];
// GLOBAL: TOWN 0x1001c824
char aJoinville[11];
// GLOBAL: TOWN 0x1001c830
char aJouy[6];
// GLOBAL: TOWN 0x1001c838
char aBackground_1[11];
// GLOBAL: TOWN 0x1001c844
char aTrade[6];
// GLOBAL: TOWN 0x1001c84c
char aVignetteDesc_0[14];
// GLOBAL: TOWN 0x1001c85c
char aCommon_3[7];
// GLOBAL: TOWN 0x1001c864
char aVignetteMain_0[14];
// GLOBAL: TOWN 0x1001c874
char aCommon_4[7];
// GLOBAL: TOWN 0x1001c87c
char aVignette2[10];
// GLOBAL: TOWN 0x1001c888
char aTrade_0[6];
// GLOBAL: TOWN 0x1001c890
char aVignette3[10];
// GLOBAL: TOWN 0x1001c89c
char aTrade_1[6];
// GLOBAL: TOWN 0x1001c8a4
char aLbWonboard[12];
// GLOBAL: TOWN 0x1001c8b0
char aTrade_2[6];
// GLOBAL: TOWN 0x1001c8b8
char aLbWallowed[12];
// GLOBAL: TOWN 0x1001c8c4
char aTrade_3[6];
// GLOBAL: TOWN 0x1001c8cc
char aLbExit_0[8];
// GLOBAL: TOWN 0x1001c8d4
char aTrade_4[6];
// GLOBAL: TOWN 0x1001c8dc
char aLbSell_0[8];
// GLOBAL: TOWN 0x1001c8e4
char aTrade_5[6];
// GLOBAL: TOWN 0x1001c8ec
char aLbAll[7];
// GLOBAL: TOWN 0x1001c8f4
char aTrade_6[6];
// GLOBAL: TOWN 0x1001c8fc
char aLbBuy_0[7];
// GLOBAL: TOWN 0x1001c904
char aTrade_7[6];
// GLOBAL: TOWN 0x1001c90c
char aLbScancel[11];
// GLOBAL: TOWN 0x1001c918
char aTrade_8[6];
// GLOBAL: TOWN 0x1001c920
char aLbBcancel[11];
// GLOBAL: TOWN 0x1001c92c
char aTrade_9[6];
// GLOBAL: TOWN 0x1001c934
char aLbLeft[8];
// GLOBAL: TOWN 0x1001c93c
char aTrade_10[6];
// GLOBAL: TOWN 0x1001c944
char aLbRight[9];
// GLOBAL: TOWN 0x1001c950
char aTrade_11[6];
// GLOBAL: TOWN 0x1001c958
char aLbTovarup[11];
// GLOBAL: TOWN 0x1001c964
char aTrade_12[6];
// GLOBAL: TOWN 0x1001c96c
char aLbTovardown[13];
// GLOBAL: TOWN 0x1001c97c
char aTrade_13[6];
// GLOBAL: TOWN 0x1001c984
char aLbTovarup1[12];
// GLOBAL: TOWN 0x1001c990
char aTrade_14[6];
// GLOBAL: TOWN 0x1001c998
char aLbTovardown1[14];
// GLOBAL: TOWN 0x1001c9a8
char aTrade_15[6];
// GLOBAL: TOWN 0x1001c9b0
char aLbPrevship_0[12];
// GLOBAL: TOWN 0x1001c9bc
char aTrade_16[6];
// GLOBAL: TOWN 0x1001c9c4
char aLbNextship_0[12];
// GLOBAL: TOWN 0x1001c9d0
char aTrade_17[6];
// GLOBAL: TOWN 0x1001c9d8
char aLbDescup_0[10];
// GLOBAL: TOWN 0x1001c9e4
char aTrade_18[6];
// GLOBAL: TOWN 0x1001c9ec
char aLbDescdown_0[12];
// GLOBAL: TOWN 0x1001c9f8
char aTrade_19[6];
// GLOBAL: TOWN 0x1001ca00
char aTitleD_0[8];
// GLOBAL: TOWN 0x1001ca08
char aTrade_20[6];
// GLOBAL: TOWN 0x1001ca10
char aEdittitle_0[10];
// GLOBAL: TOWN 0x1001ca1c
char aCommon_5[7];
// GLOBAL: TOWN 0x1001ca24
char aTitletxt_0[9];
// GLOBAL: TOWN 0x1001ca30
char aTrade_21[6];
// GLOBAL: TOWN 0x1001ca38
char aEdithelp_1[9];
// GLOBAL: TOWN 0x1001ca44
char aCommon_6[7];
// GLOBAL: TOWN 0x1001ca4c
char aEditdesc_0[9];
// GLOBAL: TOWN 0x1001ca58
char aTrade_22[6];
// GLOBAL: TOWN 0x1001ca60
char aEditchars[10];
// GLOBAL: TOWN 0x1001ca6c
char aTrade_23[6];
// GLOBAL: TOWN 0x1001ca74
char aRamka_0[6];
// GLOBAL: TOWN 0x1001ca7c
char aTrade_24[6];
// GLOBAL: TOWN 0x1001ca84
char aRectTovar[11];
// GLOBAL: TOWN 0x1001ca90
char aTrade_25[6];
// GLOBAL: TOWN 0x1001ca98
char aRamkaTavern[13];
// GLOBAL: TOWN 0x1001caa8
char aTrade_26[6];
// GLOBAL: TOWN 0x1001cab0
char aRamkaShip[11];
// GLOBAL: TOWN 0x1001cabc
char aTrade_27[6];
// GLOBAL: TOWN 0x1001cac4
char aEditshiptovars[15];
// GLOBAL: TOWN 0x1001cad4
char aTrade_28[6];
// GLOBAL: TOWN 0x1001cadc
char aEditshoptovars[15];
// GLOBAL: TOWN 0x1001caec
char aTrade_29[6];
// GLOBAL: TOWN 0x1001caf4
char aD_12[3];
// GLOBAL: TOWN 0x1001caf8
char aPShiptovarname[16];
// GLOBAL: TOWN 0x1001cb08
char aTrade_30[6];
// GLOBAL: TOWN 0x1001cb10
char aD_13[3];
// GLOBAL: TOWN 0x1001cb14
char aPShipprice[12];
// GLOBAL: TOWN 0x1001cb20
char aTrade_31[6];
// GLOBAL: TOWN 0x1001cb28
char aD_14[3];
// GLOBAL: TOWN 0x1001cb2c
char aPShiponboard[14];
// GLOBAL: TOWN 0x1001cb3c
char aTrade_32[6];
// GLOBAL: TOWN 0x1001cb44
char aD_15[3];
// GLOBAL: TOWN 0x1001cb48
char aPShopstore[12];
// GLOBAL: TOWN 0x1001cb54
char aTrade_33[6];
// GLOBAL: TOWN 0x1001cb5c
char aD_16[3];
// GLOBAL: TOWN 0x1001cb60
char aPShopbuyprice[15];
// GLOBAL: TOWN 0x1001cb70
char aTrade_34[6];
// GLOBAL: TOWN 0x1001cb78
char aD_17[3];
// GLOBAL: TOWN 0x1001cb7c
char aPShopbalance[14];
// GLOBAL: TOWN 0x1001cb8c
char aTrade_35[6];
// GLOBAL: TOWN 0x1001cb94
char aTTrademoney[15];
// GLOBAL: TOWN 0x1001cba4
char aScrollTovar[13];
// GLOBAL: TOWN 0x1001cbb4
char aTrade_36[6];
// GLOBAL: TOWN 0x1001cbbc
char aSWeight[9];
// GLOBAL: TOWN 0x1001cbc8
char aTrade_37[6];
// GLOBAL: TOWN 0x1001cbd0
char aSCapacity_0[11];
// GLOBAL: TOWN 0x1001cbdc
char aTrade_38[6];
// GLOBAL: TOWN 0x1001cbe4
char aSMoney_0[8];
// GLOBAL: TOWN 0x1001cbec
char aTrade_39[6];
// GLOBAL: TOWN 0x1001cbf4
char aSQuant[8];
// GLOBAL: TOWN 0x1001cbfc
char aTrade_40[6];
// GLOBAL: TOWN 0x1001cc04
char aSSum[6];
// GLOBAL: TOWN 0x1001cc0c
char aTrade_41[6];
// GLOBAL: TOWN 0x1001cc14
char aSCost[7];
// GLOBAL: TOWN 0x1001cc1c
char aTrade_42[6];
// GLOBAL: TOWN 0x1001cc24
char aSQuantity[11];
// GLOBAL: TOWN 0x1001cc30
char aTrade_43[6];
// GLOBAL: TOWN 0x1001cc38
char aEditshipname_0[13];
// GLOBAL: TOWN 0x1001cc48
char aTrade_44[6];
// GLOBAL: TOWN 0x1001cc50
char aEditshopname[13];
// GLOBAL: TOWN 0x1001cc60
char aTrade_45[6];
// GLOBAL: TOWN 0x1001cc68
char aRect0[7];
// GLOBAL: TOWN 0x1001cc70
char aTrade_46[6];
// GLOBAL: TOWN 0x1001cc78
char aRect1[7];
// GLOBAL: TOWN 0x1001cc80
char aTrade_47[6];
// GLOBAL: TOWN 0x1001cc88
char aRect2[7];
// GLOBAL: TOWN 0x1001cc90
char aTrade_48[6];
// GLOBAL: TOWN 0x1001cc98
char aTD[5];
// GLOBAL: TOWN 0x1001cca0
char aTrade_49[6];
// GLOBAL: TOWN 0x1001cca8
char aTradeexporting[17];
// GLOBAL: TOWN 0x1001ccbc
char aTradeimporting[17];
// GLOBAL: TOWN 0x1001ccd0
char aResourceImages_0[37];
// GLOBAL: TOWN 0x1001ccf8
char aR_1[2];
// GLOBAL: TOWN 0x1001ccfc
char aResourceWorlds_7[26];
// GLOBAL: TOWN 0x1001cd18
char aName_8[5];
// GLOBAL: TOWN 0x1001cd20
char aFilename_6[9];
// GLOBAL: TOWN 0x1001cd2c
char aResourceTextsS_3[37];
// GLOBAL: TOWN 0x1001cd54
char aGoodsGoodsS64T_0[21];
// GLOBAL: TOWN 0x1001cd6c
char aD_63[3];
// GLOBAL: TOWN 0x1001cd70
char aClass_3[6];
// GLOBAL: TOWN 0x1001cd78
char aD_64[3];
// GLOBAL: TOWN 0x1001cd7c
char aType_3[5];
// GLOBAL: TOWN 0x1001cd84
char aDDDDD_1[15];
// GLOBAL: TOWN 0x1001cd94
char aParams_0[7];
// GLOBAL: TOWN 0x1001cd9c
char aD_65[3];
// GLOBAL: TOWN 0x1001cda0
char aWeight_0[7];
// GLOBAL: TOWN 0x1001cda8
char aResourceTextsS_4[37];
// GLOBAL: TOWN 0x1001cdd0
char aD_66[3];
// GLOBAL: TOWN 0x1001cdd4
char aPrice_0[6];
// GLOBAL: TOWN 0x1001cddc
char aResourceWorlds_8[30];
// GLOBAL: TOWN 0x1001cdfc
char aName_9[5];
// GLOBAL: TOWN 0x1001ce04
char aType_4[5];
// GLOBAL: TOWN 0x1001ce0c
char aName_10[5];
// GLOBAL: TOWN 0x1001ce14
char aResourceTextsS_5[39];
// GLOBAL: TOWN 0x1001ce3c
char aS_17[3];
// GLOBAL: TOWN 0x1001ce40
char aWicked_0[7];
// GLOBAL: TOWN 0x1001ce48
char aD_67[3];
// GLOBAL: TOWN 0x1001ce4c
char aD_68[3];
// GLOBAL: TOWN 0x1001ce50
char aD_69[3];
// GLOBAL: TOWN 0x1001ce54
char aD_70[3];
// GLOBAL: TOWN 0x1001ce58
char a012345[7];
// GLOBAL: TOWN 0x1001ce60
char aD_18[3];
// GLOBAL: TOWN 0x1001ce64
char aD_19[3];
// GLOBAL: TOWN 0x1001ce68
char aS_18[3];
// GLOBAL: TOWN 0x1001ce6c
char aD_81[3];
// GLOBAL: TOWN 0x1001ce70
char aD_82[3];
// GLOBAL: TOWN 0x1001ce74
char aMoney[6];
// GLOBAL: TOWN 0x1001ce7c
char aClick_0[6];
// GLOBAL: TOWN 0x1001ce84
char aMoney_0[6];
// GLOBAL: TOWN 0x1001ce8c
char aClick_1[6];
// GLOBAL: TOWN 0x1001ce94
char aSell[5];
// GLOBAL: TOWN 0x1001ce9c
char aBuy[4];
// GLOBAL: TOWN 0x1001cea0
char aS_7[3];
// GLOBAL: TOWN 0x1001cea4
char aAbcd_4[5];
// GLOBAL: TOWN 0x1001ceac
char aS_20[3];
// GLOBAL: TOWN 0x1001ceb0
char aClick[6];
// GLOBAL: TOWN 0x1001ceb8
char aAbcd_0[5];
// GLOBAL: TOWN 0x1001ced4
char aD_83[3];
// GLOBAL: TOWN 0x1001cedc
char aResourceTextsS_2[36];
// GLOBAL: TOWN 0x1001cf08
char AppName[5];
// GLOBAL: TOWN 0x1001cf14
char aS_21[5];
// GLOBAL: TOWN 0x1001cf1c
char aS_6[5];
// GLOBAL: TOWN 0x1001cf4c
char aDDDD[12];
// GLOBAL: TOWN 0x1001cf58
char aDDDDS[15];
// GLOBAL: TOWN 0x1001cf68
char aDD_5[6];
// GLOBAL: TOWN 0x1001cf70
char aErrorNewfontAp[39];
// GLOBAL: TOWN 0x1001cf98
char aResourceIni[14];
// GLOBAL: TOWN 0x1001cfa8
char aFontsIni[10];
// GLOBAL: TOWN 0x1001cfb4
char aFDDS[12];
// GLOBAL: TOWN 0x1001cfc0
char String2[8];
// GLOBAL: TOWN 0x1001cff4
char aR_0[2];
// GLOBAL: TOWN 0x1001cffc
char aSS[5];
// GLOBAL: TOWN 0x1001d004
char aSS_0[5];
// GLOBAL: TOWN 0x1001d00c
char Mode[3];
// GLOBAL: TOWN 0x1001d010
char aWB[4];

// Module globals.
// GLOBAL: TOWN 0x1001b228
char g_fmtFloat1[3];
// GLOBAL: TOWN 0x1001b238
char g_fmtFloat2[3];
// GLOBAL: TOWN 0x1001b34c
char g_fmtFloat3[3];
// GLOBAL: TOWN 0x1001c05c
char asc_1001C05C[2];
// GLOBAL: TOWN 0x1001c0c4
char asc_1001C0C4[2];
// GLOBAL: TOWN 0x1001c160
dword dword_1001C160;
// GLOBAL: TOWN 0x1001c164
dword dword_1001C164;
// GLOBAL: TOWN 0x1001c168
dword dword_1001C168;
// GLOBAL: TOWN 0x1001c3ec
char asc_1001C3EC[2];
// GLOBAL: TOWN 0x1001c3f8
char asc_1001C3F8[2];
// GLOBAL: TOWN 0x1001c404
char asc_1001C404[2];
// GLOBAL: TOWN 0x1001c410
char asc_1001C410[2];
// GLOBAL: TOWN 0x1001c41c
char asc_1001C41C[2];
// GLOBAL: TOWN 0x1001c428
char asc_1001C428[2];
// GLOBAL: TOWN 0x1001c438
char asc_1001C438[2];
// GLOBAL: TOWN 0x1001c44c
char asc_1001C44C[2];
// GLOBAL: TOWN 0x1001c46c
char asc_1001C46C[2];
// GLOBAL: TOWN 0x1001c478
char asc_1001C478[2];
// GLOBAL: TOWN 0x1001c49c
char asc_1001C49C[2];
// GLOBAL: TOWN 0x1001c4b0
char asc_1001C4B0[2];
// GLOBAL: TOWN 0x1001c4c0
char asc_1001C4C0[2];
// GLOBAL: TOWN 0x1001c4cc
char asc_1001C4CC[2];
// GLOBAL: TOWN 0x1001c4d8
char asc_1001C4D8[2];
// GLOBAL: TOWN 0x1001c510
char asc_1001C510[2];
// GLOBAL: TOWN 0x1001c524
char asc_1001C524[2];
// GLOBAL: TOWN 0x1001c52c
char asc_1001C52C[2];
// GLOBAL: TOWN 0x1001c538
char asc_1001C538[2];
// GLOBAL: TOWN 0x1001c594
char asc_1001C594[2];
// GLOBAL: TOWN 0x1001c5a8
char asc_1001C5A8[2];
// GLOBAL: TOWN 0x1001c5c0
char asc_1001C5C0[2];
// GLOBAL: TOWN 0x1001c5d0
char asc_1001C5D0[2];
// GLOBAL: TOWN 0x1001c5dc
char asc_1001C5DC[2];
// GLOBAL: TOWN 0x1001c604
char asc_1001C604[2];
// GLOBAL: TOWN 0x1001cf00
char asc_1001CF00[4];
// GLOBAL: TOWN 0x1001cf04
char byte_1001CF04;
// GLOBAL: TOWN 0x1001cf10
char asc_1001CF10[4];
// GLOBAL: TOWN 0x1001cf24
char asc_1001CF24[4];
// GLOBAL: TOWN 0x1001cf28
char byte_1001CF28;
// GLOBAL: TOWN 0x1001cf2c
char asc_1001CF2C[4];
// GLOBAL: TOWN 0x1001cfc8
dword dword_1001CFC8;
// GLOBAL: TOWN 0x1001cfcc
dword dword_1001CFCC;
// GLOBAL: TOWN 0x1001cfd0
dword dy;
// GLOBAL: TOWN 0x1001cfd4
float flt_1001CFD4;
// GLOBAL: TOWN 0x1001cfd8
float flt_1001CFD8;
// GLOBAL: TOWN 0x1001cfdc
dword dword_1001CFDC;
// GLOBAL: TOWN 0x1001cff8
char byte_1001CFF8;
// GLOBAL: TOWN 0x1001d030
dword dword_1001D030;
// GLOBAL: TOWN 0x1001dbc0
char unk_1001DBC0[4];
// GLOBAL: TOWN 0x1001dbc4
char byte_1001DBC4[4];
// GLOBAL: TOWN 0x1001dbc8
char unk_1001DBC8[4];
// GLOBAL: TOWN 0x1001dbcc
char byte_1001DBCC[4];
// GLOBAL: TOWN 0x1001dbd0
char byte_1001DBD0[4];
// GLOBAL: TOWN 0x1001dbd4
char byte_1001DBD4[4];
// GLOBAL: TOWN 0x1001dbd8
char byte_1001DBD8[4];
// GLOBAL: TOWN 0x1001dbdc
char byte_1001DBDC[4];
// GLOBAL: TOWN 0x1001dbe0
char byte_1001DBE0[4];
// GLOBAL: TOWN 0x1001dbe4
char unk_1001DBE4[4];
// GLOBAL: TOWN 0x1001dbe8
void * dword_1001DBE8[8];
// GLOBAL: TOWN 0x1001dc08
dword dword_1001DC08;
// GLOBAL: TOWN 0x1001dc0c
dword dword_1001DC0C;
// GLOBAL: TOWN 0x1001dc10
dword dword_1001DC10;
// GLOBAL: TOWN 0x1001dc14
dword dword_1001DC14;
// GLOBAL: TOWN 0x1001dc18
dword dword_1001DC18;
// GLOBAL: TOWN 0x1001dc1c
dword dword_1001DC1C;
// GLOBAL: TOWN 0x1001dc20
TWN_UI_MANAGER unk_1001DC20;
// GLOBAL: TOWN 0x1001dc70
dword dword_1001DC70;
// GLOBAL: TOWN 0x1001dc74
dword dword_1001DC74;
// GLOBAL: TOWN 0x1001dc78
TWN_DATA * dword_1001DC78;
// GLOBAL: TOWN 0x1001dc7c
char ReturnedString[4096];
// GLOBAL: TOWN 0x1001ec7c
dword dword_1001EC7C;
// GLOBAL: TOWN 0x1001ed90
dword dword_1001ED90;
// GLOBAL: TOWN 0x1001ed94
dword unk_1001ED94[32][8];
// GLOBAL: TOWN 0x1001f194
float flt_1001F194;
// GLOBAL: TOWN 0x1001f1d8
float flt_1001F1D8;
// GLOBAL: TOWN 0x1001f1dc
dword dword_1001F1DC[10][8];
// GLOBAL: TOWN 0x1001f31c
dword dword_1001F31C;
// GLOBAL: TOWN 0x1001f320
dword unk_1001F320[3];
// GLOBAL: TOWN 0x1001f334
dword dword_1001F334;
// GLOBAL: TOWN 0x1001f338
dword dword_1001F338;
// GLOBAL: TOWN 0x1001f33c
dword dword_1001F33C;
// GLOBAL: TOWN 0x1001f348
dword dword_1001F348;
// GLOBAL: TOWN 0x1001f34c
dword dword_1001F34C;
// GLOBAL: TOWN 0x1001f350
dword dword_1001F350;
// GLOBAL: TOWN 0x1001f35c
dword dword_1001F35C;
// GLOBAL: TOWN 0x1001f360
TWN_WINDOW_BASE * dword_1001F360[32];
// GLOBAL: TOWN 0x1001f504
TWN_PATH * lpFileName;
// GLOBAL: TOWN 0x1001f508
TOWN_API * dword_1001F508;
// GLOBAL: TOWN 0x1001f50c
TOWN_DISPATCH * dword_1001F50C;
// GLOBAL: TOWN 0x1001f510
TOWN_API2D * dword_1001F510;
// GLOBAL: TOWN 0x1001f514
TOWN_SOUND_API * dword_1001F514;
// GLOBAL: TOWN 0x1001f518
dword dword_1001F518;
// GLOBAL: TOWN 0x1001f51c
dword dword_1001F51C;
// GLOBAL: TOWN 0x1001f524
dword dword_1001F524;
// GLOBAL: TOWN 0x1001f528
dword dword_1001F528;
// GLOBAL: TOWN 0x1001f52c
void * dword_1001F52C;
// GLOBAL: TOWN 0x1001f530
TWN_FONT * ArgList;
// GLOBAL: TOWN 0x1001f534
void * dword_1001F534;
// GLOBAL: TOWN 0x1001f538
void * dword_1001F538;
// GLOBAL: TOWN 0x1001f53c
void * dword_1001F53C;
// GLOBAL: TOWN 0x1001f540
void * dword_1001F540;
// GLOBAL: TOWN 0x1001f544
dword dword_1001F544;
// GLOBAL: TOWN 0x1001f548
void * dword_1001F548;
// GLOBAL: TOWN 0x1001f54c
void * dword_1001F54C;
// GLOBAL: TOWN 0x1001f550
dword dword_1001F550;
// GLOBAL: TOWN 0x1001f554
dword dword_1001F554;
// GLOBAL: TOWN 0x1001f558
dword dword_1001F558;
// GLOBAL: TOWN 0x1001f55c
dword dword_1001F55C;
// GLOBAL: TOWN 0x1001f560
char unk_1001F560[4];
// GLOBAL: TOWN 0x1001f564
char unk_1001F564[4];
// GLOBAL: TOWN 0x1001f568
char unk_1001F568[4];
// GLOBAL: TOWN 0x1001f56c
char byte_1001F56C[4];
// GLOBAL: TOWN 0x1001f570
char unk_1001F570[4];
// GLOBAL: TOWN 0x1001f574
char byte_1001F574[4];
// GLOBAL: TOWN 0x1001f578
char byte_1001F578[4];
// GLOBAL: TOWN 0x1001f57c
char byte_1001F57C[4];
// GLOBAL: TOWN 0x1001f580
dword dword_1001F580;
// GLOBAL: TOWN 0x1001f584
dword dword_1001F584;
// GLOBAL: TOWN 0x1001f588
dword dword_1001F588;
// GLOBAL: TOWN 0x1001f58c
dword dword_1001F58C;
// GLOBAL: TOWN 0x1001f594
char Default[4];
// GLOBAL: TOWN 0x1001f598
char byte_1001F598[4];
// GLOBAL: TOWN 0x1001f59c
char byte_1001F59C[4];
// GLOBAL: TOWN 0x1001f5a0
dword dword_1001F5A0;
// GLOBAL: TOWN 0x1001f5a4
dword dword_1001F5A4;
// GLOBAL: TOWN 0x1001f5a8
dword dword_1001F5A8;
// GLOBAL: TOWN 0x1001f5ac
dword dword_1001F5AC;
// GLOBAL: TOWN 0x1001f5b0
dword dword_1001F5B0;
// GLOBAL: TOWN 0x1001f5c8
dword dword_1001F5C8;
// GLOBAL: TOWN 0x1001f5d0
dword dword_1001F5D0;
// GLOBAL: TOWN 0x1001f5d4
dword dword_1001F5D4;
// GLOBAL: TOWN 0x1001f5d8
byte byte_1001F5D8[4];
// GLOBAL: TOWN 0x1001f5dc
dword dword_1001F5DC;
// GLOBAL: TOWN 0x1001f5e0
dword dword_1001F5E0;
// GLOBAL: TOWN 0x1001f5e4
char byte_1001F5E4[4];
// GLOBAL: TOWN 0x1001f5e8
char unk_1001F5E8[0x400][128];
// GLOBAL: TOWN 0x1003f5e8
dword dword_1003F5E8[0x400];
// GLOBAL: TOWN 0x100405e8
dword dword_100405E8;
// GLOBAL: TOWN 0x10041cf4
TOWN_API2D * dword_10041CF4;
// GLOBAL: TOWN 0x10041cf8
word word_10041CF8;
// GLOBAL: TOWN 0x10041cfc
word word_10041CFC;

// Module functions.

// FUNCTION: TOWN 0x10001000 SYMBOL
// ?Init@Entity@@UAEKPAX@Z

// FUNCTION: TOWN 0x10001010 SYMBOL
// ?f4@Entity@@UAEKKK@Z

// FUNCTION: TOWN 0x10001020 SYMBOL
// ?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z

// FUNCTION: TOWN 0x10001030 SYMBOL
// ?f5@Entity@@UAEKKKK@Z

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
// ?Create@TWN_WINDOW@@UAEHXZ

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
// ?OpenDialog@TWN_WINDOW@@QAEHHPADHHH@Z

// FUNCTION: TOWN 0x10001f50 SYMBOL
// ?TWN_WindowButtonNotify@@YIHPAVTWN_BUTTON@@PAVTWN_WINDOW@@@Z

// FUNCTION: TOWN 0x10002070 SYMBOL
// ?TWN_WindowEditNotify@@YIHPAVTWN_TEXTPANEL@@PAVTWN_WINDOW@@@Z

// FUNCTION: TOWN 0x100021c0 SYMBOL
// ?FleetRemove@TWN_GAME_SHIP@@QAEHPAU1@@Z

// FUNCTION: TOWN 0x10002220 SYMBOL
// ?UpdateCrew@TWN_GAME_SHIP@@QAEHH@Z

// FUNCTION: TOWN 0x10002380 SYMBOL
// ?FleetAssign@TWN_GAME_SHIP@@QAEHPAU1@@Z

// FUNCTION: TOWN 0x10002400 SYMBOL
// ?TWN_ShipCalc@TWN_GAME_SHIP@@QAEHI@Z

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
// ?FindNation@TWN_DATA@@QAEHPBD@Z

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
// ?Create@TWN_SHIPYARD@@UAEHXZ

// FUNCTION: TOWN 0x10004cb0 SYMBOL
// ?Activate@TWN_SHIPYARD@@UAEHXZ

// FUNCTION: TOWN 0x10004cc0 SYMBOL
// ?Show@TWN_SHIPYARD@@UAEXXZ

// FUNCTION: TOWN 0x10005270 SYMBOL
// ?TWN_GetRigPercent@@YANXZ

// FUNCTION: TOWN 0x10005310 SYMBOL
// ?UpdateCost@TWN_SHIPYARD@@QAEHXZ

// FUNCTION: TOWN 0x10005600 SYMBOL
// ?Update@TWN_SHIPYARD@@UAEHXZ

// FUNCTION: TOWN 0x100056c0 SYMBOL
// ?UpdateMode@TWN_SHIPYARD@@QAEHH@Z

// FUNCTION: TOWN 0x10005c00 SYMBOL
// ?SelectItem@TWN_SHIPYARD@@QAEXH@Z

// FUNCTION: TOWN 0x10005f10 SYMBOL
// ?UpdateWeaponDisplay@TWN_SHIPYARD@@QAEHXZ

// FUNCTION: TOWN 0x10006120 SYMBOL
// ?UpdateInfo@TWN_SHIPYARD@@QAEHXZ

// FUNCTION: TOWN 0x10006830 SYMBOL
// ?MouseMove@TWN_SHIPYARD@@UAEHH@Z

// FUNCTION: TOWN 0x100068f0 SYMBOL
// ?OnNotify@TWN_SHIPYARD@@UAEHPAX@Z

// FUNCTION: TOWN 0x10006940 SYMBOL
// ?Input@TWN_SHIPYARD@@UAEHHHH@Z

// FUNCTION: TOWN 0x10006ba0 SYMBOL
// ?ApplyRepair@TWN_SHIPYARD@@QAEHXZ

// FUNCTION: TOWN 0x10006e10 SYMBOL
// ?SelectShip@TWN_SHIPYARD@@QAEHH@Z

// FUNCTION: TOWN 0x10006fa0 SYMBOL
// ?TWN_ShipyardButtonNotify@@YIHPAVTWN_BUTTON@@PAVTWN_SHIPYARD@@@Z

// FUNCTION: TOWN 0x10007710 SYMBOL
// ?TWN_ShipyardEditNotify@@YIHPAVTWN_TEXTPANEL@@PAVTWN_SHIPYARD@@@Z

// FUNCTION: TOWN 0x10007860 SYMBOL
// ?TWN_ShipyardEditBuyNotify@@YIHPAVTWN_TEXTPANEL@@PAVTWN_SHIPYARD@@@Z

// FUNCTION: TOWN 0x100079a0 SYMBOL
// ?TWN_ShipyardShipSelectNotify@@YIXPAVTWN_TEXTPANEL@@PAVTWN_SHIPYARD@@@Z

// FUNCTION: TOWN 0x10007a00 SYMBOL
// ?TWN_ShipyardSumNotify@@YIHPAVTWN_TEXTPANEL@@PAVTWN_SHIPYARD@@@Z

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
// ?Realize@TOWN@@UAEKK@Z

// FUNCTION: TOWN 0x100087d0 SYMBOL
// ?f4@TOWN@@UAEKKK@Z

// FUNCTION: TOWN 0x10008850 SYMBOL
// ?ProcessMessage@TOWN@@UAEKPAUMESSAGE@@@Z

// FUNCTION: TOWN 0x100089c0 SYMBOL
// ?f5@TOWN@@UAEKKKK@Z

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
// ?TWN_FindShipIndex@@YAHPBX@Z

// FUNCTION: TOWN 0x1000a720 SYMBOL
// ??0TWN_TRADE@@QAE@XZ

// FUNCTION: TOWN 0x1000a770 SYMBOL
// ?Activate@TWN_TRADE@@UAEHXZ

// FUNCTION: TOWN 0x1000a780 SYMBOL
// ??1TWN_TRADE@@QAE@XZ

// FUNCTION: TOWN 0x1000a7c0 SYMBOL
// ?Create@TWN_TRADE@@UAEHXZ

// FUNCTION: TOWN 0x1000b2e0 SYMBOL
// ?GenerateGoods@TWN_TRADE@@QAEXHHHH@Z

// FUNCTION: TOWN 0x1000bb60 SYMBOL
// ?Show@TWN_TRADE@@UAEXXZ

// FUNCTION: TOWN 0x1000bdb0 SYMBOL
// ?Update@TWN_TRADE@@UAEHXZ

// FUNCTION: TOWN 0x1000be20 SYMBOL
// ?BuildGoodsOverlay@TWN_TRADE@@QAEPAXXZ

// FUNCTION: TOWN 0x1000c070 SYMBOL
// ?DrawRowAdjust@TWN_TRADE@@QAEHHH@Z

// FUNCTION: TOWN 0x1000c270 SYMBOL
// ?CalcShipWeight@TWN_TRADE@@QAEHXZ

// FUNCTION: TOWN 0x1000c350 SYMBOL
// ?DrawGoodsRows@TWN_TRADE@@QAEHXZ

// FUNCTION: TOWN 0x1000c5b0 SYMBOL
// ?DrawTradeInfo@TWN_TRADE@@QAEHXZ

// FUNCTION: TOWN 0x1000c7f0 SYMBOL
// ?MouseMove@TWN_TRADE@@UAEHH@Z

// FUNCTION: TOWN 0x1000c960 SYMBOL
// ?OnNotify@TWN_TRADE@@UAEHPAX@Z

// FUNCTION: TOWN 0x1000c9b0 SYMBOL
// ?Input@TWN_TRADE@@UAEHHHH@Z

// FUNCTION: TOWN 0x1000ccb0 SYMBOL
// ?ResetTradeMode@TWN_TRADE@@QAEHH@Z

// FUNCTION: TOWN 0x1000cdb0 SYMBOL
// ?ChangeQuantity@TWN_TRADE@@QAEHH@Z

// FUNCTION: TOWN 0x1000cfc0 SYMBOL
// ?TwnTradeButtonNotify@@YIHPAVTWN_BUTTON@@PAVTWN_TRADE@@@Z

// FUNCTION: TOWN 0x1000d5c0 SYMBOL
// ?TwnTradeTextDraw@@YIHPAVTWN_TEXTPANEL@@PAVTWN_TRADE@@@Z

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
// ?GetCallback@TWN_BUTTON@@UAEXXZ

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
// ?SetText@TWN_TEXTPANEL@@QAEHPAD@Z

// FUNCTION: TOWN 0x1000e280 SYMBOL
// ?GetCallback@TWN_TEXTPANEL@@UAEXXZ

// FUNCTION: TOWN 0x1000e3d0 SYMBOL
// ?SetActive@TWN_TEXTPANEL@@UAEXH@Z

// FUNCTION: TOWN 0x1000e3f0 SYMBOL
// ?InputChar@TWN_TEXTPANEL@@QAEHI@Z

// FUNCTION: TOWN 0x1000e4f0 SYMBOL
// ?HandleKey@TWN_TEXTPANEL@@QAEHH@Z

// FUNCTION: TOWN 0x1000e710 SYMBOL
// ?OnEvent@TWN_TEXTPANEL@@UAEXXZ

// FUNCTION: TOWN 0x1000e740 SYMBOL
// ?Process@TWN_TEXTPANEL@@UAEHPAUtagPOINT@@HHH@Z

// FUNCTION: TOWN 0x1000e910 SYMBOL
// ?TWN_FindToken@@YIPBDPBD0@Z

// FUNCTION: TOWN 0x1000e9d0 SYMBOL
// ?GetCallback@TWN_EDITBOX@@UAEXXZ

// FUNCTION: TOWN 0x1000e9e0 SYMBOL
// ??0TWN_PATH@@QAE@PBD00@Z

// FUNCTION: TOWN 0x1000eac0 SYMBOL
// ?ResolveTemplate@TWN_PATH@@QAEPBDPAD@Z

// FUNCTION: TOWN 0x1000ec40 SYMBOL
// ?ResolveKey@TWN_PATH@@QAEXPADPBD@Z

// FUNCTION: TOWN 0x1000ec70 SYMBOL
// ?ResolveApp@TWN_PATH@@QAEPBDPBDPAD@Z

// FUNCTION: TOWN 0x1000eee0 SYMBOL
// ?ReadKey@TWN_PATH@@QAEPBDPBD0PAD@Z

// FUNCTION: TOWN 0x1000eff0 SYMBOL
// ?GetKey@TWN_PATH@@QAEPADPBD0@Z

// FUNCTION: TOWN 0x1000f110 SYMBOL
// ?GetKeyInto@TWN_PATH@@QAEPBDPBD0PAD@Z

// FUNCTION: TOWN 0x1000f270 SYMBOL
// ?ResolveText@TWN_PATH@@QAEXPAD@Z

// FUNCTION: TOWN 0x1000f300 SYMBOL
// ?GetRectKey@TWN_PATH@@QAEXPBD0PAHMM@Z

// FUNCTION: TOWN 0x1000f4a0 SYMBOL
// ?GetIntList@TWN_PATH@@QAEXPBD0PAHH@Z

// FUNCTION: TOWN 0x1000f600 SYMBOL
// ??0TWN_2D@@QAE@PAVTOWN_API@@PAX@Z

// FUNCTION: TOWN 0x1000f6a0 SYMBOL
// ??1TWN_2D@@QAE@XZ

// FUNCTION: TOWN 0x1000f700 SYMBOL
// ?SetViewport@TWN_2D@@QAEXHH@Z

// FUNCTION: TOWN 0x1000f720 SYMBOL
// ?CreateButton@TWN_2D@@QAEPAVTWN_BUTTON@@HPAUtagRECT@@HHHH@Z

// FUNCTION: TOWN 0x1000f7c0 SYMBOL
// ?CreateTextPanel@TWN_2D@@QAEPAVTWN_TEXTPANEL@@HPAUtagRECT@@PAVTWN_FONT@@PBDHHHH@Z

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
// ?BlendSurfaces@TWN_FONT@@QAEXHH@Z

// FUNCTION: TOWN 0x10010280 SYMBOL
// ?ClipBlit@TWN_FONT@@QAEXHPAUtagRECT@@0@Z

// FUNCTION: TOWN 0x100103c0 SYMBOL
// ??0TWN_FONT@@QAE@PAVTOWN_API@@PAVTOWN_API2D@@@Z

// FUNCTION: TOWN 0x100104b0 SYMBOL
// ??1TWN_FONT@@QAE@XZ

// FUNCTION: TOWN 0x10010530 SYMBOL
// ?GetFont@TWN_FONT@@QAEHPADH@Z

// FUNCTION: TOWN 0x10010790 SYMBOL
// ?TWN_DrawText@@YAJPAVTWN_FONT@@PADHHHHHHKPBDZZ

// FUNCTION: TOWN 0x10010b90 SYMBOL
// ?MeasureText@TWN_FONT@@QAEPAHPADHHPBDPAH2@Z

// FUNCTION: TOWN 0x10010c50 SYMBOL
// ?GetFontId@TWN_FONT@@QAEHPBDH@Z

// FUNCTION: TOWN 0x10010c70 SYMBOL
// ?MeasureFont@TWN_FONT@@QAEPAHHPBDPAH1@Z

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
// ?TWN_RegisterApi2D@@YIHPAVTOWN_API2D@@@Z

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

// FUNCTION: TOWN 0x10012414 SYMBOL
// ?TWN_SetTime@@YAHH@Z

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
// __alloca_probe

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

