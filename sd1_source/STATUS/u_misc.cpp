#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "STATUS.h"

// 0x10012B70
int __fastcall STATUS_FileExists(const char * name)
{
    FILE * f = fopen(name, "r");
    if (f)
    {
        fclose(f);
        return 1;
    }
    return 0;
}

// 0x10012BA0
void __fastcall STATUS_ScaleRect(RECT * rect)
{
    rect->left = (int)((float)rect->left * g_scaleX);
    rect->top = (int)((float)rect->top * g_scaleY);
    rect->right = (int)((float)rect->right * g_scaleX);
    rect->bottom = (int)((float)rect->bottom * g_scaleY);
}

// 0x10012E90
void __fastcall STATUS_LoadTextFromFile(char * fileName, void * buffer,
                                        unsigned int size)
{
    memset(buffer, 0, size);
    FILE * f = fopen(fileName, "rb");
    if (f)
    {
        fread(buffer, size, 1, f);
        fclose(f);
    }
}

