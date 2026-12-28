#ifndef _G01_API_BASE_H_
#define _G01_API_BASE_H_

#include "d_types.h"

// Compatible local view of the G06 interface classes (owner G06).
// Declarations match g06_interfaces.h so mangled method/vtable symbols align;
// the API_BASE_CON constructor 0x41e470 is a G01 addition.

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

extern const float g_f_zero;
extern float g_f_negOne;

// TUs that instantiate the API objects inline these empty base destructors so
// their implicit derived destructors emit the reference base-vtable body;
// g06_layer.cpp keeps the out-of-line base destructor bodies and declares the
// derived destructors explicitly so LAYER::~LAYER inlines their vtable resets
// in the reference schedule.
class IEngineApi
{
public:
#ifdef SD1_INLINE_BASE_DESTRUCTORS
    virtual ~IEngineApi()
    {
    }
#else
    virtual ~IEngineApi();
#endif

    virtual long OpenResourceByName(const char *moduleName, const char *dataName)
    {
        return -1;
    }

    virtual long InvokeModuleCreate(long handle)
    {
        return 0;
    }

    virtual void UnloadByName(const char *moduleName, const char *dataName)
    {
    }

    virtual void ReleaseResource(dword handle)
    {
    }

    virtual long FindResourceHandle(const char *moduleName, const char *dataName)
    {
        return -1;
    }

    virtual long LoadResourceByName(long type, const char *name)
    {
        return -1;
    }

    virtual long OpenResourceStub(long type, long name)
    {
        return -1;
    }

    virtual void ReleaseGeometryRecord(dword index)
    {
    }

    virtual void ReleaseLoadedResource(void *resource)
    {
    }

    virtual void SetErrorText(const char *text)
    {
    }

    virtual long GetResourceNames(long handle, char **moduleName, char **dataName)
    {
        return 0;
    }

    virtual void *GetLog()
    {
        return 0;
    }

    virtual void *GetFont(dword index)
    {
        return 0;
    }

    virtual void *GetFontLineHeightPtr()
    {
        return 0;
    }

    virtual dword UnknownStub15(dword unused)
    {
        return 0;
    }

    virtual long LoadFont(const char *name, const char *fileName)
    {
        return INVALID_FONT;
    }

    virtual long MeasureText(long fontIndex, const char *text)
    {
        return 0;
    }

    virtual long MeasureWord(long fontIndex, const char *text)
    {
        return 0;
    }

    virtual long WrapText(long fontIndex, void **lineStarts, const char *text)
    {
        return 0;
    }

    virtual long DrawGlyphQuad(long fontIndex, float *position, unsigned char ch)
    {
        return -1;
    }

    virtual void DrawFontText(dword fontIndex, RECT_F *rect, const char *text, dword flags)
    {
    }

    virtual void SetFontCacheClipRect(const void *state)
    {
    }

    virtual void SetFontClipRect(RECT_F rect, dword flag)
    {
    }

    virtual dword GetWindowHandle()
    {
        return 0;
    }

    virtual long LoadModule(const char *name)
    {
        return -1;
    }

    virtual void ReleaseModuleByName(const char *name)
    {
    }

    virtual void ReleaseModule(dword index)
    {
    }

    virtual long FindModule(const char *name)
    {
        return -1;
    }

    virtual void GetScreenSize(void *screenSize)
    {
    }

    virtual void SetFrameFlags(dword flags)
    {
    }

    virtual void *GetGameConfig()
    {
        return 0;
    }

    virtual long ChangeMode(const void *config, long directCopy)
    {
        return 0;
    }

    virtual void GetSetTimeScale(float value, float *oldValue)
    {
    }

    virtual long CreateEntity_By_LogicName(const char *name, long category, long type)
    {
        return -1;
    }

    virtual long CreateEntityDefault(const char *name, long type, long initArg)
    {
        return -1;
    }

    virtual long CreateEntity(const char *name, const char *category, long unused, long configId, long type,
                              long initArg)
    {
        return -1;
    }

    virtual dword DeleteEntity(dword handle)
    {
        return 0;
    }

    virtual long GetEntityCount()
    {
        return -1;
    }

    virtual void *GetEntityByIndex(dword entityIndex)
    {
        return 0;
    }

    virtual dword GetEntity(dword handle)
    {
        return 0;
    }

    virtual long FindEntityByServiceId(long serviceId)
    {
        return -1;
    }

