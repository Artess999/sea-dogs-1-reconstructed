// Module string data for RANSACK (extracted from ref .data layout).
#include "RANSACK.h"
#include "api2d.h"

// ref 0x10018040
char g_strBackground[11] = "background";
// ref 0x1001804c
char g_strMessageBox[11] = "MessageBox";
// ref 0x10018058
char g_strFonRect[9] = "fon_rect";
// ref 0x10018064
char g_strMessageBox_2[11] = "MessageBox";
// ref 0x10018070
char g_strEditText[9] = "EditText";
// ref 0x1001807c
char g_strMessageBox_3[11] = "MessageBox";
// ref 0x10018088
char g_strLbYes[7] = "lb_Yes";
// ref 0x10018090
char g_strMessageBox_4[11] = "MessageBox";
// ref 0x1001809c
char g_strLbOk[6] = "lb_Ok";
// ref 0x100180a4
char g_strMessageBox_5[11] = "MessageBox";
// ref 0x100180b0
char g_strLbNo[6] = "lb_No";
// ref 0x100180b8
char g_strMessageBox_6[11] = "MessageBox";
// ref 0x100180c4
char g_strLbCancel[10] = "lb_Cancel";
// ref 0x100180d0
char g_strMessageBox_7[11] = "MessageBox";
// ref 0x100180dc
char g_strLbRetry[9] = "lb_Retry";
// ref 0x100180e8
char g_strMessageBox_8[11] = "MessageBox";
// ref 0x100180f4
char g_strABCD[5] = "ABCD";
// ref 0x100180fc
char g_strFormatStr[3] = "%s";
// ref 0x10018130
char g_strJanuary[8] = "January";
// ref 0x10018138
char g_strFebruary[9] = "February";
// ref 0x10018144
char g_strMarch[6] = "March";
// ref 0x1001814c
char g_strApril[6] = "April";
// ref 0x10018154
char g_strMay[4] = "May";
// ref 0x10018158
char g_strJune[5] = "June";
// ref 0x10018160
char g_strJuly[5] = "July";
// ref 0x10018168
char g_strAugust[7] = "August";
// ref 0x10018170
char g_strSeptember[10] = "September";
// ref 0x1001817c
char g_strOctober[8] = "October";
// ref 0x10018184
char g_strNovember[9] = "November";
// ref 0x10018190
char g_strDecember[9] = "December";
// ref 0x1001819c
char g_strFormatDate[17] = "%s %d, %d, %d.%d";
// ref 0x100181c0
char g_strButtonSuffixNormal[5] = "-nor";
// ref 0x10018220
char g_strJonhGorynuch[14] = "Jonh Gorynuch";
// ref 0x1001824c
char g_strUpLine[8][16] = {"up-line",      "down-line",     "left-line",      "right-line",
                           "up-left-ugol", "up-right-ugol", "down-left-ugol", "down-right-ugol"};
