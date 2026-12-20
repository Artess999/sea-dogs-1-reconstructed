#ifndef _G06_INTERFACES_H_
#define _G06_INTERFACES_H_

#include <windows.h>
#undef DrawText
#include <string.h>
#include "d_types.h"

// G06: engine module interfaces and the LAYER implementation object.
//
// Layout of the LAYER object (0xBEB8 bytes):
//   +0x0000  dword m_unk0000
//   +0x0004  dword m_unk0004
//   +0x0008  ENGINE_IDF * m_pIdf
//   +0x000C  API_BASE_CON m_api1      (95-slot interface, vtable 0x4316E8)
//   +0x0018  ENGINE_2D_API m_api2     (16-slot interface, vtable 0x4316A8)
//   +0x0024  ENGINE_CORE_API m_api3   (45-slot interface, vtable 0x4315F4)
//   +0x0030  ENGINE_SOUND_API m_api4  (14-slot interface, vtable 0x4315BC)
// Each embedded interface object is 12 bytes: vfptr, m_nLayerIndex, m_nLayerId.

class ENGINE_IDF;
class LAYER;

extern float flt_4312A4;
extern const float g_f_zero;
extern unsigned int g_gammaRamp[0x4000];

struct ENGINE_FLOAT3
{
    float x;
    float y;
    float z;
};

struct ENGINE_CONTEXT_SLOT
{
    byte m_unk[0x120];
};

// ---------------------------------------------------------------------------
// Canonical owner-class views (definitions live in the owning groups).
// Method names and signatures match the owner headers so the mangled symbols
// resolve against the owning translation units.
// ---------------------------------------------------------------------------

struct _DDSURFACEDESC2;
struct ENGINE_CONFIG;
struct MESSAGE;
struct ENGINE_SPRITE_INSTANCE;
struct ENGINE_G12_VERTEX;
struct ENGINE_G12_MATRIX4;
struct ENGINE_G12_MESH;
struct G10_LAYER_NODE;
class ENGINE_ENTITY;
struct ENGINE_FONT_DATA;
class ENGINE_LIGHT_ITEM;
struct ENGINE_CAMERA_RECORD;
struct ENGINE_STREAM_PACKET;
struct ENGINE_SERVER_MESSAGE;
struct G04_TRACK;

// Engine context (global lpContext, 0x906390).  G03/G04/G05 methods.
class ENGINE_CONTEXT
{
public:
    // G04 renderer / sprite / texture methods (0x40A330..0x40C2C0).
    int   EnumerateDisplayDevices(char * namesBuffer);
    int   ClearViewport();
    char * BeginFrame();
    int   EndScene();
    void  FlipFrame();
    void  FlipFrameSimple();
    char * LoadSprite(int * outIndex, const char * fileName);
    char * CreateSprite(int * outIndex, const RECT * rect);
    void  SetSpriteSystemLocked(int index, int locked);
    void  ReleaseSprite(int index);
    RECT * GetSpriteRect(int index, RECT * outRect);
    int   GetSpriteLineSize(int index);
    void  DrawSpriteProjected(int index, float leftFrac, float topFrac,
                              float rightFrac, int flags);
    void  DrawSpriteBlend(int destId, int srcId, RECT * destRect,
                          RECT * srcRect, int flags);
    void  DrawSpriteClipped(int srcId, RECT * destRect, RECT * srcRect,
                            dword flags);
    int   FillSprite(int index, dword color);
    void * LockSprite(int index);
    int   UnlockSprite(int index, int unused);
    void  SetProjection(float fov, float width, float height,
                        float centerX, float centerY);
    char * LoadTexture(const char * fileName, int * outIndex);
    void  FreeTexture(int index);
    void * GetTextureInfo(int index, dword * outA, dword * outB,
                          dword * outC);
    void  TextureSlotUnused(int x);
    int   BindTexture(int slot, int textureIndex);
    int   BindTextureSlot(int slot, int textureIndex);
    void  BlendRawSprite(int destId, int srcId, RECT * srcRect,
                         RECT * destRect);
    char * SetRenderState(int state, dword value);
    int   GetRenderState(int state, dword * out);
    int   ReleaseSpriteDC(int index, HDC hdc);
    void * GetSpriteDC(int index);
    bool  SetGlobalParam(int index, dword value, float param);
    int   SetTextureStageState(dword stage, dword type, dword value);
    float * ProjectToScreen(const float * world, float * screen);
    float * UnprojectFromScreen(const float * screen, float * world);

    // G03 texture-cache methods (0x424E90, 0x426220).
    int   LoadTextureResource(const char * fileName);
    struct _DDSURFACEDESC2 * GetTextureDesc(int index);

    // G05 2D method (0x40C2F0) and gamma (0x40C790).
    void  DrawSpriteQuads(int unused, int textureId, int gridWidth,
                          int gridHeight, int count,
                          ENGINE_SPRITE_INSTANCE * sprites);
    int   SetGamma(float gamma);

    int IsScreenFlipped();

    // Offsets read/written directly by the G06 wrappers.
    byte  m_unk_0000[0x000C];                   // +0x000000 .. +0x00000B
    ENGINE_CONTEXT_SLOT m_slots[0x800];         // +0x00000C .. +0x09000B
    byte  m_unk_9000C[0x9C3F0 - 0x9000C];       // +0x09000C .. +0x09C3EF
    dword m_unk_9C3F0;                          // +0x09C3F0 (width)
    dword m_unk_9C3F4;                          // +0x09C3F4 (height)
    byte  m_unk_9C3F8[0x9C4AC - 0x9C3F8];       // +0x09C3F8 .. +0x09C4AB
    float m_gamma;                              // +0x09C4AC
};