    virtual long FindEntityByName(const char *moduleName, const char *dataName)
    {
        return -1;
    }

    virtual long SelectNextEntity()
    {
        return -1;
    }

    virtual long MoveEntityToEdge(long id, long down)
    {
        return 0;
    }

    // Deliberately void here while module-facing VAPI::Send_Command keeps a
    // dword result (see COMMON_H/vapi.h); the reference base stub is a bare ret.
    virtual void __cdecl Send_Command(long message, long destination, long source, char *fmt, ...)
    {
    }

    virtual long __cdecl Send_Message(long message, long destination, long source, char *fmt, ...)
    {
        return -1;
    }

    virtual void *__cdecl Send_Event_For_Reply(long message, long destination, long source, char *fmt, ...)
    {
        return 0;
    }

    virtual long GetLayerCount()
    {
        return -1;
    }

    virtual void SetWorldState(long mode, long handle, long value)
    {
    }

    virtual long GetLayerId()
    {
        return -1;
    }

    virtual long CreateCore(const char *fileName)
    {
        return -1;
    }

    virtual long DestroyCore(long handle)
    {
        return 0;
    }

    virtual long SetCoreState(long handle, long shareMode, long paused, long shareLimit)
    {
        return 0;
    }

    virtual void UnknownStub54(dword unused, dword flags)
    {
    }

    virtual long GetCoreId(long handle)
    {
        return -1;
    }

    virtual long GetCoreIndex(long handle)
    {
        return -1;
    }

    virtual long MoveCoreZOrder(long handle, long direction)
    {
        return 0;
    }

    virtual long IsCoreValid(dword handle)
    {
        return 0;
    }

    virtual void *GetService(long coreHandle, long interfaceType)
    {
        return 0;
    }

    virtual void *GetCoreInterface(long handle)
    {
        return 0;
    }

    virtual long GetLayerMode()
    {
        return -1;
    }

    virtual long SetWatcher(long add, long handle, long limit)
    {
        return 0;
    }

    virtual void SetWatcherLimit(dword limit)
    {
    }

    virtual long SetEvent(long add, long handle, long eventCode, long fieldIndex, long mask)
    {
        return 0;
    }

    virtual long SetControlledEntity(long handle)
    {
        return -1;
    }

    virtual long GetSelectedEntityId()
    {
        return -1;
    }

    virtual long GetCameraCount()
    {
        return -1;
    }

    virtual long AddCamera(const void *desc)
    {
        return -1;
    }

    virtual long RemoveCamera(dword slot)
    {
        return 0;
    }

    virtual long SetCameraVectors(long slot, const void *vecA, const void *vecB)
    {
        return 0;
    }

    virtual long UpdateCamera(long slot, const void *desc)
    {
        return 0;
    }

    virtual long MoveCamera(long slot, long direction)
    {
        return 0;
    }

    virtual long GetCameraSlotByIndex(long index)
    {
        return -1;
    }

    virtual long GetCameraIndexBySlot(long slot)
    {
        return -1;
    }

    virtual void *GetCamera(dword slot)
    {
        return 0;
    }

    virtual long SetCursorTexture(long value)
    {
        return 0;
    }

    virtual void SetupCursor(long mode, void *pos)
    {
    }

    virtual long GetCursorState(void *cursorPos)
    {
        return 0;
    }

    virtual long GetCursorTexture()
    {
        return INVALID_TEXTURE;
    }

    virtual void *GetCursorPosPtr()
    {
        return 0;
    }

    virtual long LinkEntity(long childId, long parentId)
    {
        return 0;
    }

    virtual long UnlinkEntity(long childId)
    {
        return 0;
    }

    virtual long ExecuteChain(long rootId)
    {
        return 0;
    }

    virtual long SetChainField(long rootId, long field, long value, long mode)
    {
        return 0;
    }

    virtual void *BuildChainList(dword rootId, void *outCount)
    {
        return 0;
    }

    virtual long FindRoot(long childId)
    {
        return -1;
    }

    virtual long LoadFontPage(const char *faceName, long height, long style)
    {
        return INVALID_FONT;
    }

    virtual long SetCurrentFontPage(long index)
    {
        return INVALID_FONT;
    }

    virtual void ReleaseFontPage(long index)
    {
    }

    virtual void SetFontColor(long red, long green, long blue)
    {
    }

    virtual void SetCurrentPageAux(long value)
    {
    }

    virtual dword GetFontHeight()
    {
        return 0;
    }

