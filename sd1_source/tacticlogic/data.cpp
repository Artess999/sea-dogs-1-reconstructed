#include "tacticlogic.h"

// Module initialized data in reference address order.

dword g_resultOwner = (dword)-1;

char g_wsVradio[10] = "ws_vradio";
char g_ll_vradio[3] = "ll";
char g_l_vradio[2] = "l";
char g_s_vradio[2] = "s";
char g_wsButton[10] = "ws_button";
char g_ll_button[3] = "ll";
char g_l_button[2] = "l";
char g_s_button[2] = "s";
char g_s_button2[2] = "s";
char g_wsVcheck[10] = "ws_vcheck";
char g_ll_vcheck[3] = "ll";
char g_l_vcheck[2] = "l";
char g_s_vcheck[2] = "s";
char g_wsEditstring[14] = "ws_editstring";
char g_ll_edit[3] = "ll";
char g_l_edit[2] = "l";
char g_s_edit[2] = "s";
char g_s_edit2[2] = "s";
char g_wsProgress[12] = "ws_progress";
char g_ll_progress[3] = "ll";
char g_l_progress[2] = "l";
char g_s_progress[2] = "s";
char g_ll_bg0[3] = "ll";
char g_wsBackground[14] = "ws_background";
char g_ll_bg[3] = "ll";
char g_l_bg[2] = "l";
char g_s_bg[2] = "s";
char g_wsSpin[8] = "ws_spin";
char g_ll_spin[3] = "ll";
char g_l_spin[2] = "l";
char g_s_spin[2] = "s";
char g_lll_spin[4] = "lll";
char g_wsVmenu[9] = "ws_vmenu";
char g_ll_vmenu[3] = "ll";
char g_l_vmenu[2] = "l";
char g_s_vmenu[2] = "s";
char g_wsHmenu[9] = "ws_hmenu";
char g_ll_hmenu[3] = "ll";
char g_l_hmenu[2] = "l";
char g_s_hmenu[2] = "s";
char g_wsSlider[10] = "ws_slider";
char g_ll_slider[3] = "ll";
char g_s_slider[2] = "s";
char g_lll_slider[4] = "lll";
char g_l_slider[2] = "l";
char g_wsList[8] = "ws_list";
char g_l_list[2] = "l";
char g_s_list[2] = "s";
char g_s_list2[2] = "s";
char g_ll_list[3] = "ll";

extern char g_january[8];
extern char g_february[9];
extern char g_march[6];
extern char g_april[6];
extern char g_may[4];
extern char g_june[5];
extern char g_july[5];
extern char g_august[7];
extern char g_september[10];
extern char g_october[8];
extern char g_november[9];
extern char g_december[9];

char * g_months[12] =
{
    g_january, g_february, g_march, g_april, g_may, g_june,
    g_july, g_august, g_september, g_october, g_november, g_december
};

char g_january[8] = "January";
char g_february[9] = "February";
char g_march[6] = "March";
char g_april[6] = "April";
char g_may[4] = "May";
char g_june[5] = "June";
char g_july[5] = "July";
char g_august[7] = "August";
char g_september[10] = "September";
char g_october[8] = "October";
char g_november[9] = "November";
char g_december[9] = "December";
char g_dateFormat[17] = "%s %d, %d, %d.%d";
int g_deadB214 = 1;
long g_fortCannonId = -1;

extern char g_idfShips[26];
extern char g_idfShipNames[31];
extern char g_idfGoods[26];
extern char g_idfItems[26];
extern char g_idfNations[28];

char * g_idfPaths[5] =
{
    g_idfShips, g_idfShipNames, g_idfGoods, g_idfItems, g_idfNations
};

char g_idfShips[26] = "resource\\worlds\\ships.idf";
char g_idfShipNames[31] = "resource\\worlds\\ship_names.idf";
char g_idfGoods[26] = "resource\\worlds\\goods.idf";
char g_idfItems[26] = "resource\\worlds\\items.idf";
char g_idfNations[28] = "resource\\worlds\\nations.idf";

