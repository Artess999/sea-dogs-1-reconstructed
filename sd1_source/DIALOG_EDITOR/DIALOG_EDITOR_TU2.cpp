#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "DIALOG_EDITOR.h"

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
