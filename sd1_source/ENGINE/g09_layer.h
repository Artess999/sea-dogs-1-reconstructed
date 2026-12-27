#ifndef _ENGINE_G09_LAYER_H_
#define _ENGINE_G09_LAYER_H_

#include <windows.h>
#include "d_types.h"
#include "ENGINE_SERVER_TYPES.h"

// Canonical engine log object type from G01 (vtable slot 1 is AppendTrace).  Only the
// virtual layout is needed here; the object lives at 0x9A2C68 and the pointer
// global g_logPointer lives at 0x77DD24.

// ---------------------------------------------------------------------------
// ENGINE LAYER (reference 0x411F40..0x4150A0 methods).
// The LAYER owns the entity slot table, the watched-entity table, the event
// subscriptions and the 32 camera descriptors.  The first subobject at +0x0C
// is the engine entity-service interface; the pointer fields at +0x3D28 and
// +0x3D30 are allocated outside this group.
// ---------------------------------------------------------------------------

class LAYER;
class ENGINE_ENTITY;
struct G10_LAYER_NODE;

// The entity-service interface.  Only the slots invoked by this translation
// unit are named after their observed roles; the remaining slots keep the
// reference vtable layout.

// Entity data words from +0x04 through +0x83.  The event system addresses
// these words by index (entity + 4 + index * 4), so the same storage carries
// both the named fields and the word view.
struct ENGINE_ENTITY_FIELDS
{
    dword m_id;           // +0x04
    int m_serviceId;      // +0x08
    dword m_flags;        // +0x0C
    int m_state;          // +0x10
    int m_configId;       // +0x14
    int m_active;         // +0x18
    byte m_unk_1C[4];     // +0x1C
    int m_ownerId;        // +0x20
    int m_unk_24;         // +0x24
    int m_type;           // +0x28
    dword m_ticks;        // +0x2C
    int m_time;           // +0x30
    int m_unk_34;         // +0x34
    dword m_flags2;       // +0x38
    dword m_layerTag;     // +0x3C
    int m_unk_40;         // +0x40
    int m_unk_44;         // +0x44
    int m_unk_48;         // +0x48
    int m_unk_4C;         // +0x4C
    int m_unk_50;         // +0x50
    int m_slotIndex;      // +0x54
    byte m_unk_58[0x2C];  // +0x58..+0x83
};

// Entity vtable order matches the nine-slot v1 entity base.
class ENGINE_ENTITY
{
public:
    virtual ~ENGINE_ENTITY();                     // +0x00
    virtual dword Init(API_BASE_CON *service);    // +0x04
    virtual dword f2(dword value);                // +0x08
    virtual dword Execute(dword DeltaTime);       // +0x0C
    virtual long Realize(dword DeltaTime, long viewportCode);  // +0x10
    // VC6 emits overloaded virtuals in reverse declaration order: slot 5
    // (+0x14) is ProcessMessage(DWORD,DWORD,DWORD), slot 6 (+0x18) is LPBYTE.
    virtual dword ProcessMessage(LPBYTE pData);                            // +0x18
    virtual dword ProcessMessage(dword iMsg, dword wParam, dword lParam);  // +0x14

    union
    {
        ENGINE_ENTITY_FIELDS m;
        dword m_words[32];
    };

    float m_matrix[16];    // +0x84..+0xC3
    byte m_unk_C4[0x20];   // +0xC4..+0xE3
    float m_unk_E4;        // +0xE4
    float m_unk_E8;        // +0xE8
    byte m_unk_EC[0x18];   // +0xEC..+0x103
    float m_angle[3];      // +0x104..+0x10C
    byte m_unk_110[0x30];  // +0x110..+0x13F
    float m_position[3];   // +0x140..+0x148
    float m_rotation[3];   // +0x14C..+0x154
    byte m_unk_158[4];     // +0x158..+0x15B
};

struct ENGINE_WATCHER
{
    int m_id;     // +0x00
    int m_limit;  // +0x04
};

struct ENGINE_SLOT_INFO
{
    dword m_used;  // +0x00
    int m_first;   // +0x04
    int m_last;    // +0x08
};

struct ENGINE_EVENT_ENTRY
{
    int m_eventCode;     // +0x00
    int m_entityHandle;  // +0x04
    int m_fieldIndex;    // +0x08
    int m_mask;          // +0x0C
};

// Layer render/light state returned by ENGINE_CORE_API::GetLayerData().
// The pointer at +0x04 defaults to the gamma ramp and becomes g_alphaRamp.
struct LAYER_DATA
{
    dword m_unk_00;           // +0x00 module-owned slot, cleared by the constructor
    byte *m_alphaRamp;        // +0x04 default alpha/gamma ramp
    float m_depthAlphaScale;  // +0x08 depth-alpha scale passed to SetClipScaleB
    float m_lightScale;       // +0x0C
    float m_lightR;           // +0x10
    float m_lightG;           // +0x14
    float m_lightB;           // +0x18
    dword m_fogColor;         // +0x1C passed to D3DRS_FOGCOLOR (render state 34)
};