// G03 render-context view of lpContext (G04 implements the methods).
// G04 geometry/animation cache (global g_geometryCache, 0x7C9388).
class G04_CACHE
{
public:
    void       DeleteRecord(int index);
    int        GetFrameCount(int index);
    G04_TRACK * GetTrack(void ** outKeyBase, void ** outKeyBase2,
                         int index, int subIndex);
    int        GetAnimIndex(int index);
    int        SetAnimIndex(int index, int newIndex);
    float      GetAnimTime(int index);
    double     ComputeAnimation(int index, float time);
    float      GetBounds(int index, float * outA, float * outB);
    int        DrawInstance(int modelHandle, int coreItemId);
    int        DrawInstanceSimple(void * instance);
    float      GetInstanceDistance(int modelHandle, int coreItemId);
    int        AnimateInstance(int modelHandle, int index);
};

// Free G04 helper (0x410920).
extern int __stdcall sub_410920(int modelHandle, int coreItemId);

// G07 geometry trace view of g_geometryCache.
class EngineGeometry
{
public:
    double TraceModel(int model, const float * start, const float * end,
                      dword * objectIdOut, dword * groupOut,
                      dword * triangleOut, float * normalOut,
                      char flags, const dword * idList);
};

// G08 collision query view of g_geometryCache.
class CollisionWorld
{
public:
    void * Query(int layerHandle, float * origin, float * angles,
                 float * extents, int * outCount, int flags,
                 int * handles);
};

// G08 font glyph-page cache (global g_dataTable, 0x7C8900).
class FontTextureCache
{
public:
    int   LoadPage(const char * faceName, int number, int style);
    int   SetCurrentPage(int index);
    void  ReleasePage(int index);
    dword SetPose(const dword * state);
    dword ApplyColor(byte r, byte g, byte b);
    dword SetPageField3C(dword value);
    dword GetPageField4C();
    dword MeasureCurrentText(byte * text);
    dword DrawCurrentPage(int a2, int dy, byte * a4);
};

// G05 font manager (global g_fontManager, 0x711F78).
class ENGINE_FONT_MANAGER
{
public:
    ENGINE_FONT_DATA * GetFont(int index);
    int  LoadFont(const char * name, const char * fileName);
    int  DrawGlyphQuad(int fontIndex, float * position, unsigned char ch);
    int  MeasureWord(int fontIndex, const char * text);
    int  MeasureText(int fontIndex, const char * text);
    void DrawText(int fontIndex, float * rect, const char * text, int flags);
    int  WrapText(int fontIndex, void ** lineStarts, const char * text);
};

// G01/G03 sound object (global g_sound, 0x713488).
class CSOUND
{
public:
    dword InitDirectSound(HWND hwnd);
    int   LoadSound(int variant);
    unsigned int PlaySoundByName(const char * name, int position, int flags);
    int   AllocateStreamBuffer();
    char  ControlSound(unsigned int id, char start);
    void  ReleaseSound(unsigned int id);
    dword StopAllVoices();
    int   SetSoundParam(unsigned int id, int type, int value);
    dword Execute(dword deltaTime);
    dword LoadConfig();
    float GetMusicProgress(char * name);
    int   PlayMusic(const char * name, char fromStart);
    int   ControlMusic(int value);
    int   InitMusic();
    dword ReleaseStreams();
    dword SetMasterVolume(float volume);
    int   IsSoundPlaying(const char * name);
    int   IsSoundPlayingId(unsigned int id);
};

// G12 renderer view of lpContext (0x41B870..0x41DF50).
class ENGINE_G12_RENDERER
{
public:
    void UpdateCamera(float posX, float posY, float posZ,
                      float angleX, float angleY, float angleZ);
    void DrawClippedPolygon(int textureId,
                            const ENGINE_G12_VERTEX * verts, int mode);
    void DrawGridSprite(float x, float y, float z, float size, int layer,
                        float alpha, int columns, int rows, int frame);
    void DrawProjectedTriangles(const ENGINE_G12_VERTEX * verts,
                                int textureId);
    void DrawMesh(ENGINE_G12_MESH * mesh);
    void ApplyTransform(const ENGINE_G12_MATRIX4 * matrix);
};

// G10 per-world LAYER tree methods (called on the G06 LAYER object).
class ENGINE_LAYER
{
public:
    int Link(long childId, long parentId);
    int Unlink(long childId);
    int BuildChainList(long rootId);
    int FindRoot(long childId);
    int ExecuteChain(long rootId);
    int SetChainField(long rootId, int field, dword value, int mode);
    int MoveToEdge(long id, int down);
};

// G10 light cache pointed to by global 0x77DD20.
class ENGINE_LIGHT_CACHE
{
public:
    void ResetLayer(int layerSlot);
    void RealizeNode(G10_LAYER_NODE * node, int unused, int layerSlot);
    int  AddLight(int layerSlot, int unused);
    int  RemoveLight(int layerSlot, int slot);
    ENGINE_LIGHT_ITEM * GetLight(int layerSlot, int slot);
};

