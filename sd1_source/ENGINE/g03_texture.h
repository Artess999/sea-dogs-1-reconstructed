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
struct G03_TEXTURE_DATA
{
    byte *m_pixels;     // +0x00
    int   m_width;      // +0x04
    int   m_height;     // +0x08
    int   m_flags;      // +0x0C (always 1 from CreateTexture)
};

struct G03_TEXTURE_ENTRY
{
    char m_name[256];                   // +0x000
    int  m_width;                       // +0x100
    int  m_height;                      // +0x104
    int  m_usage;                       // +0x108 (m_lowDetail at load time)
    int  m_pixelFormat;                 // +0x10C (0=565, 1=1555, 2=4444)
    int  m_lastUsedFrame;               // +0x110
    G03_TEXTURE_DATA *m_data;           // +0x114
    IDirectDrawSurface4 *m_surface;     // +0x118
    IDirect3DTexture2 *m_texture;       // +0x11C
};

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
class ENGINE_CONTEXT
{
public:
    int GetFreeVideoMemory();                                            // 424AB0
    int InitTextureCache();                                              // 424AF0
    int ReleaseTextures();                                               // 424BF0
    int CreateTextureResource(const char *name, int unused, int width, int height,
                              int format, int *outDataIndex);            // 424C50 (G05 name)
    int LoadTextureResource(const char *fileName);                       // 424E90 (G05 name)
    int ReleaseLostTextures();                                           // 425190
    int BindTexture(int texIndex, int stage);                            // 4251F0 (G05 name)
    int UpdateTextureCache();                                            // 426050
    DDSURFACEDESC2 *GetTextureDesc(int index);                           // 426220
    void *LockScreen(int *outPitch);                                    // 40B4E0
    void  UnlockScreen();                                               // 40B540
    int   IsScreenFlipped();                                            // 40B570

    byte unk_00000[0x0C];                       // +0x00000
    G03_TEXTURE_ENTRY m_textures[2048];         // +0x0000C .. +0x9000C
    byte unk_9000C[4];                          // +0x9000C
    int m_textureTimeout;                       // +0x90010
    int m_textureStages[8];                     // +0x90014 .. +0x90033
    byte unk_90034[0x120];                      // +0x90034 .. +0x90153
    int m_lowDetail;                            // +0x90154
    int m_frameCounter;                         // +0x90158
    int m_availableVidMem;                      // +0x9015C
    int unk_90160;                              // +0x90160
    IDirectDraw4 *m_ddraw;                      // +0x90164
    int unk_90168;                              // +0x90168
    IDirectDrawSurface4 *m_primarySurface;      // +0x9016C
    int unk_90170;                              // +0x90170
    int unk_90174;                              // +0x90174
    G03_TEXTURE_DATA m_textureData[2048];       // +0x90178 .. +0x98178
    byte unk_98178[0x1000];                     // +0x98178 .. +0x99178
    byte unk_99178[0x3004];                     // +0x99178 .. +0x9C17C
    IDirect3DDevice3 *m_device;                 // +0x9C17C
    byte unk_9C180[0x1EC];                      // +0x9C180 .. +0x9C36B
    void *m_lockedSurface;                      // +0x9C36C
    int m_flipScreen;                           // +0x9C370
    byte unk_9C374[0x7C];                       // +0x9C374 .. +0x9C3EF
    int m_screenWidth;                          // +0x9C3F0
    int m_screenHeight;                         // +0x9C3F4
    byte unk_9C3F8[0x60];                       // +0x9C3F8 .. +0x9C457
    float m_dotAxis1[3];                        // +0x9C458
    byte unk_9C464[0x0C];                       // +0x9C464 .. +0x9C46F
    float m_dotAxis2[3];                        // +0x9C470
    byte unk_9C47C[4];                          // +0x9C47C
};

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