// The reference camera descriptor is 0x61 bytes: byte m_enabled at +0x5C is
// followed by the unaligned float m_renderValue at +0x5D, so packing is required.
#pragma pack(push, 1)

struct ENGINE_CAMERA_RECORD
{
    dword m_flags;    // +0x00
    int m_slot;       // +0x04
    int m_entityA;    // +0x08
    int m_entityB;    // +0x0C
    float m_fov;      // +0x10
    dword m_unk_14;   // +0x14
    float m_vecA[3];  // +0x18..+0x20
    float m_vecB[3];  // +0x24..+0x2C
    dword m_rect[4];  // +0x30..+0x3C
    dword m_unk_40;   // +0x40
    float m_tan;      // +0x44
    float m_aspect;   // +0x48
    int m_centerX;    // +0x4C
    int m_centerY;    // +0x50
    int m_width;      // +0x54
    int m_height;     // +0x58
    byte m_enabled;   // +0x5C
    float m_renderValue;  // +0x5D
};

#pragma pack(pop)

struct ENGINE_STREAM_PACKET
{
    dword m_size;         // +0x00
    dword m_message;      // +0x04
    dword m_destination;  // +0x08
    dword m_source;       // +0x0C
};

struct ENGINE_CREATE_PAYLOAD
{
    const char *m_name;      // +0x14
    const char *m_category;  // +0x18
    dword m_unused;          // +0x1C
    int m_configId;          // +0x20
    int m_type;              // +0x24
};

union ENGINE_SERVER_PAYLOAD
{
    ENGINE_CREATE_PAYLOAD m_create;
    char m_text[1];
    dword m_words[1];
};

struct ENGINE_SERVER_MESSAGE
{
    dword m_id;                       // +0x00
    dword m_event;                    // +0x04
    dword m_targetId;                 // +0x08
    int m_argument;                   // +0x0C
    dword m_length;                   // +0x10
    ENGINE_SERVER_PAYLOAD m_payload;  // +0x14
};

// Empty trace callback at 0x410B70 (the reference folds it with the empty
// ENGINE_INI_NAME destructor).
extern "C" void ENGINE_TraceLog(void *server, const char *format, ...);

// Shared core globals (defined by the server/globals translation unit).
// G01 owns SERVER g_server (0x77DD28) and LOG_OBJECT* g_logPointer (0x77DD24).
class SERVER;
extern SERVER g_server;
extern LOG_OBJECT *g_logPointer;

// LAYER translation-unit globals.
extern char g_sharedMessageBuffer[0x100];
extern dword g_engineTickSaved;

class LAYER
{
public:
    LAYER();
    ~LAYER();
    long SetLayerRange(long shareMode, long paused);
    int Init(ENGINE_IDF *idf, long layerId, long layerIndex);
    void SetLayerIndex(long index);
    int AllocateBuffers();
    long Reset();

    // Priority/slot management and entity table.
    int AllocSlot(int priority);                    // 0x411F40
    int GetHandleSlot(int handle);                  // 0x412590
    ENGINE_ENTITY *GetEntity(int handle);           // 0x4125C0
    BOOL _DeleteEntity(int Id, int free_entity_memory);                  // 0x412610
    long CreateEntity_By_LogicName(const char *name, long category, long type);  // 0x414150
    int FindEntityByName(const char *moduleName, const char *dataName);  // 0x412CC0
    int FindEntityByServiceId(int serviceId);       // 0x412D30
    int SelectNextEntity();                         // 0x412D90
    int CreateEntity(const char *name, const char *category, int configId, int, int type,
                     int initArg);  // 0x412DE0
    int CreateEntityDefault(const char *name, int type,
                            int initArg);  // 0x414170

    // Stream and message handling.
    int AppendStream(const ENGINE_STREAM_PACKET *packet);      // 0x413150
    int Transfer_Message(ENGINE_SERVER_MESSAGE *pTemp);        // 0x4131C0
    int ExecuteServerMessage(ENGINE_SERVER_MESSAGE *pMData);   // 0x4133D0
    signed int ProcessMessages();                              // 0x4135D0

    // Entity tree / chain list (G10).
    int Link(long child_id, long parent_id);  // 0x415120
    int Unlink(long child_id);                // 0x415390
    int Build_ChainList(long root_id);        // 0x4155A0
    int FindRoot(long child_id);              // 0x415640
    int Add_ChainNode(long root_id);          // 0x415820
    int ExecuteChain(long rootId);            // 0x415A30
    int SetChainField(long rootId, int field, dword value, int mode);  // 0x415AB0
    int MoveInOrder(long id, int down);                                // 0x415B60
    int MoveToEdge(long id, int down);                                 // 0x415CD0

    // Execution.
    dword Execute(dword DeltaTime);          // 0x413700
    int ExecuteExclusive(dword DeltaTime);   // 0x413870
    int ExecuteNormal(dword DeltaTime);      // 0x413930
    void UpdateEntityTransform(int handle);  // 0x413CF0
    int UpdateCameras();                     // 0x413F80