// G01 log object (global g_log, 0x9A2C68).
class LOG_OBJECT
{
public:
    virtual ~LOG_OBJECT();
    virtual void v01(const char * text);
};

// G08 geometry buffer container (global g_geometryCache type).
class ENGINE_CACHE
{
public:
    byte m_unk[0x800];
};

// G01 font table container (global g_dataTable type).
class ENGINE_DATA_TABLE
{
public:
    byte m_unk[0x428];
};

// Small server callback interface (base vtable 0x431CB0, derived 0x431CA8).
class IEngineHook
{
public:
    virtual ~IEngineHook();
    virtual long Hook(long a) { return -1; }
};

// G02 server runtime methods (called on g_server via cast).
class ENGINE_SERVER
{
public:
    void ChangeMode(const ENGINE_CONFIG * config, int directCopy);
    int  HardwareRestart();
    int  Init(HWND hwnd);
    int  Shutdown();
    int  OpenResourceStub(int a, dword b);
    int  LoadResourceByName(int type, const char * name);
    void ReleaseLoadedResource(void * resource);
    int  SetErrorText(const char * text);
    void Realize();
    void Realize_Core();
    void Realize_Layers();
    int  SetWorldState(int mode, int handle, int value);
    int  QueueMessage(const void * message);
    int  PushEvent(dword a, dword b, dword c);
    void ProcessSystemMessages();
    void * ProcessSystemMessage(MESSAGE * message);
    int  ProcessMessages();
    void * TransferMessage(MESSAGE * message);
    int  CreateCore(const char * fileName);
    int  GetCoreIndex(int handle);
    int  GetCoreId(int handle);
    int  DestroyCore(int handle);
    int  IsCoreValid(int handle);
    int  SetCoreState(int handle, int a3, int a4, int a5);
    void * GetCoreVisual(int handle);
    int  MoveCoreZOrder(int handle, int direction);
    void RenderCoreItem(int handle, int itemIndex);
    int  LoadModule(const char * name);
    int  RegisterData(const char * name);
    int  OpenResourceByName(const char * moduleName, const char * dataName);
    int  InvokeModuleCreate(dword handle);
    void ReleaseResource(dword handle);
    int  GetResourceNames(dword handle, char ** moduleName, char ** dataName);
    void ReleaseModule(int index);
    void ReleaseModuleByName(const char * name);
    void UnloadByName(const char * a, const char * b);
    int  FindModule(const char * name);
    int  FindResourceHandle(const char * a, const char * b);
};

class SERVER_HOOK_API : public IEngineHook
{
public:
    virtual long Hook(long a);
};

// A polymorphic layer object stored in LAYER::m_pEntityList.
class LAYER_OBJECT
{
public:
    virtual ~LAYER_OBJECT();
    dword m_unk4;    // +0x04
    dword m_id;      // +0x08
};

// ---------------------------------------------------------------------------
// LAYER message buffer at +0x3D4C and the default one at 0x7B54AC.
// ---------------------------------------------------------------------------
struct ENGINE_MESSAGE_BUFFER
{
    dword m_size;        // +0x00
    dword m_message;     // +0x04
    dword m_destination; // +0x08
    dword m_source;      // +0x0C
    byte  m_data[0x3FF0];// +0x10
};

// 12-byte chain entry at LAYER+0x3C.
struct LAYER_CHAIN_ENTRY
{
    dword m_unk0;
    dword m_unk4;
    dword m_unk8;
};

struct LAYER_HASH_ENTRY
{
    int   m_id;
    dword m_unk4;
};

struct LAYER_SLOT
{
    int   m_index;
    dword m_unk4;
    dword m_unk8;
    dword m_unkC;
};

struct LAYER_DRAW_RECORD
{
    byte m_unk00[0x30];
    byte m_rect[0x10];            // +0x30 (four dwords, used as RECT)
    byte m_unk40[0x61 - 0x40];
};

// ---------------------------------------------------------------------------
// Interface 1: 95-slot module/engine API, base vtable 0x431864,
// derived vtable 0x4316E8. Default implementations are inline trivial stubs
// (the reference shares folded bodies for identical stubs).
// ---------------------------------------------------------------------------
class IEngineApi
{
public:
    virtual ~IEngineApi();

