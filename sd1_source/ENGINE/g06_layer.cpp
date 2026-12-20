#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "g06_interfaces.h"

// ---------------------------------------------------------------------------
// Base interface destructor bodies (reference 0x411970, 0x411AC0, 0x411B20,
// 0x411BF0).  The scalar deleting destructors are compiler-generated.
// ---------------------------------------------------------------------------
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

// ---------------------------------------------------------------------------
// LAYER (reference constructor 0x411830, destructor 0x411C40, cleanup 0x411E40,
// buffer allocation 0x411D70, context setters 0x411CF0/0x411D10/0x411D50).
// ---------------------------------------------------------------------------
LAYER::LAYER()
{
    m_entityCount = 0;    // 0x3D2C
    m_handleCursor = 10;  // 0x3D34

    for (int i = 0; i < 0x200; ++i)
        m_slots[i].m_used = 0;

    m_active = 0;
    m_currentPriority = -1;
    m_scanIndex = 0;
    m_issued = 0;
    m_watcherCount = 0;
    m_unk_2054 = 0;

    for (i = 0; i < 0x100; ++i)
    {
        m_watchers[i].m_id = -1;
        m_watchers[i].m_limit = 0;
    }
    m_watcherLimit = -1;

    m_eventCount = 0;  // 0x3D1C
    for (i = 0; i < 0x100; ++i)
        m_events[i].m_entityHandle = -1;

    for (i = 0; i < 0x20; ++i)
        m_cameraIndexMap[i] = 0xFFFFFFFF;

    m_executingId1 = -1;
    m_executingId2 = -1;

    m_unk_2CFC = 0;
    m_defaultData = 0;
    for (i = 0; i < 6; ++i)
        m_unk_2D04[i] = 0;
    m_defaultData = g_gammaRamp;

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
    m_unk_BD98 = 0;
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

    for (int i = 0; i < m_entityCount; ++i)
    {
        if (m_entities[i])
        {
            dword id = m_entities[i]->m.m_serviceId;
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

    for (i = 0; i < 0x200; ++i)
        m_slots[i].m_used = 0;

    m_currentPriority = -1;
    memset(m_handleMap, 0xFF, 0xA000);
    m_active = 0;
    m_scanIndex = 0;
    m_issued = 0;
    m_handleCursor = 10;

    for (i = 0; i < 0x20; ++i)
        m_cameraIndexMap[i] = 0xFFFFFFFF;

    m_cameraCount = 0;
    return 1;
}

int LAYER::AllocateBuffers()
{
    m_entities = (ENGINE_ENTITY **)malloc(0xA000);
    if (!m_entities)
        return 0;

    m_handleMap = (int *)malloc(0xA000);
    if (!m_handleMap)
    {
        if (m_entities)
            free(m_entities);
        m_entities = 0;
        return 0;
    }

    memset(m_handleMap, 0xFF, 0xA000);

    m_streamBuffer = (char *)malloc(0xFFFF);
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

int LAYER::Init(ENGINE_IDF *idf, long layerId, long layerIndex)
{
    m_pIdf = idf;
    m_layerTag = layerId;

    m_baseApi.m_nLayerIndex = layerIndex;
    m_baseApi.m_nLayerId = layerId;
    m_render2dApi.m_nLayerIndex = layerIndex;
    m_render2dApi.m_nLayerId = layerId;
    m_coreApi.m_nLayerIndex = layerIndex;
    m_coreApi.m_nLayerId = layerId;
    m_soundApi.m_nLayerIndex = layerIndex;
    m_soundApi.m_nLayerId = layerId;

    return AllocateBuffers();
}

void LAYER::SetLayerIndex(long index)
{
    m_baseApi.m_nLayerIndex = index;
    m_render2dApi.m_nLayerIndex = index;
    m_coreApi.m_nLayerIndex = index;
    m_soundApi.m_nLayerIndex = index;
}

// ---------------------------------------------------------------------------
// Small server hook method (vtable 0x431CA8 slot 1, reference 0x4030D0).
// ---------------------------------------------------------------------------
long SERVER_HOOK_API::Hook(long fileName)
{
    return (long)g_server.PlayMovie((const char *)fileName);
}

// ---------------------------------------------------------------------------
// Misc helpers in the G06 slice.
// ---------------------------------------------------------------------------
void __stdcall VectorConstruct(void *base, dword stride, int count, ENGINE_CTOR_FN ctor)
{
    if ((int)((dword)count - 1) < 0)
        return;
    int remaining = count;
    byte *cursor = (byte *)base;
    do
    {
        ctor(cursor);
        cursor += stride;
        --remaining;
    } while (remaining);
}

// ---------------------------------------------------------------------------
// G06 varargs trace stub (reference 0x410B70 is a bare ret).
// ---------------------------------------------------------------------------
void __cdecl Engine_Trace(void *, const char *, ...)
{
}

// ---------------------------------------------------------------------------
// G01 calls this free wrapper; the reference body is API_BASE_CON::v46.
// ---------------------------------------------------------------------------
int __cdecl ApiBaseConSendMessage(API_BASE_CON *target, long message, long destination, long source, const char *format)
{
    return target->Send_Message(message, destination, source, (char *)format);
}

// ---------------------------------------------------------------------------
// G06-owned globals shared with G02/G01 and the wrapper bodies.
// ---------------------------------------------------------------------------
dword g_controlFlags;
dword g_activeEntityId;
byte g_debugLineHeight;
float g_sensitivity;
dword g_displaySizeA;
dword g_displaySizeB;
dword g_displayOtherA;
dword g_displayOtherB;
dword g_globalVars1[4];
dword g_soundVarsA[3];
dword g_soundVarsB[3];
byte g_unk_7C54B4;
byte g_unk_7C54C0;
byte g_unk_7C54CC;
byte g_unk_7C54D8;
byte g_unk_7C54F8;
ENGINE_MESSAGE_BUFFER g_defaultMessage;
word g_screenSaveBuffer[0x800];
float g_f_negOne = -1.0f;
