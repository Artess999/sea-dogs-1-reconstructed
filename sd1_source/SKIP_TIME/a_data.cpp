#include <windows.h>
#include "SKIP_TIME.h"

// Module initialized data in reference .data order.

extern char g_month_jan[8];
extern char g_month_feb[9];
extern char g_month_mar[6];
extern char g_month_apr[6];
extern char g_month_may[4];
extern char g_month_jun[5];
extern char g_month_jul[5];
extern char g_month_aug[7];
extern char g_month_sep[10];
extern char g_month_oct[8];
extern char g_month_nov[9];
extern char g_month_dec[9];

char * g_months[12] =
{
    g_month_jan,
    g_month_feb,
    g_month_mar,
    g_month_apr,
    g_month_may,
    g_month_jun,
    g_month_jul,
    g_month_aug,
    g_month_sep,
    g_month_oct,
    g_month_nov,
    g_month_dec,
};

char g_month_jan[8] = "January";
char g_month_feb[9] = "February";
char g_month_mar[6] = "March";
char g_month_apr[6] = "April";
char g_month_may[4] = "May";
char g_month_jun[5] = "June";
char g_month_jul[5] = "July";
char g_month_aug[7] = "August";
char g_month_sep[10] = "September";
char g_month_oct[8] = "October";
char g_month_nov[9] = "November";
char g_month_dec[9] = "December";

char g_dateFormat[17] = "%s %d, %d, %d.%d";

char g_resourceWorlds[26] = "RESOURCE\\WORLDS\\ships.idf";

char g_classKey1[6] = "class";

char g_format1[3] = "%d";

char g_class_0[6] = "class";

char g_d_0[3] = "%d";

char g_name[5] = "name";

char g_type[5] = "type";

char g_d_1[3] = "%d";

char g_capacity[9] = "capacity";

char g_d_2[3] = "%d";

char g_maxcrew[8] = "maxcrew";

char g_d_3[3] = "%d";

char g_mincrew[8] = "mincrew";

char g_d_4[3] = "%d";

char g_length[7] = "length";

char g_formatF1[3] = "%f";

char g_speedrate[10] = "speedrate";

char g_formatF2[3] = "%f";

char g_turnrate[9] = "turnrate";

char g_d_5[3] = "%d";

char g_hitpoint[9] = "hitpoint";

char g_dD[6] = "%d,%d";

char g_draft[6] = "draft";

char g_d_6[3] = "%d";

char g_damagemin[10] = "damagemin";

char g_dDD[9] = "%d,%d,%d";

char g_cannonback[11] = "cannonback";

char g_d_7[3] = "%d";

char g_cannonforward[14] = "cannonforward";

char g_d_8[3] = "%d";

char g_cannonstotal[13] = "cannonstotal";

char g_d_9[3] = "%d";

char g_buyprice[9] = "buyprice";

char g_d_10[3] = "%d";

char g_sellprice[10] = "sellprice";

char g_d_11[3] = "%d";

char g_weaponType[12] = "weapon_type";

char g_dDD_0[9] = "%d,%d,%d";

char g_deckcannons[12] = "deckcannons";

char g_filename[9] = "filename";

char g_resourceWorlds_0[28] = "RESOURCE\\WORLDS\\cannons.idf";

char g_name_0[5] = "name";

char g_filename_0[9] = "filename";

char g_d_12[3] = "%d";

char g_firerange[10] = "firerange";

char g_formatF3[3] = "%f";

char g_damage[7] = "damage";

char g_d_13[3] = "%d";

char g_reloadtime[11] = "reloadtime";

char g_d_14[3] = "%d";

char g_weight[7] = "weight";

char g_d_15[3] = "%d";

char g_price[6] = "price";

char g_dDDDD[15] = "%d,%d,%d,%d,%d";

char g_params[7] = "params";

char g_filename_1[9] = "filename";

char g_resourceWorlds_6[27] = "RESOURCE\\WORLDS\\shells.idf";

char g_shelltypes[11] = "shelltypes";

char g_d_26[3] = "%d";

char g_class_3[6] = "class";

char g_shellD[8] = "shell%d";

char g_d_27[3] = "%d";

char g_hull[5] = "hull";

char g_d_28[3] = "%d";

char g_rigging[8] = "rigging";

char g_d_29[3] = "%d";

char g_crew[5] = "crew";

char g_d_30[3] = "%d";

