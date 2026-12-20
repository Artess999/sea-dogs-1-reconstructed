// PLAYER.dll carries no module code in the shipped image: it has no export
// directory, and every body in the reference .text is a static LIBC (/ML)
// member. The module's own functions were COMDATs that /OPT:REF discarded at
// original link time; the only trace of them is the CRT closure their undefined
// symbols pulled in, and that closure is what this unit reproduces. Nothing
// defined here survives into the image - the link discards it - but the
// undefined symbols keep the CRT members the reference has.
//
// The closure, from the reference .text: a float touch (__fltused), a
// float-to-int conversion (__ftol), malloc/free, the string helpers
// (strcpy/strcat/memset/memcpy/strlen), the ctype macros (isalpha/tolower),
// strncpy, _ecvt/atof (the cvt/fptostr/strgtold float conversion cluster) and
// _stricmp. See notes/player.md for the member-by-member evidence.

#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int PLAYER_TextToNumber(char * text)
{
    char scratch[64];
    double value = atof(text);
    char * digits = _ecvt(value, 6, 0, 0);
    strncpy(scratch, digits, 6);
    for (int i = 0; scratch[i]; i++)
        scratch[i] = tolower(scratch[i]);
    return _stricmp(scratch, text) + isalpha(scratch[0]) + (int)value;
}
