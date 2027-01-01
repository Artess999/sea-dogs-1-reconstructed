#include "fake_api.h"

VAPI::~VAPI() {}
long VAPI::OpenResourceByName(const char *moduleName, const char *dataName) { return 0; }
long VAPI::InvokeModuleCreate(long handle) { return 0; }
void VAPI::UnloadByName(const char *moduleName, const char *dataName) {}
void VAPI::ReleaseResource(dword handle) {}
long VAPI::FindResourceHandle(const char *moduleName, const char *dataName) { return 0; }
long VAPI::LoadResourceByName(long type, const char *name) { return 0; }
long VAPI::OpenResourceStub(long type, long name) { return 0; }
void VAPI::ReleaseGeometryRecord(dword index) {}
void VAPI::ReleaseLoadedResource(void *resource) {}
void VAPI::SetErrorText(const char *text) {}
long VAPI::GetResourceNames(long handle, char **moduleName, char **dataName) { return 0; }
void * VAPI::GetLog() { return 0; }
void * VAPI::GetFont(dword index) { return 0; }
void * VAPI::GetFontLineHeightPtr() { return 0; }
dword VAPI::UnknownStub15(dword) { return 0; }
long VAPI::LoadFont(const char *name, const char *fileName) { return 0; }
long VAPI::MeasureText(long fontIndex, const char *text) { return 0; }
long VAPI::MeasureWord(long fontIndex, const char *text) { return 0; }
long VAPI::WrapText(long fontIndex, void **lineStarts, const char *text) { return 0; }
long VAPI::DrawGlyphQuad(long fontIndex, float *position, unsigned char ch) { return 0; }
void VAPI::DrawFontText(dword fontIndex, RECT_F *rect, const char *text, dword flags) {}
void VAPI::SetFontCacheClipRect(const void *clipRect) {}
void VAPI::SetFontClipRect(RECT_F rect, dword flag) {}
dword VAPI::GetWindowHandle() { return 0; }
long VAPI::LoadModule(const char *name) { return 0; }
void VAPI::ReleaseModuleByName(const char *name) {}
void VAPI::ReleaseModule(dword index) {}
long VAPI::FindModule(const char *name) { return 0; }
void VAPI::GetScreenSize(void *screenSize) {}
void VAPI::SetFrameFlags(dword flags) {}
void * VAPI::GetGameConfig() { return 0; }
long VAPI::ChangeMode(const void *config, long directCopy) { return 0; }
void VAPI::GetSetTimeScale(float value, float *oldValue) {}
long VAPI::CreateEntity_By_LogicName(const char *name, long category, long type) { return 0; }
long VAPI::CreateEntityDefault(const char *name, long type, long initArg) { return 0; }
long VAPI::CreateEntity(const char *name, const char *category, long, long configId, long type, long initArg) { return 0; }
dword VAPI::DeleteEntity(dword handle) { return 0; }
long VAPI::GetEntityCount() { return 0; }
void * VAPI::GetEntityByIndex(dword entityIndex) { return 0; }
dword VAPI::GetEntity(dword handle) { return 0; }
long VAPI::FindEntityByServiceId(long serviceId) { return 0; }
long VAPI::FindEntityByName(const char *moduleName, const char *dataName) { return 0; }
long VAPI::SelectNextEntity() { return 0; }
long VAPI::MoveEntityToEdge(long id, long down) { return 0; }
dword __cdecl VAPI::Send_Command(long message, long destination, long source, char *fmt, ...) { return 0; }
long __cdecl VAPI::Send_Message(long message, long destination, long source, char *fmt, ...) { return 0; }
void *__cdecl VAPI::Send_Event_For_Reply(long message, long destination, long source, char *fmt, ...) { return 0; }
long VAPI::GetLayerCount() { return 0; }
void VAPI::SetWorldState(long mode, long handle, long value) {}
long VAPI::GetLayerId() { return 0; }
long VAPI::CreateCore(const char *fileName) { return 0; }
long VAPI::DestroyCore(long handle) { return 0; }
long VAPI::SetCoreState(long handle, long shareMode, long paused, long shareLimit) { return 0; }
void VAPI::SetLayerFlags(dword, dword flags) {}
long VAPI::GetCoreId(long handle) { return 0; }
long VAPI::GetCoreIndex(long handle) { return 0; }
long VAPI::MoveCoreZOrder(long handle, long direction) { return 0; }
long VAPI::IsCoreValid(dword handle) { return 0; }
void * VAPI::GetService(long coreHandle, long interfaceType) { return 0; }
void * VAPI::GetCoreInterface(long handle) { return 0; }
long VAPI::GetLayerMode() { return 0; }
long VAPI::SetWatcher(long add, long handle, long limit) { return 0; }
void VAPI::SetWatcherLimit(dword limit) {}
long VAPI::SetEvent(long add, long handle, long eventCode, long fieldIndex, long mask) { return 0; }
long VAPI::SetControlledEntity(long handle) { return 0; }
long VAPI::GetSelectedEntityId() { return 0; }
long VAPI::GetCameraCount() { return 0; }
long VAPI::AddCamera(const void *desc) { return 0; }
long VAPI::RemoveCamera(dword slot) { return 0; }
long VAPI::SetCameraVectors(long slot, const void *vecA, const void *vecB) { return 0; }
long VAPI::UpdateCamera(long slot, const void *desc) { return 0; }
long VAPI::MoveCamera(long slot, long direction) { return 0; }
long VAPI::GetCameraSlotByIndex(long index) { return 0; }
long VAPI::GetCameraIndexBySlot(long slot) { return 0; }
void * VAPI::GetCamera(dword slot) { return 0; }
long VAPI::SetCursorTexture(long value) { return 0; }
void VAPI::SetupCursor(long mode, void *pos) {}
long VAPI::GetCursorState(void *cursorPos) { return 0; }
long VAPI::GetCursorTexture() { return 0; }
void * VAPI::GetCursorPosPtr() { return 0; }
long VAPI::LinkEntity(long childId, long parentId) { return 0; }
long VAPI::UnlinkEntity(long childId) { return 0; }
long VAPI::ExecuteChain(long rootId) { return 0; }
long VAPI::SetChainField(long rootId, long field, long value, long mode) { return 0; }
void * VAPI::BuildChainList(dword rootId, void *outCount) { return 0; }
long VAPI::FindRoot(long childId) { return 0; }
long VAPI::LoadFontPage(const char *faceName, long height, long style) { return 0; }
long VAPI::SetCurrentFontPage(long index) { return 0; }
void VAPI::ReleaseFontPage(long index) {}
void VAPI::SetFontColor(long red, long green, long blue) {}
void VAPI::SetCurrentPageAux(long value) {}
long VAPI::GetFontHeight() { return 0; }
long VAPI::MeasureCurrentText(char *text) { return 0; }
long VAPI::DrawCurrentPageText(long x, long y, char *text) { return 0; }

