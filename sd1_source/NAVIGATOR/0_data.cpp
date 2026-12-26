// Module data for NAVIGATOR (extracted from ref .data layout).
#include <windows.h>
#include "NAVIGATOR.h"
#include "NAVIGATOR_data.h"

// ref 0x10015040
char g_controlsIniPath[26] = "RESOURCE\\INI\\controls.ini";
// ref 0x1001505c
char g_controlIdFormat[10] = "control%d";
// ref 0x10015068
char g_controlsSection[9] = "Controls";
// ref 0x10015074
char g_formatFiveIntsCommaUnused[15] = "%d,%d,%d,%d,%d";
// ref 0x10015084
float g_minZoomScale = 0.300000012f;
// ref 0x10015088
float g_gridStep = 3.0f;
// ref 0x1001508c
float g_minDistanceToEnemy = 7.0f;
// ref 0x10015090
float g_distanceBetweenShips = 5.0f;
// ref 0x10015094
float g_fireRangeModifier = 1.0f;
// ref 0x10015098
int g_unk_15098[12] = {-1, 4, 3, 6, 8, 7, 5, 4, 3, 2, 1, 0};
// ref 0x100150c8
char g_ammoItemNames[4][32] = {"Cannonballs", "Grapes", "Knippels", "Bombs"};
// ref 0x10015148
int g_townNationData[211] = {
    -1, 40, 41, 40, 49, 49, 39, 40, 48, 40, 50, 40, 32, 40, 39, 41, 31, 40, 49, 49, 39, 41, 40, 48, 50, 40, 30,
    50, 40, 32, 48, 40, 39, 38, 41, 31, 40, 49, 58, 48, 29, 50, 33, 39, 41, 56, 60, 40, 30, 50, 60, 40, 32, 48,
    56, 40, 38, 39, 41, 42, 22, 31, 40, 49, 58, 58, 48, 29, 50, 33, 31, 39, 41, 56, 60, 40, 20, 30, 50, 60, 40,
    32, 48, 56, 24, 40, 37, 38, 39, 41, 42, 22, 31, 40, 49, 58, 67, 57, 19, 38, 59, 42, 25, 21, 23, 38, 55, 61,
    42, 40, 20, 30, 50, 60, 70, 40, 32, 48, 56, 24, 64, 40, 37, 38, 39, 41, 42, 43, 13, 22, 31, 40, 49, 58, 67,
    67, 10, 29, 48, 50, 33, 16, 13, 30, 32, 47, 51, 64, 70, 40, 10, 20, 30, 50, 60, 70, 40, 16, 24, 32, 48, 56,
    64, 40, 36, 37, 38, 39, 41, 42, 43, 13, 22, 31, 40, 49, 58, 67, 76, 57, 0,  19, 38, 59, 42, 25, 8,  21, 23,
    38, 55, 72, 80, 61, 42, 40, 10, 20, 30, 50, 60, 70, 80, 40, 16, 24, 32, 48, 56, 64, 72};
