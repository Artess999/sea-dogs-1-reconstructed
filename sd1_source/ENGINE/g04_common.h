#ifndef _G04_COMMON_H_
#define _G04_COMMON_H_

#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "../TOOLCHAIN/DX81SDK/include/ddraw.h"
#include "../TOOLCHAIN/DX81SDK/include/d3d.h"
#include "ENGINE.h"
#include "ENGINE_strings.h"

// ---------------------------------------------------------------------------
// Small view types used by the renderer and the geometry cache.
// ---------------------------------------------------------------------------
struct G04_TEXTURE_ENTRY
{
    void * m_data;      // +0x00
    dword  m_field4;    // +0x04
    dword  m_field8;    // +0x08
    dword  m_bpp;       // +0x0C
};

struct G04_RENDER_SLOT
{
    byte m_name[0x100];              // +0x000 .. +0x0FF
    dword m_width;                   // +0x100
    dword m_height;                  // +0x104
    dword m_usage;                   // +0x108
    dword m_pixelFormat;             // +0x10C
    dword m_lastUsedFrame;           // +0x110
    G04_TEXTURE_ENTRY * m_data;      // +0x114
    IUnknown * m_surface;            // +0x118
    IUnknown * m_texture;            // +0x11C
};

struct G04_KEYFRAME
{
    float m_posX;       // +0x00
    float m_posY;       // +0x04
    float m_posZ;       // +0x08
    float m_rotX;       // +0x0C
    float m_rotY;       // +0x10
    float m_rotZ;       // +0x14
    float m_unk18;      // +0x18
};

struct G04_TRACK
{
    int m_count;        // +0x00
    int m_unk04;        // +0x04
    int m_frameBase;    // +0x08
    int m_keyOffset;    // +0x0C
    byte m_pad_10[0x54 - 0x10]; // +0x10 .. +0x53
    float m_mat00;      // +0x54
    float m_mat01;      // +0x58
    float m_mat02;      // +0x5C
    float m_unk60;      // +0x60
    float m_mat10;      // +0x64
    float m_mat11;      // +0x68
    float m_mat12;      // +0x6C
    float m_unk70;      // +0x70
    float m_mat20;      // +0x74
    float m_mat21;      // +0x78
    float m_mat22;      // +0x7C
    float m_unk80;      // +0x80
    float m_transX;     // +0x84
    float m_transY;     // +0x88
    float m_transZ;     // +0x8C
    float m_unk90;      // +0x90
    byte  m_keyData[1]; // +0x94 (variable keyframe table)

    G04_KEYFRAME * KeyframeAt(int frame)
    {
        int byteOffset = 40 * m_frameBase + 6 * m_keyOffset + 28 * frame;
        return (G04_KEYFRAME *)&m_keyData[byteOffset];
    }
};

struct G04_ANIM_SET
{
    int m_count;        // +0x00
    int m_length;       // +0x04
    int m_unk08;        // +0x08
    G04_TRACK * m_tracks[64]; // +0x0C .. (variable)
};

struct G04_TEXTURE_INSTANCE;

struct G04_CACHE_RECORD
{
    int m_headerCount;  // +0x00 (cache destructor count for record 0)
    int m_headerMax;    // +0x04 (cache record count for record 0)
    int m_animIndex;    // +0x08
    float m_animTime;   // +0x0C
    float m_unk10;      // +0x10
    float m_unk14;      // +0x14
    float m_unk18;      // +0x18
    float m_unk1C;      // +0x1C
    float m_unk20;      // +0x20
    float m_unk24;      // +0x24
    float m_unk28;      // +0x28
    int m_count;        // +0x2C
    G04_ANIM_SET * m_frames[4]; // +0x30 .. +0x3F
    void * m_extra;     // +0x40
    byte m_pad44[0x13C - 0x44]; // +0x44 .. +0x13B
};

class G04_CACHE
{
public:
    void DeleteRecord(int index);
    int GetFrameCount(int index);
    G04_TRACK * GetTrack(void ** outKeyBase, void ** outKeyBase2, int index, int subIndex);
    int GetAnimIndex(int index);
    int SetAnimIndex(int index, int newIndex);
    float GetAnimTime(int index);
    double ComputeAnimation(int index, float time);
    float GetBounds(int index, float * outA, float * outB);
    int DrawInstance(int modelHandle, int coreItemId);
    int DrawInstanceSimple(G04_TEXTURE_INSTANCE * instance);
    float GetInstanceDistance(int modelHandle, int coreItemId);
    int AnimateInstance(int modelHandle, int index);

    G04_CACHE_RECORD m_records[0x1000]; // +0x0000 (record 0 header at +0/+4)
};

// ---------------------------------------------------------------------------
// Objects reached through the shared engine globals.
// ---------------------------------------------------------------------------
struct G04_TEXTURE_INSTANCE
{
    byte pad_00[0x0C];
    dword m_flags;      // +0x0C
    int m_recordIndex;  // +0x10
    byte pad_14[0xB4 - 0x14];
    float m_posX;       // +0xB4
    float m_posY;       // +0xB8
    float m_posZ;       // +0xBC
    byte pad_C0[0x120 - 0xC0];
    float m_field120;   // +0x120
    byte pad_124[0x134 - 0x124];
    float m_radius;     // +0x134
};

