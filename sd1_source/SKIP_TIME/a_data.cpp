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

char *g_months[12] = {
    g_month_jan, g_month_feb, g_month_mar, g_month_apr, g_month_may, g_month_jun,
    g_month_jul, g_month_aug, g_month_sep, g_month_oct, g_month_nov, g_month_dec,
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

char g_shipsIdfPath[26] = "RESOURCE\\WORLDS\\ships.idf";

char g_classKey[6] = "class";

char g_shipClassFormat[3] = "%d";

char g_shipClassKey[6] = "class";

char g_shipNameFormat[3] = "%d";

char g_shipNameKey[5] = "name";

char g_shipTypeKey[5] = "type";

char g_shipCapacityFormat[3] = "%d";

char g_shipCapacityKey[9] = "capacity";

char g_shipMaxCrewFormat[3] = "%d";

char g_shipMaxCrewKey[8] = "maxcrew";

char g_shipMinCrewFormat[3] = "%d";

char g_shipMinCrewKey[8] = "mincrew";

char g_shipLengthFormat[3] = "%d";

char g_shipLengthKey[7] = "length";

char g_shipSpeedRateFormat[3] = "%f";

char g_shipSpeedRateKey[10] = "speedrate";

char g_shipTurnRateFormat[3] = "%f";

char g_shipTurnRateKey[9] = "turnrate";

char g_shipHitPointFormat[3] = "%d";

char g_shipHitPointKey[9] = "hitpoint";

char g_shipDraftFormat[6] = "%d,%d";

char g_shipDraftKey[6] = "draft";

char g_shipDamageMinFormat[3] = "%d";

char g_shipDamageMinKey[10] = "damagemin";

char g_shipCannonBackFormat[9] = "%d,%d,%d";

char g_shipCannonBackKey[11] = "cannonback";

char g_shipCannonForwardFormat[3] = "%d";

char g_shipCannonForwardKey[14] = "cannonforward";

char g_shipCannonTotalFormat[3] = "%d";

char g_shipCannonTotalKey[13] = "cannonstotal";

char g_shipBuyPriceFormat[3] = "%d";

char g_shipBuyPriceKey[9] = "buyprice";

char g_shipSellPriceFormat[3] = "%d";

char g_shipSellPriceKey[10] = "sellprice";

char g_shipWeaponTypeFormat[3] = "%d";

char g_shipWeaponTypeKey[12] = "weapon_type";

char g_shipDeckCannonsFormat[9] = "%d,%d,%d";

char g_shipDeckCannonsKey[12] = "deckcannons";

char g_shipFilenameKey[9] = "filename";

char g_cannonsIdfPath[28] = "RESOURCE\\WORLDS\\cannons.idf";

char g_cannonNameKey[5] = "name";

char g_cannonFilenameLookupKey[9] = "filename";

char g_cannonFireRangeFormat[3] = "%d";

char g_cannonFireRangeKey[10] = "firerange";

char g_cannonDamageFormat[3] = "%f";

char g_cannonDamageKey[7] = "damage";

char g_cannonReloadTimeFormat[3] = "%d";

char g_cannonReloadTimeKey[11] = "reloadtime";

char g_cannonWeightFormat[3] = "%d";

char g_cannonWeightKey[7] = "weight";

char g_cannonPriceFormat[3] = "%d";

char g_cannonPriceKey[6] = "price";

char g_cannonParamsFormat[15] = "%d,%d,%d,%d,%d";

char g_cannonParamsKey[7] = "params";

char g_cannonFilenameKey[9] = "filename";

char g_shellsIdfPath[27] = "RESOURCE\\WORLDS\\shells.idf";

char g_shellTypesKey[11] = "shelltypes";

char g_shellTypesFormat[3] = "%d";

char g_shellClassKey[6] = "class";

char g_shellNameFormat[8] = "shell%d";

char g_shellClassFormat[3] = "%d";

char g_shellHullKey[5] = "hull";

char g_shellHullFormat[3] = "%d";

char g_shellRiggingKey[8] = "rigging";

char g_shellRiggingFormat[3] = "%d";

char g_shellCrewKey[5] = "crew";

char g_shellCrewFormat[3] = "%d";

char g_shellWeightKey[7] = "weight";

char g_shellWeightFormat[3] = "%d";

char g_shellBuyKey[4] = "buy";

char g_shellBuyFormat[3] = "%d";

char g_shellSellKey[5] = "sell";

char g_shellSellFormat[3] = "%d";

char g_shellRangeAdjustKey[12] = "rangeadjust";

char g_shellFilenameKey[9] = "filename";

char g_nationsIdfPath[28] = "RESOURCE\\WORLDS\\nations.idf";

char g_nationNameKey[5] = "name";

char g_nationFilenameKey[9] = "filename";

char g_nationTextKey[5] = "text";

char g_nationMusicKey[6] = "music";

char g_crewIdfPath[25] = "RESOURCE\\WORLDS\\crew.idf";

char g_crewTypesKey[10] = "crewtypes";

char g_crewTypesFormat[3] = "%d";

char g_crewClassKey[6] = "class";

char g_crewNameFormat[7] = "crew%d";

char g_crewClassFormat[3] = "%d";

char g_crewBuyKey[4] = "buy";

char g_officersIdfPath[28] = "RESOURCE\\WORLDS\\officer.idf";

char g_officerNameKey[5] = "name";

char g_officerClassFormat[3] = "%d";

char g_officerClassKey[6] = "class";

char g_officerShipClassFormat[3] = "%d";

char g_officerShipClassKey[10] = "shipclass";

char g_officerGradationFormat[3] = "%d";

char g_officerGradationKey[10] = "gradation";

char g_officerMinFormat[3] = "%d";

char g_officerMinKey[4] = "min";

char g_officerMaxFormat[3] = "%d";

char g_officerMaxKey[4] = "max";

char g_officerSalaryFormat[3] = "%d";

char g_officerSalaryKey[7] = "Salary";

char g_officerTextKey[5] = "text";

char g_officerNoExitsTextKey[14] = "no_exits_text";

char g_officerFilenameFormat[3] = "%s";

char g_officerFilenameKey[9] = "filename";

char g_defaultFieldValue[2] = "0";

char g_itemsIdfPath[26] = "RESOURCE\\WORLDS\\items.idf";

char g_itemNameKey[5] = "name";

char g_itemFilenameKey[9] = "filename";

char g_itemFilenameFormat[3] = "%s";

char g_itemDescriptionKey[12] = "description";

char g_itemDescriptionFormat[3] = "%s";

char g_skillsIdfPath[27] = "RESOURCE\\WORLDS\\skills.idf";

char g_skillNameKey[5] = "name";

char g_skillFilenameFormat[3] = "%s";

char g_skillFilenameKey[9] = "filename";

char g_skillUpgradePerPointFormat[3] = "%d";

char g_skillUpgradePerPointKey[18] = "upgrade_per_point";

char g_skillMinValueFormat[3] = "%d";

char g_skillMinValueKey[10] = "min_value";

char g_skillMaxValueFormat[3] = "%d";

char g_skillMaxValueKey[10] = "max_value";

char g_skillTextFormat[3] = "%s";

char g_skillTextKey[5] = "text";

char g_islandsIdfPath[30] = "RESOURCE\\WORLDS\\islands_x.idf";

char g_islandNameKey[5] = "name";

char g_islandClassKey[6] = "class";

char g_islandMapCellFormat[3] = "%d";

char g_islandMapCellKey[9] = "map_cell";

char g_islandTypeFormat[9] = "%d,%d,%d";

char g_islandTypeKey[5] = "type";

char g_islandTradeNameKey[11] = "trade_name";

char g_islandTownKey[5] = "town";

char g_islandNationFormat[3] = "%d";

char g_islandNationKey[7] = "nation";

char g_errorShipsIdf[24] = "ERROR: Check ships.idf\n";

char g_errorCannonsIdf[26] = "ERROR: Check cannons.idf\n";

char g_errorNationsIdf[26] = "ERROR: Check Nations.idf\n";

char g_errorOfficersIdf[27] = "ERROR: Check officers.idf\n";

char g_errorItemsIdf[24] = "ERROR: Check items.idf\n";

char g_errorSkillsIdf[25] = "ERROR: Check skills.idf\n";

char g_errorIslandsIdf[28] = "ERROR: Check islands_x.idf\n";

char g_monthTable[13][32] = {"",     "January", "February",  "March",   "April",    "May",     "July",
                             "June", "August",  "September", "October", "November", "December"};

char g_toolbarWhiteTexture[28] = "toolbar\\white-zapolnenie.tf";

char g_navigatorKey[10] = "navigator";

char g_navigationEventLl[3] = "ll";

char g_noneStringArg[5] = "none";

char g_noneString[5] = "none";

char g_eventTypeString[2] = "s";

char g_navigationResetLl[3] = "ll";

char g_formationFlag0[2] = "f";

char g_navigatorLink0[3] = "ls";

char g_formationFlag1[2] = "f";

char g_navigatorLink1[3] = "ls";

char g_formationFlag2[2] = "f";

char g_navigatorLink2[3] = "ls";

char g_formationFlag3[2] = "f";

char g_navigatorLink3[3] = "ls";

char g_formationFlag4[2] = "f";

char g_navigatorLink4[3] = "ls";
