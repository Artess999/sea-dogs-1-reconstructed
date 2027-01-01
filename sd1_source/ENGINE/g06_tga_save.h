#ifndef _G06_TGA_SAVE_H_
#define _G06_TGA_SAVE_H_

#include <windows.h>
#include "d_types.h"
#include "g06_interfaces.h"
#include "pixel_convert.h"

struct ENGINE_TGA_FILE_HEADER
{
    byte m_idLength;
    byte m_colorMapType;
    byte m_imageType;
    byte m_colorMapOrigin[2];
    byte m_colorMapLength[2];
    byte m_colorMapDepth;
    byte m_xOrigin[2];
    byte m_yOrigin[2];
    word m_width;
    word m_height;
    byte m_bitsPerPixel;
    byte m_descriptor;
};

__inline long SaveScreenToTga(ENGINE *context, long id, const char *fileName)
{
    if (id < 0)
    {
        return -1;
    }
    if (!fileName)
    {
        return -1;
    }

    ENGINE_TGA_FILE_HEADER header = {0, 0, 2, {0, 0}, {0, 0}, 0, {0, 0}, {0, 0}, 0, 0, 16, 0};

    RECT rectOut;
    RECT rect = *context->GetSpriteRect(&rectOut, (int)id);
    header.m_width = (word)rect.right;
    header.m_height = (word)rect.bottom;

    HANDLE hFile = CreateFileA(fileName, GENERIC_WRITE, FILE_SHARE_READ, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (hFile == INVALID_HANDLE_VALUE)
    {
        return -1;
    }

    DWORD written;
    WriteFile(hFile, &header, sizeof(header), &written, 0);

    byte *surface = (byte *)context->SpriteLock((long)id);
    if (!surface)
    {
        CloseHandle(hFile);
        return -1;
    }

    dword stride = (dword)context->GetSpriteLineSize((int)id);
    byte *row = surface + 2 * ((stride * rect.bottom) >> 1);
    if (rect.bottom > 0)
    {
        dword rowStep = 2 * (stride >> 1);
        dword lineBytes = 2 * (dword)rect.right;
        int rows = (int)rect.bottom;
        do
        {
            row -= rowStep;
            if (!context->IsScreenFlipped())
            {
                memcpy(g_screenSaveBuffer, row, stride);
            }
            else
            {
                word *sourceRow = reinterpret_cast<word *>(row);
                dword wordCount = stride >> 1;
                for (dword wordIndex = 0; wordIndex < wordCount; ++wordIndex)
                {
                    g_screenSaveBuffer[wordIndex] = ConvertRgb565ToRgb555(sourceRow[wordIndex]);
                }
            }
            WriteFile(hFile, g_screenSaveBuffer, lineBytes, &written, 0);
        } while (--rows);
    }
    context->UnlockSprite((int)id, (int)row);
    CloseHandle(hFile);
    return 0;
}

#endif
