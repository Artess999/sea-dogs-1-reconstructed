#include "MENU.h"
#include "sound_api.h"
#include "api2d.h"

MenuPath * lpFileName = 0;
MenuFont * ArgList = 0;
VAPI * dword_1001F768 = 0;
VAPI_DISPATCH_OBJECT * dword_1001F76C = 0;
API2D * dword_1001F770 = 0;
SOUND_API * dword_1001F774 = 0;
void * dword_1001F778 = 0;

CreditsWindow * dword_1001F7A4 = 0;
KeyControlsWindow * dword_1001F7A0 = 0;
LoadGameWindow * dword_1001F794 = 0;
MainMenuWindow * dword_1001F788 = 0;
MessageBoxWindow * dword_1001F79C = 0;
OptionsWindow * dword_1001F78C = 0;
SaveGameWindow * dword_1001F790 = 0;
MenuWorld * dword_1001DBFC = 0;

MenuWindowBase * dword_1001F4BC[7];

dword dword_1001EDF4 = 0;
dword dword_1001F77C = 0;
dword dword_1001F784 = 0;
dword dword_1001B7B0 = 0xFFFFFFFF;
dword dword_1001B7B4 = 0xFFFFFFFF;
dword dword_1001B7DC = 2;
void * dword_1001F7A8 = 0;
dword dword_1001F7AC = 0;
dword dword_1001F7B4 = 0;
dword dword_1001F7B8 = 0;
dword dword_1001F7BC = 0;

MenuUiManager unk_1001DBA8;

RECT dword_1001DB90;

dword dword_1001DB58 = 0;
dword dword_1001DB5C = 0;
dword dword_1001DBA0 = 0;
dword dword_1001DBF8 = 0;

dword dword_1001CF70 = 0xFFFFFFFF;
dword dword_1001CF74 = 3000;
dword dy = 3000;
dword dword_1001CF84 = 0xFFFFFFFF;

dword dword_1001F464 = 0;
dword dword_1001F474 = 0;
dword dword_1001F47C = 0;
dword dword_1001F480 = 0;
dword dword_1001F484 = 0;
dword dword_1001F490 = 0;
dword dword_1001F494 = 0;
dword dword_1001F498 = 0;
dword unk_1001F468[3];
void * dword_1001F4A4 = 0;
float flt_1001F2DC = 0.0f;
float flt_1001F320 = 0.0f;

dword dword_1001F7E4 = 0;
dword dword_1001F7E8 = 0;
dword dword_1001F7EC = 0;
dword dword_1001F7F0 = 0;
byte byte_1001F7FC[4];
byte byte_1001F800[4];
dword dword_1001F804 = 0;
dword dword_1001F808 = 0;
dword dword_1001F80C = 0;
dword dword_1001F810 = 0;
dword dword_1001F814 = 0;
dword dword_1001F82C = 0;
dword dword_1001F834 = 0;
dword dword_1001F838 = 0;
dword dword_1001F840 = 0;
dword dword_1001F844 = 0;
byte byte_1001F83C = 0;
byte byte_1001F848[4];
char byte_1001F50C[0x100];
char ReturnedString[0x1000];
char String1[36];
char unk_1001F7C0[4];
char unk_1001DB54[4];
char unk_1001DB60[4];
char unk_1001F7E0[4];
byte byte_1001CECC = 0x40;
byte byte_1001CFA0 = 0x2c;

dword dword_1001EE64 = 0;
float flt_1001EE68 = 0.0f;
dword dword_1001EE14 = 0;
dword dword_1001EE18 = 0;
dword dword_1001EE90 = 0;
dword dword_1001EEA0 = 0;
dword dword_1001EEEC[256];
float flt_1001EE1C = 0.0f;
float flt_1001EE20 = 0.0f;

char unk_1001F850[1024][128];
dword dword_1003F850[1024];
dword dword_10040850 = 0;
API2D * dword_10041F5C = 0;
word word_10041F60 = 0;
word word_10041F64 = 0;
word unk_10040A5C[0xA80];