    virtual long MeasureCurrentText(char *text)
    {
        return 0;
    }

    virtual long DrawCurrentPageText(long x, long y, char *text)
    {
        return 0;
    }

    long m_nLayerIndex;  // +0x04
    long m_nLayerId;     // +0x08
};

class API_BASE_CON : public IEngineApi
{
public:
#ifdef SD1_EXPLICIT_DERIVED_DESTRUCTORS
    virtual ~API_BASE_CON()
    {
    }
#endif

    API_BASE_CON()
    {
    }

    long OpenResourceByName(const char *moduleName, const char *dataName);
    long InvokeModuleCreate(long handle);
    void UnloadByName(const char *moduleName, const char *dataName);
    void ReleaseResource(dword handle);
    long FindResourceHandle(const char *moduleName, const char *dataName);
    long LoadResourceByName(long type, const char *name);
    long OpenResourceStub(long type, long name);
    void ReleaseGeometryRecord(dword index);
    void ReleaseLoadedResource(void *resource);
    void SetErrorText(const char *text);
    long GetResourceNames(long handle, char **moduleName, char **dataName);
    void *GetLog();
    void *GetFont(dword index);
    void *GetFontLineHeightPtr();
    dword UnknownStub15(dword unused);
    long LoadFont(const char *name, const char *fileName);
    long MeasureText(long fontIndex, const char *text);
    long MeasureWord(long fontIndex, const char *text);
    long WrapText(long fontIndex, void **lineStarts, const char *text);
    long DrawGlyphQuad(long fontIndex, float *position, unsigned char ch);
    void DrawFontText(dword fontIndex, RECT_F *rect, const char *text, dword flags);
    void SetFontCacheClipRect(const void *state);
    void SetFontClipRect(RECT_F rect, dword flag);
    dword GetWindowHandle();
    long LoadModule(const char *name);
    void ReleaseModuleByName(const char *name);
    void ReleaseModule(dword index);
    long FindModule(const char *name);
    void GetScreenSize(void *screenSize);
    void SetFrameFlags(dword flags);
    void *GetGameConfig();
    long ChangeMode(const void *config, long directCopy);
    void GetSetTimeScale(float value, float *oldValue);
    long CreateEntity_By_LogicName(const char *name, long category, long type);
    long CreateEntityDefault(const char *name, long type, long initArg);
    long CreateEntity(const char *name, const char *category, long unused, long configId, long type, long initArg);
    dword DeleteEntity(dword handle);
    long GetEntityCount();
    void *GetEntityByIndex(dword entityIndex);
    dword GetEntity(dword handle);
    long FindEntityByServiceId(long serviceId);
    long FindEntityByName(const char *moduleName, const char *dataName);
    long SelectNextEntity();
    long MoveEntityToEdge(long id, long down);
    void __cdecl Send_Command(long message, long destination, long source, char *fmt, ...);
    long __cdecl Send_Message(long _Message, long _Destination, long _Source, char *_Data_Format, ...);
    void *__cdecl Send_Event_For_Reply(long message, long destination, long source, char *fmt, ...);
    long GetLayerCount();
    void SetWorldState(long mode, long handle, long value);
    long GetLayerId();
    long CreateCore(const char *fileName);
    long DestroyCore(long handle);
    long SetCoreState(long handle, long shareMode, long paused, long shareLimit);
    void UnknownStub54(dword unused, dword flags);
    long GetCoreId(long handle);
    long GetCoreIndex(long handle);
    long MoveCoreZOrder(long handle, long direction);
    long IsCoreValid(dword handle);
    void *GetService(long coreHandle, long interfaceType);
    void *GetCoreInterface(long handle);
    long GetLayerMode();
    long SetWatcher(long add, long handle, long limit);
    void SetWatcherLimit(dword limit);
    long SetEvent(long add, long handle, long eventCode, long fieldIndex, long mask);
    long SetControlledEntity(long handle);
    long GetSelectedEntityId();
    long GetCameraCount();
    long AddCamera(const void *desc);
    long RemoveCamera(dword slot);
    long SetCameraVectors(long slot, const void *vecA, const void *vecB);
    long UpdateCamera(long slot, const void *desc);
    long MoveCamera(long slot, long direction);
    long GetCameraSlotByIndex(long index);
    long GetCameraIndexBySlot(long slot);
    void *GetCamera(dword slot);
    long SetCursorTexture(long value);
    void SetupCursor(long mode, void *pos);
    long GetCursorState(void *cursorPos);
    long GetCursorTexture();
    void *GetCursorPosPtr();
    long LinkEntity(long childId, long parentId);
    long UnlinkEntity(long childId);
    long ExecuteChain(long rootId);
    long SetChainField(long rootId, long field, long value, long mode);
    void *BuildChainList(dword rootId, void *outCount);
    long FindRoot(long childId);
    long LoadFontPage(const char *faceName, long height, long style);
    long SetCurrentFontPage(long index);
    void ReleaseFontPage(long index);
    void SetFontColor(long red, long green, long blue);
    void SetCurrentPageAux(long value);
    dword GetFontHeight();
    long MeasureCurrentText(char *text);
    long DrawCurrentPageText(long x, long y, char *text);
};

