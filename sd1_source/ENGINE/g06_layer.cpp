#define SD1_EXPLICIT_DERIVED_DESTRUCTORS
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "g06_interfaces.h"

IEngineApi::~IEngineApi()
{
}

IRenderApi::~IRenderApi()
{
}

ICoreApi::~ICoreApi()
{
}

ISoundApi::~ISoundApi()
{
}

LAYER::LAYER()
{
    m_entityCount = 0;
    m_handleCursor = 10;

    int i;
    for (i = 0; i < (int)(ENGINE_LAYER_SLOT_CAPACITY); ++i)
    {
        m_slots[i].m_used = 0;
    }

    m_active = 0;
    m_currentPriority = -1;
    m_scanIndex = 0;
    m_issued = 0;
    m_watcherCount = 0;
    m_unk_2054 = 0;

    for (i = 0; i < (int)(ENGINE_LAYER_WATCHER_CAPACITY); ++i)
    {
        m_watchers[i].m_id = -1;
        m_watchers[i].m_limit = 0;
    }
    m_watcherLimit = -1;

    m_eventCount = 0;
    for (i = 0; i < (int)(ENGINE_LAYER_EVENT_CAPACITY); ++i)
        m_events[i].m_entityHandle = -1;

    for (i = 0; i < (int)(ENGINE_LAYER_CAMERA_CAPACITY); ++i)
        m_cameraIndexMap[i] = -1;

    m_executingId1 = -1;
    m_executingId2 = -1;

    m_cameraCount = 0;
    m_streamLength = 0;
    m_layerTag = 0;
    m_exclusiveEntity = 0;
    m_unk_3D38 = 0;
    m_shareMode = 0;
    m_paused = 0;
    m_shareLimit = 0;
    m_shareCounter = 0;
    m_layerMode = 0;
    m_flags = 0;

    memset(&m_layerData, 0, sizeof(m_layerData));
    m_layerData.m_alphaRamp = (byte *)g_gammaRamp;
}

LAYER::~LAYER()
{
    Reset();

    if (m_entities)
        free(m_entities);
    m_entities = 0;

    if (m_handleMap)
        free(m_handleMap);
    m_handleMap = 0;

    if (m_streamBuffer)
        free(m_streamBuffer);
    m_streamBuffer = 0;
}

long LAYER::Reset()
{
    m_unk_3D38 = 0;

    int i;
    for (i = 0; i < m_entityCount; ++i)
    {
        if (m_entities[i])
        {
            dword id = m_entities[i]->m_fields.m_serviceId;
            m_baseApi.ReleaseLoadedResource(m_entities[i]);
            delete m_entities[i];
            m_entities[i] = 0;
            m_baseApi.ReleaseResource(id);
        }
    }
    m_entityCount = 0;

    if (m_exclusiveEntity)
    {
        delete m_exclusiveEntity;
        m_exclusiveEntity = 0;
        m_baseApi.UnloadByName(m_moduleName, m_moduleName);
    }

    for (i = 0; i < (int)(ENGINE_LAYER_SLOT_CAPACITY); ++i)
        m_slots[i].m_used = 0;

    m_currentPriority = -1;
    memset(m_handleMap, 0xFF, sizeof(int) * ENGINE_LAYER_MAX_HANDLES);
    m_active = 0;
    m_scanIndex = 0;
    m_issued = 0;
    m_handleCursor = 10;

    for (i = 0; i < (int)(ENGINE_LAYER_CAMERA_CAPACITY); ++i)
        m_cameraIndexMap[i] = -1;

    m_cameraCount = 0;
    return 1;
}

int LAYER::AllocateBuffers()
{
    m_entities = (ENGINE_ENTITY **)malloc(sizeof(ENGINE_ENTITY *) * ENGINE_LAYER_MAX_HANDLES);
    if (!m_entities)
        return 0;

    m_handleMap = (int *)malloc(sizeof(int) * ENGINE_LAYER_MAX_HANDLES);
    if (!m_handleMap)
    {
        if (m_entities)
            free(m_entities);
        m_entities = 0;
        return 0;
    }

    memset(m_handleMap, 0xFF, sizeof(int) * ENGINE_LAYER_MAX_HANDLES);

    m_streamBuffer = (char *)malloc(ENGINE_MESSAGE_BUFFER_CAPACITY);
    if (!m_streamBuffer)
    {
        if (m_entities)
            free(m_entities);
        m_entities = 0;
        if (m_handleMap)
            free(m_handleMap);
        m_handleMap = 0;
        return 0;
    }
    return 1;
}

long LAYER::SetLayerRange(long shareMode, long paused)
{
    m_shareMode = shareMode;
    m_paused = paused;
    return shareMode;
}

int LAYER::Init(IDF *idf, long layerId, long layerIndex)
{
    m_pIdf = idf;
    m_layerTag = layerId;

    m_baseApi.m_nLayerId = layerId;
    m_baseApi.m_nLayerIndex = layerIndex;
    m_render2dApi.m_nLayerId = layerId;
    m_render2dApi.m_nLayerIndex = layerIndex;
    m_coreApi.m_nLayerId = layerId;
    m_coreApi.m_nLayerIndex = layerIndex;
    m_soundApi.m_nLayerId = layerId;
    m_soundApi.m_nLayerIndex = layerIndex;

    return AllocateBuffers();
}

void LAYER::SetLayerIndex(long index)
{
    m_baseApi.m_nLayerIndex = index;
    m_render2dApi.m_nLayerIndex = index;
    m_coreApi.m_nLayerIndex = index;
    m_soundApi.m_nLayerIndex = index;
}

long SERVER_HOOK_API::Hook(long fileName)
{
    return (long)g_server.PlayMovie((const char *)fileName);
}

void __stdcall VectorConstruct(void *base, dword stride, int elementCount, ENGINE_CTOR_FN ctor)
{
    if (--elementCount < 0)
        return;
    int remaining = elementCount + 1;
    do
    {
        ctor(base);
        base = (char *)base + stride;
    } while (--remaining);
}

void __cdecl Engine_Trace(void *, const char *, ...)
{
}

int __cdecl ApiBaseConSendMessage(API_BASE_CON *target, long message, long destination, long source, const char *format)
{
    return target->Send_Message(message, destination, source, (char *)format);
}

dword g_controlFlags;
dword g_activeEntityId;
int g_debugLineHeight;
float g_sensitivity;
dword g_displaySizeA;
dword g_displaySizeB;
dword g_displayOtherA;
dword g_displayOtherB;
dword g_globalVars1[ENGINE_GLOBAL_VARS_COUNT];
dword g_soundVarsA[ENGINE_SOUND_VARS_COUNT];
dword g_soundVarsB[ENGINE_SOUND_VARS_COUNT];
ENGINE_MESSAGE_BUFFER g_defaultMessage;
word g_screenSaveBuffer[ENGINE_SCREEN_SAVE_CAPACITY];
float g_f_negOne = -1.0f;