    virtual long v01(long a, long b) { return -1; }
    virtual long v02(long a) { return 0; }
    virtual void v03(void * a, void * b) {}
    virtual void v04(dword a) {}
    virtual long v05(long a, char * name) { return -1; }
    virtual long v06(long a, long b) { return -1; }
    virtual long v07(long a, long b) { return -1; }
    virtual void v08(dword a) {}
    virtual void v09(void * a) {}
    virtual void v10(dword a) {}
    virtual long v11(long a, long b, long c) { return 0; }
    virtual void * v12() { return 0; }
    virtual dword v13(dword a) { return 0; }
    virtual void * v14() { return 0; }
    virtual dword v15(dword a) { return 0; }
    virtual long v16(long a, long b) { return -1; }
    virtual long v17(long a, long b) { return 0; }
    virtual long v18(long a, long b) { return 0; }
    virtual long v19(long a, long b, long c) { return 0; }
    virtual long v20(long a, long b, long c) { return -1; }
    virtual void v21(dword a, dword b, dword c, float d) {}
    virtual void v22(dword a) {}
    virtual void v23(dword a, dword b, dword c, dword d, dword e) {}
    virtual dword v24() { return 0; }
    virtual long v25(long a) { return -1; }
    virtual void v26(dword a) {}
    virtual void v27(dword a) {}
    virtual long v28(long a) { return -1; }
    virtual void v29(dword * out) {}
    virtual void v30(dword a) {}
    virtual void * v31() { return 0; }
    virtual long v32(long a, long b) { return 0; }
    virtual void v33(float value, float * oldValue) {}
    virtual long v34(long a, long b, long c) { return -1; }
    virtual long v35(long a, long b, long c) { return -1; }
    virtual long v36(long a, long b, long c, long d, long e, long f) { return -1; }
    virtual dword v37(dword a) { return 0; }
    virtual long v38() { return -1; }
    virtual void * v39(dword a) { return 0; }
    virtual dword v40(dword a) { return 0; }
    virtual long v41(long a) { return -1; }
    virtual long v42(long a, long b) { return -1; }
    virtual long v43() { return -1; }
    virtual long v44(long a, long b) { return 0; }
    virtual void __cdecl v45(long a, long b, long c, char * fmt, ...) {}
    virtual long __cdecl v46(long a, long b, long c, char * fmt, ...) { return -1; }
    virtual void * __cdecl v47(long a, long b, long c, char * fmt, ...) { return 0; }
    virtual long v48() { return -1; }
    virtual void v49(long a, long b, long c) {}
    virtual long v50() { return -1; }
    virtual long v51(long a) { return -1; }
    virtual long v52(long a) { return 0; }
    virtual long v53(long a, long b, long c, long d) { return 0; }
    virtual void v54(dword a, dword b) {}
    virtual long v55(long a) { return -1; }
    virtual long v56(long a) { return -1; }
    virtual long v57(long a, long b) { return 0; }
    virtual long v58(dword a) { return 0; }
    virtual void * v59(long a, long b) { return 0; }
    virtual void * v60(long a) { return 0; }
    virtual long v61() { return -1; }
    virtual long v62(long a, long b, long c) { return 0; }
    virtual void v63(dword a) {}
    virtual long v64(long a, long b, long c, long d, long e) { return 0; }
    virtual long v65(long a) { return -1; }
    virtual long v66() { return -1; }
    virtual long v67() { return -1; }
    virtual long v68(long a) { return -1; }
    virtual long v69(dword a) { return 0; }
    virtual long v70(long a, long b, long c) { return 0; }
    virtual long v71(long a, long b) { return 0; }
    virtual long v72(long a, long b) { return 0; }
    virtual long v73(long a) { return -1; }
    virtual long v74(long a) { return -1; }
    virtual dword v75(dword a) { return 0; }
    virtual long v76(long a) { return 0; }
    virtual void v77(long a, long b) {}
    virtual long v78(dword * out) { return 0; }
    virtual long v79() { return -1; }
    virtual void * v80() { return 0; }
    virtual long v81(long a, long b) { return 0; }
    virtual long v82(long a) { return 0; }
    virtual long v83(long a) { return 0; }
    virtual long v84(long a, long b, long c, long d) { return 0; }
    virtual void * v85(dword a, dword * out) { return 0; }
    virtual long v86(long a) { return -1; }
    virtual long v87(char * name, long height, long style) { return -1; }
    virtual long v88(long a) { return -1; }
    virtual void v89(long a) {}
    virtual void v90(long a, long b, long c) {}
    virtual void v91(long a) {}
    virtual dword v92() { return 0; }
    virtual long v93(long a) { return 0; }
    virtual long v94(long a, long b, long c) { return 0; }

    long m_nLayerIndex;    // +0x04
    long m_nLayerId;       // +0x08
};

class API_BASE_CON : public IEngineApi
{
public:
    virtual ~API_BASE_CON() {}

    long v01(long a, long b);
    long v02(long a);
    void v03(void * a, void * b);
    void v04(dword a);
    long v05(long a, char * name);
    long v06(long a, long b);
    long v07(long a, long b);
    void v08(dword a);
    void v09(void * a);
    void v10(dword a);
    long v11(long a, long b, long c);
    void * v12();
    dword v13(dword a);
    void * v14();
    dword v15(dword a);
    long v16(long a, long b);
    long v17(long a, long b);
    long v18(long a, long b);
    long v19(long a, long b, long c);
    long v20(long a, long b, long c);
    void v21(dword a, dword b, dword c, float d);
    void v22(dword a);
    void v23(dword a, dword b, dword c, dword d, dword e);
    dword v24();
    long v25(long a);
    void v26(dword a);
    void v27(dword a);
    long v28(long a);
    void v29(dword * out);
    void v30(dword a);
    void * v31();
    long v32(long a, long b);
    void v33(float value, float * oldValue);
    long v34(long a, long b, long c);
    long v35(long a, long b, long c);
    long v36(long a, long b, long c, long d, long e, long f);
    dword v37(dword a);
    long v38();
    void * v39(dword a);
    dword v40(dword a);
    long v41(long a);
    long v42(long a, long b);
    long v43();
    long v44(long a, long b);
    void __cdecl v45(long a, long b, long c, char * fmt, ...);
    long __cdecl v46(long a, long b, long c, char * fmt, ...);
    void * __cdecl v47(long a, long b, long c, char * fmt, ...);
    long v48();
    void v49(long a, long b, long c);
    long v50();
    long v51(long a);
    long v52(long a);
    long v53(long a, long b, long c, long d);
    void v54(dword a, dword b);
    long v55(long a);
    long v56(long a);
    long v57(long a, long b);
    long v58(dword a);
    void * v59(long a, long b);
    void * v60(long a);
    long v61();
    long v62(long a, long b, long c);
    void v63(dword a);
    long v64(long a, long b, long c, long d, long e);
    long v65(long a);
    long v66();
    long v67();
    long v68(long a);
    long v69(dword a);
    long v70(long a, long b, long c);
    long v71(long a, long b);
    long v72(long a, long b);
    long v73(long a);
    long v74(long a);
    dword v75(dword a);
    long v76(long a);
    void v77(long a, long b);
    long v78(dword * out);
    long v79();
    void * v80();
    long v81(long a, long b);
    long v82(long a);
    long v83(long a);
    long v84(long a, long b, long c, long d);
    void * v85(dword a, dword * out);
    long v86(long a);
    long v87(char * name, long height, long style);
    long v88(long a);
    void v89(long a);
    void v90(long a, long b, long c);
    void v91(long a);
    dword v92();
    long v93(long a);
    long v94(long a, long b, long c);
};