class IRenderApi
{
public:
#ifdef SD1_INLINE_BASE_DESTRUCTORS
    virtual ~IRenderApi()
    {
    }
#else
    virtual ~IRenderApi();
#endif

    virtual void BeginFrame()
    {
    }

    virtual long CreateSprite(RECT *rect)
    {
        return -1;
    }

    virtual long LoadSprite(const char *name)
    {
        return -1;
    }

    virtual void DrawSpriteProjected(dword layer, dword spriteIndex, dword leftFrac, dword topFrac, dword rightFrac,
                                     float flags)
    {
    }

    virtual void DrawSpriteBlend(dword layer, dword destId, dword srcId, dword destRect, dword srcRect, dword flags)
    {
    }

    virtual void DrawSpriteClipped(dword cameraSlot, dword srcId, RECT *rect, dword srcRect, dword flags)
    {
    }

    virtual long GetSpriteRect(long id, RECT *out)
    {
        return -1;
    }

    virtual void ReleaseSprite(dword spriteId)
    {
    }

    virtual void UnlockSprite(dword spriteId, void *data)
    {
    }

    virtual void FillSprite(dword spriteId, dword color)
    {
    }

    virtual byte *LockSprite(dword spriteId)
    {
        return 0;
    }

    virtual void ReleaseSpriteDC(dword spriteId, HDC hdc)
    {
    }

    virtual HDC GetSpriteDC(dword spriteId)
    {
        return 0;
    }

    virtual dword IsScreenFlipped()
    {
        return 1;
    }

    virtual long SaveScreenTga(long id, const char *fileName)
    {
        return -1;
    }

    long m_nLayerIndex;
    long m_nLayerId;
};

class ENGINE_2D_API : public IRenderApi
{
public:
#ifdef SD1_EXPLICIT_DERIVED_DESTRUCTORS
    virtual ~ENGINE_2D_API()
    {
    }
#endif

    void BeginFrame();
    long CreateSprite(RECT *rect);
    long LoadSprite(const char *name);
    void DrawSpriteProjected(dword layer, dword spriteIndex, dword leftFrac, dword topFrac, dword rightFrac,
                             float flags);
    void DrawSpriteBlend(dword layer, dword destId, dword srcId, dword destRect, dword srcRect, dword flags);
    void DrawSpriteClipped(dword cameraSlot, dword srcId, RECT *rect, dword srcRect, dword flags);
    long GetSpriteRect(long id, RECT *out);
    void ReleaseSprite(dword spriteId);
    void UnlockSprite(dword spriteId, void *data);
    void FillSprite(dword spriteId, dword color);
    byte *LockSprite(dword spriteId);
    void ReleaseSpriteDC(dword spriteId, HDC hdc);
    HDC GetSpriteDC(dword spriteId);
    dword IsScreenFlipped();
    long SaveScreenTga(long id, const char *fileName);
};

class ICoreApi
{
public:
#ifdef SD1_INLINE_BASE_DESTRUCTORS
    virtual ~ICoreApi()
    {
    }
#else
    virtual ~ICoreApi();
#endif

    virtual long LoadTexture(dword fileName, dword outIndex)
    {
        return 0;
    }

    virtual void FreeTexture(dword index)
    {
    }

    virtual long GetTextureInfo(dword index, dword outA, dword outB, dword outC)
    {
        return 0;
    }

    virtual void TextureSlotUnused(dword slot)
    {
    }

    virtual long BindTextureSlot(dword slot, dword textureIndex)
    {
        return 0;
    }

    virtual long LoadTextureResource(dword fileName)
    {
        return INVALID_TEXTURE;
    }