char g_weight_0[7] = "weight";

char g_d_31[3] = "%d";

char g_buy[4] = "buy";

char g_d_32[3] = "%d";

char g_sell[5] = "sell";

char g_d_33[3] = "%d";

char g_rangeadjust[12] = "rangeadjust";

char g_filename_6[9] = "filename";

char g_resourceWorlds_1[28] = "RESOURCE\\WORLDS\\nations.idf";

char g_name_1[5] = "name";

char g_filename_2[9] = "filename";

char g_text[5] = "text";

char g_music[6] = "music";

char g_resourceWorlds_7[25] = "RESOURCE\\WORLDS\\crew.idf";

char g_crewtypes[10] = "crewtypes";

char g_d_34[3] = "%d";

char g_class_4[6] = "class";

char g_crewD[7] = "crew%d";

char g_d_35[3] = "%d";

char g_buy_0[4] = "buy";

char g_resourceWorlds_2[28] = "RESOURCE\\WORLDS\\officer.idf";

char g_name_2[5] = "name";

char g_d_16[3] = "%d";

char g_class_1[6] = "class";

char g_d_17[3] = "%d";

char g_shipclass[10] = "shipclass";

char g_d_18[3] = "%d";

char g_gradation[10] = "gradation";

char g_d_19[3] = "%d";

char g_min[4] = "min";

char g_d_20[3] = "%d";

char g_max[4] = "max";

char g_d_21[3] = "%d";

char g_salary[7] = "Salary";

char g_text_0[5] = "text";

char g_noExitsText[14] = "no_exits_text";

char g_s[3] = "%s";

char g_filename_3[9] = "filename";

char g_0[2] = "0";

char g_resourceWorlds_3[26] = "RESOURCE\\WORLDS\\items.idf";

char g_name_3[5] = "name";

char g_filename_4[9] = "filename";

char g_s_0[3] = "%s";

char g_description[12] = "description";

char g_s_1[3] = "%s";

char g_resourceWorlds_4[27] = "RESOURCE\\WORLDS\\skills.idf";

char g_name_4[5] = "name";

char g_s_2[3] = "%s";

char g_filename_5[9] = "filename";

char g_d_22[3] = "%d";

char g_upgradePerPoin[18] = "upgrade_per_point";

char g_d_23[3] = "%d";

char g_minValue[10] = "min_value";

char g_d_24[3] = "%d";

char g_maxValue[10] = "max_value";

char g_s_3[3] = "%s";

char g_text_1[5] = "text";

char g_resourceWorlds_5[30] = "RESOURCE\\WORLDS\\islands_x.idf";

char g_name_5[5] = "name";

char g_class_2[6] = "class";

char g_d_25[3] = "%d";

char g_mapCell[9] = "map_cell";

char g_dDD_1[9] = "%d,%d,%d";

char g_type_0[5] = "type";

char g_tradeName[11] = "trade_name";

char g_town[5] = "town";

char g_d_26b[3] = "%d";

char g_nation[7] = "nation";

char g_errorShips[24] = "ERROR: Check ships.idf\n";

char g_errorCheckCann[26] = "ERROR: Check cannons.idf\n";

char g_errorCheckNati[26] = "ERROR: Check Nations.idf\n";

char g_errorCheckOffi[27] = "ERROR: Check officers.idf\n";

char g_errorCheckItem[24] = "ERROR: Check items.idf\n";

char g_errorCheckSkil[25] = "ERROR: Check skills.idf\n";

char g_errorCheckIsla[28] = "ERROR: Check islands_x.idf\n";

char g_monthTable[13][32] =
{
    "",
    "January",
    "February",
    "March",
    "April",
    "May",
    "July",
    "June",
    "August",
    "September",
    "October",
    "November",
    "December"
};

char g_toolbarWhiteZa[28] = "toolbar\\white-zapolnenie.tf";

char g_navigator[10] = "navigator";

char g_ll[3] = "ll";

char g_none_0[5] = "none";

char g_none[5] = "none";

char g_s_4[2] = "s";

char g_ll_0[3] = "ll";

char g_f0[2] = "f";

char g_ls0[3] = "ls";

char g_f1[2] = "f";

char g_ls1[3] = "ls";

char g_f2[2] = "f";

char g_ls2[3] = "ls";

char g_f3[2] = "f";

char g_ls3[3] = "ls";

char g_f4[2] = "f";

char g_ls4[3] = "ls";
