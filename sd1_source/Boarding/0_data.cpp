#include <windows.h>
#include "log.h"
#include "Boarding.h"

// The action definition table (0x10011040). The final entry is the null
// terminator scanned by CBoarding::LoadActions' loader.
BRD_ACTION_DEF g_actionDefs[19] = {{g_strToAttackPos, 0x82, 0.0f},
                                   {g_strHit2, 0x65, 15.0f},
                                   {g_strHit1, 0x66, 10.0f},
                                   {g_strHit3, 0x67, 10.0f},
                                   {g_strHit4, 0x68, 15.0f},
                                   {g_strBlock2, 0x6D, 3.0f},
                                   {g_strBlock1, 0x6E, 2.0f},
                                   {g_strBlock3, 0x6F, 2.0f},
                                   {g_strBlock4, 0x70, 3.0f},
                                   {g_strTurnRightAttack, 0x69, 4.0f},
                                   {g_strTurnRightAttack_2, 0x6A, 4.0f},
                                   {g_strTurnRightAttack_3, 0x6B, 4.0f},
                                   {g_strTurnRightAttack_4, 0x6C, 4.0f},
                                   {g_strPause1, 0x3D, 0.0f},
                                   {g_strPause2, 0x3E, 0.0f},
                                   {g_strPause3, 0x3F, 0.0f},
                                   {g_strDeath1, 0x29, 0.0f},
                                   {g_strDeath2, 0x2A, 0.0f},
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
char g_strBFEngl[] = "b_fengl";
char g_strEFEngl[] = "e_fengl";
char g_strPirate[] = "pirate";
char g_strBFPirat[] = "b_fpirat";
char g_strEFPirat[] = "e_fpirat";
char g_strFrance[] = "france";
char g_strBFFrance[] = "b_ffrance";
char g_strEFFrance[] = "e_ffrance";
char g_strSpain[] = "spain";
char g_strBFSpain[] = "b_fspain";
char g_strEFSpain[] = "e_fspain";
char g_strError[] = "error";
char g_strResourceWorldsFortBrdIdf[] = "resource\\worlds\\fortbrd.idf";
char g_strToAll[] = "to_all";
char g_strBEngl[] = "b_engl";
char g_strEEngl[] = "e_engl";
char g_strBPirat[] = "b_pirat";
char g_strEPirat[] = "e_pirat";
char g_strBFrance[] = "b_france";
char g_strEFrance[] = "e_france";
char g_strBSpain[] = "b_spain";
char g_strESpain[] = "e_spain";
char g_strKayutaCff[] = "kayuta.cff";
char g_strModel[] = "model";
char g_strLs[] = "ls";
char g_strResourceWorldsBrdMovesIdf[] = "resource\\worlds\\brd_moves.idf";
char g_strClass[] = "class";
char g_strClass_2[] = "class";
char g_strModelMan[] = "model";
char g_strResourceWorldsCharactersBrdMansIdf[] = "resource\\worlds\\characters\\brd_mans.idf";
char g_strEngl[] = "engl";
char g_strModelEngl[] = "model";
char g_strFrnc[] = "frnc";
char g_strModelFrnc[] = "model";
char g_strSpan[] = "span";
char g_strModelSpan[] = "model";
char g_strPira[] = "pira";
char g_strModelPira[] = "model";
char g_strOthe[] = "othe";
char g_strModelOther[] = "model";
char g_strModelOtherNext[] = "model";
char g_strEngl_2[] = "engl";
char g_strPira_2[] = "pira";
char g_strFrnc_2[] = "frnc";
char g_strSpan_2[] = "span";
char g_strModelTemplate[] = "model";
char g_strModels[] = "models";
char g_strFormatInt[] = "%i";
char g_strCffSuffix[] = ".cff";
char g_strLsModel[] = "ls";
char g_strSwout[] = "swout";
char g_strSwin[] = "swin";
char g_strShader[] = "shader";
char g_strLll[] = "lll";
char g_strLll_2[] = "lll";
char g_strUnderscore[] = "_";
char g_strS[] = "s";
char g_strRansack[] = "ransack";
char g_strLl[] = "ll";
char g_strSs[] = "ss";
char g_strLl_2[] = "ll";
char g_strUnderscore_2[] = "_";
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
