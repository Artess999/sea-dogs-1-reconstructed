#ifndef _VAPI_H_
#define _VAPI_H_

#include "d_types.h"

// The engine interface's raw dispatch entries for slots 45..47. Unlike the
// thiscall methods of VAPI below, these entries are __cdecl functions that
// receive the interface pointer as their first stack argument.
typedef dword(__cdecl *VAPI_SEND_COMMAND_FN)(void *api, long message, long destination, long source, char *fmt, ...);
typedef long(__cdecl *VAPI_SEND_MESSAGE_FN)(void *api, long message, long destination, long source, char *fmt, ...);
typedef void *(__cdecl *VAPI_SEND_EVENT_FOR_REPLY_FN)(void *api, long message, long destination, long source, char *fmt,
                                                      ...);

struct VAPI_DISPATCH_TABLE
{
    void *unk_00[0xB4 / 4];                             // +0x000 .. +0x0B3
    VAPI_SEND_COMMAND_FN Send_Command;                  // +0x0B4
    VAPI_SEND_MESSAGE_FN Send_Message;                  // +0x0B8
    VAPI_SEND_EVENT_FOR_REPLY_FN Send_Event_For_Reply;  // +0x0BC
};

struct VAPI_DISPATCH_OBJECT
{
    VAPI_DISPATCH_TABLE *table;  // +0x000
};

#define VAPI_SEND_COMMAND_OF(iface) (((VAPI_DISPATCH_OBJECT *)(iface))->table->Send_Command)
#define VAPI_SEND_MESSAGE_OF(iface) (((VAPI_DISPATCH_OBJECT *)(iface))->table->Send_Message)
#define VAPI_SEND_EVENT_FOR_REPLY_OF(iface) (((VAPI_DISPATCH_OBJECT *)(iface))->table->Send_Event_For_Reply)

