#include "g04_common.h"

// Error message / render state globals referenced by this group.
char g_localErrorText[256];
float g_accumulatedArea;
int g_animationUpdateCount;
float g_secondTextureScale = 1.0f;
float g_depthFogScale = 0.02f;

// Module strings that are absent from the generated string table.
char g_strResourceImagesDirG04[17] = "RESOURCE\\IMAGES\\";
char g_strIniKeyBpp[4] = "BPP";
char g_strIniKeyEax[4] = "EAX";

// engine.ini key-name table (reference 0x437064).
char *g04_iniKeys[17] = {g_strIniKeyCoreModule,    g_strIniKeyWindowWidth,   g_strIniKeyWindowHeight,
                         g_strIniKeyWindowMode,    g_strIniKeyDdrawDevice,   g_strIniKeyAntialiasMode,
                         g_strIniKeySoundOn,       g_strIniKeyMusicOn,       g_strIniKeyBpp,
                         g_strIniKeyGamma,         g_strIniKeySoundVol,      g_strIniKeyMusicVol,
                         g_strIniKeyTextureDetail, g_strIniKeySystemMonitor, g_strIniKeySleepTime,
                         g_strIniKeyEax,           g_strIniKeyLanguage};