// ---------------------------------------------------------------------------
// Interface 2: 16-slot renderer/2D API, base vtable 0x4319E0,
// derived vtable 0x4316A8.
// ---------------------------------------------------------------------------
class IRenderApi
{
public:
    virtual ~IRenderApi();

    virtual void BeginFrame() {}
    virtual long CreateSprite(RECT * rect) { return -1; }
    virtual long LoadSprite(const char * name) { return -1; }
    virtual void DrawImage(dword a0, dword a1, dword a2, dword a3, dword a4, float a5) {}
    virtual void FillRect(dword a0, dword a1, dword a2, dword a3, dword a4, dword a5) {}
    virtual void DrawSprite(dword a, dword b, RECT * rc, dword d, dword e) {}
    virtual long GetSpriteRect(long id, RECT * out) { return -1; }
    virtual void SetException(void * exception) {}
    virtual void UnlockSurface(dword a, void * b) {}
    virtual void LockSurfaceRect(dword a, dword b) {}
    virtual byte * LockSurface(dword a) { return 0; }
    virtual void DrawLine(dword a, dword b) {}
    virtual dword SetClip(dword a) { return 0; }
    virtual dword GetFrame() { return 1; }
    virtual long SaveScreenTga(long id, const char * fileName) { return -1; }

    long m_nLayerIndex;
    long m_nLayerId;
};

class ENGINE_2D_API : public IRenderApi
{
public:
    virtual ~ENGINE_2D_API() {}

    void BeginFrame();
    long CreateSprite(RECT * rect);
    long LoadSprite(const char * name);
    void DrawImage(dword a0, dword a1, dword a2, dword a3, dword a4, float a5);
    void FillRect(dword a0, dword a1, dword a2, dword a3, dword a4, dword a5);
    void DrawSprite(dword a, dword b, RECT * rc, dword d, dword e);
    long GetSpriteRect(long id, RECT * out);
    void SetException(void * exception);
    void UnlockSurface(dword a, void * b);
    void LockSurfaceRect(dword a, dword b);
    byte * LockSurface(dword a);
    void DrawLine(dword a, dword b);
    dword SetClip(dword a);
    dword GetFrame();
    long SaveScreenTga(long id, const char * fileName);
};

// ---------------------------------------------------------------------------
// Interface 3: 45-slot core/system API, base vtable 0x431A20,
// derived vtable 0x4315F4.
// ---------------------------------------------------------------------------
class ICoreApi
{
public:
    virtual ~ICoreApi();

    virtual long Is40B650(dword a, dword b) { return 0; }
    virtual void Call40B820(dword a) {}
    virtual long Call40B850(dword a, dword b, dword c, dword d) { return 0; }
    virtual void Call40B8A0(dword a) {}
    virtual long Is40B8B0(dword a, dword b) { return 0; }
    virtual long Find424E90(dword a) { return -1; }
    virtual ENGINE_CONTEXT_SLOT * GetContextSlot(dword index) { return 0; }
    virtual long Call426220(dword a) { return 0; }
    virtual void RenderState8(dword a, dword b, dword c, dword d,
                             dword e, dword f, dword g, dword h) {}
    virtual void DrawSprite3D(dword a, dword b, dword c) {}
    virtual void DrawGeneral9(float a0, dword a1, float a2, float a3,
                              dword a4, float a5, dword a6, dword a7, dword a8) {}
    virtual void Call41D160(dword a, dword b) {}
    virtual void Call41D5A0(dword a) {}
    virtual void RemoveLayerObjects(dword a) {}
    virtual void SetGamma(float value) {}
    virtual dword CacheCall16(dword a) { return 0; }
    virtual float CacheCall17(dword a, float b) { return g_f_zero; }
    virtual long Check18(dword a, dword b, dword c) { return 0; }
    virtual float CacheCall19(float a, float b, float c) { return g_f_zero; }
    virtual long CacheCall20(dword a) { return -1; }
    virtual long CacheCall21(dword a, dword b, dword c, dword d) { return 0; }
    virtual float CacheCall22(float a) { return flt_4312A4; }
    virtual float CacheCall23(dword a, float b) { return flt_4312A4; }
    virtual long CacheCall24(dword a) { return -1; }
    virtual long CacheCall25(dword a, dword b) { return -1; }
    virtual void ServerCall26(dword a) {}
    virtual void Call40C030(dword a, dword b) {}
    virtual long Call40C050(dword a, dword b) { return 0; }
    virtual void * GetLayerData29() { return 0; }
    virtual void ReleaseModels30() {}
    virtual long CacheCall31(dword a, dword b, dword c, dword d, dword e, dword f) { return 0; }
    virtual float CacheCall32(dword a, dword b, dword c, dword d,
                              dword e, dword f, dword g, dword h) { return g_f_zero; }
    virtual void Call40C070(dword a, dword b, dword c) {}
    virtual void Call40C110(dword a, dword b, dword c) {}
    virtual void Call41DF50(dword a) {}
    virtual void TransformVector2(const ENGINE_FLOAT3 * a, const ENGINE_FLOAT3 * b) {}
    virtual void LayerCall37(dword a) {}
    virtual long ModelCall38() { return -1; }
    virtual void ModelCall39(dword a) {}
    virtual long ModelCall40(dword a) { return 0; }
    virtual void ModelCall41(dword a, dword b, dword c) {}
    virtual bool Call40C2A0(dword a, dword b, dword c) { return false; }
    virtual void Call40C2C0(dword a, dword b, dword c) {}
    virtual void Call40C2F0(dword a, dword b, dword c, dword d, dword e, dword f) {}