    virtual ENGINE_CONTEXT_SLOT *GetContextSlot(dword index)
    {
        return 0;
    }

    virtual long GetTextureDesc(dword index)
    {
        return 0;
    }

    virtual void SetRenderStateBlock(dword, dword, dword, dword, dword, dword, dword, dword)
    {
    }

    virtual void DrawClippedPolygon(dword textureId, dword verts, dword mode)
    {
    }

    virtual void DrawGridSprite(float x, float y, float z, float size, dword layer, float alpha, dword columns,
                                dword rows, dword frame)
    {
    }

    virtual void DrawProjectedTriangles(dword verts, dword textureId)
    {
    }

    virtual void DrawMesh(dword mesh)
    {
    }

    virtual void AnimateInstance(dword index)
    {
    }

    virtual void SetGamma(float value)
    {
    }

    virtual dword IsInstanceVisible(dword coreItemId)
    {
        return 0;
    }

    virtual float GetInstanceDistance(dword coreItemId)
    {
        return g_f_zero;
    }

    virtual long CheckObjectState(dword, dword, dword)
    {
        return 0;
    }

    virtual float GetBounds(float indexArg, float outAArg, float outBArg)
    {
        return g_f_zero;
    }

    virtual long GetFrameCount(dword index)
    {
        return -1;
    }

    virtual long GetTrack(dword outKeyBase, dword outKeyBase2, dword index, dword subIndex)
    {
        return 0;
    }

    virtual float GetAnimTime(float indexArg)
    {
        return g_f_negOne;
    }

    virtual float ComputeAnimation(dword index, float time)
    {
        return g_f_negOne;
    }

    virtual long GetAnimIndex(dword index)
    {
        return -1;
    }

    virtual long SetAnimIndex(dword index, dword newIndex)
    {
        return -1;
    }

    virtual void RenderCoreItem(dword itemIndex)
    {
    }

    virtual void SetRenderState(dword state, dword value)
    {
    }

    virtual long GetRenderState(dword state, dword outValue)
    {
        return 0;
    }

    virtual void *GetLayerData()
    {
        return 0;
    }

    virtual void ResetLayerLights()
    {
    }

    virtual long QueryCollision(dword origin, dword angles, dword extents, dword outCount, dword flags, dword handles)
    {
        return 0;
    }

    virtual float TraceModel(dword start, dword end, dword objectIdOut, dword groupOut, dword triangleOut,
                             dword normalOut, dword flags, dword idList)
    {
        return g_f_zero;
    }

    virtual void ProjectToScreen(dword, dword world, dword screen)
    {
    }

    virtual void UnprojectFromScreen(dword, dword screen, dword world)
    {
    }

    virtual void ApplyTransform(dword matrix)
    {
    }

    virtual void UpdateCamera(const ENGINE_FLOAT3 *position, const ENGINE_FLOAT3 *angles)
    {
    }

    virtual void UpdateEntityTransform(dword handle)
    {
    }

    virtual long AddLight()
    {
        return -1;
    }

    virtual void RemoveLight(dword slot)
    {
    }

    virtual long GetLight(dword slot)
    {
        return 0;
    }

    virtual void RealizeLightNode(dword entityHandle, dword, dword)
    {
    }

    virtual bool SetGlobalParam(dword index, dword value, dword param)
    {
        return false;
    }

    virtual void SetTextureStageState(dword stage, dword type, dword value)
    {
    }

    virtual void DrawSpriteQuads(dword reserved, dword textureId, dword gridWidth, dword gridHeight, dword count,
                                 dword sprites)
    {
    }

    long m_nLayerIndex;
    long m_nLayerId;
};

class ENGINE_CORE_API : public ICoreApi
{
public:
#ifdef SD1_EXPLICIT_DERIVED_DESTRUCTORS
    virtual ~ENGINE_CORE_API()
    {
    }
#endif

