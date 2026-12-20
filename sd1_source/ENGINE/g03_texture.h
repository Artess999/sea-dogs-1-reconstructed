#ifndef _G03_TEXTURE_H_
#define _G03_TEXTURE_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ddraw.h>
#include <d3d.h>
#include "g03_sound.h"

// ---------------------------------------------------------------------------
// Texture cache (the render context is the canonical G01 global object at
// 0x906390; 2048 descriptor entries of 0x120 bytes each).
// ---------------------------------------------------------------------------

struct G03_TEX_FILE_HEADER
{
    byte  m_unknown00[5];   // +0x00
    byte  m_format;         // +0x05 (0=565, 1=1555, 2=4444)
    byte  m_mipCount;       // +0x06
    byte  m_reserved;       // +0x07
    dword m_width;          // +0x08
    dword m_height;         // +0x0C
};

// Canonical owner class name (G01 lpContext type).

extern ENGINE_CONTEXT *lpContext;               // 0x77DD1C (G01 definition)

// Texture statistics globals (reported by 420220 in G02).
extern int dword_9A3DE8;
extern int dword_9A3DEC;
extern int dword_9A3DF0;
extern DDSURFACEDESC2 dword_9A3DF8;
extern char byte_9A3E80[4];
extern char byte_9A3E84[4];
extern byte unk_9A3E88[0x2000];

extern int dword_7C5590;

// TGA header template (0x437978) and screenshot writer (0x4264E0 / G01 name).
struct G03_TGA_HEADER
{
    byte m_idLength;        // +0x00
    byte m_colorMapType;    // +0x01
    byte m_imageType;       // +0x02
    byte m_colorMapSpec[5]; // +0x03
    word m_xOrigin;         // +0x08
    word m_yOrigin;         // +0x0A
    word m_width;           // +0x0C
    word m_height;          // +0x0E
    byte m_pixelDepth;      // +0x10
    byte m_descriptor;      // +0x11
    byte m_pad[2];          // +0x12
};

extern G03_TGA_HEADER unk_437978;

void TakeScreenshot();          // 0x4264E0

#endif
