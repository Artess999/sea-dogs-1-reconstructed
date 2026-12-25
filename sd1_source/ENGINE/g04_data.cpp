#include "g04_common.h"

// Error message / render state globals referenced by this group.
char g_localErrorText[256];
float g_accumulatedArea;
int g_animationUpdateCount;
float g_secondTextureScale = 1.0f;
float g_depthFogScale = 0.02f;

// Module strings that are absent from the generated string table.
char g_strResourceImagesDirG04[17] = "RESOURCE\\IMAGES\\";