    // Exclusive entity selection and watchers/events.
    void SetExclusiveEntity(int mode, const char *name);  // 0x414020
    int ProcessInput(int message, int wParam, int lParam);  // 0x414190
    int AddWatcher(int handle, int limit);                // 0x4143D0
    int RemoveWatcher(int handle);                        // 0x414470
    int SetWatcherLimit(int limit);                       // 0x4144F0
    int AddEvent(int handle, int eventCode, int fieldIndex,
                 int mask);                                     // 0x414500
    int RemoveEvent(int handle);                                // 0x414600
    void ProcessEvent(long event_code, long event_data_size, int *event_data_PTR);  // 0x414690
    int SetControlledEntity(int handle);                        // 0x4148A0

    // Camera records.
    int AddCamera(const ENGINE_CAMERA_RECORD *desc);               // 0x414900
    int GetCameraIndexBySlot(int slot);                            // 0x414B80
    int GetCameraSlotByIndex(int index);                           // 0x414BB0
    int RemoveCamera(int slot);                                    // 0x414BE0
    ENGINE_CAMERA_RECORD *GetCamera(int slot);                     // 0x414C80
    int UpdateCamera(int slot, const ENGINE_CAMERA_RECORD *desc);  // 0x414CC0
    int MoveCamera(int slot, int direction);                       // 0x414F40
    int SetCameraVectors(int slot, const float *vecA,
                         const float *vecB);  // 0x4150A0

    // Inline helpers mirroring the reference's expanded code.
    int IsValidEntity(int handle);
    ENGINE_ENTITY *FindEntityInline(int handle);
    ENGINE_ENTITY *ValidateEntityInline(int handle);
    int IsValidNode(int handle);
    G10_LAYER_NODE *FindNodeInline(int handle);
    void MoveEntitySlot(int fromIndex, int toIndex);
    int RemoveWatcherInline(int handle);
    __forceinline void ComputeEntityMatrix(ENGINE_ENTITY *entity, ENGINE_ENTITY *parent);

    int m_currentSlot;                   // +0x000
    int m_currentServiceId;              // +0x004
    ENGINE_IDF *m_pIdf;                  // +0x008
    API_BASE_CON m_baseApi;              // +0x00C..+0x017
    ENGINE_2D_API m_render2dApi;         // +0x018..+0x023
    ENGINE_CORE_API m_coreApi;           // +0x024..+0x02F
    ENGINE_SOUND_API m_soundApi;         // +0x030..+0x03B
    ENGINE_SLOT_INFO m_slots[512];       // +0x03C..+0x183B
    int m_active;                        // +0x183C
    int m_scanIndex;                     // +0x1840
    int m_issued;                        // +0x1844
    int m_currentPriority;               // +0x1848
    byte m_unk_184C[4];                  // +0x184C
    ENGINE_WATCHER m_watchers[256];      // +0x1850..+0x204F
    int m_watcherCount;                  // +0x2050
    dword m_unk_2054;                    // +0x2054
    int m_watcherLimit;                  // +0x2058
    ENGINE_CAMERA_RECORD m_cameras[32];  // +0x205C..+0x2C7B
    int m_cameraIndexMap[32];            // +0x2C7C..+0x2CFB
    LAYER_DATA m_layerData;              // +0x2CFC..+0x2D1B

    ENGINE_EVENT_ENTRY m_events[256];  // +0x2D1C..+0x3D1B
    int m_eventCount;                  // +0x3D1C

    union
    {
        int m_chainCount;
        dword m_unk_3D20;
    };  // +0x3D20

    ENGINE_ENTITY *m_exclusiveEntity;  // +0x3D24

    union
    {
        ENGINE_ENTITY **m_entities;  // +0x3D28
        G10_LAYER_NODE **m_nodes;    // G10 view
    };

    int m_entityCount;                // +0x3D2C
    int *m_handleMap;                 // +0x3D30
    int m_handleCursor;               // +0x3D34
    dword m_unk_3D38;                 // +0x3D38
    int m_layerTag;                   // +0x3D3C
    int m_cameraCount;                // +0x3D40
    int m_layerMode;                  // +0x3D44
    int m_selectedEntityId;           // +0x3D48
    ENGINE_MESSAGE_BUFFER m_message;  // +0x3D4C..+0x7D4B
    int m_chain[0x400];               // +0x7D4C..+0x8D4B
    byte m_unk_8D4C[0x3000];          // +0x8D4C..+0xBD4B
    char *m_streamBuffer;             // +0xBD4C
    dword m_streamLength;             // +0xBD50
    char m_moduleName[0x40];          // +0xBD54..+0xBD93
    int m_processAbort;               // +0xBD94

    union
    {
        dword m_unk_BD98;  // +0xBD98

        struct
        {
            byte m_flags;        // +0xBD98
            byte m_pad_BD99[3];  // +0xBD99..+0xBD9B
        };
    };

    int m_shareMode;            // +0xBD9C
    int m_paused;               // +0xBDA0
    int m_shareLimit;           // +0xBDA4
    int m_shareCounter;         // +0xBDA8
    int m_executingId1;         // +0xBDAC
    int m_executingId2;         // +0xBDB0
    int m_stopFlag;             // +0xBDB4
    char m_errorBuffer[0x100];  // +0xBDB8..+0xBEB7
};

#endif
