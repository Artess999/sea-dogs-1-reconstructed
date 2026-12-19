// Module globals (TOWN reference .data layout).
#include <windows.h>
#include "sound_api.h"
#include "api2d.h"
#include "TOWN.h"

TWN_PATH * lpFileName = 0;
TWN_FONT * ArgList = 0;
VAPI * dword_1001F508 = 0;
VAPI_DISPATCH_OBJECT * dword_1001F50C = 0;
API2D * dword_1001F510 = 0;
SOUND_API * dword_1001F514 = 0;
API2D * dword_10041CF4 = 0;
TWN_DATA * dword_1001DC78 = 0;

dword dword_1001C160 = 0xFFFFFFFF;
dword dword_1001C164 = 0xFFFFFFFF;
dword dword_1001C168 = 1;
dword dword_1001DC18 = 0;
dword dword_1001DC70 = 0;
dword dword_1001DC74 = 0;
dword dword_1001EC7C = 0;
dword dword_1001ED90 = 0;

dword unk_1001ED94[32][8];
dword dword_1001F1DC[10][8];

dword dword_1001F31C = 0;
dword unk_1001F320[3];
dword dword_1001F334 = 0;
dword dword_1001F338 = 0;
dword dword_1001F33C = 0;
dword dword_1001F348 = 0;
dword dword_1001F34C = 0;
dword dword_1001F350 = 0;
dword dword_1001F35C = 0;
TWN_WINDOW_BASE * dword_1001F360[32];
dword dword_1001F518 = 0;
dword dword_1001F51C = 0;
dword dword_1001F524 = 0;
dword dword_1001F528 = 0;
void * dword_1001F52C = 0;
void * dword_1001F534 = 0;
void * dword_1001F538 = 0;
void * dword_1001F53C = 0;
void * dword_1001F540 = 0;
dword dword_1001F544 = 0;
void * dword_1001F548 = 0;
void * dword_1001F54C = 0;
dword dword_1001F550 = 0;
dword dword_1001F554 = 0;
dword dword_1001F558 = 0;
dword dword_1001F55C = 0;
char unk_1001F560[4];
char unk_1001F564[4];
char unk_1001F568[4];
char byte_1001F56C[4];
char unk_1001F570[4];
char byte_1001F574[4];
char byte_1001F578[4];
char byte_1001F57C[4];
dword dword_1001F580 = 0;
dword dword_1001F584 = 0;
dword dword_1001F588 = 0;
dword dword_1001F58C = 0;
dword dword_1001F5A0 = 0;
dword dword_1001F5A4 = 0;
dword dword_1001F5A8 = 0;
dword dword_1001F5AC = 0;
dword dword_1001F5B0 = 0;
dword dword_1001F5C8 = 0;
dword dword_1001F5D0 = 0;
dword dword_1001F5D4 = 0;
byte byte_1001F5D8[4];
dword dword_1001F5DC = 0;
dword dword_1001F5E0 = 0;
char byte_1001F5E4[4];
char unk_1001F5E8[0x400][128];
dword dword_1003F5E8[0x400];
dword dword_100405E8 = 0;
word word_10041CF8 = 0;
word word_10041CFC = 0;

dword dword_1001CFC8 = 0xFFFFFFFF;
dword dword_1001CFCC = 3000;
dword dy = 3000;
float flt_1001CFD4 = 1.0f;
float flt_1001CFD8 = 1.0f;
dword dword_1001CFDC = 0xFFFFFFFF;
float flt_1001F194 = 0.0f;
float flt_1001F1D8 = 0.0f;
char byte_1001F598[4];
char byte_1001F59C[4];
char Default[4];

dword dword_1001DC08 = 0;
dword dword_1001DC0C = 0;
dword dword_1001DC10 = 0;
dword dword_1001DC14 = 0;
dword dword_1001DC1C = 0;
TWN_UI_MANAGER unk_1001DC20;

char unk_1001DBC0[4];
char byte_1001DBC4[4];
char unk_1001DBC8[4];
char byte_1001DBCC[4];
char byte_1001DBD0[4];
char byte_1001DBD4[4];
char byte_1001DBD8[4];
char byte_1001DBDC[4];
char byte_1001DBE0[4];
char unk_1001DBE4[4];
void * dword_1001DBE8[8];

char ReturnedString[4096];
