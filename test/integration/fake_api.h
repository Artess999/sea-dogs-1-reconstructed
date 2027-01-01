#ifndef _SD1_FAKE_API_H_
#define _SD1_FAKE_API_H_

#include "vapi.h"
#include "service.h"

class FakeVapi : public VAPI
{
public:
    virtual ~FakeVapi() {}
    virtual long OpenResourceByName(const char *moduleName, const char *dataName) { return 0; }
    virtual long InvokeModuleCreate(long handle) { return 0; }
    virtual void UnloadByName(const char *moduleName, const char *dataName) {}
    virtual void ReleaseResource(dword handle) {}
    virtual long FindResourceHandle(const char *moduleName, const char *dataName) { return 0; }
    virtual long LoadResourceByName(long type, const char *name) { return 0; }
    virtual long OpenResourceStub(long type, long name) { return 0; }
    virtual void ReleaseGeometryRecord(dword index) {}
    virtual void ReleaseLoadedResource(void *resource) {}
    virtual void SetErrorText(const char *text) {}
    virtual long GetResourceNames(long handle, char **moduleName, char **dataName) { return 0; }
    virtual void *GetLog() { return 0; }
    virtual void *GetFont(dword index) { return 0; }
    virtual void *GetFontLineHeightPtr() { return 0; }
    virtual dword UnknownStub15(dword) { return 0; }
    virtual long LoadFont(const char *name, const char *fileName) { return 0; }
    virtual long MeasureText(long fontIndex, const char *text) { return 0; }
    virtual long MeasureWord(long fontIndex, const char *text) { return 0; }
    virtual long WrapText(long fontIndex, void **lineStarts, const char *text) { return 0; }
    virtual long DrawGlyphQuad(long fontIndex, float *position, unsigned char ch) { return 0; }
    virtual void DrawFontText(dword fontIndex, RECT_F *rect, const char *text, dword flags) {}
    virtual void SetFontCacheClipRect(const void *clipRect) {}
    virtual void SetFontClipRect(RECT_F rect, dword flag) {}
    virtual dword GetWindowHandle() { return 0; }
    virtual long LoadModule(const char *name) { return 0; }
    virtual void ReleaseModuleByName(const char *name) {}
    virtual void ReleaseModule(dword index) {}
    virtual long FindModule(const char *name) { return 0; }
    virtual void GetScreenSize(void *screenSize) {}
    virtual void SetFrameFlags(dword flags) {}
    virtual void *GetGameConfig() { return 0; }
    virtual long ChangeMode(const void *config, long directCopy) { return 0; }
    virtual void GetSetTimeScale(float value, float *oldValue) {}
    virtual long CreateEntity_By_LogicName(const char *name, long category, long type) { return 0; }
    virtual long CreateEntityDefault(const char *name, long type, long initArg) { return 0; }
    virtual long CreateEntity(const char *name, const char *category, long, long configId, long type, long initArg) { return 0; }
    virtual dword DeleteEntity(dword handle) { return 0; }
    virtual long GetEntityCount() { return 0; }
    virtual void *GetEntityByIndex(dword entityIndex) { return 0; }
    virtual dword GetEntity(dword handle) { return 0; }
    virtual long FindEntityByServiceId(long serviceId) { return 0; }
    virtual long FindEntityByName(const char *moduleName, const char *dataName) { return 0; }
    virtual long SelectNextEntity() { return 0; }
    virtual long MoveEntityToEdge(long id, long down) { return 0; }
    virtual dword __cdecl Send_Command(long message, long destination, long source, char *fmt, ...) { return 0; }
    virtual long __cdecl Send_Message(long message, long destination, long source, char *fmt, ...) { return 0; }
    virtual void *__cdecl Send_Event_For_Reply(long message, long destination, long source, char *fmt, ...) { return 0; }
    virtual long GetLayerCount() { return 0; }
    virtual void SetWorldState(long mode, long handle, long value) {}
    virtual long GetLayerId() { return 0; }
    virtual long CreateCore(const char *fileName) { return 0; }
    virtual long DestroyCore(long handle) { return 0; }
    virtual long SetCoreState(long handle, long shareMode, long paused, long shareLimit) { return 0; }
    virtual void SetLayerFlags(dword, dword flags) {}
    virtual long GetCoreId(long handle) { return 0; }
    virtual long GetCoreIndex(long handle) { return 0; }
    virtual long MoveCoreZOrder(long handle, long direction) { return 0; }
    virtual long IsCoreValid(dword handle) { return 0; }
    virtual void *GetService(long coreHandle, long interfaceType) { return 0; }
    virtual void *GetCoreInterface(long handle) { return 0; }
    virtual long GetLayerMode() { return 0; }
    virtual long SetWatcher(long add, long handle, long limit) { return 0; }
    virtual void SetWatcherLimit(dword limit) {}
    virtual long SetEvent(long add, long handle, long eventCode, long fieldIndex, long mask) { return 0; }
    virtual long SetControlledEntity(long handle) { return 0; }
    virtual long GetSelectedEntityId() { return 0; }
    virtual long GetCameraCount() { return 0; }
    virtual long AddCamera(const void *desc) { return 0; }
    virtual long RemoveCamera(dword slot) { return 0; }
    virtual long SetCameraVectors(long slot, const void *vecA, const void *vecB) { return 0; }
    virtual long UpdateCamera(long slot, const void *desc) { return 0; }
    virtual long MoveCamera(long slot, long direction) { return 0; }
    virtual long GetCameraSlotByIndex(long index) { return 0; }
    virtual long GetCameraIndexBySlot(long slot) { return 0; }
    virtual void *GetCamera(dword slot) { return 0; }
    virtual long SetCursorTexture(long value) { return 0; }
    virtual void SetupCursor(long mode, void *pos) {}
    virtual long GetCursorState(void *cursorPos) { return 0; }
    virtual long GetCursorTexture() { return 0; }
    virtual void *GetCursorPosPtr() { return 0; }
    virtual long LinkEntity(long childId, long parentId) { return 0; }
    virtual long UnlinkEntity(long childId) { return 0; }
    virtual long ExecuteChain(long rootId) { return 0; }
    virtual long SetChainField(long rootId, long field, long value, long mode) { return 0; }
    virtual void *BuildChainList(dword rootId, void *outCount) { return 0; }
    virtual long FindRoot(long childId) { return 0; }
    virtual long LoadFontPage(const char *faceName, long height, long style) { return 0; }
    virtual long SetCurrentFontPage(long index) { return 0; }
    virtual void ReleaseFontPage(long index) {}
    virtual void SetFontColor(long red, long green, long blue) {}
    virtual void SetCurrentPageAux(long value) {}
    virtual long GetFontHeight() { return 0; }
    virtual long MeasureCurrentText(char *text) { return 0; }
    virtual long DrawCurrentPageText(long x, long y, char *text) { return 0; }
};

