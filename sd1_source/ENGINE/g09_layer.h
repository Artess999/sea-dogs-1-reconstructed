#ifndef _ENGINE_LAYER_H_
#define _ENGINE_LAYER_H_

#include <windows.h>
#include "d_types.h"
#include "layer_data.h"
#include "camera.h"
#include "ENGINE_SERVER_TYPES.h"

#define ENGINE_LAYER_SLOT_CAPACITY 512
#define ENGINE_LAYER_WATCHER_CAPACITY 256
#define ENGINE_LAYER_EVENT_CAPACITY 256
#define ENGINE_LAYER_CAMERA_CAPACITY 32
#define ENGINE_ENTITY_WORD_COUNT 32

#define ENGINE_SHARED_MESSAGE_CAPACITY 256
#define ENGINE_LAYER_MODULE_NAME_CAPACITY 64
#define ENGINE_LAYER_ERROR_CAPACITY 256

class LAYER;
struct GeometryMesh;
class ENGINE_ENTITY;
struct ENGINE_LAYER_NODE;

enum LAYER_ROUTE
{
    LAYER_ROUTE_SERVER = 0,
    LAYER_ROUTE_EXCLUSIVE = 3,
    LAYER_ROUTE_SELECTED_ENTITY = 4
};

enum LAYER_EVENT_CODE
{
    LAYER_EVENT_MODE_CHANGED = 4
};

enum LAYER_CAPACITY
{
    ENGINE_LAYER_MIN_HANDLE = 10,
    ENGINE_LAYER_MAX_HANDLES = 10240,
    ENGINE_LAYER_CHAIN_CAPACITY = 1024,
    ENGINE_MESSAGE_BUFFER_CAPACITY = 65535
};

struct ENGINE_ENTITY_FIELDS
{
    dword m_id;
    int m_serviceId;
    dword m_flags;

    union
    {
        int m_resourceIndex;
        GeometryMesh *m_mesh;
    };
    int m_configId;
    int m_active;
    dword m_unk_1C;
    int m_ownerId;
    int m_unk_24;
    int m_type;
    dword m_ticks;
    int m_time;
    int m_linkId;
    dword m_flags2;
    dword m_layerTag;
    int m_unk_40;
    int m_unk_44;
    int m_unk_48;
    int m_unk_4C;
    int m_owner;
    int m_slotIndex;
    dword m_pad_054[9];
    dword unk_7C;
    dword m_pad_07C[1];
};

typedef char ENGINE_ENTITY_FIELDS_WORD_SIZE_CHECK
    [(sizeof(ENGINE_ENTITY_FIELDS) == ENGINE_ENTITY_WORD_COUNT * sizeof(dword)) ? 1 : -1];

class ENGINE_ENTITY
{
public:
    virtual ~ENGINE_ENTITY();
    virtual dword Init(API_BASE_CON *service);
    virtual dword f2(dword value);
    virtual dword Execute(dword DeltaTime);
    virtual long Realize(dword DeltaTime, long viewportCode);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword ProcessMessage(dword iMsg, dword wParam, dword lParam);

    union
    {
        ENGINE_ENTITY_FIELDS m_fields;
        dword m_words[ENGINE_ENTITY_WORD_COUNT];
    };

    GAME_MATRIX m_matrix;
    byte pad_0C4[0x20];
    float m_unk_E4;
    float m_unk_E8;
    byte pad_0EC[0x18];
    GAME_VECTOR m_angle;
    CVECTOR m_boundsA;
    CVECTOR m_boundsB;
    CVECTOR unk_128;

    union
    {
        float m_radius;
        dword m_syncState;
    };

    dword unk_138;
    dword unk_13C;
    GAME_VECTOR m_position;
    GAME_VECTOR m_rotation;
    byte m_unk_158[4];
};

struct ENGINE_WATCHER
{
    int m_id;
    int m_limit;
};

struct ENGINE_SLOT_INFO
{
    dword m_used;
    int m_first;
    int m_last;
};

struct ENGINE_EVENT_ENTRY
{
    int m_eventCode;
    int m_entityHandle;
    int m_fieldIndex;
    int m_mask;
};

struct ENGINE_STREAM_PACKET
{
    dword m_size;
    dword m_message;
    dword m_destination;
    dword m_source;
};

struct ENGINE_CREATE_PAYLOAD
{
    const char *m_name;
    const char *m_category;
    dword m_unused;
    int m_configId;
    int m_type;
};

union ENGINE_SERVER_PAYLOAD
{
    ENGINE_CREATE_PAYLOAD m_create;
    char m_text[1];
    dword m_words[1];
};

struct ENGINE_SERVER_MESSAGE
{
    dword m_id;
    dword m_event;
    dword m_targetId;
    int m_argument;
    dword m_length;
    ENGINE_SERVER_PAYLOAD m_payload;
};

extern "C" void ENGINE_TraceLog(void *server, const char *format, ...);

class SERVER;
extern SERVER g_server;
extern LOG_OBJECT *g_logPointer;

extern char g_sharedMessageBuffer[ENGINE_SHARED_MESSAGE_CAPACITY];
extern dword g_engineTickSaved;

