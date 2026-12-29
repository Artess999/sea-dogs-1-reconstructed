// Module string data, reference address order.
// Byte contents are taken from ref/ENGINE.exe at the listed addresses.
#include "ENGINE_strings.h"

char g_strTraceServerRealizeLayers[25] = "SERVER::Realize_Layers()";
char g_strTraceExclusiveEntityExecute[36] = "ExclusiveEntity->Execute(DeltaTime)";
char g_strTraceServerExecuteLayers[34] = "SERVER::Execute(): Layers execute";
char g_strTraceSoundExecute[26] = "CSound.Execute(DeltaTime)";
const char g_strProcessorFeaturePresent[26] = "IsProcessorFeaturePresent";
const char g_strKernel32ModuleName[9] = "KERNEL32";
const char g_strPositiveExponentZero[6] = "e+000";
char *g04_iniKeys[17] = {g_strIniKeyCoreModule,    g_strIniKeyWindowWidth,   g_strIniKeyWindowHeight,
                         g_strIniKeyWindowMode,    g_strIniKeyDdrawDevice,   g_strIniKeyAntialiasMode,
                         g_strIniKeySoundOn,       g_strIniKeyMusicOn,       g_strIniKeyBpp,
                         g_strIniKeyGamma,         g_strIniKeySoundVol,      g_strIniKeyMusicVol,
                         g_strIniKeyTextureDetail, g_strIniKeySystemMonitor, g_strIniKeySleepTime,
                         g_strIniKeyEax,           g_strIniKeyLanguage};
char g_strIniKeyCoreModule[12] = "CORE_MODULE";
char g_strIniKeyWindowWidth[13] = "WINDOW_WIDTH";
char g_strIniKeyWindowHeight[14] = "WINDOW_HEIGHT";
char g_strIniKeyWindowMode[12] = "WINDOW_MODE";
char g_strIniKeyDdrawDevice[13] = "DDRAW_DEVICE";
char g_strIniKeyAntialiasMode[15] = "ANTIALIAS_MODE";
char g_strIniKeySoundOn[9] = "SOUND_ON";
char g_strIniKeyMusicOn[9] = "MUSIC_ON";
char g_strIniKeyBpp[4] = "BPP";
char g_strIniKeyGamma[6] = "GAMMA";
char g_strIniKeySoundVol[10] = "SOUND_VOL";
char g_strIniKeyMusicVol[10] = "MUSIC_VOL";
char g_strIniKeyTextureDetail[15] = "TEXTURE_DETAIL";
char g_strIniKeySystemMonitor[15] = "SYSTEM_MONITOR";
char g_strIniKeySleepTime[11] = "SLEEP_TIME";
char g_strIniKeyEax[4] = "EAX";
char g_strIniKeyLanguage[9] = "LANGUAGE";
char g_strIniValueCore[5] = "core";
char g_strIniValueEnglish[8] = "ENGLISH";
char g_strNoneAlt[5] = "none";
char g_strNone[5] = "none";
char g_strStormEngineVersionFormat[24] = "STORM ENGINE v %d.%d %s";
char g_strScreenshotTgaName[13] = "shot0000.tga";