// ---------------------------------------------------------------------------
// Compatible views of owner classes (prototypes only; definitions live in the
// translation units of the owning groups).  Exact class/method names keep the
// VC6 C++ mangled symbols aligned with those owners.
// ---------------------------------------------------------------------------
struct ENGINE_G12_MESH;
struct G10_LAYER_NODE;
class ENGINE_ENTITY;
class LAYER;

class LOG_OBJECT
{
public:
    virtual ~LOG_OBJECT();
    virtual void v01(const char * text);
};

class SERVER
{
public:
    void NotifyExclusiveLayer(); // G01 0x422B90

    byte m_unk_0000[0x478B4];
    LAYER *m_layerPtrs[0x400];
};

class ENGINE_SERVER
{
public:
    int GetCoreIndex(int handle); // G02 0x421D90
};

class LAYER
{
public:
    ENGINE_ENTITY * GetEntity(int handle); // G09 0x4125C0
};

class ENGINE
{
public:
    void RenderGeometry(int geometryIndex, int meshIndex, dword flags); // G11 0x418110
};

class ENGINE_G12_RENDERER
{
public:
    void DrawMesh(ENGINE_G12_MESH * mesh); // G12 0x41D5A0
};

class ENGINE_LIGHT_CACHE
{
public:
    void RealizeNode(G10_LAYER_NODE * node, int unused, int layerSlot); // G10 0x415E10
    void RemoveMeshLights(int meshId); // G10 0x4166E0
};

class ENGINE_CONTEXT
{
public:
    int ReleaseLostTextures();
    int UpdateTextureCache();
    void * LockScreen(int * outPitch);
    int IsScreenFlipped();
    void UnlockScreen();

    // Device enumeration / frame control (0x40A000..0x40A3A0).
    int EnumerateDisplayDevices(char * namesBuffer);
    int ClearViewport();
    char * BeginFrame();
    int EndScene();
    void FlipFrame();
    void FlipFrameSimple();
    char * LoadSprite(int * outIndex, const char * fileName);

    // Sprite surface / texture management (0x40AB30..0x40C2C0).
    char * CreateSprite(int * outIndex, const RECT * rect);
    void SetSpriteSystemLocked(int index, int locked);
    void ReleaseSprite(int index);
    RECT * GetSpriteRect(int index, RECT * outRect);
    int GetSpriteLineSize(int index);
    void DrawSpriteProjected(int index, float leftFrac, float topFrac,
                             float rightFrac, int flags);
    void DrawSpriteBlend(int destId, int srcId, RECT * destRect, RECT * srcRect, int flags);
    void DrawSpriteClipped(int srcId, RECT * destRect, RECT * srcRect, dword flags);
    int FillSprite(int index, dword color);
    void * LockSprite(int index);
    int UnlockSprite(int index, int unused);
    void SetProjection(float fov, float width, float height, float centerX, float centerY);
    char * LoadTexture(const char * fileName, int * outIndex);
    void FreeTexture(int index);
    void * GetTextureInfo(int index, dword * outA, dword * outB, dword * outC);
    void TextureSlotUnused(int x);
    int BindTextureSlot(int slot, int textureIndex);
    void BlendRawSprite(int destId, int srcId, RECT * srcRect, RECT * destRect);
    char * SetRenderState(int state, dword value);
    int GetRenderState(int state, dword * out);
    int ReleaseSpriteDC(int index, HDC hdc);
    void * GetSpriteDC(int index);
    bool SetGlobalParam(int index, dword value, float param);
    int SetTextureStageState(dword stage, dword type, dword value);
    float * ProjectToScreen(const float * world, float * screen);
    float * UnprojectFromScreen(const float * screen, float * world);

