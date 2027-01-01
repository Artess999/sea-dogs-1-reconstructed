#include "TOOLS_TACTIC.h"

int g_widgetOwner = -1;
char g_strWeatherNames[WEATHER_NAME_COUNT][WEATHER_NAME_CAPACITY] = {"fair", "dull", "storm", "hurricane"};
int g_compassTexture = INVALID_TEXTURE;
float g_mapScale = 0.2f;
int g_formation2[TACTIC_FORMATION_COUNT][TACTIC_FORMATION_2_SHIP_COUNT] = {{40, 41}, {40, 49}, {49, 39},
                                                                           {40, 48}, {40, 50}, {40, 32}};
int g_formation3[TACTIC_FORMATION_COUNT][TACTIC_FORMATION_3_SHIP_COUNT] = {{40, 39, 41}, {40, 31, 49}, {49, 39, 41},
                                                                           {40, 48, 50}, {40, 30, 50}, {40, 32, 48}};
int g_formation4[TACTIC_FORMATION_COUNT][TACTIC_FORMATION_4_SHIP_COUNT] = {
    {40, 39, 38, 41}, {40, 31, 49, 58}, {48, 29, 50, 33}, {39, 41, 56, 60}, {40, 30, 50, 60}, {40, 32, 48, 56}};
int g_formation5[TACTIC_FORMATION_COUNT][TACTIC_FORMATION_5_SHIP_COUNT] = {{40, 38, 39, 41, 42}, {40, 31, 22, 49, 58},
                                                                           {58, 48, 29, 50, 33}, {31, 39, 41, 56, 60},
                                                                           {40, 20, 30, 50, 60}, {40, 32, 48, 56, 24}};
int g_formation6[TACTIC_FORMATION_COUNT][TACTIC_FORMATION_6_SHIP_COUNT] = {
    {40, 37, 38, 39, 41, 42}, {40, 67, 31, 22, 49, 58}, {57, 19, 38, 59, 42, 25},
    {21, 23, 38, 55, 61, 42}, {40, 20, 30, 50, 60, 70}, {40, 32, 48, 56, 24, 64}};
int g_formation7[TACTIC_FORMATION_COUNT][TACTIC_FORMATION_7_SHIP_COUNT] = {
    {40, 37, 38, 39, 41, 42, 43}, {40, 67, 31, 22, 49, 58, 13}, {67, 10, 29, 48, 50, 33, 16},
    {13, 30, 32, 47, 51, 64, 70}, {40, 10, 20, 30, 50, 60, 70}, {40, 16, 24, 32, 48, 56, 64}};
int g_formation8[TACTIC_FORMATION_COUNT][TACTIC_FORMATION_8_SHIP_COUNT] = {
    {40, 36, 37, 38, 39, 41, 42, 43}, {40, 67, 31, 22, 49, 58, 13, 76}, {57, 0, 19, 38, 59, 42, 25, 8},
    {21, 23, 38, 55, 72, 80, 61, 42}, {40, 10, 20, 30, 50, 60, 70, 80}, {40, 16, 24, 32, 48, 56, 64, 72}};

VAPI *g_widgetApi;
dword unk_fbb4;
VAPI *g_api;
VAPI *g_extraApi;
int g_started;
dword unk_fbc4;
RECT_F g_mapRect;
int g_screenWidth;
int g_screenHeight;
dword g_mapPixelDataSize = 0;
dword unk_fbe4 = 0;
dword unk_fbe8 = 0;
dword unk_fbec = 0;
float g_drawScale = 0.0f;
dword g_tornadoEnabled;
dword g_rainEnabled;
dword g_lensflareEnabled;
char g_emptyText0[TACTIC_EMPTY_TEXT_CAPACITY];
char g_emptyText1[TACTIC_EMPTY_TEXT_CAPACITY];
char g_emptyText2[TACTIC_EMPTY_TEXT_CAPACITY];
char g_emptyText3[TACTIC_EMPTY_TEXT_CAPACITY];
char g_emptyText4[TACTIC_EMPTY_TEXT_CAPACITY];
char g_emptyText5[TACTIC_EMPTY_TEXT_CAPACITY];
char g_emptyText6[TACTIC_EMPTY_TEXT_CAPACITY];
