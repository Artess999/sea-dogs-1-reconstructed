// DIALOG_EDITOR.dll links two module objects (two 0x0b/8447 Rich entries).
// The reference's second translation unit is a larger, unreferenced editor
// implementation: its code is removed by /OPT:REF, but its CRT references
// still pull the old LIBC objects (malloc/free/strncmp) the reference links.
// This object keeps the second module entry and reproduces that closure.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "DIALOG_EDITOR.h"

void DIALOG_EDITOR_dead_strings(char * a, char * b)
{
    free(a);

    char * p = (char *)malloc(4);

    if (strncmp(p, b, 4) == 0)
        free(p);
}