// ref 0x10015494
char g_coordinatorName[12] = "coordinator";
// ref 0x100154a0
char g_coordinatorClass[12] = "coordinator";
// ref 0x100154ac
char g_classNationsIdfPath[28] = "resource\\worlds\\nations.idf";
// ref 0x100154c8
char g_gunsStatusTexturePath[23] = "toolbar\\guns_status.tf";
// ref 0x100154e0
char g_gunsInfoTexturePath[21] = "toolbar\\guns_info.tf";
// ref 0x100154f8
char g_selectTexturePath[22] = "toolbar\\selection2.tf";
// ref 0x10015510
char g_enemySelectTexturePath[24] = "toolbar\\enemy_select.tf";
// ref 0x10015528
char g_objectLandTexturePath[23] = "toolbar\\object_land.tf";
// ref 0x10015540
char g_fieldMusic[6] = "music";
// ref 0x10015548
char g_fieldColor[6] = "color";
// ref 0x10015550
char g_checkerTexturePath[19] = "toolbar\\checker.tf";
// ref 0x10015564
char g_upgradeSkillsIdfPath[27] = "resource\\worlds\\skills.idf";
// ref 0x10015580
char g_hookingSection[8] = "hooking";
// ref 0x10015588
char g_fieldUpgradePerPoint[18] = "upgrade_per_point";
// ref 0x1001559c
char g_formatUpgradePerPointInt[3] = "%d";
// ref 0x100155a0
char g_fieldMinValue[10] = "min_value";
// ref 0x100155ac
char g_formatMinValueInt[3] = "%d";
// ref 0x100155b0
char g_fieldMaxValue[10] = "max_value";
// ref 0x100155bc
char g_formatMaxValueInt[3] = "%d";
// ref 0x100155c0
char g_compassGearTextureAPath[22] = "toolbar\\compas-new.tf";
// ref 0x100155d8
char g_compassGearTextureBPath[20] = "toolbar\\obrooch4.tf";
// ref 0x100155ec
char g_babaTopTexturePath[16] = "toolbar\\baba.tf";
// ref 0x100155fc
char g_babaBottomTexturePath[20] = "toolbar\\baba_niz.tf";
// ref 0x10015610
char g_windTexturePath[16] = "toolbar\\wind.tf";
// ref 0x10015620
char g_toolbarIdfPath[28] = "resource\\worlds\\toolbar.idf";
// ref 0x1001563c
char g_damagePanelSection[13] = "damage_panel";
// ref 0x1001564c
char g_fieldEmpty[6] = "empty";
// ref 0x10015654
char g_fieldFull[5] = "full";
// ref 0x1001565c
char g_fieldDamageLeft[5] = "left";
// ref 0x10015664
char g_fieldDamageRight[6] = "right";
// ref 0x1001566c
char g_fieldDamageCenter[7] = "center";
// ref 0x10015674
char g_formatDamageCenterPair[6] = "%d,%d";
// ref 0x1001567c
char g_fieldDamageHeight[8] = "dheight";
// ref 0x10015684
char g_fieldDamageD1[3] = "d1";
// ref 0x10015688
char g_fieldDamageD2[3] = "d2";
// ref 0x1001568c
char g_fieldDamageD3[3] = "d3";
// ref 0x10015690
char g_whiteTexturePath[28] = "toolbar\\white-zapolnenie.tf";
// ref 0x100156ac
char g_cannonSideSection[12] = "cannon_side";
// ref 0x100156b8
char g_fieldCannonCoordinates[12] = "coordinates";
// ref 0x100156c4
char g_formatSixFloatsComma[18] = "%f,%f,%f,%f,%f,%f";
// ref 0x100156d8
char g_specialForOrzelSection[18] = "special_for_orzel";
// ref 0x100156ec
char g_fieldMinDistanceToEnemy[22] = "min_distance_to_enemy";
// ref 0x10015704
char g_formatMinDistance[3] = "%f";
// ref 0x10015708
char g_fieldDistanceBetweenShips[23] = "distance_between_ships";
// ref 0x10015720
char g_formatShipDistance[3] = "%f";
// ref 0x10015724
char g_keyLeftCharge[12] = "left_charge";
// ref 0x10015730
char g_keyBackCharge[12] = "back_charge";
// ref 0x1001573c
char g_keyRightCharge[13] = "right_charge";
// ref 0x1001574c
char g_chargeIndicatorSection[17] = "charge_indicator";
// ref 0x10015760
char g_formatFourFloatsComma[12] = "%f,%f,%f,%f";
// ref 0x1001576c
char g_ourShipSection[9] = "our_ship";
// ref 0x10015778
char g_fieldAmmoText[5] = "txt1";
// ref 0x10015780
char g_fieldChargeText[5] = "txt2";
// ref 0x10015788
char g_chargesSection[8] = "charges";
// ref 0x10015790
char g_formatChargeBarInt[3] = "%d";
// ref 0x10015794
char g_commandSection[8] = "command";
// ref 0x1001579c
char g_fieldOurPassiveCommand[8] = "our_pas";
// ref 0x100157a4
char g_fieldOurActiveCommand[8] = "our_act";
// ref 0x100157ac
char g_fieldPartyPassiveCommand[10] = "party_pas";
// ref 0x100157b8
char g_fieldPartyActiveCommand[10] = "party_act";
// ref 0x100157c4
char g_fieldCommandLineHeight[12] = "line_height";
// ref 0x100157d0
char g_fieldCommandLeft[5] = "left";
// ref 0x100157d8
char g_fieldCommandTopDelta[10] = "top_delta";
// ref 0x100157e4
char g_mainButtonSection[12] = "main_button";
// ref 0x100157f0
char g_fieldMapButtonTexture[4] = "map";
// ref 0x100157f4
char g_fieldCityButtonTexture[6] = "gorod";
// ref 0x100157fc
char g_fieldBoardButtonTexture[6] = "board";
// ref 0x10015804
char g_assaultButtonTexturePath[19] = "icons\\assault_a.tf";
// ref 0x10015818
char g_fieldMainButtonLeft[5] = "left";
// ref 0x10015820
char g_fieldMainButtonRight[6] = "right";
// ref 0x10015828
char g_zoomSection[5] = "zoom";
// ref 0x10015830
char g_fieldZoomSize[5] = "size";
// ref 0x10015838
char g_fieldZoomIn[8] = "zoom_in";
// ref 0x10015840
char g_fieldZoomOut[9] = "zoom_out";
// ref 0x1001584c
char g_chargesQuantSection[14] = "charges_quant";
// ref 0x1001585c
char g_fieldChargesPosition[4] = "pos";
// ref 0x10015860
char g_cameraEntityName[7] = "camera";
// ref 0x10015868
char g_unknownSpeedText[8] = "unknown";
// ref 0x10015870
char g_fontNameArial[6] = "arial";
// ref 0x10015878
char g_sunEntityName[4] = "sun";
// ref 0x1001587c
char g_eventFormatFfl[4] = "ffl";
// ref 0x10015880
char g_planeEntityName[6] = "plane";
// ref 0x10015888
char g_skyEventFormat[2] = "s";
// ref 0x1001588c
char g_fantomEntityName[8] = "fantoms";
// ref 0x10015894
char g_oceanMapPathCompare[6] = "ocean";
// ref 0x1001589c
char g_fantomEventFormat[3] = "ls";
// ref 0x100158a0
char g_statusFreeSailing[12] = "Freesailing";
// ref 0x100158ac
char g_statusFg[3] = "Fg";
// ref 0x100158b0
char g_statusSr[3] = "Sr";
// ref 0x100158b4
char g_statusSt[3] = "St";
// ref 0x100158b8
char g_statusEventFormat[4] = "sll";
// ref 0x100158bc
char g_compassFanTexturePath[20] = "toolbar\\t256x256.tf";
// ref 0x100158d0 is the string literal ".tf" in this function.
// ref 0x100158d4
char g_oceanMapNameCheck[6] = "ocean";
// ref 0x100158dc
char g_defaultOceanMapName[6] = "ocean";
// ref 0x100158e4
char g_oceanMapInitialPathCheck[6] = "ocean";
// ref 0x100158ec
char g_islandEntityName[7] = "island";
// ref 0x100158f4
char g_animalEntityName[7] = "animal";
// ref 0x100158fc
char g_mapPathEventFormat[2] = "s";
// ref 0x10015900
char g_fortEntityName[5] = "fort";
// ref 0x10015908
char g_oceanMapFallbackCheck[6] = "ocean";
// ref 0x10015910
char g_shelfEntityName[6] = "shelf";
// ref 0x10015918
char g_shelfBlackTextureData[15] = "shelf_black.tf";
// ref 0x10015928
char g_shelfBlackTextureName[15] = "shelf_black.tf";
// ref 0x10015938
char g_shelfTextureEventFormat[2] = "s";
// ref 0x1001593c
char g_oceanMapFallbackName[6] = "ocean";
// ref 0x10015944
char g_oceanMapNameTrackCheck[6] = "ocean";
// ref 0x1001594c
char g_fortCannonEntityName[12] = "fort_cannon";
// ref 0x10015958
char g_islandInfoIdfPath[30] = "RESOURCE\\WORLDS\\islands_x.idf";
// ref 0x10015978
char g_formatIslandInfoInt[3] = "%d";
// ref 0x1001597c
char g_fieldIslandNationInfo[7] = "nation";
// ref 0x10015984
char g_fieldIslandTownInfo[5] = "town";
// ref 0x1001598c
char g_abordageResetEventFormat[4] = "sll";
// ref 0x10015990
char g_musicModeDieText[4] = "Die";
// ref 0x10015994
char g_musicModeWinText[4] = "Win";
// ref 0x10015998
char g_pendingMusicEventFormat[4] = "sll";
// ref 0x1001599c
char g_statusMusicEventFormat[4] = "sll";
// ref 0x100159a0
char g_targetNotifyEventFormat[3] = "ll";
// ref 0x100159a4
char g_fortEntityNameLifecycle[5] = "fort";
// ref 0x100159ac
char g_fortCannonEntityNameLifecycle[12] = "fort_cannon";
// ref 0x100159b8
char g_abordageLoaderData[16] = "abordage_loader";
// ref 0x100159c8
char g_abordageLoaderName[16] = "abordage_loader";
// ref 0x100159d8
char g_abordageLoaderEventFormat[2] = "s";
// ref 0x100159dc
char g_abordagePairEventFormat[3] = "ll";
// ref 0x100159e0
char g_eventFormatInt[2] = "l";
// ref 0x100159e4
char g_routesEventFormat[2] = "s";
// ref 0x100159e8
char g_formatDecimalInt[3] = "%d";
// ref 0x100159ec
char g_formatSpeedFloat[5] = "%.1f";
// ref 0x100159f4
char g_formatWindSpeedFloat[5] = "%.1f";
// ref 0x100159fc
char g_target2SoundName[8] = "target2";
// ref 0x10015a04
char g_dglMapsDirPath[18] = "RESOURCE\\DGLMAPS\\";
// ref 0x10015a18
char g_suffixDlm[5] = ".dlm";
// ref 0x10015a20
char g_oceanMapNameLoad[6] = "ocean";
// ref 0x10015a28
char g_dglMapsDataDirPath[18] = "RESOURCE\\DGLMAPS\\";
// ref 0x10015a3c
char g_suffixDlt[5] = ".dlt";
// ref 0x10015a44
char g_landTexturePath[9] = "land.tga";
// ref 0x10015a50
char g_ammoItemNameCannonballs[12] = "Cannonballs";
// ref 0x10015a5c
char g_ammoItemNameGrapes[7] = "Grapes";
// ref 0x10015a64
char g_ammoItemNameKnippels[9] = "Knippels";
// ref 0x10015a70
char g_ammoItemNameBombs[6] = "Bombs";
// ref 0x10015a78
char g_selectedAmmoEventFormat[2] = "s";
// ref 0x10015a7c
char g_goodsIdfPath[26] = "resource\\worlds\\goods.idf";
// ref 0x10015a98
char g_fieldName[5] = "name";
// ref 0x10015aa0
char g_fieldFireRangeModifier[22] = "firerange_modificator";
// ref 0x10015ab8
char g_ammoKeyNameCannonballs[12] = "Cannonballs";
// ref 0x10015ac4
char g_ammoKeyNameGrapes[7] = "Grapes";
// ref 0x10015acc
char g_ammoKeyNameKnippels[9] = "Knippels";
// ref 0x10015ad8
char g_ammoKeyNameBombs[6] = "Bombs";
// ref 0x10015ae0
char g_dglMapsTextureDirPath[18] = "RESOURCE\\DGLMAPS\\";
// ref 0x10015af4
// ref 0x10015afc
char g_mapTextureFile[12] = "t256x256.tf";
// ref 0x10015b08
char g_oceanMapNameSkipTargets[6] = "ocean";
// ref 0x10015b10
char g_formatNameInParens[8] = "%s (%s)";
// ref 0x10015b18
char g_ammoNameBombsUnused[6] = "Bombs";
// ref 0x10015b20
char g_ammoNameKnippelsUnused[9] = "Knippels";
// ref 0x10015b2c
char g_ammoNameGrapesUnused[7] = "Grapes";
// ref 0x10015b34
char g_ammoNameCannonballsUnused[12] = "Cannonballs";
// ref 0x10015b40
char g_formatFourIntsDash[12] = "%d-%d-%d-%d";
// ref 0x10015b4c
char g_formatThreeIntsDash[9] = "%d-%d-%d";
// ref 0x10015b58
char g_fieldModel[6] = "model";
// ref 0x10015b60
char g_fortEntityNameUnused[5] = "fort";
// ref 0x10015b68
char g_planeEntityNameSendTarget[6] = "plane";
// ref 0x10015b70
char g_islandEntityNameNearby[7] = "island";
// ref 0x10015b78
char g_fortEntityNameNearby[5] = "fort";
// ref 0x10015b80
char g_errorGridStepNonPositive[15] = "GRID_STEP <= 0";
// ref 0x10015b90
char g_errorGridStepNan[17] = "GRID_STEP is NAN";
// ref 0x10015ba4
char g_errorLocateXNan[17] = "locate->x is NAN";
// ref 0x10015bb8
char g_errorLocateYNan[17] = "locate->y is NAN";
// ref 0x10015bcc
char g_errorLocateZNan[17] = "locate->z is NAN";
// ref 0x10015be0
char g_errorIterationOverflow[6] = "65535";
// ref 0x10015be8
char g_eventFormatShipFloat[2] = "f";
// ref 0x10015bec
char g_shipEntityName[5] = "ship";
// ref 0x10015bf4
char g_targetFortEventFormat[3] = "ll";
// ref 0x10015bf8
char g_eventFormatTargetFloat[2] = "f";
// ref 0x10015bfc
char g_targetLinkEventFormat[3] = "ll";
// ref 0x10015c00
char g_eventFormatShipSkyEvent[2] = "l";
// ref 0x10015c04
char g_eventFormatAbordageSkyEvent[2] = "l";
// ref 0x10015c08
char g_formatCharA[2] = "a";
// ref 0x10015c0c
char g_errorsFileName[11] = "errors.err";
// ref 0x10015c18
char g_debugOurShipPrefix[11] = "Our ship: ";
// ref 0x10015c24
char g_debugTargetPositionFormat[39] = "id = %d, x = %.2f, y = %.2f, z = %.2f\n";
// ref 0x10015c4c
char g_debugPlayerLocationFormat[33] = "player_PTR->v_location.y = %.2f\n";
// ref 0x10015cc0
char g_monthJanuary[8] = "January";
// ref 0x10015cc8
char g_monthFebruary[9] = "February";
// ref 0x10015cd4
char g_monthMarch[6] = "March";
// ref 0x10015cdc
char g_monthApril[6] = "April";
// ref 0x10015ce4
char g_monthMay[4] = "May";
// ref 0x10015ce8
char g_monthJune[5] = "June";
// ref 0x10015cf0
char g_monthJuly[5] = "July";
// ref 0x10015cf8
char g_monthAugust[7] = "August";
// ref 0x10015d00
char g_monthSeptember[10] = "September";
// ref 0x10015d0c
char g_monthOctober[8] = "October";
// ref 0x10015d14
char g_monthNovember[9] = "November";
// ref 0x10015d20
char g_monthDecember[9] = "December";
// ref 0x10015d2c
char g_formatDateString[17] = "%s %d, %d, %d.%d";
// ref 0x10015d40
char g_shipsIdfPath[26] = "RESOURCE\\WORLDS\\ships.idf";
// ref 0x10015d5c
char g_fieldShipClassCheck[6] = "class";
// ref 0x10015d64
char g_formatShipClassInt[3] = "%d";
// ref 0x10015d68
char g_fieldShipClass[6] = "class";
// ref 0x10015d70
char g_formatShipNameInt[3] = "%d";
// ref 0x10015d74
char g_fieldShipName[5] = "name";
// ref 0x10015d7c
char g_fieldShipType[5] = "type";
// ref 0x10015d84
char g_formatShipCapacityInt[3] = "%d";
// ref 0x10015d88
char g_fieldShipCapacity[9] = "capacity";
// ref 0x10015d94
char g_formatShipMaxCrewInt[3] = "%d";
// ref 0x10015d98
char g_fieldShipMaxCrew[8] = "maxcrew";
// ref 0x10015da0
char g_formatShipMinCrewInt[3] = "%d";
// ref 0x10015da4
char g_fieldShipMinCrew[8] = "mincrew";
// ref 0x10015dac
char g_formatShipLengthInt[3] = "%d";
// ref 0x10015db0
char g_fieldShipLength[7] = "length";
// ref 0x10015db8
char g_formatSpeedRate[3] = "%f";
// ref 0x10015dbc
char g_fieldShipSpeedRate[10] = "speedrate";
// ref 0x10015dc8
char g_formatTurnRate[3] = "%f";
// ref 0x10015dcc
char g_fieldShipTurnRate[9] = "turnrate";
// ref 0x10015dd8
char g_formatShipHitPointInt[3] = "%d";
// ref 0x10015ddc
char g_fieldShipHitPoint[9] = "hitpoint";
// ref 0x10015de8
char g_formatShipDraftPair[6] = "%d,%d";
// ref 0x10015df0
char g_fieldShipDraft[6] = "draft";
// ref 0x10015df8
char g_formatShipDamageMinInt[3] = "%d";
// ref 0x10015dfc
char g_fieldShipDamageMin[10] = "damagemin";
// ref 0x10015e08
char g_formatShipCannonBackTriple[9] = "%d,%d,%d";
// ref 0x10015e14
char g_fieldShipCannonBack[11] = "cannonback";
// ref 0x10015e20
char g_formatShipCannonForwardInt[3] = "%d";
// ref 0x10015e24
char g_fieldShipCannonForward[14] = "cannonforward";
// ref 0x10015e34
char g_formatShipCannonsTotalInt[3] = "%d";
// ref 0x10015e38
char g_fieldShipCannonsTotal[13] = "cannonstotal";
// ref 0x10015e48
char g_formatShipBuyPriceInt[3] = "%d";
// ref 0x10015e4c
char g_fieldShipBuyPrice[9] = "buyprice";
// ref 0x10015e58
char g_formatShipSellPriceInt[3] = "%d";
// ref 0x10015e5c
char g_fieldShipSellPrice[10] = "sellprice";
// ref 0x10015e68
char g_formatShipWeaponTypeInt[3] = "%d";
// ref 0x10015e6c
char g_fieldShipWeaponType[12] = "weapon_type";
// ref 0x10015e78
char g_formatShipDeckCannonsTriple[9] = "%d,%d,%d";
// ref 0x10015e84
char g_fieldShipDeckCannons[12] = "deckcannons";
// ref 0x10015e90
char g_fieldShipFilename[9] = "filename";
// ref 0x10015e9c
char g_cannonsIdfPath[28] = "RESOURCE\\WORLDS\\cannons.idf";
// ref 0x10015eb8
char g_fieldCannonNameCheck[5] = "name";
// ref 0x10015ec0
char g_fieldCannonFilename[9] = "filename";
// ref 0x10015ecc
char g_formatCannonFireRangeInt[3] = "%d";
// ref 0x10015ed0
char g_fieldCannonFireRange[10] = "firerange";
// ref 0x10015edc
char g_formatCannonDamage[3] = "%f";
// ref 0x10015ee0
char g_fieldCannonDamage[7] = "damage";
// ref 0x10015ee8
char g_formatCannonReloadTimeInt[3] = "%d";
// ref 0x10015eec
char g_fieldCannonReloadTime[11] = "reloadtime";
// ref 0x10015ef8
char g_formatCannonWeightInt[3] = "%d";
// ref 0x10015efc
char g_fieldCannonWeight[7] = "weight";
// ref 0x10015f04
char g_formatCannonPriceInt[3] = "%d";
// ref 0x10015f08
char g_fieldCannonPrice[6] = "price";
// ref 0x10015f10
char g_formatCannonParamsFiveInts[15] = "%d,%d,%d,%d,%d";
// ref 0x10015f20
char g_fieldCannonParams[7] = "params";
// ref 0x10015f28
char g_fieldCannonFilenameRaw[9] = "filename";
// ref 0x10015f34
char g_shellsIdfPath[27] = "RESOURCE\\WORLDS\\shells.idf";
// ref 0x10015f50
char g_fieldShellTypes[11] = "shelltypes";
// ref 0x10015f5c
char g_formatShellClassInt[3] = "%d";
// ref 0x10015f60
char g_fieldShellClass[6] = "class";
// ref 0x10015f68
char g_formatShellIndex[8] = "shell%d";
// ref 0x10015f70
char g_formatShellHullInt[3] = "%d";
// ref 0x10015f74
char g_fieldShellHull[5] = "hull";
// ref 0x10015f7c
char g_formatShellRiggingInt[3] = "%d";
// ref 0x10015f80
char g_fieldShellRigging[8] = "rigging";
// ref 0x10015f88
char g_formatShellCrewInt[3] = "%d";
// ref 0x10015f8c
char g_fieldShellCrew[5] = "crew";
// ref 0x10015f94
char g_formatShellWeightInt[3] = "%d";
// ref 0x10015f98
char g_fieldShellWeight[7] = "weight";
// ref 0x10015fa0
char g_formatShellBuyInt[3] = "%d";
// ref 0x10015fa4
char g_fieldShellBuy[4] = "buy";
// ref 0x10015fa8
char g_formatShellSellInt[3] = "%d";
// ref 0x10015fac
char g_fieldShellSell[5] = "sell";
// ref 0x10015fb4
char g_formatShellRangeAdjustInt[3] = "%d";
// ref 0x10015fb8
char g_fieldShellRangeAdjust[12] = "rangeadjust";
// ref 0x10015fc4
char g_fieldShellFilename[9] = "filename";
// ref 0x10015fd0
char g_nationsIdfPath[28] = "RESOURCE\\WORLDS\\nations.idf";
// ref 0x10015fec
char g_fieldNationName[5] = "name";
// ref 0x10015ff4
char g_fieldNationFilename[9] = "filename";
// ref 0x10016000
char g_fieldNationText[5] = "text";
// ref 0x10016008
char g_fieldNationMusic[6] = "music";
// ref 0x10016010
char g_crewIdfPath[25] = "RESOURCE\\WORLDS\\crew.idf";
// ref 0x1001602c
char g_fieldCrewTypes[10] = "crewtypes";
// ref 0x10016038
char g_formatCrewClassInt[3] = "%d";
// ref 0x1001603c
char g_fieldCrewClass[6] = "class";
// ref 0x10016044
char g_formatCrewIndex[7] = "crew%d";
// ref 0x1001604c
char g_formatCrewBuyInt[3] = "%d";
// ref 0x10016050
char g_fieldCrewBuy[4] = "buy";
// ref 0x10016054
char g_officersIdfPath[28] = "RESOURCE\\WORLDS\\officer.idf";
// ref 0x10016070
char g_fieldOfficerName[5] = "name";
// ref 0x10016078
char g_formatOfficerClassInt[3] = "%d";
// ref 0x1001607c
char g_fieldOfficerClass[6] = "class";
// ref 0x10016084
char g_formatOfficerShipClassInt[3] = "%d";
// ref 0x10016088
char g_fieldOfficerShipClass[10] = "shipclass";
// ref 0x10016094
char g_formatOfficerGradationInt[3] = "%d";
// ref 0x10016098
char g_fieldOfficerGradation[10] = "gradation";
// ref 0x100160a4
char g_formatOfficerMinValueInt[3] = "%d";
// ref 0x100160a8
char g_fieldOfficerMin[4] = "min";
// ref 0x100160ac
char g_formatOfficerMaxValueInt[3] = "%d";
// ref 0x100160b0
char g_fieldOfficerMax[4] = "max";
// ref 0x100160b4
char g_formatOfficerSalaryInt[3] = "%d";
// ref 0x100160b8
char g_fieldOfficerSalary[7] = "Salary";
// ref 0x100160c0
char g_fieldOfficerText[5] = "text";
// ref 0x100160c8
char g_fieldOfficerNoExitsText[14] = "no_exits_text";
// ref 0x100160d8
char g_formatOfficerFilenameString[3] = "%s";
// ref 0x100160dc
char g_fieldOfficerFilename[9] = "filename";
// ref 0x100160e8
char g_defaultFieldValue[2] = "0";
// ref 0x100160ec
char g_itemsIdfPath[26] = "RESOURCE\\WORLDS\\items.idf";
// ref 0x10016108
char g_fieldItemName[5] = "name";
// ref 0x10016110
char g_fieldItemFilename[9] = "filename";
// ref 0x1001611c
char g_formatItemFilenameString[3] = "%s";
// ref 0x10016120
char g_fieldItemDescription[12] = "description";
// ref 0x1001612c
char g_formatItemDescriptionString[3] = "%s";
// ref 0x10016130
char g_skillsIdfPath[27] = "RESOURCE\\WORLDS\\skills.idf";
// ref 0x1001614c
char g_fieldSkillName[5] = "name";
// ref 0x10016154
char g_formatSkillFilenameString[3] = "%s";
// ref 0x10016158
char g_fieldSkillFilename[9] = "filename";
// ref 0x10016164
char g_formatSkillUpgradePerPointInt[3] = "%d";
// ref 0x10016168
char g_fieldSkillUpgradePerPoint[18] = "upgrade_per_point";
// ref 0x1001617c
char g_formatSkillMinValueInt[3] = "%d";
// ref 0x10016180
char g_fieldSkillMinValue[10] = "min_value";
// ref 0x1001618c
char g_formatSkillMaxValueInt[3] = "%d";
// ref 0x10016190
char g_fieldSkillMaxValue[10] = "max_value";
// ref 0x1001619c
char g_formatSkillTextString[3] = "%s";
// ref 0x100161a0
char g_fieldSkillText[5] = "text";
// ref 0x100161a8
char g_islandsIdfPath[30] = "RESOURCE\\WORLDS\\islands_x.idf";
// ref 0x100161c8
char g_fieldIslandName[5] = "name";
// ref 0x100161d0
char g_fieldIslandClass[6] = "class";
// ref 0x100161d8
char g_formatIslandMapCellInt[3] = "%d";
// ref 0x100161dc
char g_fieldIslandMapCell[9] = "map_cell";
// ref 0x100161e8
char g_formatIslandTypesTriple[9] = "%d,%d,%d";
// ref 0x100161f4
char g_fieldIslandType[5] = "type";
// ref 0x100161fc
char g_fieldIslandTradeName[11] = "trade_name";
// ref 0x10016208
char g_fieldIslandTown[5] = "town";
// ref 0x10016210
char g_formatIslandNationInt[3] = "%d";
// ref 0x10016214
char g_fieldIslandNation[7] = "nation";
// ref 0x1001621c
char g_errorShipsIdf[24] = "ERROR: Check ships.idf\n";
// ref 0x10016234
char g_errorCannonsIdf[26] = "ERROR: Check cannons.idf\n";
// ref 0x10016250
char g_errorNationsIdf[26] = "ERROR: Check Nations.idf\n";
// ref 0x1001626c
char g_errorOfficersIdf[27] = "ERROR: Check officers.idf\n";
// ref 0x10016288
char g_errorItemsIdf[24] = "ERROR: Check items.idf\n";
// ref 0x100162a0
char g_errorSkillsIdf[25] = "ERROR: Check skills.idf\n";
// ref 0x100162bc
char g_errorIslandsIdf[28] = "ERROR: Check islands_x.idf\n";
// ref 0x100162d8
char g_textureSuffix[4] = ".tf";
// ref 0x100162dc
char g_resourceSystemDirPath[17] = "RESOURCE\\SYSTEM\\";
// ref 0x100162f0
char g_layoutSuffix[5] = ".lay";
// ref 0x100162f8
char g_resourceSystemDirPathUnused[17] = "RESOURCE\\SYSTEM\\";
// ref 0x1001630c
char g_filterSuffix[5] = ".flt";

// ref 0x10016318 (module direction table, 8 pairs)
int g_dirs[8][2] = {{-1, -1}, {0, -1}, {1, -1}, {1, 0}, {1, 1}, {0, 1}, {-1, 1}, {-1, 0}};