    long LoadTexture(dword fileName, dword outIndex);
    void FreeTexture(dword index);
    long GetTextureInfo(dword index, dword outA, dword outB, dword outC);
    void TextureSlotUnused(dword slot);
    long BindTextureSlot(dword slot, dword textureIndex);
    long LoadTextureResource(dword fileName);
    ENGINE_CONTEXT_SLOT *GetContextSlot(dword index);
    long GetTextureDesc(dword index);
    void SetRenderStateBlock(dword, dword, dword, dword, dword, dword, dword, dword);
    void DrawClippedPolygon(dword textureId, dword verts, dword mode);
    void DrawGridSprite(float x, float y, float z, float size, dword layer, float alpha, dword columns, dword rows,
                        dword frame);
    void DrawProjectedTriangles(dword verts, dword textureId);
    void DrawMesh(dword mesh);
    void AnimateInstance(dword index);
    void SetGamma(float value);
    dword IsInstanceVisible(dword coreItemId);
    float GetInstanceDistance(dword coreItemId);
    long CheckObjectState(dword, dword, dword);
    float GetBounds(float indexArg, float outAArg, float outBArg);
    long GetFrameCount(dword index);
    long GetTrack(dword outKeyBase, dword outKeyBase2, dword index, dword subIndex);
    float GetAnimTime(float indexArg);
    float ComputeAnimation(dword index, float time);
    long GetAnimIndex(dword index);
    long SetAnimIndex(dword index, dword newIndex);
    void RenderCoreItem(dword itemIndex);
    void SetRenderState(dword state, dword value);
    long GetRenderState(dword state, dword outValue);
    void *GetLayerData();
    void ResetLayerLights();
    long QueryCollision(dword origin, dword angles, dword extents, dword outCount, dword flags, dword handles);
    float TraceModel(dword start, dword end, dword objectIdOut, dword groupOut, dword triangleOut, dword normalOut,
                     dword flags, dword idList);
    void ProjectToScreen(dword, dword world, dword screen);
    void UnprojectFromScreen(dword, dword screen, dword world);
    void ApplyTransform(dword matrix);
    void UpdateCamera(const ENGINE_FLOAT3 *position, const ENGINE_FLOAT3 *angles);
    void UpdateEntityTransform(dword handle);
    long AddLight();
    void RemoveLight(dword slot);
    long GetLight(dword slot);
    void RealizeLightNode(dword entityHandle, dword, dword);
    bool SetGlobalParam(dword index, dword value, dword param);
    void SetTextureStageState(dword stage, dword type, dword value);
    void DrawSpriteQuads(dword reserved, dword textureId, dword gridWidth, dword gridHeight, dword count,
                         dword sprites);
};

class ISoundApi
{
public:
#ifdef SD1_INLINE_BASE_DESTRUCTORS
    virtual ~ISoundApi()
    {
    }
#else
    virtual ~ISoundApi();
#endif

    virtual long PlaySoundByName(const char *name, dword position, dword flags)
    {
        return -1;
    }

    virtual long SetSoundParam(dword id, dword type, dword value)
    {
        return 0;
    }

    virtual void ControlSound(dword id, void *active)
    {
    }

    virtual void PlayMusic(char *name, void *loop)
    {
    }

    virtual void SetSoundParams(dword soundParam0, dword soundParam1, dword soundParam2, dword soundParam3,
                                dword soundParam4, dword soundParam5)
    {
    }

    virtual void ControlMusic(dword value)
    {
    }

    virtual float GetMusicProgress(dword name)
    {
        return g_f_negOne;
    }

    virtual void ReleaseSound(dword id)
    {
    }

    virtual void SetMasterVolume(float volume)
    {
    }

    virtual dword IsMusicEnabled()
    {
        return 0;
    }

    virtual dword IsSoundEnabled()
    {
        return 0;
    }

    virtual dword IsSoundPlayingById(dword id)
    {
        return 0;
    }

    virtual dword IsSoundPlaying(char *name)
    {
        return 0;
    }

    long m_nLayerIndex;
    long m_nLayerId;
};

class ENGINE_SOUND_API : public ISoundApi
{
public:
#ifdef SD1_EXPLICIT_DERIVED_DESTRUCTORS
    virtual ~ENGINE_SOUND_API()
    {
    }
#endif

    long PlaySoundByName(const char *name, dword position, dword flags);
    long SetSoundParam(dword id, dword type, dword value);
    void ControlSound(dword id, void *active);
    void PlayMusic(char *name, void *loop);
    void SetSoundParams(dword soundParam0, dword soundParam1, dword soundParam2, dword soundParam3, dword soundParam4,
                        dword soundParam5);
    void ControlMusic(dword value);
    float GetMusicProgress(dword name);
    void ReleaseSound(dword id);
    void SetMasterVolume(float volume);
    dword IsMusicEnabled();
    dword IsSoundEnabled();
    dword IsSoundPlayingById(dword id);
    dword IsSoundPlaying(char *name);
};

#endif
