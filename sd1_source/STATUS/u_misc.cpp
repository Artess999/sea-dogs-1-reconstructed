#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "STATUS.h"

int __fastcall STATUS_FileExists(const char *name)
{
    FILE *file = fopen(name, "r");
    if (file)
    {
        fclose(file);
        return 1;
    }
    return 0;
}

void __fastcall STATUS_ScaleRect(RECT *rect)
{
    rect->left = (int)((float)rect->left * g_scaleX);
    rect->right = (int)((float)rect->right * g_scaleX);
    rect->top = (int)((float)rect->top * g_scaleY);
    rect->bottom = (int)((float)rect->bottom * g_scaleY);
}

void __fastcall LoadTextFromFile(char *fileName, void *buffer, unsigned int size)
{
    memset(buffer, 0, size);
    FILE *file = fopen(fileName, "rb");
    if (file)
    {
        fread(buffer, size, 1, file);
        fclose(file);
    }
}
