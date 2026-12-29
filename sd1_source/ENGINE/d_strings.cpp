// Module string data, reference address order.
// Byte contents are taken from ref/ENGINE.exe at the listed addresses.
#include "ENGINE_strings.h"
char g_strTraceServerInit[15] = "SERVER::Init()";

extern const char g_strTraceServerHardwareRestart[] = "SERVER::HardwareRestart()";
extern const char g_strTraceServerRealize[] = "SERVER::Realize()";
extern const char g_strTraceServerRealizeCore[] = "SERVER::Realize_Core()";
extern const char g_strTraceServerProcessSystemMessages[] = "SERVER::ProcessSystemMessages()";
extern const char g_strTraceServerProcessMessages[] = "SERVER::ProcessMessages()";

const char g_strTraceServerRealizeLayers[25] = "SERVER::Realize_Layers()";
const char g_strTraceExclusiveEntityExecute[36] = "ExclusiveEntity->Execute(DeltaTime)";
const char g_strTraceServerExecuteLayers[34] = "SERVER::Execute(): Layers execute";
const char g_strTraceSoundExecute[26] = "CSound.Execute(DeltaTime)";
char g_strTraceServerExecute[] = "SERVER::Execute()";
char g_strTraceNewline[] = "\n";
const char g_strProcessorFeaturePresent[26] = "IsProcessorFeaturePresent";
const char g_strKernel32ModuleName[9] = "KERNEL32";
const char g_strPositiveExponentZero[6] = "e+000";
char g_strNoneAlt[5] = "none";
char g_strNone[5] = "none";
char g_strScreenshotTgaName[13] = "shot0000.tga";
