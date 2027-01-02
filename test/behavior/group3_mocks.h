#ifndef SD1_GROUP3_MOCKS_H
#define SD1_GROUP3_MOCKS_H

#include <windows.h>
#include <string.h>
#include <stdarg.h>
#include "fake_api.h"
#include "sound_api.h"
#include "message_cursor.h"

struct GROUP3_SERVICE_GROUP
{
    int m_unused;
};

typedef void *(*GROUP3_GET_ENTITY_FN)(dword handle);
typedef long (*GROUP3_FIND_ENTITY_FN)(const char *moduleName, const char *dataName);
typedef long (*GROUP3_FIND_RESOURCE_FN)(const char *moduleName, const char *dataName);
typedef void *(*GROUP3_BUILD_CHAIN_FN)(dword rootId, void *outCount);
typedef long (*GROUP3_SELECT_NEXT_FN)();
typedef long (*GROUP3_CREATE_DEFAULT_FN)(const char *name, long type, long initArg);

typedef long (*GROUP3_TRACK_FN)(dword outVertices, dword outTriangles, dword index, dword subIndex);
typedef ENGINE_CONTEXT_SLOT *(*GROUP3_CONTEXT_SLOT_FN)(dword index);
typedef long (*GROUP3_TEXTURE_DESC_FN)(dword index);
typedef long (*GROUP3_QUERY_COLLISION_FN)(dword origin, dword angles, dword extents, dword outCount, dword flags,
                                          dword handles);
typedef float (*GROUP3_TRACE_MODEL_FN)(dword start, dword end, dword objectIdOut, dword groupOut, dword triangleOut,
                                       dword normalOut, dword flags, dword idList);
typedef long (*GROUP3_FRAME_COUNT_FN)(dword index);
typedef long (*GROUP3_RENDER_STATE_FN)(dword state, dword outValue);

class Group3Service : public FakeService
{
public:
    Group3Service();
    virtual long LoadTextureResource(dword fileName);
    virtual long GetTextureDesc(dword index);
    virtual ENGINE_CONTEXT_SLOT *GetContextSlot(dword index);
    virtual long GetTrack(dword outVertices, dword outTriangles, dword index, dword subIndex);
    virtual long GetFrameCount(dword index);
    virtual long QueryCollision(dword origin, dword angles, dword extents, dword outCount, dword flags,
                                dword handles);
    virtual float TraceModel(dword start, dword end, dword objectIdOut, dword groupOut, dword triangleOut,
                             dword normalOut, dword flags, dword idList);
    virtual long GetRenderState(dword state, dword outValue);
    virtual void SetRenderState(dword state, dword value);
    virtual long SetAnimIndex(dword index, dword newIndex);
    virtual void DrawProjectedTriangles(dword verts, dword textureId);

    long m_texture;
    int m_loadTextureCount;
    char m_lastTextureName[128];
    GROUP3_TEXTURE_DESC_FN m_textureDescHook;
    GROUP3_CONTEXT_SLOT_FN m_contextSlotHook;
    GROUP3_TRACK_FN m_trackHook;
    GROUP3_FRAME_COUNT_FN m_frameCountHook;
    GROUP3_QUERY_COLLISION_FN m_queryCollisionHook;
    GROUP3_TRACE_MODEL_FN m_traceModelHook;
    GROUP3_RENDER_STATE_FN m_renderStateHook;
    int m_setRenderStateCount;
    int m_drawProjectedCount;
    int m_setAnimIndexCount;
    long m_setAnimIndexResult;
};

struct GROUP3_MESSAGE_LOG
{
    long m_message;
    long m_destination;
    long m_source;
    long m_longs[4];
    int m_longCount;
    unsigned char m_bytes[32];
    int m_bytesLength;
    char m_text[64];
};

class Group3Vapi : public FakeVapi
{
public:
    Group3Vapi();

    virtual void *GetFont(dword index);
    virtual long MeasureText(long fontIndex, const char *text);
    virtual void GetScreenSize(void *screenSize);
    virtual void *GetService(long coreHandle, long interfaceType);
    virtual void *GetGameConfig();
    virtual dword GetEntity(dword handle);
    virtual long FindEntityByName(const char *moduleName, const char *dataName);
    virtual long FindResourceHandle(const char *moduleName, const char *dataName);
    virtual long SelectNextEntity();
    virtual long CreateEntityDefault(const char *name, long type, long initArg);
    virtual void *BuildChainList(dword rootId, void *outCount);
    virtual long GetLayerId();
    virtual void *GetCamera(dword slot);
    virtual long GetCameraSlotByIndex(long index);
    virtual void *GetCoreInterface(long handle);
    virtual void SetupCursor(long mode, void *pos);
    virtual long GetCursorState(void *cursorPos);
    virtual dword __cdecl Send_Command(long message, long destination, long source, char *fmt, ...);
    virtual long __cdecl Send_Message(long message, long destination, long source, char *fmt, ...);
    virtual void *__cdecl Send_Event_For_Reply(long message, long destination, long source, char *fmt, ...);
    virtual dword DeleteEntity(dword handle);
    virtual long SetWatcher(long add, long handle, long limit);

    void ResetMessages();
    void CaptureMessage(long message, long destination, long source, char *fmt, va_list args);

    void *m_services[8];
    void *m_font;
    long m_screen[2];
    long m_layerId;
    long m_measureScale;
    long m_measureFixed;
    void *m_camera;
    long m_cameraSlot;
    void *m_gameConfig;
    void *m_coreInterface;
    GROUP3_GET_ENTITY_FN m_getEntityHook;
    GROUP3_FIND_ENTITY_FN m_findEntityHook;
    GROUP3_FIND_RESOURCE_FN m_findResourceHook;
    GROUP3_BUILD_CHAIN_FN m_buildChainHook;
    GROUP3_SELECT_NEXT_FN m_selectNextHook;
    GROUP3_CREATE_DEFAULT_FN m_createDefaultHook;
    long m_defaultEntityHandle;

    int m_messageCount;
    int m_commandCount;
    int m_eventCount;
    int m_deleteEntityCount;
    int m_setupCursorCount;
    dword m_lastDeletedEntity;
    long m_lastMessage;
    long m_lastDestination;
    long m_lastSource;
    long m_lastLongs[8];
    int m_lastLongCount;
    unsigned char m_lastBytes[1024];
    int m_lastBytesLength;
    char m_lastText[1024];

    int m_messageLogCount;
    GROUP3_MESSAGE_LOG m_messages[32];
};

#endif
