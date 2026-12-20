// Module string data for RANSACK (extracted from ref .data layout).
#include "RANSACK.h"
#include "api2d.h"

// ref 0x10018040
char aBackground[11] = "background";
// ref 0x1001804c
char aMessagebox[11] = "MessageBox";
// ref 0x10018058
char aFonRect[9] = "fon_rect";
// ref 0x10018064
char aMessagebox_0[11] = "MessageBox";
// ref 0x10018070
char aEdittext[9] = "EditText";
// ref 0x1001807c
char aMessagebox_1[11] = "MessageBox";
// ref 0x10018088
char aLbYes[7] = "lb_Yes";
// ref 0x10018090
char aMessagebox_2[11] = "MessageBox";
// ref 0x1001809c
char aLbOk[6] = "lb_Ok";
// ref 0x100180a4
char aMessagebox_3[11] = "MessageBox";
// ref 0x100180b0
char aLbNo[6] = "lb_No";
// ref 0x100180b8
char aMessagebox_4[11] = "MessageBox";
// ref 0x100180c4
char aLbCancel[10] = "lb_Cancel";
// ref 0x100180d0
char aMessagebox_5[11] = "MessageBox";
// ref 0x100180dc
char aLbRetry[9] = "lb_Retry";
// ref 0x100180e8
char aMessagebox_6[11] = "MessageBox";
// ref 0x100180f4
char aAbcd[5] = "ABCD";
// ref 0x100180fc
char aS[3] = "%s";
// ref 0x10018130
char aJanuary[8] = "January";
// ref 0x10018138
char aFebruary[9] = "February";
// ref 0x10018144
char aMarch[6] = "March";
// ref 0x1001814c
char aApril[6] = "April";
// ref 0x10018154
char aMay[4] = "May";
// ref 0x10018158
char aJune[5] = "June";
// ref 0x10018160
char aJuly[5] = "July";
// ref 0x10018168
char aAugust[7] = "August";
// ref 0x10018170
char aSeptember[10] = "September";
// ref 0x1001817c
char aOctober[8] = "October";
// ref 0x10018184
char aNovember[9] = "November";
// ref 0x10018190
char aDecember[9] = "December";
// ref 0x1001819c
char aSDDDD[17] = "%s %d, %d, %d.%d";
// ref 0x100181c0
char aNor[5] = "-nor";
// ref 0x10018220
char aJonhGorynuch[14] = "Jonh Gorynuch";
// ref 0x1001824c
char aUpLine[8][16] = { "up-line",      "down-line",     "left-line",      "right-line",
                        "up-left-ugol", "up-right-ugol", "down-left-ugol", "down-right-ugol" };
