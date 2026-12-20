// DIALOG_EDITOR.dll links two module objects (two 0x0b/8447 Rich entries).
// The reference's second translation unit is a larger, unreferenced editor
// implementation: its code is removed by /OPT:REF, but its CRT references
// still pull the old LIBC objects (malloc/free/strncmp) the reference links.
// This object keeps the second module entry and reproduces that closure.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "DIALOG_EDITOR.h"

// Kept unreferenced: /OPT:REF drops its code, but the object still carries the
// malloc/free/strncmp references that pull the reference CRT closure. Keep the
// call order (free, malloc, strncmp, free): it fixes the CRT pull order.
void DIALOG_EDITOR_dead_strings(char *freedBuffer, char *compareBuffer)
{
    free(freedBuffer);

    char *block = (char *)malloc(4);

    if (!block)
        return;

    block[0] = 0;
    block[1] = 0;
    block[2] = 0;
    block[3] = 0;

    if (strncmp(block, compareBuffer, 4) == 0)
        free(block);
}
