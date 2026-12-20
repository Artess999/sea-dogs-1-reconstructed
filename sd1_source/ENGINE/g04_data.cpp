#include "g04_common.h"

// Error message / render state globals referenced by this group.
char byte_44D4CC[256];
float dword_44D5CC;
int dword_44D6D4;
float dword_4373F4 = 1.0f;
float flt_437404 = 0.02f;

// Module strings that are absent from the generated string table.
char g04_aResourceImages[17] = "RESOURCE\\IMAGES\\";
char g04_aBpp[4] = "BPP";
char g04_aEax[4] = "EAX";

// engine.ini key-name table (reference 0x437064).
char * g04_iniKeys[17] = { aCoreModule,      aWindowWidth_0, aWindowHeight_0, aWindowMode_0,  aDdrawDevice_0,
                           aAntialiasMode_0, aSoundOn_0,     aMusicOn,        g04_aBpp,       aGamma,
                           aSoundVol,        aMusicVol,      aTextureDetail,  aSystemMonitor, aSleepTime,
                           g04_aEax,         aLanguage };
