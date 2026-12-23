#include <windows.h>
#include "log.h"
#include "Boarding.h"

// The action definition table (0x10011040). The final entry is the null
// terminator scanned by CBoarding::LoadActions' loader.
BRD_ACTION_DEF g_actionDefs[19] = {{g_strToAttackPos, BRD_ACTION_TO_ATTACK_POS, 0.0f},
                                   {g_strHit2, BRD_ACTION_HIT_2, 15.0f},
                                   {g_strHit1, BRD_ACTION_HIT_1, 10.0f},
                                   {g_strHit3, BRD_ACTION_HIT_3, 10.0f},
                                   {g_strHit4, BRD_ACTION_HIT_4, 15.0f},
                                   {g_strBlock2, BRD_ACTION_BLOCK_2, 3.0f},
                                   {g_strBlock1, BRD_ACTION_BLOCK_1, 2.0f},
                                   {g_strBlock3, BRD_ACTION_BLOCK_3, 2.0f},
                                   {g_strBlock4, BRD_ACTION_BLOCK_4, 3.0f},
                                   {g_strTurnRightAttack, BRD_ACTION_TURN_RIGHT_ATTACK_1, 4.0f},
                                   {g_strTurnRightAttack_2, BRD_ACTION_TURN_RIGHT_ATTACK_2, 4.0f},
                                   {g_strTurnRightAttack_3, BRD_ACTION_TURN_RIGHT_ATTACK_3, 4.0f},
                                   {g_strTurnRightAttack_4, BRD_ACTION_TURN_RIGHT_ATTACK_4, 4.0f},
                                   {g_strPause1, BRD_ACTION_PAUSE_1, 0.0f},
                                   {g_strPause2, BRD_ACTION_PAUSE_2, 0.0f},
                                   {g_strPause3, BRD_ACTION_PAUSE_3, 0.0f},
                                   {g_strDeath1, BRD_ACTION_DEATH_1, 0.0f},
                                   {g_strDeath2, BRD_ACTION_DEATH_2, 0.0f},
                                   {0, 0, 0.0f}};

