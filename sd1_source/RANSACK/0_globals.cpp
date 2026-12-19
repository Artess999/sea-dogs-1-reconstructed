// Module globals for RANSACK (ref .data layout).
#include "RANSACK.h"
#include "sound_api.h"
#include "api2d.h"

RansackPath * lpFileName = 0;
RansackFont * ArgList = 0;
VAPI * dword_1001C038 = 0;
VAPI_DISPATCH_OBJECT * dword_1001C03C = 0;
API2D * dword_1001C040 = 0;
SOUND_API * dword_1001C044 = 0;
API2D * dword_1003E814 = 0;

dword dword_10018210 = 0xFFFFFFFF;
dword dword_10018218 = 0xFFFFFFFF;
dword dword_1001821C = 0xFFFFFFFF;
dword dword_10018240 = 2;
dword dword_10018CCC = 1;
dword dword_10019C08 = 0xFFFFFFFF;
dword dword_10019C0C = 3000;
float flt_10019C14 = 1.0f;
float flt_10019C18 = 1.0f;
dword dword_10019C1C = 0xFFFFFFFF;

dword dword_1001A828 = 0;
dword dword_1001A82C = 0;
dword dword_1001A830 = 0;
dword dword_1001A834 = 0;
dword dword_1001A838 = 0;
dword dword_1001A890 = 0;
RansackWorld * dword_1001A894 = 0;

dword dword_1001B8A8 = 0;
dword dword_1001B8BC[0x800];
dword unk_1001B8AC[32][8];
dword dword_1001BCF4[10][8];
dword unk_1001BE38[3];
dword dword_1001BD24 = 0;
dword dword_1001BD28 = 0;
dword dword_1001BD2C = 0;
dword dword_1001BD44 = 0;
dword dword_1001BD48 = 0;
dword dword_1001BD4C = 0;
dword dword_1001BE34 = 0;
dword dword_1001BE44 = 0;
dword dword_1001BE4C = 0;
dword dword_1001BE50 = 0;
dword dword_1001BE54 = 0;
dword dword_1001BE60 = 0;
dword dword_1001BE64 = 0;
dword dword_1001BE68 = 0;
dword dword_1001BE74 = 0;
void * dword_1001BE8C[32];
float flt_1001BCAC = 0.0f;
float flt_1001BCF0 = 0.0f;

dword dword_1001C048 = 0;
dword dword_1001C050 = 0;
void * dword_1001C058 = 0;
void * dword_1001C05C = 0;
void * dword_1001C060 = 0;
void * dword_1001C064 = 0;
void * dword_1001C068 = 0;
dword dword_1001C06C = 0;
dword dword_1001C070 = 0;
dword dword_1001C074 = 0;
dword dword_1001C078 = 0;
dword dword_1001C07C = 0;
dword dword_1001C0A0 = 0;
dword dword_1001C0A4 = 0;
dword dword_1001C0A8 = 0;
dword dword_1001C0AC = 0;
dword dword_1001C0C0 = 0;
dword dword_1001C0C4 = 0;
dword dword_1001C0C8 = 0;
dword dword_1001C0CC = 0;
dword dword_1001C0D0 = 0;
dword dword_1001C0E8 = 0;
dword dword_1001C0F0 = 0;
dword dword_1001C0F4 = 0;
dword dword_1001C0FC = 0;
dword dword_1001C100 = 0;
dword dword_1003C108[0x400];
dword dword_1003D108 = 0;

char ReturnedString[4112];
word word_10019A8C = 0x0020;
word word_10019A90 = 0x002E;
word word_10019B10 = 0x005C;
char byte_10019B3C = '#';
char byte_10019B60 = '@';
char byte_10019C38 = ',';
char byte_1001C098[4];
char byte_1001C09C[4];
char byte_1001C0B8[4];
char byte_1001C0BC[4];
char byte_1001C0F8[4];
char byte_1001C104[4];
char unk_1001C080[4];
char unk_1001C084[4];
char unk_1001C088[4];
char unk_1001C08C[4];
char unk_1001C090[4];
char unk_1001C094[4];
char unk_1001C108[0x400][128];
word word_1003E818 = 0;
word word_1003E81C = 0;

RANSACK_UI_MANAGER unk_1001A840;