    long m_nLayerIndex;
    long m_nLayerId;
};

class ENGINE_CORE_API : public ICoreApi
{
public:
    virtual ~ENGINE_CORE_API() {}

    long Is40B650(dword a, dword b);
    void Call40B820(dword a);
    long Call40B850(dword a, dword b, dword c, dword d);
    void Call40B8A0(dword a);
    long Is40B8B0(dword a, dword b);
    long Find424E90(dword a);
    ENGINE_CONTEXT_SLOT * GetContextSlot(dword index);
    long Call426220(dword a);
    void RenderState8(dword a, dword b, dword c, dword d,
                      dword e, dword f, dword g, dword h);
    void DrawSprite3D(dword a, dword b, dword c);
    void DrawGeneral9(float a0, dword a1, float a2, float a3,
                      dword a4, float a5, dword a6, dword a7, dword a8);
    void Call41D160(dword a, dword b);
    void Call41D5A0(dword a);
    void RemoveLayerObjects(dword a);
    void SetGamma(float value);
    dword CacheCall16(dword a);
    float CacheCall17(dword a, float b);
    long Check18(dword a, dword b, dword c);
    float CacheCall19(float a, float b, float c);
    long CacheCall20(dword a);
    long CacheCall21(dword a, dword b, dword c, dword d);
    float CacheCall22(float a);
    float CacheCall23(dword a, float b);
    long CacheCall24(dword a);
    long CacheCall25(dword a, dword b);
    void ServerCall26(dword a);
    void Call40C030(dword a, dword b);
    long Call40C050(dword a, dword b);
    void * GetLayerData29();
    void ReleaseModels30();
    long CacheCall31(dword a, dword b, dword c, dword d, dword e, dword f);
    float CacheCall32(dword a, dword b, dword c, dword d,
                      dword e, dword f, dword g, dword h);
    void Call40C070(dword a, dword b, dword c);
    void Call40C110(dword a, dword b, dword c);
    void Call41DF50(dword a);
    void TransformVector2(const ENGINE_FLOAT3 * a, const ENGINE_FLOAT3 * b);
    void LayerCall37(dword a);
    long ModelCall38();
    void ModelCall39(dword a);
    long ModelCall40(dword a);
    void ModelCall41(dword a, dword b, dword c);
    bool Call40C2A0(dword a, dword b, dword c);
    void Call40C2C0(dword a, dword b, dword c);
    void Call40C2F0(dword a, dword b, dword c, dword d, dword e, dword f);
};

// ---------------------------------------------------------------------------
// Interface 4: 14-slot sound/music API, base vtable 0x431AD4,
// derived vtable 0x4315BC.
// ---------------------------------------------------------------------------
class ISoundApi
{
public:
    virtual ~ISoundApi();

    virtual long PlaySound(char * name, dword a, dword b) { return -1; }
    virtual long SoundMethod2(dword a, dword b, dword c) { return 0; }
    virtual void SoundMethod3(dword a, void * b) {}
    virtual void LoadMusic(char * name, void * flag) {}
    virtual void SetSoundParams(dword a, dword b, dword c,
                                dword d, dword e, dword f) {}
    virtual void SoundMethod6(dword a) {}
    virtual float GetSoundFloat7(dword a) { return flt_4312A4; }
    virtual void SoundMethod8(dword a) {}
    virtual void SoundMethod9(float a) {}
    virtual dword IsSoundFlag10() { return 0; }
    virtual dword IsSoundFlag11() { return 0; }
    virtual dword SoundMethod12(dword a) { return 0; }
    virtual dword SoundMethod13(char * name) { return 0; }

    long m_nLayerIndex;
    long m_nLayerId;
};

class ENGINE_SOUND_API : public ISoundApi
{
public:
    virtual ~ENGINE_SOUND_API() {}

