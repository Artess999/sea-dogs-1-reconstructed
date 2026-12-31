#ifndef _ENGINE_TEXTURE_H_
#define _ENGINE_TEXTURE_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ddraw.h>
#include <d3d.h>
#include "g03_sound.h"

struct ENGINE_TEXTURE_FILE_HEADER
{
    byte m_unknown00[5];
    byte m_format;
    byte m_mipCount;
    byte m_maskCount;
    dword m_width;
    dword m_height;
};

extern ENGINE *lpContext;

extern int g_textureNameCount;
extern int g_loadedTextureCount;
extern int g_loadedTextureBytes;
extern DDSURFACEDESC2 g_surfaceDescScratch;
extern char g_emptyTextureName[4];
extern char g_emptySlotName[4];
extern byte g_scanlineConvertBuffer[0x2000];

struct ENGINE_TGA_HEADER
{
    byte m_idLength;
    byte m_colorMapType;
    byte m_imageType;
    byte m_colorMapSpec[5];
    word m_xOrigin;
    word m_yOrigin;
    word m_width;
    word m_height;
    byte m_pixelDepth;
    byte m_descriptor;
    byte m_pad[2];
};

extern ENGINE_TGA_HEADER g_tgaHeader;

void TakeScreenshot();

#endif