// ref 0x100182cc
char aLeft[7][16] = { "left", "line", "center", "right", "up", "down", "vline" };
// ref 0x1001833c
char aMain[5] = "Main";
// ref 0x10018344
char aResourceIniRan[25] = "RESOURCE\\INI\\ransack.ini";
// ref 0x10018360
char OutputString[34] = "ERROR: Not found INI\\ransack.ini\n";
// ref 0x10018384
char KeyName[5] = "PATH";
// ref 0x1001838c
char aCommon_2[7] = "Common";
// ref 0x10018394
char aCursor[7] = "cursor";
// ref 0x1001839c
char aCommon_3[7] = "Common";
// ref 0x100183a4
char aTrans137Tga[14] = "trans_137.tga";
// ref 0x100183b4
char aWhite137Tga[14] = "white_137.tga";
// ref 0x100183c4
char aScrollUp[10] = "scroll_up";
// ref 0x100183d0
char aCommon_4[7] = "Common";
// ref 0x100183d8
char aNorTga[9] = "-nor.tga";
// ref 0x100183e4
char aHiTga[8] = "-hi.tga";
// ref 0x100183ec
char aDownTga[10] = "-down.tga";
// ref 0x100183f8
char aScrollDown[12] = "scroll_down";
// ref 0x10018404
char aCommon_5[7] = "Common";
// ref 0x1001840c
char aNorTga_0[9] = "-nor.tga";
// ref 0x10018418
char aHiTga_0[8] = "-hi.tga";
// ref 0x10018420
char aDownTga_0[10] = "-down.tga";
// ref 0x1001842c
char aScrollPolzunD[16] = "scroll_polzun%d";
// ref 0x1001843c
char aCommon_6[7] = "Common";
// ref 0x10018444
char aFramesSDTga[16] = "frames\\%s%d.tga";
// ref 0x10018454
char aFramesDecorSDT[22] = "frames\\decor\\%s%d.tga";
// ref 0x1001846c
char aDDDD_0[12] = "%d,%d,%d,%d";
// ref 0x10018478
char aDDDDD[15] = "%d,%d,%d,%d,%d";
// ref 0x10018488
char aLl_1[3] = "ll";
// ref 0x1001848c
char aXo_0[4] = "xo:";
// ref 0x10018490
char asc_10018490[2] = ",";
// ref 0x10018494
char aD_26[3] = "%d";
// ref 0x10018498
char aYo_0[4] = "yo:";
// ref 0x1001849c
char asc_1001849C[2] = ",";
// ref 0x100184a0
char aD_27[3] = "%d";
// ref 0x100184a4
char aXl_0[4] = "xl:";
// ref 0x100184a8
char asc_100184A8[2] = ",";
// ref 0x100184ac
char aD_28[3] = "%d";
// ref 0x100184b0
char aYl_0[4] = "yl:";
// ref 0x100184b4
char asc_100184B4[2] = ",";
// ref 0x100184b8
char aD_29[3] = "%d";
// ref 0x100184bc
char aXr_0[4] = "xr:";
// ref 0x100184c0
char asc_100184C0[2] = ",";
// ref 0x100184c4
char aD_30[3] = "%d";
// ref 0x100184c8
char aYr_0[4] = "yr:";
// ref 0x100184cc
char asc_100184CC[2] = ",";
// ref 0x100184d0
char aD_31[3] = "%d";
// ref 0x100184d4
char aFont_1[7] = "font:\"";
// ref 0x100184dc
char asc_100184DC[2] = ",";
// ref 0x100184e0
char aDD_1[6] = "%d,%d";
// ref 0x100184e8
char aFile_0[7] = "file:\"";
// ref 0x100184f0
char asc_100184F0[2] = "\"";
// ref 0x100184f4
char aRgb_0[6] = "rgb:\"";
// ref 0x100184fc
char aDDD_6[9] = "%d,%d,%d";
// ref 0x10018508
char aTxt_0[6] = "txt:\"";
// ref 0x10018510
char asc_10018510[2] = "\"";
// ref 0x10018514
char aRun_0[6] = "run:\"";
// ref 0x1001851c
char asc_1001851C[2] = "\"";
// ref 0x10018520
char aRgbfont_0[10] = "rgbfont:\"";
// ref 0x1001852c
char aDDD_7[9] = "%d,%d,%d";
// ref 0x10018538
char aFont[7] = "font:\"";
// ref 0x10018540
char asc_10018540[2] = ",";
// ref 0x10018544
char aDD[6] = "%d,%d";
// ref 0x1001854c
char aType[6] = "type:";
// ref 0x10018554
char asc_10018554[2] = ",";
// ref 0x10018558
char aD[3] = "%d";
// ref 0x1001855c
char aShadow[8] = "shadow:";
// ref 0x10018564
char asc_10018564[2] = ",";
// ref 0x10018568
char aD_0[3] = "%d";
// ref 0x1001856c
char aDx[4] = "dx:";
// ref 0x10018570
char asc_10018570[2] = "\"";
// ref 0x10018574
char aD_1[3] = "%d";
// ref 0x10018578
char aDy[4] = "dy:";
// ref 0x1001857c
char asc_1001857C[2] = "\"";
// ref 0x10018580
char aD_2[3] = "%d";
// ref 0x10018584
char aRgb[6] = "rgb:\"";
// ref 0x1001858c
char aDDD[9] = "%d,%d,%d";
// ref 0x10018598
char aRgb1[7] = "rgb1:\"";
// ref 0x100185a0
char aDDD_0[9] = "%d,%d,%d";
// ref 0x100185ac
char aFont_2[7] = "font:\"";
// ref 0x100185b4
char asc_100185B4[2] = ",";
// ref 0x100185b8
char aDD_2[6] = "%d,%d";
// ref 0x100185c0
char aTxt_1[6] = "txt:\"";
// ref 0x100185c8
char asc_100185C8[2] = "\"";
// ref 0x100185cc
char aDx_1[4] = "dx:";
// ref 0x100185d0
char asc_100185D0[2] = "\"";
// ref 0x100185d4
char aD_6[3] = "%d";
// ref 0x100185d8
char aDy_1[4] = "dy:";
// ref 0x100185dc
char asc_100185DC[2] = "\"";
// ref 0x100185e0
char aD_7[3] = "%d";
// ref 0x100185e4
char aXo[4] = "xo:";
// ref 0x100185e8
char aYo[4] = "yo:";
// ref 0x100185ec
char aXl[4] = "xl:";
// ref 0x100185f0
char aYl[4] = "yl:";
// ref 0x100185f4
char aXr[4] = "xr:";
// ref 0x100185f8
char aYr[4] = "yr:";
// ref 0x100185fc
char aRgb_1[6] = "rgb:\"";
// ref 0x10018604
char aDDD_8[9] = "%d,%d,%d";
// ref 0x10018610
char aRgbfont_1[10] = "rgbfont:\"";
// ref 0x1001861c
char aDDD_9[9] = "%d,%d,%d";
// ref 0x10018628
char aD_8[3] = "%d";
// ref 0x1001862c
char aD_9[3] = "%d";
// ref 0x10018630
char aFont_0[7] = "font:\"";
// ref 0x10018638
char asc_10018638[2] = ",";
// ref 0x1001863c
char aDD_0[6] = "%d,%d";
// ref 0x10018644
char aFile[7] = "file:\"";
// ref 0x1001864c
char asc_1001864C[2] = "\"";
// ref 0x10018650
char Format[9] = "%s%s.tga";
// ref 0x1001865c
char aType_0[6] = "type:";
// ref 0x10018664
char asc_10018664[2] = ",";
// ref 0x10018668
char aD_3[3] = "%d";
// ref 0x1001866c
char aTxt1[7] = "txt1:\"";
// ref 0x10018674
char asc_10018674[2] = "\"";
// ref 0x10018678
char aTxt[6] = "txt:\"";
// ref 0x10018680
char asc_10018680[2] = "\"";
// ref 0x10018684
char aASa[5] = "A%sA";
// ref 0x1001868c
char aS_0[3] = "%s";
// ref 0x10018690
char aDx_0[4] = "dx:";
// ref 0x10018694
char aD_4[3] = "%d";
// ref 0x10018698
char aDy_0[4] = "dy:";
// ref 0x1001869c
char aD_5[3] = "%d";
// ref 0x100186a0
char aRun[6] = "run:\"";
// ref 0x100186a8
char asc_100186A8[2] = "\"";
// ref 0x100186ac
char aRgbn[7] = "rgbn:\"";
// ref 0x100186b4
char aDDD_1[9] = "%d,%d,%d";
// ref 0x100186c0
char aRgba[7] = "rgba:\"";
// ref 0x100186c8
char aDDD_2[9] = "%d,%d,%d";
// ref 0x100186d4
char aRgbd[7] = "rgbd:\"";
// ref 0x100186dc
char aDDD_3[9] = "%d,%d,%d";
// ref 0x100186e8
char aRgbi[7] = "rgbi:\"";
// ref 0x100186f0
char aDDD_4[9] = "%d,%d,%d";
// ref 0x100186fc
char aRgbfont[10] = "rgbfont:\"";
// ref 0x10018708
char aDDD_5[9] = "%d,%d,%d";
// ref 0x10018714
char aS_12[3] = "%s";
// ref 0x10018718
char aS_13[3] = "%s";
// ref 0x1001871c
char aDDDD_1[12] = "%d,%d,%d,%d";
// ref 0x10018728
char aDDD_13[9] = "%d,%d,%d";
// ref 0x10018734
char aResourceWorlds_1[26] = "RESOURCE\\WORLDS\\ships.idf";
// ref 0x10018750
char String1[6] = "class";
// ref 0x10018758
char aD_32[3] = "%d";
// ref 0x1001875c
char aClass_1[6] = "class";
// ref 0x10018764
char aD_33[3] = "%d";
// ref 0x10018768
char aName_1[5] = "name";
// ref 0x10018770
char aType_3[5] = "type";
// ref 0x10018778
char aD_34[3] = "%d";
// ref 0x1001877c
char aCapacity[9] = "capacity";
// ref 0x10018788
char aD_35[3] = "%d";
// ref 0x1001878c
char aMaxcrew[8] = "maxcrew";
// ref 0x10018794
char aD_36[3] = "%d";
// ref 0x10018798
char aMincrew[8] = "mincrew";
// ref 0x100187a0
char aD_37[3] = "%d";
// ref 0x100187a4
char aLength[7] = "length";
// ref 0x100187b0
char aSpeedrate[10] = "speedrate";
// ref 0x100187c0
char aTurnrate[9] = "turnrate";
// ref 0x100187cc
char aD_38[3] = "%d";
// ref 0x100187d0
char aHitpoint[9] = "hitpoint";
// ref 0x100187dc
char aDD_3[6] = "%d,%d";
// ref 0x100187e4
char aDraft[6] = "draft";
// ref 0x100187ec
char aD_39[3] = "%d";
// ref 0x100187f0
char aDamagemin[10] = "damagemin";
// ref 0x100187fc
char aDDD_10[9] = "%d,%d,%d";
// ref 0x10018808
char aCannonback[11] = "cannonback";
// ref 0x10018814
char aD_40[3] = "%d";
// ref 0x10018818
char aCannonforward[14] = "cannonforward";
// ref 0x10018828
char aD_41[3] = "%d";
// ref 0x1001882c
char aCannonstotal[13] = "cannonstotal";
// ref 0x1001883c
char aD_42[3] = "%d";
// ref 0x10018840
char aBuyprice[9] = "buyprice";
// ref 0x1001884c
char aD_43[3] = "%d";
// ref 0x10018850
char aSellprice[10] = "sellprice";
// ref 0x1001885c
char aD_44[3] = "%d";
// ref 0x10018860
char aWeaponType[12] = "weapon_type";
// ref 0x1001886c
char aDDD_11[9] = "%d,%d,%d";
// ref 0x10018878
char aDeckcannons[12] = "deckcannons";
// ref 0x10018884
char aFilename_0[9] = "filename";
// ref 0x10018890
char aResourceWorlds_2[28] = "RESOURCE\\WORLDS\\cannons.idf";
// ref 0x100188ac
char aName_2[5] = "name";
// ref 0x100188b4
char aFilename_1[9] = "filename";
// ref 0x100188c0
char aD_45[3] = "%d";
// ref 0x100188c4
char aFirerange[10] = "firerange";
// ref 0x100188d4
char aDamage[7] = "damage";
// ref 0x100188dc
char aD_46[3] = "%d";
// ref 0x100188e0
char aReloadtime[11] = "reloadtime";
// ref 0x100188ec
char aD_47[3] = "%d";
// ref 0x100188f0
char aWeight_0[7] = "weight";
// ref 0x100188f8
char aD_48[3] = "%d";
// ref 0x100188fc
char aPrice_0[6] = "price";
// ref 0x10018904
char aDDDDD_1[15] = "%d,%d,%d,%d,%d";
// ref 0x10018914
char aParams_0[7] = "params";
// ref 0x1001891c
char aFilename_2[9] = "filename";
// ref 0x10018928
char aResourceWorlds_8[27] = "RESOURCE\\WORLDS\\shells.idf";
// ref 0x10018944
char aShelltypes[11] = "shelltypes";
// ref 0x10018950
char aD_68[3] = "%d";
// ref 0x10018954
char aClass_4[6] = "class";
// ref 0x1001895c
char aShellD[8] = "shell%d";
// ref 0x10018964
char aD_69[3] = "%d";
// ref 0x10018968
char aHull[5] = "hull";
// ref 0x10018970
char aD_70[3] = "%d";
// ref 0x10018974
char aRigging[8] = "rigging";
// ref 0x1001897c
char aD_71[3] = "%d";
// ref 0x10018980
char aCrew[5] = "crew";
// ref 0x10018988
char aD_72[3] = "%d";
// ref 0x1001898c
char aWeight_1[7] = "weight";
// ref 0x10018994
char aD_73[3] = "%d";
// ref 0x10018998
char aBuy[4] = "buy";
// ref 0x1001899c
char aD_74[3] = "%d";
// ref 0x100189a0
char aSell[5] = "sell";
// ref 0x100189a8
char aD_75[3] = "%d";
// ref 0x100189ac
char aRangeadjust[12] = "rangeadjust";
// ref 0x100189b8
char aFilename_7[9] = "filename";
// ref 0x100189c4
char aResourceWorlds_3[28] = "RESOURCE\\WORLDS\\nations.idf";
// ref 0x100189e0
char aName_3[5] = "name";
// ref 0x100189e8
char aFilename_3[9] = "filename";
// ref 0x100189f4
char aText[5] = "text";
// ref 0x100189fc
char aMusic[6] = "music";
// ref 0x10018a04
char aResourceWorlds_9[25] = "RESOURCE\\WORLDS\\crew.idf";
// ref 0x10018a20
char aCrewtypes[10] = "crewtypes";
// ref 0x10018a2c
char aD_76[3] = "%d";
// ref 0x10018a30
char aClass_5[6] = "class";
// ref 0x10018a38
char aCrewD[7] = "crew%d";
// ref 0x10018a40
char aD_77[3] = "%d";
// ref 0x10018a44
char aBuy_0[4] = "buy";
// ref 0x10018a48
char aResourceWorlds_4[28] = "RESOURCE\\WORLDS\\officer.idf";
// ref 0x10018a64
char aName_4[5] = "name";
// ref 0x10018a6c
char aD_49[3] = "%d";
// ref 0x10018a70
char aClass_2[6] = "class";
// ref 0x10018a78
char aD_50[3] = "%d";
// ref 0x10018a7c
char aShipclass[10] = "shipclass";
// ref 0x10018a88
char aD_51[3] = "%d";
// ref 0x10018a8c
char aGradation[10] = "gradation";
// ref 0x10018a98
char aD_52[3] = "%d";
// ref 0x10018a9c
char aMin[4] = "min";
// ref 0x10018aa0
char aD_58[3] = "%d";
// ref 0x10018aa4
char aMax[4] = "max";
// ref 0x10018aa8
char aD_59[3] = "%d";
// ref 0x10018aac
char aSalary[7] = "Salary";
// ref 0x10018ab4
char aText_0[5] = "text";
// ref 0x10018abc
char aNoExitsText[14] = "no_exits_text";
// ref 0x10018acc
char aS_7[3] = "%s";
// ref 0x10018ad0
char aFilename_4[9] = "filename";
// ref 0x10018adc
char a0[2] = "0";
// ref 0x10018ae0
char aResourceWorlds_5[26] = "RESOURCE\\WORLDS\\items.idf";
// ref 0x10018afc
char aName_5[5] = "name";
// ref 0x10018b04
char aFilename_5[9] = "filename";
// ref 0x10018b10
char aS_8[3] = "%s";
// ref 0x10018b14
char aDescription[12] = "description";
// ref 0x10018b20
char aS_9[3] = "%s";
// ref 0x10018b24
char aResourceWorlds_6[27] = "RESOURCE\\WORLDS\\skills.idf";
// ref 0x10018b40
char aName_6[5] = "name";
// ref 0x10018b48
char aS_10[3] = "%s";
// ref 0x10018b4c
char aFilename_6[9] = "filename";
// ref 0x10018b58
char aD_53[3] = "%d";
// ref 0x10018b5c
char aUpgradePerPoin[18] = "upgrade_per_point";
// ref 0x10018b70
char aD_54[3] = "%d";
// ref 0x10018b74
char aMinValue[10] = "min_value";
// ref 0x10018b80
char aD_55[3] = "%d";
// ref 0x10018b84
char aMaxValue[10] = "max_value";
// ref 0x10018b90
char aS_11[3] = "%s";
// ref 0x10018b94
char aText_1[5] = "text";
// ref 0x10018b9c
char aResourceWorlds_7[30] = "RESOURCE\\WORLDS\\islands_x.idf";
// ref 0x10018bbc
char aName_7[5] = "name";
// ref 0x10018bc4
char aClass_3[6] = "class";
// ref 0x10018bcc
char aD_56[3] = "%d";
// ref 0x10018bd0
char aMapCell[9] = "map_cell";
// ref 0x10018bdc
char aDDD_12[9] = "%d,%d,%d";
// ref 0x10018be8
char aType_4[5] = "type";
// ref 0x10018bf0
char aTradeName[11] = "trade_name";
// ref 0x10018bfc
char aTown[5] = "town";
// ref 0x10018c04
char aD_57[3] = "%d";
// ref 0x10018c08
char aNation[7] = "nation";
// ref 0x10018c10
char aErrorCheckShip[24] = "ERROR: Check ships.idf\n";
// ref 0x10018c28
char aErrorCheckCann[26] = "ERROR: Check cannons.idf\n";
// ref 0x10018c44
char aErrorCheckNati[26] = "ERROR: Check Nations.idf\n";
// ref 0x10018c60
char aErrorCheckOffi[27] = "ERROR: Check officers.idf\n";
// ref 0x10018c7c
char aErrorCheckItem[24] = "ERROR: Check items.idf\n";
// ref 0x10018c94
char aErrorCheckSkil[25] = "ERROR: Check skills.idf\n";
// ref 0x10018cb0
char aErrorCheckIsla[28] = "ERROR: Check islands_x.idf\n";
// ref 0x10018cd0
char aBackground_0[11] = "background";
// ref 0x10018cdc
char aShipexchange[13] = "ShipExchange";
// ref 0x10018cec
char aEdithelp[9] = "EditHelp";
// ref 0x10018cf8
char aCommon[7] = "Common";
// ref 0x10018d00
char aLbExit[8] = "lb_Exit";
// ref 0x10018d08
char aTransfer[9] = "Transfer";
// ref 0x10018d14
char aLbGoods[9] = "lb_Goods";
// ref 0x10018d20
char aTransfer_0[9] = "Transfer";
// ref 0x10018d2c
char aLbChangeship[14] = "lb_ChangeShip";
// ref 0x10018d3c
char aShipexchange_0[13] = "ShipExchange";
// ref 0x10018d4c
char aTitle0[7] = "title0";
// ref 0x10018d54
char aShipexchange_1[13] = "ShipExchange";
// ref 0x10018d64
char aVignetteMain[14] = "vignette_main";
// ref 0x10018d74
char aCommon_0[7] = "Common";
// ref 0x10018d7c
char aVignette0[10] = "vignette0";
// ref 0x10018d88
char aShipexchange_2[13] = "ShipExchange";
// ref 0x10018d98
char aVignette1[10] = "vignette1";
// ref 0x10018da4
char aShipexchange_3[13] = "ShipExchange";
// ref 0x10018db4
char aVignetteDesc[14] = "vignette_desc";
// ref 0x10018dc4
char aCommon_1[7] = "Common";
// ref 0x10018dcc
char aTitleD[8] = "title%d";
// ref 0x10018dd4
char aShipexchange_4[13] = "ShipExchange";
// ref 0x10018de4
char aLbCurrentship[15] = "lb_CurrentShip";
// ref 0x10018df4
char aShipexchange_5[13] = "ShipExchange";
// ref 0x10018e04
char aLbTargetship[14] = "lb_TargetShip";
// ref 0x10018e14
char aShipexchange_6[13] = "ShipExchange";
// ref 0x10018e24
char aLbTakeprize[13] = "lb_TakePrize";
// ref 0x10018e34
char aShipexchange_7[13] = "ShipExchange";
// ref 0x10018e44
char aLbDescup[10] = "lb_DescUp";
// ref 0x10018e50
char aShipexchange_8[13] = "ShipExchange";
// ref 0x10018e60
char aLbDescdown[12] = "lb_DescDown";
// ref 0x10018e6c
char aShipexchange_9[13] = "ShipExchange";
// ref 0x10018e7c
char aEditcenterstyp[16] = "EditCenterSType";
// ref 0x10018e8c
char aShipexchange_10[13] = "ShipExchange";
// ref 0x10018e9c
char aEditcentersnam[16] = "EditCenterSName";
// ref 0x10018eac
char aShipexchange_11[13] = "ShipExchange";
// ref 0x10018ebc
char aRamka[6] = "ramka";
// ref 0x10018ec4
char aShipexchange_12[13] = "ShipExchange";
// ref 0x10018ed4
char aEditchar[9] = "EditChar";
// ref 0x10018ee0
char aShipexchange_13[13] = "ShipExchange";
// ref 0x10018ef0
char aEditdesc[9] = "EditDesc";
// ref 0x10018efc
char aShipexchange_14[13] = "ShipExchange";
// ref 0x10018f0c
char aSShipD[9] = "s_ship%d";
// ref 0x10018f18
char aShipexchange_15[13] = "ShipExchange";
// ref 0x10018f28
char aSRect[7] = "s_rect";
// ref 0x10018f30
char aShipexchange_16[13] = "ShipExchange";
// ref 0x10018f40
char aSType[7] = "s_type";
// ref 0x10018f48
char aShipexchange_17[13] = "ShipExchange";
// ref 0x10018f58
char aSClass[8] = "s_class";
// ref 0x10018f60
char aShipexchange_18[13] = "ShipExchange";
// ref 0x10018f70
char aSHitpoints[12] = "s_hitpoints";
// ref 0x10018f7c
char aShipexchange_19[13] = "ShipExchange";
// ref 0x10018f8c
char aSSpeedrate[12] = "s_speedrate";
// ref 0x10018f98
char aShipexchange_20[13] = "ShipExchange";
// ref 0x10018fa8
char aSTurnrate[11] = "s_turnrate";
// ref 0x10018fb4
char aShipexchange_21[13] = "ShipExchange";
// ref 0x10018fc4
char aSMaxcrew[10] = "s_maxcrew";
// ref 0x10018fd0
char aShipexchange_22[13] = "ShipExchange";
// ref 0x10018fe0
char aSMincrew[10] = "s_mincrew";
// ref 0x10018fec
char aShipexchange_23[13] = "ShipExchange";
// ref 0x10018ffc
char aSCapacity[11] = "s_capacity";
// ref 0x10019008
char aShipexchange_24[13] = "ShipExchange";
// ref 0x10019018
char aSGunports[11] = "s_gunports";
// ref 0x10019024
char aShipexchange_25[13] = "ShipExchange";
// ref 0x10019034
char aSWeight[9] = "s_weight";
// ref 0x10019040
char aShipexchange_26[13] = "ShipExchange";
// ref 0x10019050
char aSHull[7] = "s_Hull";
// ref 0x10019058
char aShipexchange_27[13] = "ShipExchange";
// ref 0x10019068
char aSRig[6] = "s_Rig";
// ref 0x10019070
char aShipexchange_28[13] = "ShipExchange";
// ref 0x10019080
char aSShiptypename[15] = "s_ShipTypeName";
// ref 0x10019090
char aShipexchange_29[13] = "ShipExchange";
// ref 0x100190a0
char aTGold[7] = "t_gold";
// ref 0x100190a8
char aShipexchange_30[13] = "ShipExchange";
// ref 0x100190b8
char aResourceTextsS[37] = "resource\\TEXTS\\%s\\GOODS\\SHIPS\\%s.nme";
// ref 0x100190e0
char aResourceTextsS_0[37] = "resource\\TEXTS\\%s\\GOODS\\SHIPS\\%s.txt";
// ref 0x10019108
char aEdithullpercen[16] = "EditHullPercent";
// ref 0x10019118
char aShipexchange_31[13] = "ShipExchange";
// ref 0x10019128
char aEditrigpercent[15] = "EditRigPercent";
// ref 0x10019138
char aShipexchange_32[13] = "ShipExchange";
// ref 0x10019148
char aEdithullhp[11] = "EditHullHP";
// ref 0x10019154
char aShipexchange_33[13] = "ShipExchange";
// ref 0x10019164
char aEditrighp[10] = "EditRigHP";
// ref 0x10019170
char aShipexchange_34[13] = "ShipExchange";
// ref 0x10019180
char aEdithullrepair[15] = "EditHullRepair";
// ref 0x10019190
char aShipexchange_35[13] = "ShipExchange";
// ref 0x100191a0
char aEditrigrepair[14] = "EditRigRepair";
// ref 0x100191b0
char aShipexchange_36[13] = "ShipExchange";
// ref 0x100191c0
char aEdithullupgrad[16] = "EditHullUpgrade";
// ref 0x100191d0
char aShipexchange_37[13] = "ShipExchange";
// ref 0x100191e0
char aEdithullpercen_0[17] = "EditHullPercent1";
// ref 0x100191f4
char aShipexchange_38[13] = "ShipExchange";
// ref 0x10019204
char aEditrigpercent_0[16] = "EditRigPercent1";
// ref 0x10019214
char aShipexchange_39[13] = "ShipExchange";
// ref 0x10019224
char aEdithullhp1[12] = "EditHullHP1";
// ref 0x10019230
char aShipexchange_40[13] = "ShipExchange";
// ref 0x10019240
char aEditrighp1[11] = "EditRigHP1";
// ref 0x1001924c
char aShipexchange_41[13] = "ShipExchange";
// ref 0x1001925c
char aEdithullrepair_0[16] = "EditHullRepair1";
// ref 0x1001926c
char aShipexchange_42[13] = "ShipExchange";
// ref 0x1001927c
char aEditrigrepair1[15] = "EditRigRepair1";
// ref 0x1001928c
char aShipexchange_43[13] = "ShipExchange";
// ref 0x1001929c
char aEdithullupgrad_0[17] = "EditHullUpgrade1";
// ref 0x100192b0
char aShipexchange_44[13] = "ShipExchange";
// ref 0x100192c0
char aRansackchangeb[24] = "#RansackChangeButClass#";
// ref 0x100192d8
char aRanshipBuybutc[22] = "#RanShip_BuyButClass#";
// ref 0x100192f0
char aRansackGetship[25] = "RanSack_GetShipButSkills";
// ref 0x1001930c
char aRanshipPrizebu[23] = "#RanShip_PrizeButCrew#";
// ref 0x10019324
char aShipspriteRect[16] = "shipsprite_rect";
// ref 0x10019334
char aShipexchange_45[13] = "ShipExchange";
// ref 0x10019344
char aGoodsShipsSLgT[22] = "GOODS\\SHIPS\\%s_lg.tga";
// ref 0x1001935c
char aS_14[3] = "%s";
// ref 0x10019360
char aD_60[3] = "%d";
// ref 0x10019364
char aD_61[3] = "%d";
// ref 0x10019368
char a1f[5] = "%.1f";
// ref 0x10019370
char a1f_0[5] = "%.1f";
// ref 0x10019378
char aD_62[3] = "%d";
// ref 0x1001937c
char aD_63[3] = "%d";
// ref 0x10019380
char aD_64[3] = "%d";
// ref 0x10019384
char aD_65[3] = "%d";
// ref 0x10019388
char aS_15[3] = "%s";
// ref 0x1001938c
char aRanshiphp[12] = "#RanShipHP#";
// ref 0x10019398
char a0f[7] = "%.0f%%";
// ref 0x100193a0
char a0f_0[7] = "%.0f%%";
// ref 0x100193a8
char aDDS[11] = "(%d/%d %s)";
// ref 0x100193b4
char aDDS_0[11] = "(%d/%d %s)";
// ref 0x100193c0
char aSHullrepair0[14] = "s_HullRepair0";
// ref 0x100193d0
char aShipexchange_46[13] = "ShipExchange";
// ref 0x100193e0
char aSHullrepair1[14] = "s_HullRepair1";
// ref 0x100193f0
char aShipexchange_47[13] = "ShipExchange";
// ref 0x10019400
char aSRigrepair0[13] = "s_RigRepair0";
// ref 0x10019410
char aShipexchange_48[13] = "ShipExchange";
// ref 0x10019420
char aSRigrepair1[13] = "s_RigRepair1";
// ref 0x10019430
char aShipexchange_49[13] = "ShipExchange";
// ref 0x10019440
char asc_10019440[2] = "l";
// ref 0x10019444
char aNavigator[10] = "navigator";
// ref 0x10019450
char aS_1[2] = "s";
// ref 0x10019454
char aLl[3] = "ll";
// ref 0x10019458
char aCameraFollow[14] = "camera_follow";
// ref 0x10019468
char aLl_0[3] = "ll";
// ref 0x1001946c
char aCameraFollow_0[14] = "camera_follow";
// ref 0x1001947c
char aSquadControl_0[14] = "squad_control";
// ref 0x1001948c
char aSquadControl[14] = "squad_control";
// ref 0x1001949c
char aAbcd_1[5] = "ABCD";
// ref 0x100194a4
char aS_2[3] = "%s";
// ref 0x100194a8
char aBackground_1[11] = "background";
// ref 0x100194b4
char aTransfer_1[9] = "Transfer";
// ref 0x100194c0
char aTitle0_0[7] = "title0";
// ref 0x100194c8
char aTransfer_2[9] = "Transfer";
// ref 0x100194d4
char aTitleD_0[8] = "title%d";
// ref 0x100194dc
char aTransfer_3[9] = "Transfer";
// ref 0x100194e8
char aLbWonboard[12] = "lb_WOnboard";
// ref 0x100194f4
char aTransfer_4[9] = "Transfer";
// ref 0x10019500
char aLbWallowed[12] = "lb_WAllowed";
// ref 0x1001950c
char aTransfer_5[9] = "Transfer";
// ref 0x10019518
char aLbExit_0[8] = "lb_Exit";
// ref 0x10019520
char aTransfer_6[9] = "Transfer";
// ref 0x1001952c
char aLbLeft[8] = "lb_Left";
// ref 0x10019534
char aTransfer_7[9] = "Transfer";
// ref 0x10019540
char aLbRight[9] = "lb_Right";
// ref 0x1001954c
char aTransfer_8[9] = "Transfer";
// ref 0x10019558
char aLbShips[9] = "lb_Ships";
// ref 0x10019564
char aTransfer_9[9] = "Transfer";
// ref 0x10019570
char aLbLoadall[11] = "lb_LoadAll";
// ref 0x1001957c
char aTransfer_10[9] = "Transfer";
// ref 0x10019588
char aLbTovarup[11] = "lb_TovarUp";
// ref 0x10019594
char aTransfer_11[9] = "Transfer";
// ref 0x100195a0
char aLbTovardown[13] = "lb_TovarDown";
// ref 0x100195b0
char aTransfer_12[9] = "Transfer";
// ref 0x100195bc
char aLbTovarup1[12] = "lb_TovarUp1";
// ref 0x100195c8
char aTransfer_13[9] = "Transfer";
// ref 0x100195d4
char aLbTovardown1[14] = "lb_TovarDown1";
// ref 0x100195e4
char aTransfer_14[9] = "Transfer";
// ref 0x100195f0
char aEditdesc_0[9] = "EditDesc";
// ref 0x100195fc
char aTransfer_15[9] = "Transfer";
// ref 0x10019608
char aEditchars[10] = "EditChars";
// ref 0x10019614
char aTransfer_16[9] = "Transfer";
// ref 0x10019620
char aEditourmoney[13] = "EditOurMoney";
// ref 0x10019630
char aTransfer_17[9] = "Transfer";
// ref 0x1001963c
char aEditourweight[14] = "EditOurWeight";
// ref 0x1001964c
char aTransfer_18[9] = "Transfer";
// ref 0x10019658
char aEditourcapacit[16] = "EditOurCapacity";
// ref 0x10019668
char aTransfer_19[9] = "Transfer";
// ref 0x10019674
char aEditenemyweigh[16] = "EditEnemyWeight";
// ref 0x10019684
char aTransfer_20[9] = "Transfer";
// ref 0x10019690
char aEditenemycapac[18] = "EditEnemyCapacity";
// ref 0x100196a4
char aTransfer_21[9] = "Transfer";
// ref 0x100196b0
char aRamka_0[6] = "ramka";
// ref 0x100196b8
char aTransfer_22[9] = "Transfer";
// ref 0x100196c4
char aRamkaTavern[13] = "ramka_tavern";
// ref 0x100196d4
char aTransfer_23[9] = "Transfer";
// ref 0x100196e0
char aRamkaShip[11] = "ramka_ship";
// ref 0x100196ec
char aTransfer_24[9] = "Transfer";
// ref 0x100196f8
char aRectTovar[11] = "rect_tovar";
// ref 0x10019704
char aTransfer_25[9] = "Transfer";
// ref 0x10019710
char aEditshiptovars[15] = "EditShipTovars";
// ref 0x10019720
char aTransfer_26[9] = "Transfer";
// ref 0x1001972c
char aEditshoptovars[15] = "EditShopTovars";
// ref 0x1001973c
char aTransfer_27[9] = "Transfer";
// ref 0x10019748
char aD_10[3] = "%d";
// ref 0x1001974c
char aPShiptovarname[16] = "p_ShipTovarName";
// ref 0x1001975c
char aTransfer_28[9] = "Transfer";
// ref 0x10019768
char aD_11[3] = "%d";
// ref 0x1001976c
char aPShiptovarname_0[17] = "p_ShipTovarName1";
// ref 0x10019780
char aTransfer_29[9] = "Transfer";
// ref 0x1001978c
char aD_12[3] = "%d";
// ref 0x10019790
char aPShipprice[12] = "p_ShipPrice";
// ref 0x1001979c
char aTransfer_30[9] = "Transfer";
// ref 0x100197a8
char aD_13[3] = "%d";
// ref 0x100197ac
char aPShiponboard[14] = "p_ShipOnBoard";
// ref 0x100197bc
char aTransfer_31[9] = "Transfer";
// ref 0x100197c8
char aD_14[3] = "%d";
// ref 0x100197cc
char aPShopstore[12] = "p_ShopStore";
// ref 0x100197d8
char aTransfer_32[9] = "Transfer";
// ref 0x100197e4
char aD_15[3] = "%d";
// ref 0x100197e8
char aPShopbuyprice[15] = "p_ShopBuyPrice";
// ref 0x100197f8
char aTransfer_33[9] = "Transfer";
// ref 0x10019804
char aD_16[3] = "%d";
// ref 0x10019808
char aPShopbalance[14] = "p_ShopBalance";
// ref 0x10019818
char aTransfer_34[9] = "Transfer";
// ref 0x10019824
char aRansackmoneyfo[20] = "#RansackMoneyFound#";
// ref 0x10019838
char aRansackitemfou[19] = "#RansackItemFound#";
// ref 0x1001984c
char aRansackmoreite[23] = "#RansackMoreItemFound#";
// ref 0x10019864
char FileName[26] = "RESOURCE\\WORLDS\\goods.idf";
// ref 0x10019880
char aResourceWorlds_0[30] = "RESOURCE\\WORLDS\\islands_x.idf";
// ref 0x100198a0
char aName[5] = "name";
// ref 0x100198a8
char aType_1[5] = "type";
// ref 0x100198b0
char aName_0[5] = "name";
// ref 0x100198b8
char aFilename[9] = "filename";
// ref 0x100198c4
char aResourceTextsS_1[37] = "RESOURCE\\TEXTS\\%s\\GOODS\\GOODS\\%s.txt";
// ref 0x100198ec
char aGoodsGoodsS64T[21] = "GOODS\\GOODS\\%s64.tga";
// ref 0x10019904
char aD_17[3] = "%d";
// ref 0x10019908
char aClass[6] = "class";
// ref 0x10019910
char aResourceTextsS_2[37] = "RESOURCE\\TEXTS\\%s\\GOODS\\GOODS\\%s.nme";
// ref 0x10019938
char aD_18[3] = "%d";
// ref 0x1001993c
char aPrice[6] = "price";
// ref 0x10019944
char aD_19[3] = "%d";
// ref 0x10019948
char aType_2[5] = "type";
// ref 0x10019950
char aDDDDD_0[15] = "%d,%d,%d,%d,%d";
// ref 0x10019960
char aParams[7] = "params";
// ref 0x10019968
char aD_20[3] = "%d";
// ref 0x1001996c
char aWeight[7] = "weight";
// ref 0x10019974
char aScrollTovar[13] = "scroll_tovar";
// ref 0x10019984
char aTransfer_35[9] = "Transfer";
// ref 0x10019990
char aEditshipname[13] = "EditShipName";
// ref 0x100199a0
char aTransfer_36[9] = "Transfer";
// ref 0x100199ac
char aEditshopname[13] = "EditShopName";
// ref 0x100199bc
char aTransfer_37[9] = "Transfer";
// ref 0x100199c8
char aEditshipsname[14] = "EditShipSName";
// ref 0x100199d8
char aTransfer_38[9] = "Transfer";
// ref 0x100199e4
char aEditshopsname[14] = "EditShopSName";
// ref 0x100199f4
char aTransfer_39[9] = "Transfer";
// ref 0x10019a00
char aRect0[7] = "rect_0";
// ref 0x10019a08
char aTransfer_40[9] = "Transfer";
// ref 0x10019a14
char aRect1[7] = "rect_1";
// ref 0x10019a1c
char aTransfer_41[9] = "Transfer";
// ref 0x10019a28
char aTD[5] = "t_%d";
// ref 0x10019a30
char aTransfer_42[9] = "Transfer";
// ref 0x10019a3c
char aResourceTextsS_4[37] = "RESOURCE\\TEXTS\\%s\\GOODS\\SHIPS\\%s.nme";
// ref 0x10019a64
char aResourceTextsS_5[37] = "RESOURCE\\TEXTS\\%s\\GOODS\\SHIPS\\%s.nme";
// ref 0x10019a94
char aWicked_0[7] = "WICKED";
// ref 0x10019a9c
char aD_66[3] = "%d";
// ref 0x10019aa0
char aD_67[3] = "%d";
// ref 0x10019aa4
char a012345[7] = "012345";
// ref 0x10019aac
char aD_21[3] = "%d";
// ref 0x10019ab0
char aD_22[3] = "%d";
// ref 0x10019ab4
char aWicked[7] = "WICKED";
// ref 0x10019abc
char aD_23[3] = "%d";
// ref 0x10019ac0
char aD_24[3] = "%d";
// ref 0x10019ac4
char aAbcd_2[5] = "ABCD";
// ref 0x10019acc
char aS_4[3] = "%s";
// ref 0x10019ad0
char aAbcd_3[5] = "ABCD";
// ref 0x10019ad8
char aS_5[3] = "%s";
// ref 0x10019adc
char aAbcd_4[5] = "ABCD";
// ref 0x10019ae4
char aS_6[3] = "%s";
// ref 0x10019ae8
char aClick[6] = "click";
// ref 0x10019af0
char aAbcd_0[5] = "ABCD";
// ref 0x10019af8
char asc_10019AF8[17] = ".,;:\"'()^%$!?<>&";
// ref 0x10019b0c
char aD_25[3] = "%d";
// ref 0x10019b14
char aResourceTextsS_3[36] = "RESOURCE\\TEXTS\\%s\\INI\\interface.ini";
// ref 0x10019b38
char asc_10019B38[2] = "#";
// ref 0x10019b40
char AppName[5] = "main";
// ref 0x10019b48
char asc_10019B48[2] = "#";
// ref 0x10019b4c
char aS_16[5] = "#%s#";
// ref 0x10019b54
char aS_3[5] = "#%s#";
// ref 0x10019b5c
char asc_10019B5C[2] = "@";
// ref 0x10019b84
char aDDDD[12] = "%d,%d,%d,%d";
// ref 0x10019b90
char aDDDDS[15] = "%d,%d,%d,%d,%s";
// ref 0x10019ba0
char aDD_4[6] = "%d,%d";
// ref 0x10019ba8
char aD_78[3] = "%d";
// ref 0x10019bac
char aErrorNewfontAp[39] = "ERROR: Newfont - API || API2D == NULL\n";
// ref 0x10019bd4
char aResourceIni[14] = "RESOURCE\\INI\\";
// ref 0x10019be4
char aFontsIni[10] = "fonts.ini";
// ref 0x10019bf0
char aFDDS[12] = "%f,%d,%d,%s";
// ref 0x10019bfc
char String2[8] = "seadogs";
// ref 0x10019c34
char aR[2] = "r";
// ref 0x10019c3c
char aSS[5] = "%s%s";
// ref 0x10019c44
char aSS_0[5] = "%s%s";
// ref 0x10019c4c
char Mode[3] = "rb";
// ref 0x10019c50
char aWB[4] = "w+b";