    long PlaySound(char * name, dword a, dword b);
    long SoundMethod2(dword a, dword b, dword c);
    void SoundMethod3(dword a, void * b);
    void LoadMusic(char * name, void * flag);
    void SetSoundParams(dword a, dword b, dword c,
                        dword d, dword e, dword f);
    void SoundMethod6(dword a);
    float GetSoundFloat7(dword a);
    void SoundMethod8(dword a);
    void SoundMethod9(float a);
    dword IsSoundFlag10();
    dword IsSoundFlag11();
    dword SoundMethod12(dword a);
    dword SoundMethod13(char * name);
};

// G01 SERVER object at 0x77DD28 (layout matches G01 SERVER).
class SERVER
{
public:
    dword PlayMovie(const char * fileName);
    dword SetFrameFlags(dword flags);
    dword SetCursorValue(dword value);
    void  SetupCursor(dword mode, POINT * pos);
    dword GetCursorValue();
    POINT * GetCursorPosPtr();

    byte  m_unk_0000[0x36B18];          // +0x000000 .. +0x036B17
    HWND  m_hwnd;                       // +0x036B18
    byte  m_unk_36B1C[0x36B74 - 0x36B1C]; // +0x036B1C .. +0x036B73
    float m_timeScale;                  // +0x036B74
    byte  m_unk_36B78[0x37780 - 0x36B78]; // +0x036B78 .. +0x03777F
    dword m_messageCount;               // +0x037780
    ENGINE_MESSAGE_BUFFER m_defaultMessage; // +0x037784 .. +0x03B783
    byte  m_unk_3B784[0x4778C - 0x3B784]; // +0x03B784 .. +0x04778B
    ENGINE_CORE_API m_api1;             // +0x04778C .. +0x047797
    ENGINE_2D_API m_api2;               // +0x047798 .. +0x0477A3
    ENGINE_SOUND_API m_api3;            // +0x0477A4 .. +0x0477AF
    dword m_api4[3];                    // +0x0477B0 .. +0x0477BB (PlayMovie interface)
    byte  m_unk_477BC[0x477D0 - 0x477BC]; // +0x0477BC .. +0x0477CF
    byte  m_env[0xE4];                  // +0x0477D0 .. +0x0478B3 (ENGINE_CONFIG)
    LAYER * m_layerPtrs[0x400];         // +0x0478B4 .. +0x0488B3
    dword m_layerFlags[0x400];          // +0x0488B4 .. +0x0498B3
    dword m_layerCount;                 // +0x0498B4
    byte  m_unk_498B8[0x498C0 - 0x498B8]; // +0x0498B8 .. +0x0498BF
    dword m_frameFlags;                 // +0x0498C0
    dword m_cursorTexture;              // +0x0498C4 active cursor texture handle (-1 = none)
    dword m_cursorMode;                 // +0x0498C8
    POINT m_cursorPos;                  // +0x0498CC
    POINT m_cursorCenter;               // +0x0498D4
    POINT m_cursorSaved;                // +0x0498DC
    byte  m_unk_498E4[0x49A50 - 0x498E4]; // +0x0498E4 .. +0x049A4F
    dword m_unk_49A50;                  // +0x049A50 (sound enabled)
};

// ---------------------------------------------------------------------------
// LAYER object (0xBEB8 bytes). Non-virtual methods from the G06 slice.
// ---------------------------------------------------------------------------
class LAYER
{
public:
    LAYER();
    ~LAYER();

    long SetLayerRange(long a, long b);
    int  Init(ENGINE_IDF * idf, long layerId, long layerIndex);
    void SetLayerIndex(long index);
    int  AllocateBuffers();
    long Reset();

    // G09 entity methods.
    ENGINE_ENTITY * GetEntity(int handle);
    int  DeleteEntity(int handle, int freeEntity);
    int  OpenEntity(const char * name, int mode);
    int  FindEntityByServiceId(int serviceId);
    int  SelectNextEntity();
    int  CreateEntity(const char * name, const char * category,
                      int configId, int unusedArg, int type, int initArg);
    int  CreateEntityDefault(const char * name, int type, int initArg);
    int  AppendStream(const ENGINE_STREAM_PACKET * packet);
    int  TransferMessage(ENGINE_SERVER_MESSAGE * message);
    void UpdateEntityTransform(int handle);
    int  AddWatcher(int handle, int limit);
    int  RemoveWatcher(int handle);
    int  SetWatcherLimit(int limit);
    int  AddEvent(int handle, int eventCode, int fieldIndex, int mask);
    int  RemoveEvent(int handle);
    int  SetControlledEntity(int handle);
    int  AddCamera(const ENGINE_CAMERA_RECORD * desc);
    int  GetCameraIndexBySlot(int slot);
    int  GetCameraSlotByIndex(int index);
    int  RemoveCamera(int slot);
    ENGINE_CAMERA_RECORD * GetCamera(int slot);
    int  UpdateCamera(int slot, const ENGINE_CAMERA_RECORD * desc);
    int  MoveCamera(int slot, int direction);
    int  SetCameraVectors(int slot, const float * vecA, const float * vecB);