char g_fontWork[21] = "sle\\_font_workv2.tff";
char g_fontRed[18] = "sle\\font12_red.tf";
char g_msgWinAll[57] = "You've wasted all enemy forces. You have won the battle!";
char g_msgWinFort[56] = "Enemy fort has been destroyed. You have won the battle!";
char g_msgWinShips[57] = "All enemy ships have been sunk. You have won the battle!";
char g_msgWinBoard[51] = "You have won the boarding and captured enemy ship!";
char g_msgLose[26] = "You have lost the battle!";
char g_cameraFollow[14] = "camera_follow";
char g_resultTable[23] = "R e s u l t  t a b l e";
char g_shipsSunk[11] = "Ships sunk";
char g_shipsLost[11] = "Ships lost";
char g_damageInflicted[17] = "Damage inflicted";
char g_experienceGained[18] = "Experience gained";
char g_classObtained[15] = "Class obtained";
char g_timeFormat[44] = "Time passed: %d hours %d minutes %d seconds";
char g_we[3] = "We";
char g_enemy[6] = "Enemy";
char g_fmtD1[3] = "%d";
char g_fmtD2[3] = "%d";
char g_fmtD3[3] = "%d";
char g_fmtD4[3] = "%d";
char g_fmtD5[3] = "%d";
char g_fmtD6[3] = "%d";
char g_fmtDD1[7] = "%d(%d)";
char g_fmtD7[3] = "%d";
char g_fmtDD2[7] = "%d(%d)";
char g_fmtD8[3] = "%d";
char g_close[6] = "Close";
char g_toolsTactic[13] = "tools_tactic";
char g_fmt_l1[2] = "l";
char g_toolsTactic2[13] = "tools_tactic";
char g_fmt_l2[2] = "l";
char g_ocean[6] = "ocean";
char g_loading[11] = "Loading...";
char g_fmt_s1[2] = "s";
char g_seaSector[11] = "sea_sector";
char g_missingModule[19] = "Missing module: %s";
char g_fmt_s2[2] = "s";
char g_fmt_l3[2] = "l";
char g_fmt_s3[2] = "s";
char g_fmt_l4[2] = "l";
char g_fortCannon[12] = "fort_cannon";
char g_fmt_l5[2] = "l";
char g_goodsIdf[26] = "resource\\worlds\\goods.idf";
char g_nameField1[5] = "name";
char g_itemsIdf[26] = "resource\\worlds\\items.idf";
char g_nameField2[5] = "name";
char g_fantomFmt[10] = "fantom %d";
char g_cannonballsDead1[12] = "Cannonballs";
char g_grapes[7] = "Grapes";
char g_knippels[9] = "Knippels";
char g_bombs[6] = "Bombs";
char g_money[6] = "money";
char g_filename[9] = "filename";
char g_battleship[11] = "Battleship";
char g_pink[5] = "Pink";
char g_nameDead[5] = "name";
char g_shipNamesError[24] = "Error in ship_names.idf";
char g_filename2[9] = "filename";
char g_hitpoint[9] = "hitpoint";
char g_mincrew[8] = "mincrew";
char g_maxcrew[8] = "maxcrew";
char g_cannonballsDead2[12] = "Cannonballs";
char g_resourceShips1[18] = "RESOURCE\\SHIPS\\%s";
char g_mode1[4] = "r+b";
char g_cannonballs1[12] = "Cannonballs";
char g_llf1[4] = "llf";
char g_resourceShips2[18] = "RESOURCE\\SHIPS\\%s";
char g_mode2[4] = "r+b";
char g_cannonballs2[12] = "Cannonballs";
char g_llf2[4] = "llf";
char g_fmt_s4[2] = "s";

// BSS globals, rounded out to the reference internal layout.
VAPI * g_widgetApi;
VAPI * g_api;
byte g_padC23C[0x84];
TACTIC_SHIP g_staticShip;
char g_goods[128][32];
char g_items[128][32];
TACTIC_SHIP * g_allShips[16];
char g_buffer[0x100];
VAPI * g_toolsApi;
byte g_padEE64[8];
dword g_resultShown;
dword g_battleStarted;
dword g_battleTime;
byte g_padEE78[4];
char g_err1[4];
char g_err2[16];