char g_strToAttackPos[] = "to_atack_pos";
char g_strHit2[] = "hit_2";
char g_strHit1[] = "hit_1";
char g_strHit3[] = "hit_3";
char g_strHit4[] = "hit_4";
char g_strBlock2[] = "block_2";
char g_strBlock1[] = "block_1";
char g_strBlock3[] = "block_3";
char g_strBlock4[] = "block_4";
char g_strTurnRightAttack[] = "turn_right_atack";
char g_strTurnRightAttack_2[] = "turn_right_atack";
char g_strTurnRightAttack_3[] = "turn_right_atack";
char g_strTurnRightAttack_4[] = "turn_right_atack";
char g_strPause1[] = "pause_1";
char g_strPause2[] = "pause_2";
char g_strPause3[] = "pause_3";
char g_strDeath1[] = "death_1";
char g_strDeath2[] = "death_2";
char g_strPain[] = "pain";
char g_strBlock[] = "block";
char g_strFinch[] = "finch";
char g_strBfall[] = "bfall";
char g_strDeath[] = "death";
char g_strResourceWorldsCharactersDir[] = "resource\\worlds\\characters\\";
char g_strBIdfSuffix[] = "_b.idf";
char g_strResourceWorldsCharactersBrdAnimIdf[] = "resource\\worlds\\characters\\brd_anim.idf";
char g_strAt[] = "at";
char g_strBoardLog[] = "board.log";
char g_strNotFoundActionFormat[] = "not found action %s, file %s\n";
char g_strStartAction[] = "start_action";
char g_strEndAction[] = "end_action";
char g_strSpeed[] = "speed";
char g_strPower[] = "power";
char g_strAt_2[] = "at";
char g_strBoardLog_2[] = "board.log";
char g_strErrorActionFormat[] = "error action %s, file %s\n";
char g_strShadow[] = "shadow";
char g_strL[] = "l";
char g_strShadow_2[] = "shadow";
char g_strL_2[] = "l";
char g_strBlood[] = "blood";
char g_strMakeLight[] = "make_light";
char g_strL_3[] = "l";
char g_strEngland[] = "england";
char g_strFortBeginEnglishActionRecordKey[] = "b_fengl";
char g_strFortEndEnglishActionRecordKey[] = "e_fengl";
char g_strPirate[] = "pirate";
char g_strFortBeginPirateActionRecordKey[] = "b_fpirat";
char g_strFortEndPirateActionRecordKey[] = "e_fpirat";
char g_strFrance[] = "france";
char g_strFortBeginFrenchActionRecordKey[] = "b_ffrance";
char g_strFortEndFrenchActionRecordKey[] = "e_ffrance";
char g_strSpain[] = "spain";
char g_strFortBeginSpanishActionRecordKey[] = "b_fspain";
char g_strFortEndSpanishActionRecordKey[] = "e_fspain";
char g_strError[] = "error";
char g_strResourceWorldsFortBrdIdf[] = "resource\\worlds\\fortbrd.idf";
char g_strToAll[] = "to_all";
char g_strBeginEnglishActionRecordKey[] = "b_engl";
char g_strEndEnglishActionRecordKey[] = "e_engl";
char g_strBeginPirateActionRecordKey[] = "b_pirat";
char g_strEndPirateActionRecordKey[] = "e_pirat";
char g_strBeginFrenchActionRecordKey[] = "b_france";
char g_strEndFrenchActionRecordKey[] = "e_france";
char g_strBeginSpanishActionRecordKey[] = "b_spain";
char g_strEndSpanishActionRecordKey[] = "e_spain";
char g_strKayutaCff[] = "kayuta.cff";
char g_strModel[] = "model";
char g_strLs[] = "ls";
char g_strResourceWorldsBrdMovesIdf[] = "resource\\worlds\\brd_moves.idf";
char g_strClass[] = "class";
char g_strClass_2[] = "class";
char g_strModelMan[] = "model";
char g_strResourceWorldsCharactersBrdMansIdf[] = "resource\\worlds\\characters\\brd_mans.idf";
char g_strEnglishRecordKey[] = "engl";
char g_strEnglishModelField[] = "model";
char g_strFrenchRecordKey[] = "frnc";
char g_strFrenchModelField[] = "model";
char g_strSpanishRecordKey[] = "span";
char g_strSpanishModelField[] = "model";
char g_strPirateRecordKey[] = "pira";
char g_strPirateModelField[] = "model";
char g_strOtherRecordKey[] = "othe";
char g_strOtherModelField[] = "model";
char g_strOtherModelNextField[] = "model";
char g_strEnglishFallbackRecordKey[] = "engl";
char g_strPirateFallbackRecordKey[] = "pira";
char g_strFrenchFallbackRecordKey[] = "frnc";
char g_strSpanishFallbackRecordKey[] = "span";
char g_strModelTemplate[] = "model";
char g_strModels[] = "models";
char g_strLsModel[] = "ls";
char g_strSwout[] = "swout";
char g_strSwin[] = "swin";
char g_strShader[] = "shader";
char g_strLll[] = "lll";
char g_strLll_2[] = "lll";
char g_strS[] = "s";
char g_strRansack[] = "ransack";
char g_strLl[] = "ll";
char g_strSs[] = "ss";
char g_strLl_2[] = "ll";
char g_strS_2[] = "s";
char g_strRansack_2[] = "ransack";
char g_strLl_3[] = "ll";
char g_strSs_2[] = "ss";
char g_strLl_4[] = "ll";
char g_strS_3[] = "s";
char g_strBoardingBrdLeftTf[] = "boarding\\brd_left.tf";
char g_strBoardingBrdRightTf[] = "boarding\\brd_right.tf";
char g_strBoardingBrdMaskTf[] = "boarding\\brd_mask.tf";
char g_strBoardingEngybrTf[] = "boarding\\engybrr.tf";
char g_strFontsFont10hTff[] = "fonts\\_font10h.tff";
char g_strFontsFont10hTf[] = "fonts\\_font10h.tf";
char g_strFormatInt_2[] = "%i";
char g_strFormatInt_3[] = "%i";
char g_strStoneStepLeft[] = "stonestepl";
char g_strWoodStepLeft[] = "woodstepl";
char g_strStoneStepRight[] = "stonestepr";
char g_strWoodStepRight[] = "woodstepr";

// BSS block: module state and cross-reference pointer.
CBoarding *g_boarding;
LOG *g_logObject;
byte g_blockKey;
byte g_attackKey;
