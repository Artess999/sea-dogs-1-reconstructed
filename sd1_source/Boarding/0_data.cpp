#include <windows.h>
#include "log.h"
#include "Boarding.h"

BRD_ACTION_DEF g_actionDefs[BOARDING_ACTION_DEF_COUNT] = {{"to_atack_pos", BRD_ACTION_TO_ATTACK_POS, 0.0f},
                                                          {"hit_2", BRD_ACTION_HIT_2, 15.0f},
                                                          {"hit_1", BRD_ACTION_HIT_1, 10.0f},
                                                          {"hit_3", BRD_ACTION_HIT_3, 10.0f},
                                                          {"hit_4", BRD_ACTION_HIT_4, 15.0f},
                                                          {"block_2", BRD_ACTION_BLOCK_2, 3.0f},
                                                          {"block_1", BRD_ACTION_BLOCK_1, 2.0f},
                                                          {"block_3", BRD_ACTION_BLOCK_3, 2.0f},
                                                          {"block_4", BRD_ACTION_BLOCK_4, 3.0f},
                                                          {"turn_right_atack", BRD_ACTION_TURN_RIGHT_ATTACK_1, 4.0f},
                                                          {"turn_right_atack", BRD_ACTION_TURN_RIGHT_ATTACK_2, 4.0f},
                                                          {"turn_right_atack", BRD_ACTION_TURN_RIGHT_ATTACK_3, 4.0f},
                                                          {"turn_right_atack", BRD_ACTION_TURN_RIGHT_ATTACK_4, 4.0f},
                                                          {"pause_1", BRD_ACTION_PAUSE_1, 0.0f},
                                                          {"pause_2", BRD_ACTION_PAUSE_2, 0.0f},
                                                          {"pause_3", BRD_ACTION_PAUSE_3, 0.0f},
                                                          {"death_1", BRD_ACTION_DEATH_1, 0.0f},
                                                          {"death_2", BRD_ACTION_DEATH_2, 0.0f},
                                                          {0, 0, 0.0f}};

CBoarding *g_boarding;
LOG *g_logObject;
byte g_blockKey;
byte g_attackKey;