// The v1 engine interface object shared by all modules. The slot order is the
// reference order; slot 0 is the virtual destructor, so slot N sits at vtable
// offset N*4. Names and signatures mirror the ENGINE IEngineApi/API_BASE_CON
// interface; slots 15/54 are unconfirmed placeholders, and slot 45/47 names
// are inferred from the dispatch roles (slot 46 Send_Message has a reference
// trace-string signature).
class VAPI
{
public:
    virtual ~VAPI();
    virtual long OpenResourceByName(const char *moduleName, const char *dataName);
    virtual long InvokeModuleCreate(long handle);
    virtual void UnloadByName(const char *moduleName, const char *dataName);
    virtual void ReleaseResource(dword handle);
    virtual long FindResourceHandle(const char *moduleName, const char *dataName);
    virtual long LoadResourceByName(long type, const char *name);
    virtual long OpenResourceStub(long type, long name);
    virtual void ReleaseGeometryRecord(dword index);
    virtual void ReleaseLoadedResource(void *resource);
    virtual void SetErrorText(const char *text);
    virtual long GetResourceNames(long handle, char **moduleName, char **dataName);
    virtual void *GetLog();
    virtual void *GetFont(dword index);
    virtual void *GetFontLineHeightPtr();
    virtual dword UnknownStub15(dword unused);
    virtual long LoadFont(const char *name, const char *fileName);
    virtual long MeasureText(long fontIndex, const char *text);
    virtual long MeasureWord(long fontIndex, const char *text);
    virtual long WrapText(long fontIndex, void **lineStarts, const char *text);
    virtual long DrawGlyphQuad(long fontIndex, float *position, unsigned char ch);
    virtual void DrawFontText(dword fontIndex, RECT_F *rect, const char *text, dword flags);
    virtual void SetFontCacheClipRect(const void *state);
    virtual void SetFontClipRect(RECT_F rect, dword flag);
    virtual dword GetWindowHandle();
    virtual long LoadModule(const char *name);
    virtual void ReleaseModuleByName(const char *name);
    virtual void ReleaseModule(dword index);
    virtual long FindModule(const char *name);
    virtual void GetScreenSize(void *screenSize);
    virtual void SetFrameFlags(dword flags);
    virtual void *GetGameConfig();
    virtual long ChangeMode(const void *config, long directCopy);
    virtual void GetSetTimeScale(float value, float *oldValue);
    virtual long CreateEntity_By_LogicName(const char *name, long category, long type);
    virtual long CreateEntityDefault(const char *name, long type, long initArg);
    virtual long CreateEntity(const char *name, const char *category, long unused, long configId, long type,
                              long initArg);
    virtual dword DeleteEntity(dword handle);
    virtual long GetEntityCount();
    virtual void *GetEntityByIndex(dword entityIndex);
    virtual dword GetEntity(dword handle);
    virtual long FindEntityByServiceId(long serviceId);
    virtual long FindEntityByName(const char *moduleName, const char *dataName);
    virtual long SelectNextEntity();
    virtual long MoveEntityToEdge(long id, long down);
    // Module-facing declaration keeps the dword result: module callers consume
    // it (e.g. CANNON AcceptStateChanges returns it directly). ENGINE's
    // IEngineApi/API_BASE_CON declaration is deliberately void (reference base
    // stub is a bare `ret`; the implementation leaves EAX as the queue/append
    // status). Vtable layout is unaffected by the return type.
    virtual dword __cdecl Send_Command(long message, long destination, long source, char *fmt, ...);
    virtual long __cdecl Send_Message(long message, long destination, long source, char *fmt, ...);
    virtual void *__cdecl Send_Event_For_Reply(long message, long destination, long source, char *fmt, ...);
    virtual long GetLayerCount();
    virtual void SetWorldState(long mode, long handle, long value);
    virtual long GetLayerId();
    virtual long CreateCore(const char *fileName);
    virtual long DestroyCore(long handle);
    virtual long SetCoreState(long handle, long shareMode, long paused, long shareLimit);
    virtual void UnknownStub54(dword unused, dword flags);
    virtual long GetCoreId(long handle);
    virtual long GetCoreIndex(long handle);
    virtual long MoveCoreZOrder(long handle, long direction);
    virtual long IsCoreValid(dword handle);
    virtual void *GetService(long coreHandle, long interfaceType);
    virtual void *GetCoreInterface(long handle);
    virtual long GetLayerMode();
    virtual long SetWatcher(long add, long handle, long limit);
    // Matches IEngineApi::SetWatcherLimit (void); module callers ignore the result.
    virtual void SetWatcherLimit(dword limit);
    virtual long SetEvent(long add, long handle, long eventCode, long fieldIndex, long mask);
    virtual long SetControlledEntity(long handle);
    virtual long GetSelectedEntityId();
    virtual long GetCameraCount();
    virtual long AddCamera(const void *desc);
    virtual long RemoveCamera(dword slot);
    virtual long SetCameraVectors(long slot, const void *vecA, const void *vecB);
    virtual long UpdateCamera(long slot, const void *desc);
    virtual long MoveCamera(long slot, long direction);
    virtual long GetCameraSlotByIndex(long index);
    virtual long GetCameraIndexBySlot(long slot);
    virtual void *GetCamera(dword slot);
    virtual long SetCursorTexture(long value);
    virtual void SetupCursor(long mode, void *pos);
    virtual long GetCursorState(void *cursorPos);
    virtual long GetCursorTexture();
    virtual void *GetCursorPosPtr();
    virtual long LinkEntity(long childId, long parentId);
    virtual long UnlinkEntity(long childId);
    virtual long ExecuteChain(long rootId);
    virtual long SetChainField(long rootId, long field, long value, long mode);
    virtual void *BuildChainList(dword rootId, void *outCount);
    virtual long FindRoot(long childId);
    virtual long LoadFontPage(const char *faceName, long height, long style);
    virtual long SetCurrentFontPage(long index);
    virtual void ReleaseFontPage(long index);
    virtual void SetFontColor(long red, long green, long blue);
    virtual void SetCurrentPageAux(long value);
    virtual dword GetFontHeight();
    virtual long MeasureCurrentText(char *text);
    virtual long DrawCurrentPageText(long x, long y, char *text);
};

#endif
