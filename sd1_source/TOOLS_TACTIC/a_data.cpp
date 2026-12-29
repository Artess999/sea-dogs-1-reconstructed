// Module initialized data generated from the reference .data block.
#include "TOOLS_TACTIC.h"

char g_strSpace[] = " ";

int g_widgetOwner = -1;
char g_strWeatherNames[4][32] = {"fair", "dull", "storm", "hurricane"};
int g_compassTexture = INVALID_TEXTURE;
float g_mapScale = 0.2f;
int g_formation2[6][2] = {{40, 41}, {40, 49}, {49, 39}, {40, 48}, {40, 50}, {40, 32}};
int g_formation3[6][3] = {{40, 39, 41}, {40, 31, 49}, {49, 39, 41}, {40, 48, 50}, {40, 30, 50}, {40, 32, 48}};
int g_formation4[6][4] = {{40, 39, 38, 41}, {40, 31, 49, 58}, {48, 29, 50, 33},
                          {39, 41, 56, 60}, {40, 30, 50, 60}, {40, 32, 48, 56}};
int g_formation5[6][5] = {{40, 38, 39, 41, 42}, {40, 31, 22, 49, 58}, {58, 48, 29, 50, 33},
                          {31, 39, 41, 56, 60}, {40, 20, 30, 50, 60}, {40, 32, 48, 56, 24}};
int g_formation6[6][6] = {{40, 37, 38, 39, 41, 42}, {40, 67, 31, 22, 49, 58}, {57, 19, 38, 59, 42, 25},
                          {21, 23, 38, 55, 61, 42}, {40, 20, 30, 50, 60, 70}, {40, 32, 48, 56, 24, 64}};
int g_formation7[6][7] = {{40, 37, 38, 39, 41, 42, 43}, {40, 67, 31, 22, 49, 58, 13}, {67, 10, 29, 48, 50, 33, 16},
                          {13, 30, 32, 47, 51, 64, 70}, {40, 10, 20, 30, 50, 60, 70}, {40, 16, 24, 32, 48, 56, 64}};
int g_formation8[6][8] = {{40, 36, 37, 38, 39, 41, 42, 43}, {40, 67, 31, 22, 49, 58, 13, 76},
                          {57, 0, 19, 38, 59, 42, 25, 8},   {21, 23, 38, 55, 72, 80, 61, 42},
                          {40, 10, 20, 30, 50, 60, 70, 80}, {40, 16, 24, 32, 48, 56, 64, 72}};

// Module BSS state (reference 0x1000FBB0..0x1000FC1B).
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
char g_emptyText0[4];
char g_emptyText1[4];
char g_emptyText2[4];
char g_emptyText3[4];
char g_emptyText4[4];
char g_emptyText5[4];
char g_emptyText6[4];