// ref 0x100182cc
char g_strLeft[7][16] = {"left", "line", "center", "right", "up", "down", "vline"};
// ref 0x1001833c
char g_strMain[5] = "Main";
// ref 0x10018344
char g_strResourceIniRansackIni[25] = "RESOURCE\\INI\\ransack.ini";
// ref 0x10018360
char g_strErrorNotFoundIniRansackIni[34] = "ERROR: Not found INI\\ransack.ini\n";
// ref 0x10018384
char g_strPath[5] = "PATH";
// ref 0x1001838c
char g_strCommon[7] = "Common";
// ref 0x10018394
char g_strCursor[7] = "cursor";
// ref 0x1001839c
char g_strCommon_2[7] = "Common";
// ref 0x100183a4
char g_strTrans137Tga[14] = "trans_137.tga";
// ref 0x100183b4
char g_strWhite137Tga[14] = "white_137.tga";
// ref 0x100183c4
char g_strScrollUp[10] = "scroll_up";
// ref 0x100183d0
char g_strCommon_3[7] = "Common";
// ref 0x100183d8
char g_strNorTga[9] = "-nor.tga";
// ref 0x100183e4
char g_strHiTga[8] = "-hi.tga";
// ref 0x100183ec
char g_strDownTga[10] = "-down.tga";
// ref 0x100183f8
char g_strScrollDown[12] = "scroll_down";
// ref 0x10018404
char g_strCommon_4[7] = "Common";
// ref 0x1001840c
char g_strNorTga_2[9] = "-nor.tga";
// ref 0x10018418
char g_strHiTga_2[8] = "-hi.tga";
// ref 0x10018420
char g_strDownTga_2[10] = "-down.tga";
// ref 0x1001842c
char g_strScrollPolzunD[16] = "scroll_polzun%d";
// ref 0x1001843c
char g_strCommon_5[7] = "Common";
// ref 0x10018444
char g_strFramesSTga[16] = "frames\\%s%d.tga";
// ref 0x10018454
char g_strFramesDecorSTga[22] = "frames\\decor\\%s%d.tga";
// ref 0x1001846c
char g_strFormatInt4[12] = "%d,%d,%d,%d";
// ref 0x10018478
char g_strFormatInt5[15] = "%d,%d,%d,%d,%d";
// ref 0x10018488
char g_strLl[3] = "ll";
// ref 0x1001848c
char g_strXo[4] = "xo:";
// ref 0x10018490
char g_strComma[2] = ",";
// ref 0x10018494
char g_strFormatInt[3] = "%d";
// ref 0x10018498
char g_strYo[4] = "yo:";
// ref 0x1001849c
char g_strComma_2[2] = ",";
// ref 0x100184a0
char g_strFormatInt_2[3] = "%d";
// ref 0x100184a4
char g_strXl[4] = "xl:";
// ref 0x100184a8
char g_strComma_3[2] = ",";
// ref 0x100184ac
char g_strFormatInt_3[3] = "%d";
// ref 0x100184b0
char g_strYl[4] = "yl:";
// ref 0x100184b4
char g_strComma_4[2] = ",";
// ref 0x100184b8
char g_strFormatInt_4[3] = "%d";
// ref 0x100184bc
char g_strXr[4] = "xr:";
// ref 0x100184c0
char g_strComma_5[2] = ",";
// ref 0x100184c4
char g_strFormatInt_5[3] = "%d";
// ref 0x100184c8
char g_strYr[4] = "yr:";
// ref 0x100184cc
char g_strComma_6[2] = ",";
// ref 0x100184d0
char g_strFormatInt_6[3] = "%d";
// ref 0x100184d4
char g_strFont[7] = "font:\"";
// ref 0x100184dc
char g_strComma_7[2] = ",";
// ref 0x100184e0
char g_strFormatInt2[6] = "%d,%d";
// ref 0x100184e8
char g_strFile[7] = "file:\"";
// ref 0x100184f0
char g_strQuote[2] = "\"";
// ref 0x100184f4
char g_strRgb[6] = "rgb:\"";
// ref 0x100184fc
char g_strFormatInt3[9] = "%d,%d,%d";
// ref 0x10018508
char g_strTxt[6] = "txt:\"";
// ref 0x10018510
char g_strQuote_2[2] = "\"";
// ref 0x10018514
char g_strRun[6] = "run:\"";
// ref 0x1001851c
char g_strQuote_3[2] = "\"";
// ref 0x10018520
char g_strRgbfont[10] = "rgbfont:\"";
// ref 0x1001852c
char g_strFormatInt3_2[9] = "%d,%d,%d";
// ref 0x10018538
char g_strFont_2[7] = "font:\"";
// ref 0x10018540
char g_strComma_8[2] = ",";
// ref 0x10018544
char g_strFormatInt2_2[6] = "%d,%d";
// ref 0x1001854c
char g_strType[6] = "type:";
// ref 0x10018554
char g_strComma_9[2] = ",";
// ref 0x10018558
char g_strFormatInt_7[3] = "%d";
// ref 0x1001855c
char g_strShadow[8] = "shadow:";
// ref 0x10018564
char g_strComma_10[2] = ",";
// ref 0x10018568
char g_strFormatInt_8[3] = "%d";
// ref 0x1001856c
char g_strDx[4] = "dx:";
// ref 0x10018570
char g_strQuote_4[2] = "\"";
// ref 0x10018574
char g_strFormatInt_9[3] = "%d";
// ref 0x10018578
char g_strDy[4] = "dy:";
// ref 0x1001857c
char g_strQuote_5[2] = "\"";
// ref 0x10018580
char g_strFormatInt_10[3] = "%d";
// ref 0x10018584
char g_strRgb_2[6] = "rgb:\"";
// ref 0x1001858c
char g_strFormatInt3_3[9] = "%d,%d,%d";
// ref 0x10018598
char g_strRgb1[7] = "rgb1:\"";
// ref 0x100185a0
char g_strFormatInt3_4[9] = "%d,%d,%d";
// ref 0x100185ac
char g_strFont_3[7] = "font:\"";
// ref 0x100185b4
char g_strComma_11[2] = ",";
// ref 0x100185b8
char g_strFormatInt2_3[6] = "%d,%d";
// ref 0x100185c0
char g_strTxt_2[6] = "txt:\"";
// ref 0x100185c8
char g_strQuote_6[2] = "\"";
// ref 0x100185cc
char g_strDx_2[4] = "dx:";
// ref 0x100185d0
char g_strQuote_7[2] = "\"";
// ref 0x100185d4
char g_strFormatInt_11[3] = "%d";
// ref 0x100185d8
char g_strDy_2[4] = "dy:";
// ref 0x100185dc
char g_strQuote_8[2] = "\"";
// ref 0x100185e0
char g_strFormatInt_12[3] = "%d";
// ref 0x100185e4
char g_strXo_2[4] = "xo:";
// ref 0x100185e8
char g_strYo_2[4] = "yo:";
// ref 0x100185ec
char g_strXl_2[4] = "xl:";
// ref 0x100185f0
char g_strYl_2[4] = "yl:";
// ref 0x100185f4
char g_strXr_2[4] = "xr:";
// ref 0x100185f8
char g_strYr_2[4] = "yr:";
// ref 0x100185fc
char g_strRgb_3[6] = "rgb:\"";
// ref 0x10018604
char g_strFormatInt3_5[9] = "%d,%d,%d";
// ref 0x10018610
char g_strRgbfont_2[10] = "rgbfont:\"";
// ref 0x1001861c
char g_strFormatInt3_6[9] = "%d,%d,%d";
// ref 0x10018628
char g_strFormatInt_13[3] = "%d";
// ref 0x1001862c
char g_strFormatInt_14[3] = "%d";
// ref 0x10018630
char g_strFont_4[7] = "font:\"";
// ref 0x10018638
char g_strComma_12[2] = ",";
// ref 0x1001863c
char g_strFormatInt2_4[6] = "%d,%d";
// ref 0x10018644
char g_strFile_2[7] = "file:\"";
// ref 0x1001864c
char g_strQuote_9[2] = "\"";
// ref 0x10018650
char g_strFormatStrStrTga[9] = "%s%s.tga";
// ref 0x1001865c
char g_strType_2[6] = "type:";
// ref 0x10018664
char g_strComma_13[2] = ",";
// ref 0x10018668
char g_strFormatInt_15[3] = "%d";
// ref 0x1001866c
char g_strTxt1[7] = "txt1:\"";
// ref 0x10018674
char g_strQuote_10[2] = "\"";
// ref 0x10018678
char g_strTxt_3[6] = "txt:\"";
// ref 0x10018680
char g_strQuote_11[2] = "\"";
// ref 0x10018684
char g_strFormatASA[5] = "A%sA";
// ref 0x1001868c
char g_strFormatStr_2[3] = "%s";
// ref 0x10018690
char g_strDx_3[4] = "dx:";
// ref 0x10018694
char g_strFormatInt_16[3] = "%d";
// ref 0x10018698
char g_strDy_3[4] = "dy:";
// ref 0x1001869c
char g_strFormatInt_17[3] = "%d";
// ref 0x100186a0
char g_strRun_2[6] = "run:\"";
// ref 0x100186a8
char g_strQuote_12[2] = "\"";
// ref 0x100186ac
char g_strRgbn[7] = "rgbn:\"";
// ref 0x100186b4
char g_strFormatInt3_7[9] = "%d,%d,%d";
// ref 0x100186c0
char g_strRgba[7] = "rgba:\"";
// ref 0x100186c8
char g_strFormatInt3_8[9] = "%d,%d,%d";
// ref 0x100186d4
char g_strRgbd[7] = "rgbd:\"";
// ref 0x100186dc
char g_strFormatInt3_9[9] = "%d,%d,%d";
// ref 0x100186e8
char g_strRgbi[7] = "rgbi:\"";
// ref 0x100186f0
char g_strFormatInt3_10[9] = "%d,%d,%d";
// ref 0x100186fc
char g_strRgbfont_3[10] = "rgbfont:\"";
// ref 0x10018708
char g_strFormatInt3_11[9] = "%d,%d,%d";
// ref 0x10018714
char g_strFormatStr_3[3] = "%s";
// ref 0x10018718
char g_strFormatStr_4[3] = "%s";
// ref 0x1001871c
char g_strFormatInt4_2[12] = "%d,%d,%d,%d";
// ref 0x10018728
char g_strFormatInt3_12[9] = "%d,%d,%d";
// ref 0x10018734
char g_strResourceWorldsShipsIdf[26] = "RESOURCE\\WORLDS\\ships.idf";
// ref 0x10018750
char g_strClass[6] = "class";
// ref 0x10018758
char g_strFormatInt_18[3] = "%d";
// ref 0x1001875c
char g_strClass_2[6] = "class";
// ref 0x10018764
char g_strFormatInt_19[3] = "%d";
// ref 0x10018768
char g_strName[5] = "name";
// ref 0x10018770
char g_strType_3[5] = "type";
// ref 0x10018778
char g_strFormatInt_20[3] = "%d";
// ref 0x1001877c
char g_strCapacity[9] = "capacity";
// ref 0x10018788
char g_strFormatInt_21[3] = "%d";
// ref 0x1001878c
char g_strMaxcrew[8] = "maxcrew";
// ref 0x10018794
char g_strFormatInt_22[3] = "%d";
// ref 0x10018798
char g_strMincrew[8] = "mincrew";
// ref 0x100187a0
char g_strFormatInt_23[3] = "%d";
// ref 0x100187a4
char g_strLength[7] = "length";
// ref 0x100187b0
char g_strSpeedrate[10] = "speedrate";
// ref 0x100187c0
char g_strTurnrate[9] = "turnrate";
// ref 0x100187cc
char g_strFormatInt_24[3] = "%d";
// ref 0x100187d0
char g_strHitpoint[9] = "hitpoint";
// ref 0x100187dc
char g_strFormatInt2_5[6] = "%d,%d";
// ref 0x100187e4
char g_strDraft[6] = "draft";
// ref 0x100187ec
char g_strFormatInt_25[3] = "%d";
// ref 0x100187f0
char g_strDamagemin[10] = "damagemin";
// ref 0x100187fc
char g_strFormatInt3_13[9] = "%d,%d,%d";
// ref 0x10018808
char g_strCannonback[11] = "cannonback";
// ref 0x10018814
char g_strFormatInt_26[3] = "%d";
// ref 0x10018818
char g_strCannonforward[14] = "cannonforward";
// ref 0x10018828
char g_strFormatInt_27[3] = "%d";
// ref 0x1001882c
char g_strCannonstotal[13] = "cannonstotal";
// ref 0x1001883c
char g_strFormatInt_28[3] = "%d";
// ref 0x10018840
char g_strBuyprice[9] = "buyprice";
// ref 0x1001884c
char g_strFormatInt_29[3] = "%d";
// ref 0x10018850
char g_strSellprice[10] = "sellprice";
// ref 0x1001885c
char g_strFormatInt_30[3] = "%d";
// ref 0x10018860
char g_strWeaponType[12] = "weapon_type";
// ref 0x1001886c
char g_strFormatInt3_14[9] = "%d,%d,%d";
// ref 0x10018878
char g_strDeckcannons[12] = "deckcannons";
// ref 0x10018884
char g_strFilename[9] = "filename";
// ref 0x10018890
char g_strResourceWorldsCannonsIdf[28] = "RESOURCE\\WORLDS\\cannons.idf";
// ref 0x100188ac
char g_strName_2[5] = "name";
// ref 0x100188b4
char g_strFilename_2[9] = "filename";
// ref 0x100188c0
char g_strFormatInt_31[3] = "%d";
// ref 0x100188c4
char g_strFirerange[10] = "firerange";
// ref 0x100188d4
char g_strDamage[7] = "damage";
// ref 0x100188dc
char g_strFormatInt_32[3] = "%d";
// ref 0x100188e0
char g_strReloadtime[11] = "reloadtime";
// ref 0x100188ec
char g_strFormatInt_33[3] = "%d";
// ref 0x100188f0
char g_strWeight[7] = "weight";
// ref 0x100188f8
char g_strFormatInt_34[3] = "%d";
// ref 0x100188fc
char g_strPrice[6] = "price";
// ref 0x10018904
char g_strFormatInt5_2[15] = "%d,%d,%d,%d,%d";
// ref 0x10018914
char g_strParams[7] = "params";
// ref 0x1001891c
char g_strFilename_3[9] = "filename";
// ref 0x10018928
char g_strResourceWorldsShellsIdf[27] = "RESOURCE\\WORLDS\\shells.idf";
// ref 0x10018944
char g_strShelltypes[11] = "shelltypes";
// ref 0x10018950
char g_strFormatInt_35[3] = "%d";
// ref 0x10018954
char g_strClass_3[6] = "class";
// ref 0x1001895c
char g_strShellD[8] = "shell%d";
// ref 0x10018964
char g_strFormatInt_36[3] = "%d";
// ref 0x10018968
char g_strHull[5] = "hull";
// ref 0x10018970
char g_strFormatInt_37[3] = "%d";
// ref 0x10018974
char g_strRigging[8] = "rigging";
// ref 0x1001897c
char g_strFormatInt_38[3] = "%d";
// ref 0x10018980
char g_strCrew[5] = "crew";
// ref 0x10018988
char g_strFormatInt_39[3] = "%d";
// ref 0x1001898c
char g_strWeight_2[7] = "weight";
// ref 0x10018994
char g_strFormatInt_40[3] = "%d";
// ref 0x10018998
char g_strBuy[4] = "buy";
// ref 0x1001899c
char g_strFormatInt_41[3] = "%d";
// ref 0x100189a0
char g_strSell[5] = "sell";
// ref 0x100189a8
char g_strFormatInt_42[3] = "%d";
// ref 0x100189ac
char g_strRangeadjust[12] = "rangeadjust";
// ref 0x100189b8
char g_strFilename_4[9] = "filename";
// ref 0x100189c4
char g_strResourceWorldsNationsIdf[28] = "RESOURCE\\WORLDS\\nations.idf";
// ref 0x100189e0
char g_strName_3[5] = "name";
// ref 0x100189e8
char g_strFilename_5[9] = "filename";
// ref 0x100189f4
char g_strText[5] = "text";
// ref 0x100189fc
char g_strMusic[6] = "music";
// ref 0x10018a04
char g_strResourceWorldsCrewIdf[25] = "RESOURCE\\WORLDS\\crew.idf";
// ref 0x10018a20
char g_strCrewtypes[10] = "crewtypes";
// ref 0x10018a2c
char g_strFormatInt_43[3] = "%d";
// ref 0x10018a30
char g_strClass_4[6] = "class";
// ref 0x10018a38
char g_strCrewD[7] = "crew%d";
// ref 0x10018a40
char g_strFormatInt_44[3] = "%d";
// ref 0x10018a44
char g_strBuy_2[4] = "buy";
// ref 0x10018a48
char g_strResourceWorldsOfficerIdf[28] = "RESOURCE\\WORLDS\\officer.idf";
// ref 0x10018a64
char g_strName_4[5] = "name";
// ref 0x10018a6c
char g_strFormatInt_45[3] = "%d";
// ref 0x10018a70
char g_strClass_5[6] = "class";
// ref 0x10018a78
char g_strFormatInt_46[3] = "%d";
// ref 0x10018a7c
char g_strShipclass[10] = "shipclass";
// ref 0x10018a88
char g_strFormatInt_47[3] = "%d";
// ref 0x10018a8c
char g_strGradation[10] = "gradation";
// ref 0x10018a98
char g_strFormatInt_48[3] = "%d";
// ref 0x10018a9c
char g_strMin[4] = "min";
// ref 0x10018aa0
char g_strFormatInt_49[3] = "%d";
// ref 0x10018aa4
char g_strMax[4] = "max";
// ref 0x10018aa8
char g_strFormatInt_50[3] = "%d";
// ref 0x10018aac
char g_strSalary[7] = "Salary";
// ref 0x10018ab4
char g_strText_2[5] = "text";
// ref 0x10018abc
char g_strNoExitsText[14] = "no_exits_text";
// ref 0x10018acc
char g_strFormatStr_5[3] = "%s";
// ref 0x10018ad0
char g_strFilename_6[9] = "filename";
// ref 0x10018adc
char g_strZero[2] = "0";
// ref 0x10018ae0
char g_strResourceWorldsItemsIdf[26] = "RESOURCE\\WORLDS\\items.idf";
// ref 0x10018afc
char g_strName_5[5] = "name";
// ref 0x10018b04
char g_strFilename_7[9] = "filename";
// ref 0x10018b10
char g_strFormatStr_6[3] = "%s";
// ref 0x10018b14
char g_strDescription[12] = "description";
// ref 0x10018b20
char g_strFormatStr_7[3] = "%s";
// ref 0x10018b24
char g_strResourceWorldsSkillsIdf[27] = "RESOURCE\\WORLDS\\skills.idf";
// ref 0x10018b40
char g_strName_6[5] = "name";
// ref 0x10018b48
char g_strFormatStr_8[3] = "%s";
// ref 0x10018b4c
char g_strFilename_8[9] = "filename";
// ref 0x10018b58
char g_strFormatInt_51[3] = "%d";
// ref 0x10018b5c
char g_strUpgradePerPoint[18] = "upgrade_per_point";
// ref 0x10018b70
char g_strFormatInt_52[3] = "%d";
// ref 0x10018b74
char g_strMinValue[10] = "min_value";
// ref 0x10018b80
char g_strFormatInt_53[3] = "%d";
// ref 0x10018b84
char g_strMaxValue[10] = "max_value";
// ref 0x10018b90
char g_strFormatStr_9[3] = "%s";
// ref 0x10018b94
char g_strText_3[5] = "text";
// ref 0x10018b9c
char g_strResourceWorldsIslandsXIdf[30] = "RESOURCE\\WORLDS\\islands_x.idf";
// ref 0x10018bbc
char g_strName_7[5] = "name";
// ref 0x10018bc4
char g_strClass_6[6] = "class";
// ref 0x10018bcc
char g_strFormatInt_54[3] = "%d";
// ref 0x10018bd0
char g_strMapCell[9] = "map_cell";
// ref 0x10018bdc
char g_strFormatInt3_15[9] = "%d,%d,%d";
// ref 0x10018be8
char g_strType_4[5] = "type";
// ref 0x10018bf0
char g_strTradeName[11] = "trade_name";
// ref 0x10018bfc
char g_strTown[5] = "town";
// ref 0x10018c04
char g_strFormatInt_55[3] = "%d";
// ref 0x10018c08
char g_strNation[7] = "nation";
// ref 0x10018c10
char g_strErrorCheckShipsIdf[24] = "ERROR: Check ships.idf\n";
// ref 0x10018c28
char g_strErrorCheckCannonsIdf[26] = "ERROR: Check cannons.idf\n";
// ref 0x10018c44
char g_strErrorCheckNationsIdf[26] = "ERROR: Check Nations.idf\n";
// ref 0x10018c60
char g_strErrorCheckOfficersIdf[27] = "ERROR: Check officers.idf\n";
// ref 0x10018c7c
char g_strErrorCheckItemsIdf[24] = "ERROR: Check items.idf\n";
// ref 0x10018c94
char g_strErrorCheckSkillsIdf[25] = "ERROR: Check skills.idf\n";
// ref 0x10018cb0
char g_strErrorCheckIslandsXIdf[28] = "ERROR: Check islands_x.idf\n";
// ref 0x10018cd0
char g_strBackground_2[11] = "background";
// ref 0x10018cdc
char g_strShipExchange[13] = "ShipExchange";
// ref 0x10018cec
char g_strEditHelp[9] = "EditHelp";
// ref 0x10018cf8
char g_strCommon_6[7] = "Common";
// ref 0x10018d00
char g_strLbExit[8] = "lb_Exit";
// ref 0x10018d08
char g_strTransfer[9] = "Transfer";
// ref 0x10018d14
char g_strLbGoods[9] = "lb_Goods";
// ref 0x10018d20
char g_strTransfer_2[9] = "Transfer";
// ref 0x10018d2c
char g_strLbChangeShip[14] = "lb_ChangeShip";
// ref 0x10018d3c
char g_strShipExchange_2[13] = "ShipExchange";
// ref 0x10018d4c
char g_strTitle0[7] = "title0";
// ref 0x10018d54
char g_strShipExchange_3[13] = "ShipExchange";
// ref 0x10018d64
char g_strVignetteMain[14] = "vignette_main";
// ref 0x10018d74
char g_strCommon_7[7] = "Common";
// ref 0x10018d7c
char g_strVignette0[10] = "vignette0";
// ref 0x10018d88
char g_strShipExchange_4[13] = "ShipExchange";
// ref 0x10018d98
char g_strVignette1[10] = "vignette1";
// ref 0x10018da4
char g_strShipExchange_5[13] = "ShipExchange";
// ref 0x10018db4
char g_strVignetteDesc[14] = "vignette_desc";
// ref 0x10018dc4
char g_strCommon_8[7] = "Common";
// ref 0x10018dcc
char g_strTitleD[8] = "title%d";
// ref 0x10018dd4
char g_strShipExchange_6[13] = "ShipExchange";
// ref 0x10018de4
char g_strLbCurrentShip[15] = "lb_CurrentShip";
// ref 0x10018df4
char g_strShipExchange_7[13] = "ShipExchange";
// ref 0x10018e04
char g_strLbTargetShip[14] = "lb_TargetShip";
// ref 0x10018e14
char g_strShipExchange_8[13] = "ShipExchange";
// ref 0x10018e24
char g_strLbTakePrize[13] = "lb_TakePrize";
// ref 0x10018e34
char g_strShipExchange_9[13] = "ShipExchange";
// ref 0x10018e44
char g_strLbDescUp[10] = "lb_DescUp";
// ref 0x10018e50
char g_strShipExchange_10[13] = "ShipExchange";
// ref 0x10018e60
char g_strLbDescDown[12] = "lb_DescDown";
// ref 0x10018e6c
char g_strShipExchange_11[13] = "ShipExchange";
// ref 0x10018e7c
char g_strEditCenterSType[16] = "EditCenterSType";
// ref 0x10018e8c
char g_strShipExchange_12[13] = "ShipExchange";
// ref 0x10018e9c
char g_strEditCenterSName[16] = "EditCenterSName";
// ref 0x10018eac
char g_strShipExchange_13[13] = "ShipExchange";
// ref 0x10018ebc
char g_strRamka[6] = "ramka";
// ref 0x10018ec4
char g_strShipExchange_14[13] = "ShipExchange";
// ref 0x10018ed4
char g_strEditChar[9] = "EditChar";
// ref 0x10018ee0
char g_strShipExchange_15[13] = "ShipExchange";
// ref 0x10018ef0
char g_strEditDesc[9] = "EditDesc";
// ref 0x10018efc
char g_strShipExchange_16[13] = "ShipExchange";
// ref 0x10018f0c
char g_strSShipD[9] = "s_ship%d";
// ref 0x10018f18
char g_strShipExchange_17[13] = "ShipExchange";
// ref 0x10018f28
char g_strSRect[7] = "s_rect";
// ref 0x10018f30
char g_strShipExchange_18[13] = "ShipExchange";
// ref 0x10018f40
char g_strSType[7] = "s_type";
// ref 0x10018f48
char g_strShipExchange_19[13] = "ShipExchange";
// ref 0x10018f58
char g_strSClass[8] = "s_class";
// ref 0x10018f60
char g_strShipExchange_20[13] = "ShipExchange";
// ref 0x10018f70
char g_strSHitpoints[12] = "s_hitpoints";
// ref 0x10018f7c
char g_strShipExchange_21[13] = "ShipExchange";
// ref 0x10018f8c
char g_strSSpeedrate[12] = "s_speedrate";
// ref 0x10018f98
char g_strShipExchange_22[13] = "ShipExchange";
// ref 0x10018fa8
char g_strSTurnrate[11] = "s_turnrate";
// ref 0x10018fb4
char g_strShipExchange_23[13] = "ShipExchange";
// ref 0x10018fc4
char g_strSMaxcrew[10] = "s_maxcrew";
// ref 0x10018fd0
char g_strShipExchange_24[13] = "ShipExchange";
// ref 0x10018fe0
char g_strSMincrew[10] = "s_mincrew";
// ref 0x10018fec
char g_strShipExchange_25[13] = "ShipExchange";
// ref 0x10018ffc
char g_strSCapacity[11] = "s_capacity";
// ref 0x10019008
char g_strShipExchange_26[13] = "ShipExchange";
// ref 0x10019018
char g_strSGunports[11] = "s_gunports";
// ref 0x10019024
char g_strShipExchange_27[13] = "ShipExchange";
// ref 0x10019034
char g_strSWeight[9] = "s_weight";
// ref 0x10019040
char g_strShipExchange_28[13] = "ShipExchange";
// ref 0x10019050
char g_strSHull[7] = "s_Hull";
// ref 0x10019058
char g_strShipExchange_29[13] = "ShipExchange";
// ref 0x10019068
char g_strSRig[6] = "s_Rig";
// ref 0x10019070
char g_strShipExchange_30[13] = "ShipExchange";
// ref 0x10019080
char g_strSShipTypeName[15] = "s_ShipTypeName";
// ref 0x10019090
char g_strShipExchange_31[13] = "ShipExchange";
// ref 0x100190a0
char g_strTGold[7] = "t_gold";
// ref 0x100190a8
char g_strShipExchange_32[13] = "ShipExchange";
// ref 0x100190b8
char g_strResourceTextsGoodsShipsNme[37] = "resource\\TEXTS\\%s\\GOODS\\SHIPS\\%s.nme";
// ref 0x100190e0
char g_strResourceTextsGoodsShipsTxt[37] = "resource\\TEXTS\\%s\\GOODS\\SHIPS\\%s.txt";
// ref 0x10019108
char g_strEditHullPercent[16] = "EditHullPercent";
// ref 0x10019118
char g_strShipExchange_33[13] = "ShipExchange";
// ref 0x10019128
char g_strEditRigPercent[15] = "EditRigPercent";
// ref 0x10019138
char g_strShipExchange_34[13] = "ShipExchange";
// ref 0x10019148
char g_strEditHullHP[11] = "EditHullHP";
// ref 0x10019154
char g_strShipExchange_35[13] = "ShipExchange";
// ref 0x10019164
char g_strEditRigHP[10] = "EditRigHP";
// ref 0x10019170
char g_strShipExchange_36[13] = "ShipExchange";
// ref 0x10019180
char g_strEditHullRepair[15] = "EditHullRepair";
// ref 0x10019190
char g_strShipExchange_37[13] = "ShipExchange";
// ref 0x100191a0
char g_strEditRigRepair[14] = "EditRigRepair";
// ref 0x100191b0
char g_strShipExchange_38[13] = "ShipExchange";
// ref 0x100191c0
char g_strEditHullUpgrade[16] = "EditHullUpgrade";
// ref 0x100191d0
char g_strShipExchange_39[13] = "ShipExchange";
// ref 0x100191e0
char g_strEditHullPercent1[17] = "EditHullPercent1";
// ref 0x100191f4
char g_strShipExchange_40[13] = "ShipExchange";
// ref 0x10019204
char g_strEditRigPercent1[16] = "EditRigPercent1";
// ref 0x10019214
char g_strShipExchange_41[13] = "ShipExchange";
// ref 0x10019224
char g_strEditHullHP1[12] = "EditHullHP1";
// ref 0x10019230
char g_strShipExchange_42[13] = "ShipExchange";
// ref 0x10019240
char g_strEditRigHP1[11] = "EditRigHP1";
// ref 0x1001924c
char g_strShipExchange_43[13] = "ShipExchange";
// ref 0x1001925c
char g_strEditHullRepair1[16] = "EditHullRepair1";
// ref 0x1001926c
char g_strShipExchange_44[13] = "ShipExchange";
// ref 0x1001927c
char g_strEditRigRepair1[15] = "EditRigRepair1";
// ref 0x1001928c
char g_strShipExchange_45[13] = "ShipExchange";
// ref 0x1001929c
char g_strEditHullUpgrade1[17] = "EditHullUpgrade1";
// ref 0x100192b0
char g_strShipExchange_46[13] = "ShipExchange";
// ref 0x100192c0
char g_strRansackChangeButClass[24] = "#RansackChangeButClass#";
// ref 0x100192d8
char g_strRanShipBuyButClass[22] = "#RanShip_BuyButClass#";
// ref 0x100192f0
char g_strRanSackGetShipButSkills[25] = "RanSack_GetShipButSkills";
// ref 0x1001930c
char g_strRanShipPrizeButCrew[23] = "#RanShip_PrizeButCrew#";
// ref 0x10019324
char g_strShipspriteRect[16] = "shipsprite_rect";
// ref 0x10019334
char g_strShipExchange_47[13] = "ShipExchange";
// ref 0x10019344
char g_strGoodsShipsSLgTga[22] = "GOODS\\SHIPS\\%s_lg.tga";
// ref 0x1001935c
char g_strFormatStr_10[3] = "%s";
// ref 0x10019360
char g_strFormatInt_56[3] = "%d";
// ref 0x10019364
char g_strFormatInt_57[3] = "%d";
// ref 0x10019368
char g_strFormatFloat1[5] = "%.1f";
// ref 0x10019370
char g_strFormatFloat1_2[5] = "%.1f";
// ref 0x10019378
char g_strFormatInt_58[3] = "%d";
// ref 0x1001937c
char g_strFormatInt_59[3] = "%d";
// ref 0x10019380
char g_strFormatInt_60[3] = "%d";
// ref 0x10019384
char g_strFormatInt_61[3] = "%d";
// ref 0x10019388
char g_strFormatStr_11[3] = "%s";
// ref 0x1001938c
char g_strRanShipHp[12] = "#RanShipHP#";
// ref 0x10019398
char g_strFormatFloat0Pct[7] = "%.0f%%";
// ref 0x100193a0
char g_strFormatFloat0Pct_2[7] = "%.0f%%";
// ref 0x100193a8
char g_strFormatParenIntIntStr[11] = "(%d/%d %s)";
// ref 0x100193b4
char g_strFormatParenIntIntStr_2[11] = "(%d/%d %s)";
// ref 0x100193c0
char g_strSHullRepair0[14] = "s_HullRepair0";
// ref 0x100193d0
char g_strShipExchange_48[13] = "ShipExchange";
// ref 0x100193e0
char g_strSHullRepair1[14] = "s_HullRepair1";
// ref 0x100193f0
char g_strShipExchange_49[13] = "ShipExchange";
// ref 0x10019400
char g_strSRigRepair0[13] = "s_RigRepair0";
// ref 0x10019410
char g_strShipExchange_50[13] = "ShipExchange";
// ref 0x10019420
char g_strSRigRepair1[13] = "s_RigRepair1";
// ref 0x10019430
char g_strShipExchange_51[13] = "ShipExchange";
// ref 0x10019440
char g_strL[2] = "l";
// ref 0x10019444
char g_strNavigator[10] = "navigator";
// ref 0x10019450
char g_strS[2] = "s";
// ref 0x10019454
char g_strLl_2[3] = "ll";
// ref 0x10019458
char g_strCameraFollow[14] = "camera_follow";
// ref 0x10019468
char g_strLl_3[3] = "ll";
// ref 0x1001946c
char g_strCameraFollow_2[14] = "camera_follow";
// ref 0x1001947c
char g_strSquadControl[14] = "squad_control";
// ref 0x1001948c
char g_strSquadControl_2[14] = "squad_control";
// ref 0x1001949c
char g_strABCD_2[5] = "ABCD";
// ref 0x100194a4
char g_strFormatStr_12[3] = "%s";
// ref 0x100194a8
char g_strBackground_3[11] = "background";
// ref 0x100194b4
char g_strTransfer_3[9] = "Transfer";
// ref 0x100194c0
char g_strTitle0_2[7] = "title0";
// ref 0x100194c8
char g_strTransfer_4[9] = "Transfer";
// ref 0x100194d4
char g_strTitleD_2[8] = "title%d";
// ref 0x100194dc
char g_strTransfer_5[9] = "Transfer";
// ref 0x100194e8
char g_strLbWOnboard[12] = "lb_WOnboard";
// ref 0x100194f4
char g_strTransfer_6[9] = "Transfer";
// ref 0x10019500
char g_strLbWAllowed[12] = "lb_WAllowed";
// ref 0x1001950c
char g_strTransfer_7[9] = "Transfer";
// ref 0x10019518
char g_strLbExit_2[8] = "lb_Exit";
// ref 0x10019520
char g_strTransfer_8[9] = "Transfer";
// ref 0x1001952c
char g_strLbLeft[8] = "lb_Left";
// ref 0x10019534
char g_strTransfer_9[9] = "Transfer";
// ref 0x10019540
char g_strLbRight[9] = "lb_Right";
// ref 0x1001954c
char g_strTransfer_10[9] = "Transfer";
// ref 0x10019558
char g_strLbShips[9] = "lb_Ships";
// ref 0x10019564
char g_strTransfer_11[9] = "Transfer";
// ref 0x10019570
char g_strLbLoadAll[11] = "lb_LoadAll";
// ref 0x1001957c
char g_strTransfer_12[9] = "Transfer";
// ref 0x10019588
char g_strLbTovarUp[11] = "lb_TovarUp";
// ref 0x10019594
char g_strTransfer_13[9] = "Transfer";
// ref 0x100195a0
char g_strLbTovarDown[13] = "lb_TovarDown";
// ref 0x100195b0
char g_strTransfer_14[9] = "Transfer";
// ref 0x100195bc
char g_strLbTovarUp1[12] = "lb_TovarUp1";
// ref 0x100195c8
char g_strTransfer_15[9] = "Transfer";
// ref 0x100195d4
char g_strLbTovarDown1[14] = "lb_TovarDown1";
// ref 0x100195e4
char g_strTransfer_16[9] = "Transfer";
// ref 0x100195f0
char g_strEditDesc_2[9] = "EditDesc";
// ref 0x100195fc
char g_strTransfer_17[9] = "Transfer";
// ref 0x10019608
char g_strEditChars[10] = "EditChars";
// ref 0x10019614
char g_strTransfer_18[9] = "Transfer";
// ref 0x10019620
char g_strEditOurMoney[13] = "EditOurMoney";
// ref 0x10019630
char g_strTransfer_19[9] = "Transfer";
// ref 0x1001963c
char g_strEditOurWeight[14] = "EditOurWeight";
// ref 0x1001964c
char g_strTransfer_20[9] = "Transfer";
// ref 0x10019658
char g_strEditOurCapacity[16] = "EditOurCapacity";
// ref 0x10019668
char g_strTransfer_21[9] = "Transfer";
// ref 0x10019674
char g_strEditEnemyWeight[16] = "EditEnemyWeight";
// ref 0x10019684
char g_strTransfer_22[9] = "Transfer";
// ref 0x10019690
char g_strEditEnemyCapacity[18] = "EditEnemyCapacity";
// ref 0x100196a4
char g_strTransfer_23[9] = "Transfer";
// ref 0x100196b0
char g_strRamka_2[6] = "ramka";
// ref 0x100196b8
char g_strTransfer_24[9] = "Transfer";
// ref 0x100196c4
char g_strRamkaTavern[13] = "ramka_tavern";
// ref 0x100196d4
char g_strTransfer_25[9] = "Transfer";
// ref 0x100196e0
char g_strRamkaShip[11] = "ramka_ship";
// ref 0x100196ec
char g_strTransfer_26[9] = "Transfer";
// ref 0x100196f8
char g_strRectTovar[11] = "rect_tovar";
// ref 0x10019704
char g_strTransfer_27[9] = "Transfer";
// ref 0x10019710
char g_strEditShipTovars[15] = "EditShipTovars";
// ref 0x10019720
char g_strTransfer_28[9] = "Transfer";
// ref 0x1001972c
char g_strEditShopTovars[15] = "EditShopTovars";
// ref 0x1001973c
char g_strTransfer_29[9] = "Transfer";
// ref 0x10019748
char g_strFormatInt_62[3] = "%d";
// ref 0x1001974c
char g_strPShipTovarName[16] = "p_ShipTovarName";
// ref 0x1001975c
char g_strTransfer_30[9] = "Transfer";
// ref 0x10019768
char g_strFormatInt_63[3] = "%d";
// ref 0x1001976c
char g_strPShipTovarName1[17] = "p_ShipTovarName1";
// ref 0x10019780
char g_strTransfer_31[9] = "Transfer";
// ref 0x1001978c
char g_strFormatInt_64[3] = "%d";
// ref 0x10019790
char g_strPShipPrice[12] = "p_ShipPrice";
// ref 0x1001979c
char g_strTransfer_32[9] = "Transfer";
// ref 0x100197a8
char g_strFormatInt_65[3] = "%d";
// ref 0x100197ac
char g_strPShipOnBoard[14] = "p_ShipOnBoard";
// ref 0x100197bc
char g_strTransfer_33[9] = "Transfer";
// ref 0x100197c8
char g_strFormatInt_66[3] = "%d";
// ref 0x100197cc
char g_strPShopStore[12] = "p_ShopStore";
// ref 0x100197d8
char g_strTransfer_34[9] = "Transfer";
// ref 0x100197e4
char g_strFormatInt_67[3] = "%d";
// ref 0x100197e8
char g_strPShopBuyPrice[15] = "p_ShopBuyPrice";
// ref 0x100197f8
char g_strTransfer_35[9] = "Transfer";
// ref 0x10019804
char g_strFormatInt_68[3] = "%d";
// ref 0x10019808
char g_strPShopBalance[14] = "p_ShopBalance";
// ref 0x10019818
char g_strTransfer_36[9] = "Transfer";
// ref 0x10019824
char g_strRansackMoneyFound[20] = "#RansackMoneyFound#";
// ref 0x10019838
char g_strRansackItemFound[19] = "#RansackItemFound#";
// ref 0x1001984c
char g_strRansackMoreItemFound[23] = "#RansackMoreItemFound#";
// ref 0x10019864
char g_strResourceWorldsGoodsIdf[26] = "RESOURCE\\WORLDS\\goods.idf";
// ref 0x10019880
char g_strResourceWorldsIslandsXIdf_2[30] = "RESOURCE\\WORLDS\\islands_x.idf";
// ref 0x100198a0
char g_strName_8[5] = "name";
// ref 0x100198a8
char g_strType_5[5] = "type";
// ref 0x100198b0
char g_strName_9[5] = "name";
// ref 0x100198b8
char g_strFilename_9[9] = "filename";
// ref 0x100198c4
char g_strResourceTextsGoodsGoodsTxt[37] = "RESOURCE\\TEXTS\\%s\\GOODS\\GOODS\\%s.txt";
// ref 0x100198ec
char g_strGoodsGoodsS64Tga[21] = "GOODS\\GOODS\\%s64.tga";
// ref 0x10019904
char g_strFormatInt_69[3] = "%d";
// ref 0x10019908
char g_strClass_7[6] = "class";
// ref 0x10019910
char g_strResourceTextsGoodsGoodsNme[37] = "RESOURCE\\TEXTS\\%s\\GOODS\\GOODS\\%s.nme";
// ref 0x10019938
char g_strFormatInt_70[3] = "%d";
// ref 0x1001993c
char g_strPrice_2[6] = "price";
// ref 0x10019944
char g_strFormatInt_71[3] = "%d";
// ref 0x10019948
char g_strType_6[5] = "type";
// ref 0x10019950
char g_strFormatInt5_3[15] = "%d,%d,%d,%d,%d";
// ref 0x10019960
char g_strParams_2[7] = "params";
// ref 0x10019968
char g_strFormatInt_72[3] = "%d";
// ref 0x1001996c
char g_strWeight_3[7] = "weight";
// ref 0x10019974
char g_strScrollTovar[13] = "scroll_tovar";
// ref 0x10019984
char g_strTransfer_37[9] = "Transfer";
// ref 0x10019990
char g_strEditShipName[13] = "EditShipName";
// ref 0x100199a0
char g_strTransfer_38[9] = "Transfer";
// ref 0x100199ac
char g_strEditShopName[13] = "EditShopName";
// ref 0x100199bc
char g_strTransfer_39[9] = "Transfer";
// ref 0x100199c8
char g_strEditShipSName[14] = "EditShipSName";
// ref 0x100199d8
char g_strTransfer_40[9] = "Transfer";
// ref 0x100199e4
char g_strEditShopSName[14] = "EditShopSName";
// ref 0x100199f4
char g_strTransfer_41[9] = "Transfer";
// ref 0x10019a00
char g_strRect0[7] = "rect_0";
// ref 0x10019a08
char g_strTransfer_42[9] = "Transfer";
// ref 0x10019a14
char g_strRect1[7] = "rect_1";
// ref 0x10019a1c
char g_strTransfer_43[9] = "Transfer";
// ref 0x10019a28
char g_strFormatTD[5] = "t_%d";
// ref 0x10019a30
char g_strTransfer_44[9] = "Transfer";
// ref 0x10019a3c
char g_strResourceTextsGoodsShipsNme_2[37] = "RESOURCE\\TEXTS\\%s\\GOODS\\SHIPS\\%s.nme";
// ref 0x10019a64
char g_strResourceTextsGoodsShipsNme_3[37] = "RESOURCE\\TEXTS\\%s\\GOODS\\SHIPS\\%s.nme";
// ref 0x10019a94
char g_strWICKED[7] = "WICKED";
// ref 0x10019a9c
char g_strFormatInt_73[3] = "%d";
// ref 0x10019aa0
char g_strFormatInt_74[3] = "%d";
// ref 0x10019aa4
char g_strDigits[7] = "012345";
// ref 0x10019aac
char g_strFormatInt_75[3] = "%d";
// ref 0x10019ab0
char g_strFormatInt_76[3] = "%d";
// ref 0x10019ab4
char g_strWICKED_2[7] = "WICKED";
// ref 0x10019abc
char g_strFormatInt_77[3] = "%d";
// ref 0x10019ac0
char g_strFormatInt_78[3] = "%d";
// ref 0x10019ac4
char g_strABCD_3[5] = "ABCD";
// ref 0x10019acc
char g_strFormatStr_13[3] = "%s";
// ref 0x10019ad0
char g_strABCD_4[5] = "ABCD";
// ref 0x10019ad8
char g_strFormatStr_14[3] = "%s";
// ref 0x10019adc
char g_strABCD_5[5] = "ABCD";
// ref 0x10019ae4
char g_strFormatStr_15[3] = "%s";
// ref 0x10019ae8
char g_strClick[6] = "click";
// ref 0x10019af0
char g_strABCD_6[5] = "ABCD";
// ref 0x10019af8
char g_strPunctuationChars[17] = ".,;:\"'()^%$!?<>&";
// ref 0x10019b0c
char g_strFormatInt_79[3] = "%d";
// ref 0x10019b14
char g_strResourceTextsIniInterfaceIni[36] = "RESOURCE\\TEXTS\\%s\\INI\\interface.ini";
// ref 0x10019b38
char g_strHash[2] = "#";
// ref 0x10019b40
char g_strIniAppName[5] = "main";
// ref 0x10019b48
char g_strHash_2[2] = "#";
// ref 0x10019b4c
char g_strFormatHashStrHash[5] = "#%s#";
// ref 0x10019b54
char g_strFormatHashStrHash_2[5] = "#%s#";
// ref 0x10019b5c
char g_strAt[2] = "@";
// ref 0x10019b64
char g_strAt_2[2] = "@";
// ref 0x10019b84
char g_strFormatInt4_3[12] = "%d,%d,%d,%d";
// ref 0x10019b90
char g_strFormatInt4Str[15] = "%d,%d,%d,%d,%s";
// ref 0x10019ba0
char g_strFormatInt2_6[6] = "%d,%d";
// ref 0x10019ba8
char g_strFormatInt_80[3] = "%d";
// ref 0x10019bac
char g_strErrorNewfontApiApi2dNull[39] = "ERROR: Newfont - API || API2D == NULL\n";
// ref 0x10019bd4
char g_strResourceIni[14] = "RESOURCE\\INI\\";
// ref 0x10019be4
char g_strFontsIni[10] = "fonts.ini";
// ref 0x10019bf0
char g_strFormatFontSpec[12] = "%f,%d,%d,%s";
// ref 0x10019bfc
char g_strBoldFontName[8] = "seadogs";
// ref 0x10019c34
char g_strReadMode[2] = "r";
// ref 0x10019c3c
char g_strFormatStr2[5] = "%s%s";
// ref 0x10019c44
char g_strFormatStr2_2[5] = "%s%s";
// ref 0x10019c4c
char g_strReadBinaryMode[3] = "rb";
// ref 0x10019c50
char g_strWriteBinaryMode[4] = "w+b";