class FakeService : public SERVICE
{
public:
    virtual ~FakeService() {}
    virtual long LoadTexture(dword fileName, dword outIndex) { return 0; }
    virtual void FreeTexture(dword index) {}
    virtual long GetTextureInfo(dword index, dword outA, dword outB, dword outC) { return 0; }
    virtual void TextureSlotUnused(dword slot) {}
    virtual long BindTextureSlot(dword slot, dword textureIndex) { return 0; }
    virtual long LoadTextureResource(dword fileName) { return 0; }
    virtual ENGINE_CONTEXT_SLOT *GetContextSlot(dword index) { return 0; }
    virtual long GetTextureDesc(dword index) { return 0; }
    virtual void SetRenderStateBlock(dword, dword, dword, dword, dword, dword, dword, dword) {}
    virtual void DrawClippedPolygon(dword textureId, dword verts, dword mode) {}
    virtual void DrawGridSprite(float x, float y, float z, float size, dword layer, float alpha, dword columns, dword rows, dword frame) {}
    virtual void DrawProjectedTriangles(dword verts, dword textureId) {}
    virtual void DrawMesh(dword mesh) {}
    virtual void AnimateInstance(dword index) {}
    virtual void SetGamma(float value) {}
    virtual dword IsInstanceVisible(dword coreItemId) { return 0; }
    virtual float GetInstanceDistance(dword coreItemId) { return 0; }
    virtual long CheckObjectState(dword, dword, dword) { return 0; }
    virtual float GetBounds(dword handle, float *outA, float *outB) { return 0; }
    virtual long GetFrameCount(dword index) { return 0; }
    virtual long GetTrack(dword outVertices, dword outTriangles, dword index, dword subIndex) { return 0; }
    virtual float GetAnimTime(dword index) { return 0; }
    virtual float ComputeAnimation(dword index, float time) { return 0; }
    virtual long GetAnimIndex(dword index) { return 0; }
    virtual long SetAnimIndex(dword index, dword newIndex) { return 0; }
    virtual void RenderCoreItem(dword itemIndex) {}
    virtual void SetRenderState(dword state, dword value) {}
    virtual long GetRenderState(dword state, dword outValue) { return 0; }
    virtual void *GetLayerData() { return 0; }
    virtual void ResetLayerLights() {}
    virtual long QueryCollision(dword origin, dword angles, dword extents, dword outCount, dword flags, dword handles) { return 0; }
    virtual float TraceModel(dword start, dword end, dword objectIdOut, dword groupOut, dword triangleOut, dword normalOut, dword flags, dword idList) { return 0; }
    virtual void ProjectToScreen(dword, dword world, dword screen) {}
    virtual void UnprojectFromScreen(dword, dword screen, dword world) {}
    virtual void ApplyTransform(dword matrix) {}
    virtual void UpdateCamera(const ENGINE_FLOAT3 *position, const ENGINE_FLOAT3 *angles) {}
    virtual void UpdateEntityTransform(dword handle) {}
    virtual long AddLight() { return 0; }
    virtual void RemoveLight(dword slot) {}
    virtual long GetLight(dword slot) { return 0; }
    virtual void RealizeLightNode(dword entityHandle, dword, dword) {}
    virtual bool SetGlobalParam(dword index, dword value, float secondTextureScale) { return 0; }
    virtual void SetTextureStageState(dword stage, dword type, dword value) {}
    virtual void DrawSpriteQuads(dword reserved, dword textureId, dword gridWidth, dword gridHeight, dword spriteCount, dword sprites) {}
};

#endif
