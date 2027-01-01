#ifndef _ENGINE_STRINGS_H_
#define _ENGINE_STRINGS_H_

#define ENGINE_INI_KEY_COUNT 17
#define ENGINE_INI_LEGACY_KEY_COUNT 7

extern const char g_strTraceServerHardwareRestart[];
extern const char g_strTraceServerRealize[];
extern const char g_strTraceServerRealizeCore[];

extern const char g_strTraceServerRealizeLayers[];

extern const char g_strTraceServerProcessSystemMessages[];
extern const char g_strTraceServerProcessMessages[];

extern const char g_strTraceExclusiveEntityExecute[];

extern const char g_strTraceServerExecuteLayers[];

extern const char g_strTraceSoundExecute[];

extern char *g_iniKeyNames[ENGINE_INI_KEY_COUNT];

extern char g_strScreenshotTgaName[];

#endif
