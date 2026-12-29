
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int PLAYER_TextToNumber(char *text)
{
    char scratch[64];
    double value = atof(text);
    char *digits = _ecvt(value, 6, 0, 0);
    strncpy(scratch, digits, 6);
    for (int i = 0; scratch[i]; i++)
        scratch[i] = tolower(scratch[i]);
    return _stricmp(scratch, text) + isalpha(scratch[0]) + (int)value;
}