    // Layout of the engine context (reference object at 0x906390).
    byte m_unk_00000[0x0C];               // +0x000000 .. +0x00000B
    G04_RENDER_SLOT m_slots[0x800];       // +0x00000C .. +0x09000B
    int m_deviceCount;                    // +0x09000C
    byte m_pad_90010[0x90034 - 0x90010];  // +0x090010 .. +0x090033
    dword m_unk_90034[0x4C];              // +0x090034 .. +0x090163
    IDirectDraw7 * m_ddraw;               // +0x090164
    IDirectDrawSurface7 * m_surface0;     // +0x090168 (primary)
    IDirectDrawSurface7 * m_surface1;     // +0x09016C (back buffer)
    IDirectDrawSurface7 * m_surface2;     // +0x090170
    dword m_unk_90174;                    // +0x090174
    G04_TEXTURE_ENTRY m_textures[0x800];  // +0x090178 .. +0x098177
    void * m_sprites[0x400];              // +0x098178 .. +0x099177
    dword m_spriteFlags[0x400];           // +0x099178 .. +0x09A177
    dword m_spriteHeights[0x400];         // +0x09A178 .. +0x09B177
    dword m_spriteWidths[0x400];          // +0x09B178 .. +0x09C177
    IDirect3D3 * m_d3d;                   // +0x09C178
    IDirect3DDevice3 * m_device;          // +0x09C17C
    IDirect3DViewport3 * m_viewport;      // +0x09C180
    IDirectDrawClipper * m_clipper;       // +0x09C184
    dword m_vidmemTotal;                  // +0x09C188
    dword m_vidmemFree;                   // +0x09C18C
    dword m_unk_9C190;                    // +0x09C190
    GUID m_deviceGuids[4];                // +0x09C194 .. +0x09C1D3
    char * m_deviceNames;                 // +0x09C1D4
    byte m_pad_9C1D8[0x9C36C - 0x9C1D8];  // +0x09C1D8 .. +0x09C36B
    void * m_lockedScreen;                // +0x09C36C
    dword m_unk_9C370;                    // +0x09C370
    float m_centerX;                      // +0x09C374
    float m_centerY;                      // +0x09C378
    float m_boundLeft;                    // +0x09C37C
    float m_boundRight;                   // +0x09C380
    float m_boundTop;                     // +0x09C384
    float m_boundBottom;                  // +0x09C388
    float m_projScale;                    // +0x09C38C
    byte m_pad_9C390[0x9C3BC - 0x9C390];  // +0x09C390 .. +0x09C3BB
    dword m_unk_9C3BC;                    // +0x09C3BC
    float m_corners[4][3];                // +0x09C3C0 .. +0x09C3EF
    int m_width;                          // +0x09C3F0
    int m_height;                         // +0x09C3F4
    dword m_flags;                        // +0x09C3F8
    dword m_unk_9C3FC;                    // +0x09C3FC
    byte m_pad_9C400[0x9C40C - 0x9C400];  // +0x09C400 .. +0x09C40B
    float m_camX;                         // +0x09C40C
    float m_camY;                         // +0x09C410
    float m_camZ;                         // +0x09C414
    float m_invProj[6];                   // +0x09C418 .. +0x09C42F
    byte m_pad_9C430[0x9C448 - 0x9C430];  // +0x09C430 .. +0x09C447
    float m_tanHalfFov;                   // +0x09C448
    float m_unk_9C44C;                    // +0x09C44C
    float m_unk_9C450;                    // +0x09C450
    float m_unk_9C454;                    // +0x09C454
    float m_camMatrix[9];                 // +0x09C458 .. +0x09C47B
    byte m_pad_9C47C[0x9C4A0 - 0x9C47C];  // +0x09C47C .. +0x09C49F
    float m_lightDir[3];                  // +0x09C4A0 .. +0x09C4AB
    float m_unk_9C4AC;                    // +0x09C4AC
};

struct G04_INI_CONFIG
{
    int m_windowMode;       // +0x00
    int m_windowWidth;      // +0x04
    int m_windowHeight;     // +0x08
    int m_bpp;              // +0x0C
    int m_ddrawDevice;      // +0x10
    int m_antialiasMode;    // +0x14
    int m_soundOnRaw;       // +0x18
    int m_soundOff;         // +0x1C
    int m_musicOff;         // +0x20
    float m_soundVol;       // +0x24
    float m_musicVol;       // +0x28
    char m_moduleName[0x44]; // +0x2C
    float m_gamma;          // +0x70
    char m_language[0x24];  // +0x74
    int m_textureDetail;    // +0x98
    int m_systemMonitor;    // +0x9C
    int m_unkA0;            // +0xA0
    int m_eax;              // +0xA4
    int m_unkA8;            // +0xA8
    int m_sleepTime;        // +0xAC
};

class G04_INI_FILE
{
public:
    int Parse(G04_INI_CONFIG * config);
    int Save(G04_INI_CONFIG * config);

    char m_fileName[0x108]; // +0x0000
};

// ---------------------------------------------------------------------------
// Shared globals owned by G01 (canonical names/types from g01_types.h).
// ---------------------------------------------------------------------------
extern ENGINE_CONTEXT * lpContext;        // 0x77DD1C
extern SERVER g_server;                   // 0x77DD28
extern dword g_77DD20;                    // 0x77DD20 (pointer to G10 ENGINE_LIGHT_CACHE)
extern LOG_OBJECT * g_logPointer;         // 0x77DD24
extern LAYER * g_layerList[0x400];        // 0x7C55DC

// Globals defined by this group (g04_data.cpp).
extern char byte_44D4CC[256];
extern float dword_44D5CC;
extern int dword_44D6D4;
extern float dword_4373F4;
extern float flt_437404;
extern char g04_aResourceImages[17];
extern char g04_aBpp[4];
extern char g04_aEax[4];
extern char * g04_iniKeys[17];

// External helpers implemented by other groups.
extern char * __fastcall D3DErrorMessage(int errorCode);         // G08 0x407A70
extern char * __fastcall DirectDrawErrorMessage(int errorCode);  // G08 0x407D20
extern int __stdcall sub_410920(int modelHandle, int coreItemId);

#endif