SERVICE::~SERVICE() {}
long SERVICE::LoadTexture(dword fileName, dword outIndex) { return 0; }
void SERVICE::FreeTexture(dword index) {}
long SERVICE::GetTextureInfo(dword index, dword outA, dword outB, dword outC) { return 0; }
void SERVICE::TextureSlotUnused(dword slot) {}
long SERVICE::BindTextureSlot(dword slot, dword textureIndex) { return 0; }
long SERVICE::LoadTextureResource(dword fileName) { return 0; }
ENGINE_CONTEXT_SLOT * SERVICE::GetContextSlot(dword index) { return 0; }
long SERVICE::GetTextureDesc(dword index) { return 0; }
void SERVICE::SetRenderStateBlock(dword, dword, dword, dword, dword, dword, dword, dword) {}
void SERVICE::DrawClippedPolygon(dword textureId, dword verts, dword mode) {}
void SERVICE::DrawGridSprite(float x, float y, float z, float size, dword layer, float alpha, dword columns, dword rows, dword frame) {}
void SERVICE::DrawProjectedTriangles(dword verts, dword textureId) {}
void SERVICE::DrawMesh(dword mesh) {}
void SERVICE::AnimateInstance(dword index) {}
void SERVICE::SetGamma(float value) {}
dword SERVICE::IsInstanceVisible(dword coreItemId) { return 0; }
float SERVICE::GetInstanceDistance(dword coreItemId) { return 0; }
long SERVICE::CheckObjectState(dword, dword, dword) { return 0; }
float SERVICE::GetBounds(dword handle, float *outA, float *outB) { return 0; }
long SERVICE::GetFrameCount(dword index) { return 0; }
long SERVICE::GetTrack(dword outVertices, dword outTriangles, dword index, dword subIndex) { return 0; }
float SERVICE::GetAnimTime(dword index) { return 0; }
float SERVICE::ComputeAnimation(dword index, float time) { return 0; }
long SERVICE::GetAnimIndex(dword index) { return 0; }
long SERVICE::SetAnimIndex(dword index, dword newIndex) { return 0; }
void SERVICE::RenderCoreItem(dword itemIndex) {}
void SERVICE::SetRenderState(dword state, dword value) {}
long SERVICE::GetRenderState(dword state, dword outValue) { return 0; }
void * SERVICE::GetLayerData() { return 0; }
void SERVICE::ResetLayerLights() {}
long SERVICE::QueryCollision(dword origin, dword angles, dword extents, dword outCount, dword flags, dword handles) { return 0; }
float SERVICE::TraceModel(dword start, dword end, dword objectIdOut, dword groupOut, dword triangleOut, dword normalOut, dword flags, dword idList) { return 0; }
void SERVICE::ProjectToScreen(dword, dword world, dword screen) {}
void SERVICE::UnprojectFromScreen(dword, dword screen, dword world) {}
void SERVICE::ApplyTransform(dword matrix) {}
void SERVICE::UpdateCamera(const ENGINE_FLOAT3 *position, const ENGINE_FLOAT3 *angles) {}
void SERVICE::UpdateEntityTransform(dword handle) {}
long SERVICE::AddLight() { return 0; }
void SERVICE::RemoveLight(dword slot) {}
long SERVICE::GetLight(dword slot) { return 0; }
void SERVICE::RealizeLightNode(dword entityHandle, dword, dword) {}
bool SERVICE::SetGlobalParam(dword index, dword value, float secondTextureScale) { return 0; }
void SERVICE::SetTextureStageState(dword stage, dword type, dword value) {}
void SERVICE::DrawSpriteQuads(dword reserved, dword textureId, dword gridWidth, dword gridHeight, dword spriteCount, dword sprites) {}
