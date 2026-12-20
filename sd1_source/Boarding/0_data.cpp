#include <windows.h>
#include "log.h"
#include "Boarding.h"

// The action definition table (0x10011040). The final entry is the null
// terminator scanned by CBoarding::LoadActions' loader.
BRD_ACTION_DEF g_actionDefs[19] = { { aToAtackPos, 0x82, 0.0f },
                                    { aHit2, 0x65, 15.0f },
                                    { aHit1, 0x66, 10.0f },
                                    { aHit3, 0x67, 10.0f },
                                    { aHit4, 0x68, 15.0f },
                                    { aBlock2, 0x6D, 3.0f },
                                    { aBlock1, 0x6E, 2.0f },
                                    { aBlock3, 0x6F, 2.0f },
                                    { aBlock4, 0x70, 3.0f },
                                    { aTurnRightAtack, 0x69, 4.0f },
                                    { aTurnRightAtack_0, 0x6A, 4.0f },
                                    { aTurnRightAtack_1, 0x6B, 4.0f },
                                    { aTurnRightAtack_2, 0x6C, 4.0f },
                                    { aPause1, 0x3D, 0.0f },
                                    { aPause2, 0x3E, 0.0f },
                                    { aPause3, 0x3F, 0.0f },
                                    { aDeath1, 0x29, 0.0f },
                                    { aDeath2, 0x2A, 0.0f },
                                    { 0, 0, 0.0f } };

char aToAtackPos[] = "to_atack_pos";
char aHit2[] = "hit_2";
char aHit1[] = "hit_1";
char aHit3[] = "hit_3";
char aHit4[] = "hit_4";
char aBlock2[] = "block_2";
char aBlock1[] = "block_1";
char aBlock3[] = "block_3";
char aBlock4[] = "block_4";
char aTurnRightAtack[] = "turn_right_atack";
char aTurnRightAtack_0[] = "turn_right_atack";
char aTurnRightAtack_1[] = "turn_right_atack";
char aTurnRightAtack_2[] = "turn_right_atack";
char aPause1[] = "pause_1";
char aPause2[] = "pause_2";
char aPause3[] = "pause_3";
char aDeath1[] = "death_1";
char aDeath2[] = "death_2";
char aPain[] = "pain";
char aBlock[] = "block";
char aFinch[] = "finch";
char aBfall[] = "bfall";
char aDeath[] = "death";
char aResourceWorlds_2[] = "resource\\worlds\\characters\\";
char aBIdf[] = "_b.idf";
char aResourceWorlds_3[] = "resource\\worlds\\characters\\brd_anim.idf";
char aAt[] = "at";
char aBoardLog[] = "board.log";
char aNotFoundAction[] = "not found action %s, file %s\n";
char aStartAction[] = "start_action";
char aEndAction[] = "end_action";
char aSpeed[] = "speed";
char aPower[] = "power";
char aAt_0[] = "at";
char aBoardLog_0[] = "board.log";
char aErrorActionSFi[] = "error action %s, file %s\n";
char aShadow[] = "shadow";
char aL[] = "l";
char aShadow_0[] = "shadow";
char aL_0[] = "l";
char aBlood[] = "blood";
char aMakeLight[] = "make_light";
char aL_1[] = "l";
char aEngland[] = "england";
char aBFengl[] = "b_fengl";
char aEFengl[] = "e_fengl";
char aPirate[] = "pirate";
char aBFpirat[] = "b_fpirat";
char aEFpirat[] = "e_fpirat";
char aFrance[] = "france";
char aBFfrance[] = "b_ffrance";
char aEFfrance[] = "e_ffrance";
char aSpain[] = "spain";
char aBFspain[] = "b_fspain";
char aEFspain[] = "e_fspain";
char aError[] = "error";
char aResourceWorlds[] = "resource\\worlds\\fortbrd.idf";
char aToAll[] = "to_all";
char aBEngl[] = "b_engl";
char aEEngl[] = "e_engl";
char aBPirat[] = "b_pirat";
char aEPirat[] = "e_pirat";
char aBFrance[] = "b_france";
char aEFrance[] = "e_france";
char aBSpain[] = "b_spain";
char aESpain[] = "e_spain";
char aKayutaCff[] = "kayuta.cff";
char aModel[] = "model";
char aLs[] = "ls";
char aResourceWorlds_0[] = "resource\\worlds\\brd_moves.idf";
char aClass[] = "class";
char aClass_0[] = "class";
char aModel_0[] = "model";
char aResourceWorlds_1[] = "resource\\worlds\\characters\\brd_mans.idf";
char aEngl[] = "engl";
char aModel_1[] = "model";
char aFrnc[] = "frnc";
char aModel_2[] = "model";
char aSpan[] = "span";
char aModel_3[] = "model";
char aPira[] = "pira";
char aModel_4[] = "model";
char aOthe[] = "othe";
char aModel_5[] = "model";
char aModel_6[] = "model";
char aEngl_0[] = "engl";
char aPira_0[] = "pira";
char aFrnc_0[] = "frnc";
char aSpan_0[] = "span";
char aModel_7[] = "model";
char aModels[] = "models";
char aFormat[] = "%i";
char aCff[] = ".cff";
char aLs_1[] = "ls";
char aSwout[] = "swout";
char aSwin[] = "swin";
char aShader[] = "shader";
char aLll[] = "lll";
char aLll_0[] = "lll";
char aUnderscore[] = "_";
char aS_0[] = "s";
char aRansack[] = "ransack";
char aLl[] = "ll";
char aSs[] = "ss";
char aLl_0[] = "ll";
char aUnderscore_0[] = "_";
char aS_1[] = "s";
char aRansack_0[] = "ransack";
char aLl_1[] = "ll";
char aSs_0[] = "ss";
char aLl_2[] = "ll";
char aS[] = "s";
char aBoardingBrdLef[] = "boarding\\brd_left.tf";
char aBoardingBrdRig[] = "boarding\\brd_right.tf";
char aBoardingBrdMas[] = "boarding\\brd_mask.tf";
char aBoardingEngybr[] = "boarding\\engybrr.tf";
char aFontsFont10hTf[] = "fonts\\_font10h.tff";
char aFontsFont10hTf_0[] = "fonts\\_font10h.tf";
char aI_0[] = "%i";
char aI_1[] = "%i";
char aStonestepl[] = "stonestepl";
char aWoodstepl[] = "woodstepl";
char aStonestepr[] = "stonestepr";
char aWoodstepr[] = "woodstepr";

// BSS block: module state and cross-reference pointer.
CBoarding * g_boarding;
LOG * g_logObject;
byte g_blockKey;
byte g_attackKey;