class LAYER
{
public:
    LAYER();
    ~LAYER();
    long SetLayerRange(long shareMode, long paused);
    int Init(IDF *idf, long layerId, long layerIndex);
    void SetLayerIndex(long index);
    int AllocateBuffers();
    long Reset();

    int AllocSlot(int priority);
    int GetHandleSlot(int handle);
    ENGINE_ENTITY *GetEntity(int handle);
    BOOL _DeleteEntity(long Id, BOOL free_entity_memory);
    long CreateEntity_By_LogicName(const char *name, long category, long type);
    int FindEntityByName(const char *moduleName, const char *dataName);
    int FindEntityByServiceId(int serviceId);
    int SelectNextEntity();
    int CreateEntity(const char *name, const char *category, int configId, int, int type, int initArg);
    int CreateEntityDefault(const char *name, int type, int initArg);

    int AppendStream(const ENGINE_STREAM_PACKET *packet);
    int Transfer_Message(BYTE *pTemp);
    int ExecuteServerMessage(BYTE *pMData);
    signed int ProcessMessages();

    int Link(long child_id, long parent_id);
    int Unlink(long child_id);
    int Build_ChainList(long root_id);
    int FindRoot(long child_id);
    int Add_ChainNode(long root_id);
    int ExecuteChain(long rootId);
    int SetChainField(long rootId, int field, dword value, int mode);
    int MoveInOrder(long id, int down);
    int MoveToEdge(long id, int down);

    dword Execute(dword DeltaTime);
    int ExecuteExclusive(dword DeltaTime);
    int ExecuteNormal(dword DeltaTime);
    void UpdateEntityTransform(int handle);
    int UpdateCameras();

    void SetExclusiveEntity(int mode, const char *name);
    int ProcessInput(int message, int wParam, int lParam);
    int AddWatcher(int handle, int limit);
    int RemoveWatcher(int handle);
    int SetWatcherLimit(int limit);
    int AddEvent(int handle, int eventCode, int fieldIndex, int mask);
    int RemoveEvent(int handle);
    void ProcessEvent(long event_code, long event_data_size, BYTE *event_data_PTR);
    int SetControlledEntity(int handle);

    int AddCamera(const ENGINE_CAMERA_RECORD *desc);
    int GetCameraIndexBySlot(int slot);
    int GetCameraSlotByIndex(int index);
    int RemoveCamera(int slot);
    ENGINE_CAMERA_RECORD *GetCamera(int slot);
    int UpdateCamera(int slot, const ENGINE_CAMERA_RECORD *desc);
    int MoveCamera(int slot, int direction);
    int SetCameraVectors(int slot, const float *vecA, const float *vecB);

    int IsValidEntity(int handle);
    ENGINE_ENTITY *FindEntityInline(int handle);
    ENGINE_ENTITY *ValidateEntityInline(int handle);
    int IsValidNode(int handle);
    ENGINE_LAYER_NODE *FindNodeInline(int handle);
    void MoveEntitySlot(int fromIndex, int toIndex);
    int RemoveWatcherInline(int handle);
    __forceinline void ComputeEntityMatrix(ENGINE_ENTITY *entity, ENGINE_ENTITY *parent);

    int m_currentSlot;
    int m_currentServiceId;
    IDF *m_pIdf;
    API_BASE_CON m_baseApi;
    ENGINE_2D_API m_render2dApi;
    ENGINE_CORE_API m_coreApi;
    ENGINE_SOUND_API m_soundApi;
    ENGINE_SLOT_INFO m_slots[ENGINE_LAYER_SLOT_CAPACITY];
    int m_active;
    int m_scanIndex;
    int m_issued;
    int m_currentPriority;
    byte m_unk_184C[4];
    ENGINE_WATCHER m_watchers[ENGINE_LAYER_WATCHER_CAPACITY];
    int m_watcherCount;
    dword m_unk_2054;
    int m_watcherLimit;
    ENGINE_CAMERA_RECORD m_cameras[ENGINE_LAYER_CAMERA_CAPACITY];
    int m_cameraIndexMap[ENGINE_LAYER_CAMERA_CAPACITY];
    LAYER_DATA m_layerData;

    ENGINE_EVENT_ENTRY m_events[ENGINE_LAYER_EVENT_CAPACITY];
    int m_eventCount;

    int m_chainCount;

    ENGINE_ENTITY *m_exclusiveEntity;

    union
    {
        ENGINE_ENTITY **m_entities;
        ENGINE_LAYER_NODE **m_nodes;
    };

    int m_entityCount;
    int *m_handleMap;
    int m_handleCursor;
    dword m_unk_3D38;
    int m_layerTag;
    int m_cameraCount;
    int m_layerMode;
    int m_selectedEntityId;
    ENGINE_MESSAGE_BUFFER m_message;
    int m_chain[ENGINE_LAYER_CHAIN_CAPACITY];
    byte m_unk_8D4C[0x3000];
    char *m_streamBuffer;
    dword m_streamLength;
    char m_moduleName[ENGINE_LAYER_MODULE_NAME_CAPACITY];
    int m_processAbort;

    dword m_flags;

    int m_shareMode;
    int m_paused;
    int m_shareLimit;
    int m_shareCounter;
    int m_executingId1;
    int m_executingId2;
    int m_stopFlag;
    char m_errorBuffer[ENGINE_LAYER_ERROR_CAPACITY];
};

#endif