    dword m_unk0000;              // +0x0000
    dword m_unk0004;              // +0x0004
    ENGINE_IDF * m_pIdf;          // +0x0008
    API_BASE_CON m_api1;          // +0x000C
    ENGINE_2D_API m_api2;         // +0x0018
    ENGINE_CORE_API m_api3;       // +0x0024
    ENGINE_SOUND_API m_api4;      // +0x0030
    LAYER_CHAIN_ENTRY m_chains[0x200]; // +0x003C .. +0x183B
    dword m_unk183C;              // +0x183C
    dword m_unk1840;              // +0x1840
    dword m_unk1844;              // +0x1844
    int   m_unk1848;              // +0x1848
    dword m_unk184C;              // +0x184C
    LAYER_HASH_ENTRY m_hash[0x100]; // +0x1850 .. +0x204F
    dword m_unk2050;              // +0x2050
    dword m_unk2054;              // +0x2054
    int   m_unk2058;              // +0x2058
    LAYER_DRAW_RECORD m_draw[0x20]; // +0x205C .. +0x2C7B
    dword m_unk2C7C[0x20];        // +0x2C7C .. +0x2CFB
    dword m_unk2CFC;              // +0x2CFC
    void * m_pDefaultData;        // +0x2D00
    dword m_unk2D04[6];           // +0x2D04 .. +0x2D1B
    dword m_unk2D1C;              // +0x2D1C
    LAYER_SLOT m_slots[0x100];    // +0x2D20 .. +0x3D1F
    dword m_unk3D20;              // +0x3D20
    LAYER_OBJECT * m_pEntityFilter; // +0x3D24
    LAYER_OBJECT ** m_pEntityList;  // +0x3D28 (0xA000 bytes)
    int   m_entityCount;          // +0x3D2C
    int * m_pEntityMap;           // +0x3D30 (0xA000 bytes)
    int   m_unk3D34;              // +0x3D34 (= 10)
    dword m_unk3D38;              // +0x3D38
    long  m_unk3D3C;              // +0x3D3C
    dword m_unk3D40;              // +0x3D40
    dword m_unk3D44;              // +0x3D44
    dword m_unk3D48;              // +0x3D48
    ENGINE_MESSAGE_BUFFER m_message; // +0x3D4C .. +0x7D4B
    byte  m_unk7D4C[0xBD4C - 0x7D4C];
    void * m_pNameMap;            // +0xBD4C (0xFFFF bytes)
    dword m_unkBD50;              // +0xBD50
    byte  m_unkBD54[0xBD98 - 0xBD54];
    dword m_unkBD98;              // +0xBD98
    dword m_unkBD9C;              // +0xBD9C
    dword m_unkBDA0;              // +0xBDA0
    dword m_unkBDA4;              // +0xBDA4
    dword m_unkBDA8;              // +0xBDA8
    int   m_unkBDAC;              // +0xBDAC
    int   m_unkBDB0;              // +0xBDB0
    byte  m_unkBDB4[0xBEB8 - 0xBDB4];
};

// ---------------------------------------------------------------------------
// Globals.  Core/shared objects are extern (defined by their owning groups).
// ---------------------------------------------------------------------------
extern ENGINE_CONTEXT * lpContext;
extern SERVER g_server;
extern ENGINE_CACHE g_geometryCache;
extern ENGINE_FONT_MANAGER g_fontManager;
extern ENGINE_DATA_TABLE g_dataTable;
extern CSOUND g_sound;
extern LOG_OBJECT g_log;
extern LOG_OBJECT * g_logPointer;
extern dword g_77DD20;
extern dword g_7C75F0;

// Shared owner globals (G03 owns the sound-lock/trace flags).
extern dword g_traceEnabled;      // 0x7C7798 (G03)
extern dword g_soundLockA;        // 0x7C5514 (G03)
extern dword g_soundLockB;        // 0x7C5518 (G03)

// G06-owned shared globals (defined in g06_layer.cpp).
extern dword g_controlFlags;      // 0x7B4840
extern dword g_activeEntityId;    // 0x7B54A8
extern byte  g_global7C87F4;      // 0x7C87F4
extern float g_sensitivity;       // 0x7B489C
extern dword g_displaySizeA;      // 0x7C75F4
extern dword g_displaySizeB;      // 0x7C75F8
extern dword g_displayOtherA;     // 0x7C75FC
extern dword g_displayOtherB;     // 0x7C7600
extern dword g_globalVars1[4];    // 0x71245C .. 0x712468
extern dword g_soundVarsA[3];    // 0x717B20,0x717B24,0x717B28
extern dword g_soundVarsB[3];    // 0x717B38,0x717B3C,0x717B40
extern byte g_global7C54B4;
extern byte g_global7C54C0;
extern byte g_global7C54CC;
extern byte g_global7C54D8;
extern byte g_global7C54F8;
extern ENGINE_MESSAGE_BUFFER g_defaultMessage;
extern word g_screenSaveBuffer[0x800];   // 0x4388B0 screen-save scratch line

// External varargs logger (folded empty body at 0x410B70).
extern void __cdecl Engine_Trace(void * server, const char * fmt, ...);

// Free entity-service thunk (G09 owner).
void ThrowObsoleteCreateEntity();

// Non-class helpers in the G06 slice.
typedef void * (__fastcall * ENGINE_CTOR_FN)(void *);
void __stdcall VectorConstruct(void * base, dword stride, int count,
                               ENGINE_CTOR_FN ctor);
void Engine_NoOpA();
void Engine_NoOpB();

// G01 expects this free wrapper with the same ABI as API_BASE_CON::v46.
int __cdecl ApiBaseConSendMessage(API_BASE_CON * target, long message,
                                  long destination, long source,
                                  const char * format);

#endif
