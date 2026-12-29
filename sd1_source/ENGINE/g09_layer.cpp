#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "d_types.h"
#include "log.h"
#include "g09_layer.h"
#include "ENGINE_strings.h"
#include "g03_util.h"
static const char g_strTraceDeleteEntity[47] = "_DeleteEntity(long Id,BOOL free_entity_memory)";
static const char g_strTraceLayerExecuteServerMessage[42] = "LAYER::ExecuteServerMessage(BYTE* pMData)";
static const char g_strTraceLayerProcessMessages[25] = "LAYER::ProcessMessages()";
static const char g_strTraceLayerExecute[32] = "LAYER::Execute(DWORD DeltaTime)";
static const char g_strTraceLayerExecuteExclusive[41] = "LAYER::ExecuteExclusive(DWORD DeltaTime)";
static const char g_strTraceLayerExecuteNormal[38] = "LAYER::ExecuteNormal(DWORD DeltaTime)";
static const char g_strTraceLayerProcessEvent[79] =
    "LAYER::ProcessEvent(long event_code,long event_data_size,BYTE* event_data_PTR)";

extern const float g_f_half;  // 0x43130C (g12_math.cpp)

// Globals local to the LAYER translation unit.
char g_sharedMessageBuffer[0x100];
dword g_engineTickSaved;

// Empty cdecl trace callback (reference 0x410B70 is a bare ret; the target
// folds it with the empty ENGINE_INI_NAME destructor).
extern "C" void ENGINE_TraceLog(void *, const char *, ...)
{
}

// ---------------------------------------------------------------------------
// Inline helpers (expanded in the reference inside the LAYER methods).
// ---------------------------------------------------------------------------

inline int LAYER::IsValidEntity(int handle)
{
    if (m_entityCount != 0 && handle >= 10 && handle < 0x2800)
    {
        int index = m_handleMap[handle];
        if (index >= 0 && index < m_entityCount)
        {
            if (m_entities[index] != 0)
                return 1;
        }
    }
    return 0;
}

inline ENGINE_ENTITY *LAYER::FindEntityInline(int handle)
{
    ENGINE_ENTITY *entity = 0;
    if (m_entityCount != 0 && handle >= 10 && 0x2800 > handle)
    {
        int index = m_handleMap[handle];
        if (index >= 0 && index < m_entityCount && m_entities[index] != 0)
            entity = m_entities[m_handleMap[handle]];
    }
    return entity;
}

inline int ReadOwner(ENGINE_ENTITY *entity)
{
    return entity->m.m_ownerId;
}

inline void LAYER::MoveEntitySlot(int fromIndex, int toIndex)
{
    ENGINE_ENTITY *entity = m_entities[fromIndex];
    int handle = entity->m.m_id;
    if (m_entityCount != 0 && handle >= 10 && handle < 0x2800)
    {
        int *mapEntry = &m_handleMap[handle];
        int mapped = *mapEntry;
        if (mapped >= 0 && mapped < m_entityCount && m_entities[mapped] != 0)
        {
            m_entities[toIndex] = entity;
            m_entities[fromIndex] = 0;
            *mapEntry = toIndex;
            m_entities[toIndex]->m.m_slotIndex = toIndex;
        }
    }
}

inline int LAYER::RemoveWatcherInline(int handle)
{
    int count = m_watcherCount;
    if (count > 0)
    {
        for (int i = 0; i < count; ++i)
        {
            if (handle == m_watchers[i].m_id)
            {
                int last = count - 1;
                m_watchers[i] = m_watchers[last];
                if (i == last)
                    m_watchers[i].m_id = -1;
                --m_watcherCount;
                return 1;
            }
        }
    }
    return 0;
}

inline ENGINE_ENTITY *LAYER::ValidateEntityInline(int handle)
{
    int valid = 0;
    if (m_entityCount != 0 && handle >= 10 && handle < 0x2800)
    {
        int index = m_handleMap[handle];
        if (index >= 0 && index < m_entityCount && m_entities[index] != 0)
            valid = 1;
    }
    if (valid != 0)
    {
        ENGINE_ENTITY *entity = m_entities[m_handleMap[handle]];
        if (entity != 0)
            return entity;
    }
    return 0;
}

__forceinline void LAYER::ComputeEntityMatrix(ENGINE_ENTITY *entity, ENGINE_ENTITY *parent)
{
    if (parent != 0)
    {
        G03_Matrix4 temp;
        temp.SetFromAngles(entity->m_position.x, entity->m_position.y, entity->m_position.z, entity->m_rotation.x,
                           entity->m_rotation.y, entity->m_rotation.z, 1.0f);
        entity->m_angle.x = parent->m_angle.x + entity->m_rotation.x;
        entity->m_angle.y = parent->m_angle.y + entity->m_rotation.y;
        entity->m_angle.z = parent->m_angle.z + entity->m_rotation.z;
        G03_MatrixMultiply(temp.m, parent->m_matrix.m, entity->m_matrix.m);
    }
    else
    {
        float cy = (float)cos(entity->m_rotation.y);
        entity->m_matrix.m03 = 0.0f;
        entity->m_matrix.m13 = 0.0f;
        entity->m_matrix.m23 = 0.0f;
        entity->m_matrix.m30 = entity->m_position.x;
        entity->m_matrix.m31 = entity->m_position.y;
        entity->m_matrix.m32 = entity->m_position.z;
        entity->m_matrix.m33 = 1.0f;
        entity->m_angle.x = entity->m_rotation.x;
        entity->m_angle.y = entity->m_rotation.y;
        entity->m_angle.z = entity->m_rotation.z;
        float sy = (float)sin(entity->m_rotation.y);
        float cx = (float)cos(entity->m_rotation.x);
        float sx = (float)sin(entity->m_rotation.x);
        float cz = (float)cos(entity->m_rotation.z);
        float sz = (float)sin(entity->m_rotation.z);
        float sz_sx = sz * sx;
        entity->m_matrix.m00 = sz_sx * sy + cz * cy;
        entity->m_matrix.m01 = sz * cx;
        entity->m_matrix.m02 = sz_sx * cy - cz * sy;
        float cz_sx = cz * sx;
        entity->m_matrix.m10 = cz_sx * sy - sz * cy;
        entity->m_matrix.m11 = cz * cx;
        entity->m_matrix.m12 = cz_sx * cy + sz * sy;
        entity->m_matrix.m20 = cx * sy;
        entity->m_matrix.m21 = -sx;
        entity->m_matrix.m22 = cx * cy;
    }
}

// ---------------------------------------------------------------------------
// Priority/slot management and entity table.
// ---------------------------------------------------------------------------

int LAYER::AllocSlot(int priority)
{
    if (priority != 0x200)
    {
        if (priority != 10000)
        {
            if (m_currentPriority < 0)
                m_currentPriority = priority;
        }
    }
    if (priority == 0x200)
    {
        if (m_active)
            return ++m_issued;
        m_active = 1;
        if (m_currentPriority == -1)
        {
            m_scanIndex = 0;
            m_issued = 0;
            return 0;
        }
        int result = m_slots[m_currentPriority].m_last + 1;
        m_scanIndex = result;
        m_issued = result;
        return result;
    }
    if (priority == 10000)
    {
        if (m_active)
        {
            int toIndex = m_issued + 1;
            MoveEntitySlot(m_scanIndex, toIndex);
            ++m_scanIndex;
            m_issued = toIndex;
        }
        int cur = m_currentPriority;
        if (cur >= 0)
        {
            for (int p = cur; p >= 0; --p)
            {
                if (m_slots[p].m_used)
                {
                    MoveEntitySlot(m_slots[p].m_first, m_slots[p].m_last + 1);
                    ++m_slots[p].m_first;
                    ++m_slots[p].m_last;
                }
            }
        }
        m_slots[0].m_first = 0;
        if (m_slots[0].m_used == 0)
        {
            m_slots[0].m_last = 0;
            m_slots[0].m_used = 1;
        }
        return 0;
    }
            int cur = m_currentPriority;
            if (priority < cur)
            {
                int nextUsed = cur;
                if (m_active)
                {
                    int toIndex = m_issued + 1;
                    MoveEntitySlot(m_scanIndex, toIndex);
                    ++m_scanIndex;
                    m_issued = toIndex;
                }
                for (int p = m_currentPriority; p > priority; --p)
                {
                    if (m_slots[p].m_used)
                    {
                        MoveEntitySlot(m_slots[p].m_first, m_slots[p].m_last + 1);
                        ++m_slots[p].m_first;
                        ++m_slots[p].m_last;
                        nextUsed = p;
                    }
                }
                if (m_slots[priority].m_used)
                    return ++m_slots[priority].m_last;

                int base = m_slots[nextUsed].m_first - 1;
                m_slots[priority].m_first = base;
                m_slots[priority].m_last = base;
                m_slots[priority].m_used = 1;
                return m_slots[priority].m_last;
            }
            if (priority == cur)
            {
                if (m_active)
                {
                    int toIndex = m_issued + 1;
                    MoveEntitySlot(m_scanIndex, toIndex);
                    ++m_scanIndex;
                    m_issued = toIndex;
                }
                if (m_slots[priority].m_used)
                    return ++m_slots[priority].m_last;

                int prev = -1;
                for (int i = 0; i < priority; ++i)
                {
                    if (m_slots[i].m_used)
                        prev = i;
                }
                m_slots[priority].m_used = 1;
                if (prev == -1)
                {
                    m_slots[priority].m_first = 0;
                    m_slots[priority].m_last = m_slots[priority].m_first;
                    return m_slots[priority].m_last;
                }
                m_slots[priority].m_first = m_slots[prev].m_last + 1;
                m_slots[priority].m_last = m_slots[priority].m_first;
                return m_slots[priority].m_last;
            }
            if (priority > cur && cur >= 0)
            {
                if (m_active)
                {
                    int toIndex = m_issued + 1;
                    MoveEntitySlot(m_scanIndex, toIndex);
                    ++m_scanIndex;
                    m_issued = toIndex;
                }
                m_slots[priority].m_used = 1;
                int base = m_slots[m_currentPriority].m_last + 1;
                m_slots[priority].m_first = base;
                m_slots[priority].m_last = base;
                m_currentPriority = priority;
                return m_slots[priority].m_last;
            }
            if (priority > cur && cur < 0)
            {
                if (m_active)
                {
                    int toIndex = m_issued + 1;
                    MoveEntitySlot(m_scanIndex, toIndex);
                    ++m_scanIndex;
                    m_issued = toIndex;
                }
                m_slots[priority].m_used = 1;
                m_slots[priority].m_first = 0;
                m_slots[priority].m_last = 0;
                m_currentPriority = priority;
                return m_slots[priority].m_last;
            }
            return -1;
}

int LAYER::GetHandleSlot(int handle)
{
    if (handle < 10 || handle >= 0x2800)
        return -1;
    return m_handleMap[handle];
}

ENGINE_ENTITY *LAYER::GetEntity(int handle)
{
    if (!IsValidEntity(handle))
        return 0;
    return m_entities[m_handleMap[handle]];
}

BOOL LAYER::_DeleteEntity(long Id, BOOL free_entity_memory)
{
    try
    {
        if (m_entityCount == 0)
            return 0;
        int entityId = Id;
        int slotIndex;
        if (entityId >= 10 && entityId < 0x2800)
            slotIndex = m_handleMap[entityId];
        else
            slotIndex = -1;
        if (slotIndex >= m_entityCount || slotIndex < 0)
            return 0;
        if (m_entities[slotIndex] == 0)
            return 0;

        if (m_executingId1 == entityId || m_executingId2 == entityId)
        {
            m_baseApi.Send_Message(12, 0, entityId, 0);
            m_entities[slotIndex]->m.m_active = 0;
            return 1;
        }

        if (free_entity_memory)
        {
            if (m_entities[slotIndex]->m.m_flags2 & 1)
                RemoveWatcherInline(entityId);
            if (m_entities[slotIndex]->m.m_flags2 & 4)
            {
                int count = m_eventCount;
                if (count > 0)
                {
                    for (int j = 0; j < count; ++j)
                    {
                        if (entityId == m_events[j].m_entityHandle)
                        {
                            int last = count - 1;
                            m_events[j] = m_events[last];
                            if (j == last)
                                m_events[j].m_entityHandle = -1;
                            --m_eventCount;
                            break;
                        }
                    }
                }
            }
            if (m_entities[slotIndex]->m.m_flags2 & 2)
            {
                for (int k = 0; k < m_cameraCount; ++k)
                {
                    if (m_cameras[k].m_entityA == entityId)
                        m_cameras[k].m_entityA = -1;
                    if (m_cameras[k].m_entityB == entityId)
                        m_cameras[k].m_entityB = -1;
                }
            }
            int eventData = entityId;
            BYTE *eventDataPtr = (BYTE *)&eventData;
            ProcessEvent(2, 4, eventDataPtr);
        }

        ENGINE_ENTITY *entity = m_entities[slotIndex];
        int type = entity->m.m_type;
        int serviceId = entity->m.m_serviceId;
        ENGINE_ENTITY *savedEntity;
        if (free_entity_memory)
            savedEntity = entity;
        m_entities[slotIndex] = 0;

        if (type == 0x200)
        {
            if (!m_active)
                return 0;
            if (m_issued != slotIndex)
                MoveEntitySlot(m_issued, slotIndex);
            --m_issued;
        }
        else
        {
            if (type == m_currentPriority)
            {
                if (m_slots[type].m_last != slotIndex)
                    MoveEntitySlot(m_slots[type].m_last, slotIndex);
                --m_slots[type].m_last;
                if (m_active)
                {
                    MoveEntitySlot(m_issued, m_scanIndex - 1);
                    --m_issued;
                    --m_scanIndex;
                }
            }
            else if (type >= 0 && type < m_currentPriority)
            {
                int last = m_slots[type].m_last;
                if (last != slotIndex)
                    MoveEntitySlot(last, slotIndex);
                --m_slots[type].m_last;
                for (int p = type + 1; p <= m_currentPriority; ++p)
                {
                    if (m_slots[p].m_used)
                    {
                        MoveEntitySlot(m_slots[p].m_last, m_slots[p].m_first - 1);
                        --m_slots[p].m_first;
                        --m_slots[p].m_last;
                    }
                }
                if (m_active)
                {
                    MoveEntitySlot(m_issued, m_scanIndex - 1);
                    --m_issued;
                    --m_scanIndex;
                }
            }
        }
        if (type != 0x200)
        {
            if (m_slots[type].m_last < m_slots[type].m_first)
            {
                m_slots[type].m_used = 0;
                int n = 511;
                while (n >= 0 && !m_slots[n].m_used)
                    --n;
                m_currentPriority = n;
            }
        }
        else if (m_issued < m_scanIndex)
        {
            m_active = 0;
        }

        --m_entityCount;
        if (free_entity_memory)
        {
            m_handleMap[entityId] = -1;
            m_baseApi.ReleaseLoadedResource(savedEntity);
            if (savedEntity != 0)
                delete savedEntity;
            m_baseApi.ReleaseResource((dword)serviceId);
        }
        if (m_entities[slotIndex] != 0 || slotIndex >= m_entityCount)
            return 1;
        return 0;
    }
    catch (char *errorText)
    {
        g_logPointer->AppendTrace(errorText);
        g_logPointer->AppendTrace(g_strTraceDeleteEntity);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->AppendTrace(g_strTraceDeleteEntity);
        throw;
    }
}

int LAYER::FindEntityByName(const char *moduleName, const char *dataName)
{
    int serviceId = (int)m_baseApi.FindResourceHandle(moduleName, dataName);
    if (serviceId == -1)
        return -1;
    m_currentServiceId = serviceId;
    int count = m_entityCount;
    for (int i = 0; i < count; ++i)
    {
        ENGINE_ENTITY *entity = m_entities[i];
        if (entity != 0 && entity->m.m_serviceId == serviceId)
        {
            m_currentSlot = i;
            return m_entities[i]->m.m_id;
        }
    }
    return -1;
}

int LAYER::FindEntityByServiceId(int serviceId)
{
    if (serviceId == -1)
        return -1;
    m_currentServiceId = serviceId;
    int count = m_entityCount;
    for (int i = 0; i < count; ++i)
    {
        ENGINE_ENTITY *entity = m_entities[i];
        if (entity != 0 && entity->m.m_serviceId == serviceId)
        {
            m_currentSlot = i;
            return m_entities[i]->m.m_id;
        }
    }
    return -1;
}

int LAYER::SelectNextEntity()
{
    int count = m_entityCount;
    for (int i = m_currentSlot + 1; i < count; ++i)
    {
        ENGINE_ENTITY *entity = m_entities[i];
        if (entity != 0 && entity->m.m_serviceId == m_currentServiceId)
        {
            m_currentSlot = i;
            return m_entities[i]->m.m_id;
        }
    }
    return -1;
}

int LAYER::CreateEntity(const char *name, const char *category, int configId, int, int type, int initArg)
{
    try
    {
        wsprintfA(m_errorBuffer, "LAYER::CreateEntity(%s)", name);
        ENGINE_TraceLog(&g_server, "Creating entity: [%s/%s]", category, name);

        if (m_entityCount >= 10230)
            return -1;
        if (type < 0 || type >= 0x200)
        {
            if (type != 10000 && type != 512)
                type = 2;
        }

        int serviceId = (int)m_baseApi.OpenResourceByName(category, name);
        if (serviceId == -1)
            return -1;
        ENGINE_ENTITY *entity = (ENGINE_ENTITY *)m_baseApi.InvokeModuleCreate(serviceId);
        if (!entity)
            return -1;

        entity->m.m_serviceId = serviceId;
        entity->m.m_flags = 0;
        entity->m.m_unk_40 = 0;
        entity->m.m_flags2 = 0;
        entity->m.m_configId = configId;
        entity->m.m_layerTag = m_layerTag;
        entity->m.m_owner = 0;
        entity->m.m_state = -1;
        if (configId >= 0)
            entity->m.m_state = (int)m_baseApi.OpenResourceStub(configId, (long)entity);

        int slot = AllocSlot(type);
        if (slot < 0 || slot >= 0x2800)
        {
            delete entity;
            return -1;
        }

        int handle = m_handleCursor;
        m_handleMap[m_handleCursor] = slot;
        int entityId;
        int tries = 0;
        for (; tries < 0x2800; ++tries)
        {
            if (m_handleMap[m_handleCursor] == -1)
            {
                entityId = handle;
                goto done;
            }
            ++m_handleCursor;
            if (m_handleCursor >= 0x2800)
                m_handleCursor = 10;
        }
        entityId = -1;
done:
        entity->m.m_id = entityId;

        if (m_active)
        {
            m_entityCount = m_issued + 1;
        }
        else if (m_currentPriority >= 0)
        {
            m_entityCount = m_slots[m_currentPriority].m_last + 1;
        }
        else
        {
            m_entityCount = 1;
        }

        entity->m.m_type = type;
        entity->m.m_ownerId = -1;
        entity->m.m_unk_44 = -1;
        entity->m.m_unk_48 = -1;
        entity->m.m_unk_4C = -1;
        m_entities[slot] = entity;
        entity->m.m_slotIndex = slot;
        entity->m.m_active = 1;
        entity->m.m_linkId = -2;
        entity->m.m_ticks = 0;

        int slotIndex;
        dword ok;
        try
        {
            ok = entity->Init(&m_baseApi);
            slotIndex = entity->m.m_slotIndex;
            m_entities[slotIndex] = entity;
        }
        catch (...)
        {
            if (name != 0)
                wsprintfA(g_sharedMessageBuffer, "Entity deleted [%s] HPIO [pE->Init(api)]", name);
            else if (category != 0)
                wsprintfA(g_sharedMessageBuffer, "Entity deleted : [%s] HPIO [pE->Init(api)]", category);
            else
                wsprintfA(g_sharedMessageBuffer, "Entity deleted :[unknown] HPIO [pE->Init(api)]");
            _DeleteEntity(entity->m.m_id, 1);
            throw;
        }
        if (!ok)
        {
            _DeleteEntity(entity->m.m_id, 1);
            return -1;
        }

        entity->m.m_type = type;
        if (entity->m.m_flags & 0x10)
        {
            UpdateEntityTransform(entity->m.m_id);
            entity->m_unk_E4 = 100.0f;
            entity->m_unk_E8 = 100.0f;
        }
        int handleVar = entity->m.m_id;
        if (initArg != 0)
            entity->ProcessMessage((LPBYTE)initArg);
        BYTE *handleData = (BYTE *)&handleVar;
        ProcessEvent(1, 4, handleData);
        return m_entities[slotIndex]->m.m_id;
    }
    catch (char *errorText)
    {
        g_logPointer->AppendTrace(errorText);
        g_logPointer->AppendTrace(m_errorBuffer);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->AppendTrace(m_errorBuffer);
        throw;
    }
}

int LAYER::CreateEntityDefault(const char *name, int type, int initArg)
{
    return CreateEntity(name, 0, -1, 0, type, initArg);
}

// ---------------------------------------------------------------------------
// Stream/message handling.
// ---------------------------------------------------------------------------

int LAYER::AppendStream(const ENGINE_STREAM_PACKET *packet)
{
    ENGINE_STREAM_PACKET copy = *packet;
    int newLength = m_streamLength + copy.m_size;
    if (newLength >= 0xFFFF)
        return 0;
    memcpy(m_streamBuffer + m_streamLength, packet, copy.m_size);
    m_streamLength = newLength;
    return 1;
}

int LAYER::Transfer_Message(BYTE *pTemp)
{
    try
    {
        const ENGINE_STREAM_PACKET *packetData = (const ENGINE_STREAM_PACKET *)pTemp;
        ENGINE_STREAM_PACKET packet = *packetData;
        int type = (int)packet.m_destination;

        ENGINE_ENTITY *entity = 0;
        if (m_entityCount != 0 && type >= 10 && type < 0x2800)
        {
            int index = m_handleMap[type];
            if (index >= 0 && index < m_entityCount && m_entities[index] != 0)
                entity = m_entities[m_handleMap[type]];
        }
        if (entity == 0)
        {
            wsprintfA(m_errorBuffer, "LAYER::Transfer_Message(BYTE * pTemp) -> unk");
        }
        else
        {
            char *outA;
            char *outB;
            m_baseApi.GetResourceNames(entity->m.m_serviceId, &outA, &outB);
            wsprintfA(m_errorBuffer, "LAYER::Transfer_Message(BYTE * pTemp) -> %s", outB);
        }

        switch (type)
        {
            case 0:
                return ExecuteServerMessage(pTemp);
            case 3:
                if (m_exclusiveEntity != 0)
                    return m_exclusiveEntity->ProcessMessage(pTemp);
                break;
            case 4:
            {
                int id = m_selectedEntityId;
                if (m_entityCount != 0 && id >= 10 && id < 0x2800)
                {
                    int index = m_handleMap[id];
                    if (index >= 0 && index < m_entityCount && m_entities[index] != 0)
                    {
                        ENGINE_ENTITY *entity = m_entities[m_handleMap[id]];
                        if (entity != 0)
                            return entity->ProcessMessage(pTemp);
                    }
                }
                break;
            }
            default:
            {
                if (m_entityCount != 0 && type >= 10 && type < 0x2800)
                {
                    int index = m_handleMap[type];
                    if (index >= 0 && index < m_entityCount && m_entities[index] != 0)
                    {
                        ENGINE_ENTITY *entity = m_entities[m_handleMap[type]];
                        if (entity != 0)
                            return entity->ProcessMessage(pTemp);
                    }
                }
                break;
            }
        }
        return 0;
    }
    catch (char *errorText)
    {
        g_logPointer->AppendTrace(errorText);
        g_logPointer->AppendTrace(m_errorBuffer);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->AppendTrace(m_errorBuffer);
        throw;
    }
}

int LAYER::ExecuteServerMessage(BYTE *pMData)
{
    try
    {
        const ENGINE_STREAM_PACKET *messageHeader = (const ENGINE_STREAM_PACKET *)pMData;
        ENGINE_STREAM_PACKET header = *messageHeader;
        // Cursor at m_length; the payload cases advance it past the length word.
        ENGINE_SERVER_MESSAGE *message = (ENGINE_SERVER_MESSAGE *)pMData;
        dword *pData = &message->m_length;
        // Keep the case order: VC6 emits the switch blocks in source order.
        switch (header.m_message)
        {
            case 16:
            {
                for (int i = 0; i < m_entityCount; ++i)
                    m_entities[i]->ProcessMessage(pMData);
                break;
            }
            case 34:
                m_layerMode = header.m_source;
                break;
            case 41:
                return m_layerMode;
            case 17:
            {
                dword length = *pData;
                ++pData;
                if (length < 0x100)
                {
                    memcpy(g_sharedMessageBuffer, pData, length);
                    g_sharedMessageBuffer[length] = 0;
                    SetExclusiveEntity(header.m_source, g_sharedMessageBuffer);
                }
                break;
            }
            case 15:
            {
                int serviceId = (int)*pData;
                for (int i = 0; i < m_entityCount; ++i)
                {
                    ENGINE_ENTITY *entity = m_entities[i];
                    if (entity->m.m_serviceId == serviceId)
                        entity->ProcessMessage(pMData);
                }
                break;
            }
            case 11:
            {
                ++pData;
                ENGINE_CREATE_PAYLOAD payload = *(ENGINE_CREATE_PAYLOAD *)pData;
                CreateEntity(payload.m_name, payload.m_category, payload.m_configId, (int)payload.m_unused,
                             payload.m_type, 0);
                break;
            }
            case 12:
                _DeleteEntity(header.m_source, 1);
                break;
            case 32:
                m_stopFlag = 1;
                break;
        }
        return 0;
    }
    catch (char *errorText)
    {
        g_logPointer->AppendTrace(errorText);
        g_logPointer->AppendTrace(g_strTraceLayerExecuteServerMessage);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->AppendTrace(g_strTraceLayerExecuteServerMessage);
        throw;
    }
}

signed int LAYER::ProcessMessages()
{
    try
    {
        int result = 0;
        int total = m_streamLength;
        if (total < 0xFFFF)
        {
            m_processAbort = 0;
            ENGINE_STREAM_PACKET *packet = (ENGINE_STREAM_PACKET *)m_streamBuffer;
            while (result < total)
            {
                ENGINE_STREAM_PACKET header = *packet;
                int size = header.m_size;
                result += size;
                int next = result;
                BYTE *messageData = (BYTE *)packet;
                Transfer_Message(messageData);
                result = m_processAbort;
                if (result)
                    goto cleanup;
                result = next;
                packet = (ENGINE_STREAM_PACKET *)((char *)packet + size);
            }
            result = m_streamLength;
            if (result > total)
            {
                result -= total;
                m_streamLength = result;
                memcpy(m_streamBuffer, m_streamBuffer + total, result);
            }
            else
            {
                m_streamLength = 0;
            }
cleanup:
            m_processAbort = 0;
        }
        return result;
    }
    catch (char *errorText)
    {
        g_logPointer->AppendTrace(errorText);
        g_logPointer->AppendTrace(g_strTraceLayerProcessMessages);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->AppendTrace(g_strTraceLayerProcessMessages);
        throw;
    }
}

// ---------------------------------------------------------------------------
// Execution.
// ---------------------------------------------------------------------------

dword LAYER::Execute(dword DeltaTime)
{
    try
    {
        m_stopFlag = 0;
        int mode = m_shareMode;
        if (mode == 1)
            return 0;
        if (mode == 2)
        {
            int index = m_shareCounter;
            if (index < m_shareLimit)
            {
                m_shareCounter = index + 1;
                return 0;
            }
            m_shareCounter = 0;
        }
        switch (m_layerMode)
        {
            case 0:
                ExecuteNormal(DeltaTime);
                ProcessMessages();
                return 0;
            case 1:
                ExecuteExclusive(DeltaTime);
                break;
            case 2:
            case 3:
                ExecuteNormal(DeltaTime);
                ExecuteExclusive(DeltaTime);
                break;
            default:
                return -1;
        }
        ProcessMessages();
        return 0;
    }
    catch (char *errorText)
    {
        g_logPointer->AppendTrace(errorText);
        g_logPointer->AppendTrace(g_strTraceLayerExecute);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->AppendTrace(g_strTraceLayerExecute);
        throw;
    }
}

int LAYER::ExecuteExclusive(dword DeltaTime)
{
    try
    {
        if (m_exclusiveEntity == 0)
            return -1;
        m_exclusiveEntity->Execute(DeltaTime);
        return 0;
    }
    catch (char *errorText)
    {
        g_logPointer->AppendTrace(errorText);
        g_logPointer->AppendTrace(g_strTraceLayerExecuteExclusive);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->AppendTrace(g_strTraceLayerExecuteExclusive);
        throw;
    }
}

int LAYER::ExecuteNormal(dword DeltaTime)
{
    try
    {
        if (m_entityCount == 0)
            return 0;
        for (int i = 0; i < m_entityCount; ++i)
        {
            if ((int)m_entities[i] <= 0)
                throw "invalid entity pointer";
            if (m_entities[i]->m.m_active != 0)
            {
                ENGINE_ENTITY *entity = m_entities[i];
                __asm
                    {
                    rdtsc
                    mov g_engineTickSaved, eax
                    }
                entity->m.m_slotIndex = i;
                m_executingId1 = entity->m.m_id;
                try
                {
                    entity->Execute(DeltaTime);
                    m_executingId1 = -1;
                }
                catch (...)
                {
                    char *outA;
                    char *outB;
                    m_executingId1 = -1;
                    m_baseApi.GetResourceNames(entity->m.m_serviceId, &outA, &outB);
                    wsprintfA(g_sharedMessageBuffer, "[%s / %s] ID:%d  illegal operation (deleted)", outA, outB,
                              entity->m.m_id);
                    _DeleteEntity(entity->m.m_id, 1);
                    throw g_sharedMessageBuffer;
                }
                __asm
                    {
                    rdtsc
                    sub eax, g_engineTickSaved
                    mov g_engineTickSaved, eax
                    }
                entity->m.m_ticks = g_engineTickSaved;

                if (entity->m.m_flags & 0x10)
                {
                    int owner = entity->m.m_ownerId;
                    if (owner <= 0)
                    {
                        ComputeEntityMatrix(entity, 0);
                    }
                    else if (ReadOwner(entity) < 0x2800)
                    {
                        ENGINE_ENTITY *parent = FindEntityInline(owner);
                        if (parent != 0)
                            ComputeEntityMatrix(entity, parent);
                    }
                }
            }
        }
        UpdateCameras();
        return 0;
    }
    catch (char *errorText)
    {
        g_logPointer->AppendTrace(errorText);
        g_logPointer->AppendTrace(g_strTraceLayerExecuteNormal);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->AppendTrace(g_strTraceLayerExecuteNormal);
        throw;
    }
}

void LAYER::UpdateEntityTransform(int handle)
{
    if (m_entityCount != 0 && handle >= 10 && handle < 0x2800)
    {
        int index = m_handleMap[handle];
        if (index >= 0 && index < m_entityCount && m_entities[index] != 0)
        {
            ENGINE_ENTITY *entity = m_entities[m_handleMap[handle]];
            if (entity != 0 && (entity->m.m_flags & 0x10))
            {
                int owner = entity->m.m_ownerId;
                if (owner <= 0)
                {
                    ComputeEntityMatrix(entity, 0);
                }
                else if (ReadOwner(entity) < 0x2800)
                {
                    if (FindEntityInline(owner) != 0)
                    {
                        ENGINE_ENTITY *parent = m_entities[m_handleMap[owner]];
                        if (parent != 0)
                            ComputeEntityMatrix(entity, parent);
                    }
                }
            }
        }
    }
}

int LAYER::UpdateCameras()
{
    int i = 0;
    if (m_cameraCount <= 0)
        return m_cameraCount;
    while (i < m_cameraCount)
    {
        int handle = m_cameras[i].m_entityA;
        if (m_entityCount != 0 && handle >= 10 && handle < 0x2800)
        {
            int index = m_handleMap[handle];
            if (index >= 0 && index < m_entityCount && m_entities[index] != 0)
            {
                ENGINE_ENTITY *entity = m_entities[m_handleMap[handle]];
                if (entity != 0)
                {
                    m_cameras[i].m_vecA.x = entity->m_matrix.m30;
                    m_cameras[i].m_vecA.y = entity->m_matrix.m31;
                    m_cameras[i].m_vecA.z = entity->m_matrix.m32;
                    m_cameras[i].m_vecB.x = entity->m_angle.x;
                    m_cameras[i].m_vecB.y = entity->m_angle.y;
                    m_cameras[i].m_vecB.z = entity->m_angle.z;
                }
            }
        }
        ++i;
    }
    return m_cameraCount;
}

// ---------------------------------------------------------------------------
// Exclusive entity, watchers and events.
// ---------------------------------------------------------------------------

void LAYER::SetExclusiveEntity(int mode, const char *name)
{
    if (m_layerMode == 1 || m_layerMode == 2)
    {
        if (m_exclusiveEntity != 0)
        {
            delete m_exclusiveEntity;
            m_exclusiveEntity = 0;
            m_baseApi.UnloadByName(m_moduleName, m_moduleName);
        }
    }
    if (mode != 0)
    {
        if (mode > 0 && mode <= 2)
        {
            if ((int)strlen(name) >= 64)
                return;
            strcpy(m_moduleName, name);
            int id = (int)m_baseApi.OpenResourceByName(m_moduleName, m_moduleName);
            if (id == -1)
                return;
            ENGINE_ENTITY *entity = (ENGINE_ENTITY *)m_baseApi.InvokeModuleCreate(id);
            m_exclusiveEntity = entity;
            if (entity == 0)
                return;
            m_exclusiveEntity->Init(&m_baseApi);
            m_exclusiveEntity->m.m_active = 1;
        }
        else
        {
            strcpy(m_moduleName, g_strNone);
        }
    }
    else
    {
        strcpy(m_moduleName, g_strNoneAlt);
    }
    int eventMode = mode;
    BYTE *eventModePtr = (BYTE *)&eventMode;
    ProcessEvent(4, 4, eventModePtr);
    m_layerMode = mode;
}

long LAYER::CreateEntity_By_LogicName(const char *name, long category, long type)
{
    throw "obsolete function call : CreateEntity_By_LogicName()";
}

int LAYER::ProcessInput(int message, int wParam, int lParam)
{
    int mode = m_layerMode;
    if (mode != 0)
    {
        if (mode > 0 && mode <= 3 && m_exclusiveEntity != 0)
            m_exclusiveEntity->ProcessMessage(message, wParam, lParam);
        return 1;
    }

    if (m_watcherLimit < 0)
    {
        int count = m_watcherCount;
        int i = 0;
        while (i < count)
        {
            if (m_stopFlag)
                return 1;
            int id = m_watchers[i].m_id;
            ENGINE_ENTITY *entity = ValidateEntityInline(id);
            if (entity != 0)
            {
                entity->ProcessMessage(message, wParam, lParam);
            }
            else
            {
                RemoveWatcherInline(id);
            }
            ++i;
            count = m_watcherCount;
        }
    }
    else
    {
        int count = m_watcherCount;
        int i = 0;
        while (i < count)
        {
            if (m_stopFlag)
                return 1;
            ENGINE_WATCHER *watcher = &m_watchers[i];
            int id = watcher->m_id;
            ENGINE_ENTITY *entity = ValidateEntityInline(id);
            if (entity != 0)
            {
                if (watcher->m_limit < m_watcherLimit)
                    entity->ProcessMessage(message, wParam, lParam);
            }
            else
            {
                RemoveWatcherInline(id);
            }
            ++i;
            count = m_watcherCount;
        }
    }
    return 1;
}

int LAYER::AddWatcher(int handle, int limit)
{
    int count = m_watcherCount;
    if (count >= 256)
        return 0;
    int index = GetHandleSlot(handle);
    if (index < 0)
        return 0;
    ENGINE_ENTITY *entity = m_entities[index];
    if (entity == 0)
        return 0;
    entity->m.m_flags2 |= 1;
    for (int i = 0; i < count; ++i)
    {
        if (m_watchers[i].m_id == handle)
            return 1;
    }
    m_watchers[count].m_id = handle;
    m_watchers[count].m_limit = limit;
    m_watcherCount++;
    return 1;
}

int LAYER::RemoveWatcher(int handle)
{
    int count = m_watcherCount;
    if (count <= 0)
        return 0;
    for (int i = 0; i < count; ++i)
    {
        if (handle == m_watchers[i].m_id)
        {
            int last = count - 1;
            m_watchers[i] = m_watchers[last];
            if (i == last)
                m_watchers[i].m_id = -1;
            --m_watcherCount;
            return 1;
        }
    }
    return 0;
}

int LAYER::SetWatcherLimit(int limit)
{
    m_watcherLimit = limit;
    return limit;
}

int LAYER::AddEvent(int handle, int eventCode, int fieldIndex, int mask)
{
    int count = m_eventCount;
    if (count >= 256)
        return 0;
    int index = GetHandleSlot(handle);
    if (index < 0)
        return 0;
    ENGINE_ENTITY *entity = m_entities[index];
    if (entity == 0)
        return 0;
    entity->m.m_flags2 |= 4;
    ENGINE_EVENT_ENTRY entry;
    entry.m_entityHandle = handle;
    entry.m_eventCode = eventCode;
    entry.m_fieldIndex = fieldIndex;
    entry.m_mask = mask;
    for (int i = 0; i < count; ++i)
    {
        if (memcmp(&entry, &m_events[i], sizeof(entry)) == 0)
            return 1;
    }
    m_events[count] = entry;
    ++m_eventCount;
    return 1;
}

int LAYER::RemoveEvent(int handle)
{
    int count = m_eventCount;
    if (count <= 0)
        return 0;
    for (int i = 0; i < count; ++i)
    {
        if (handle == m_events[i].m_entityHandle)
        {
            int last = count - 1;
            m_events[i] = m_events[last];
            if (i == last)
                m_events[i].m_entityHandle = -1;
            --m_eventCount;
            return 1;
        }
    }
    return 0;
}

void LAYER::ProcessEvent(long event_code, long event_data_size, BYTE *event_data_PTR)
{
    try
    {
        for (int i = 0; i < m_eventCount; ++i)
        {
            if (m_events[i].m_eventCode == event_code)
            {
                int fieldIndex = m_events[i].m_fieldIndex;
                if (fieldIndex < 0 || fieldIndex >= 0x20)
                {
                    m_baseApi.Send_Message(0x15, m_events[i].m_entityHandle, event_code, "s", event_data_size,
                                           event_data_PTR);
                }
                else
                {
                    switch (event_code)
                    {
                        case 1:
                        {
                            int *eventValue = (int *)event_data_PTR;
                            ENGINE_ENTITY *entity = FindEntityInline(*eventValue);
                            if (entity != 0 && (entity->m_words[fieldIndex] & m_events[i].m_mask) != 0)
                            {
                                m_baseApi.Send_Message(0x15, m_events[i].m_entityHandle, 1, "s", event_data_size,
                                                       event_data_PTR);
                            }
                            break;
                        }
                        case 2:
                        {
                            int *eventValue = (int *)event_data_PTR;
                            ENGINE_ENTITY *entity = FindEntityInline(*eventValue);
                            if (entity != 0 && (entity->m_words[fieldIndex] & m_events[i].m_mask) != 0)
                            {
                                m_baseApi.Send_Message(0x15, m_events[i].m_entityHandle, 2, "s", event_data_size,
                                                       event_data_PTR);
                            }
                            break;
                        }
                    }
                }
            }
        }
    }
    catch (char *errorText)
    {
        g_logPointer->AppendTrace(errorText);
        g_logPointer->AppendTrace(g_strTraceLayerProcessEvent);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->AppendTrace(g_strTraceLayerProcessEvent);
        throw;
    }
}

int LAYER::SetControlledEntity(int handle)
{
    int count = m_entityCount;
    if (count != 0 && handle >= 10 && handle < 0x2800)
    {
        int index = m_handleMap[handle];
        if (index >= 0 && index < count && m_entities[index] != 0)
        {
            m_selectedEntityId = handle;
            AddWatcher(handle, 0);
        }
    }
    return m_selectedEntityId;
}

// ---------------------------------------------------------------------------
// Camera records.
// ---------------------------------------------------------------------------

int LAYER::AddCamera(const ENGINE_CAMERA_RECORD *desc)
{
    if (desc == 0)
        return -1;
    int count = m_cameraCount;
    if (count >= 0x20)
        return -1;
    int slot = 0;
    for (slot = 0; slot < 0x20; ++slot)
    {
        if (m_cameraIndexMap[slot] < 0)
            break;
    }
    if (slot >= 0x20)
        return -1;

    memcpy(&m_cameras[count], desc, sizeof(ENGINE_CAMERA_RECORD));
    m_cameras[count].m_slot = slot;
    m_cameraIndexMap[slot] = count;

    dword flags = m_cameras[count].m_flags;
    if (!(flags & 0x20))
        m_cameras[count].m_enabled = 1;
    else
        m_cameras[count].m_enabled = desc->m_enabled;

    if (!(flags & 4))
    {
        m_cameras[count].m_entityB = -1;
        m_cameras[count].m_entityA = -1;
    }
    else
    {
        int entityA = m_cameras[count].m_entityA;
        if (m_entityCount != 0 && entityA >= 10 && entityA < 0x2800)
        {
            int index = m_handleMap[entityA];
            if (index >= 0 && index < m_entityCount && m_entities[index] != 0)
            {
                ENGINE_ENTITY *resolvedA = m_entities[m_handleMap[entityA]];
                if (resolvedA != 0)
                    resolvedA->m.m_flags2 |= 2;
            }
        }
        int entityB = m_cameras[count].m_entityB;
        if (m_entityCount != 0 && entityB >= 10 && entityB < 0x2800)
        {
            int index = m_handleMap[entityB];
            if (index >= 0 && index < m_entityCount && m_entities[index] != 0)
            {
                ENGINE_ENTITY *resolvedB = m_entities[m_handleMap[entityB]];
                if (resolvedB != 0)
                    resolvedB->m.m_flags2 |= 2;
            }
        }
    }

    if (!(flags & 0x10))
    {
        m_cameras[count].m_unk_40 = 0;
        m_cameras[count].m_unk_14 = 0;
    }
    if (!(flags & 1))
        memset(&m_cameras[count].m_rect, 0, sizeof(m_cameras[count].m_rect));
    if (!(flags & 2))
    {
        memset(&m_cameras[count].m_vecB, 0, sizeof(m_cameras[count].m_vecB));
        memset(&m_cameras[count].m_vecA, 0, sizeof(m_cameras[count].m_vecA));
    }
    if (!(flags & 8))
        m_cameras[count].m_fov = 1.22f;

    float fov = m_cameras[count].m_fov;
    float tangent = (float)tan(1.570000f - fov * g_f_half);
    m_cameras[count].m_width = m_cameras[count].m_rect.right - m_cameras[count].m_rect.left;
    m_cameras[count].m_height = m_cameras[count].m_rect.bottom - m_cameras[count].m_rect.top;
    m_cameras[count].m_centerX = m_cameras[count].m_rect.left + m_cameras[count].m_width / 2;
    m_cameras[count].m_centerY = m_cameras[count].m_rect.top + m_cameras[count].m_height / 2;
    m_cameras[count].m_tan = tangent;
    if (tangent != g_f_zero && m_cameras[count].m_width != 0)
    {
        m_cameras[count].m_aspect = (float)m_cameras[count].m_height / (float)m_cameras[count].m_width / tangent;
    }
    m_cameras[count].m_renderValue = -1.0f;
    ++m_cameraCount;
    return m_cameras[count].m_slot;
}

int LAYER::GetCameraIndexBySlot(int slot)
{
    if (m_cameraCount <= 0)
        return -1;
    if (slot < 0 || slot >= 0x20)
        return -1;
    int index = m_cameraIndexMap[slot];
    if (index < 0 || index >= 0x20)
        return -1;
    return index;
}

int LAYER::GetCameraSlotByIndex(int index)
{
    if (index < 0 || index >= m_cameraCount)
        return -1;
    return m_cameras[index].m_slot;
}

int LAYER::RemoveCamera(int slot)
{
    int index = GetCameraIndexBySlot(slot);
    if (index < 0)
        return 0;
    for (int i = index; i < m_cameraCount - 1; ++i)
    {
        m_cameras[i] = m_cameras[i + 1];
        m_cameraIndexMap[m_cameras[i].m_slot] = i;
    }
    m_cameraIndexMap[slot] = -1;
    m_cameraCount--;
    return 1;
}

ENGINE_CAMERA_RECORD *LAYER::GetCamera(int slot)
{
    int index = GetCameraIndexBySlot(slot);
    if (index < 0)
        return 0;
    return &m_cameras[index];
}

int LAYER::UpdateCamera(int slot, const ENGINE_CAMERA_RECORD *desc)
{
    if (desc == 0)
        return 0;
    int index = GetCameraIndexBySlot(slot);
    if (index < 0)
        return 0;

    dword flags = desc->m_flags;
    if (flags & 0x20)
        m_cameras[index].m_enabled = desc->m_enabled;
    if (flags & 4)
    {
        m_cameras[index].m_entityB = desc->m_entityB;
        m_cameras[index].m_entityA = desc->m_entityA;
        int entityA = m_cameras[index].m_entityA;
        if (m_entityCount != 0 && entityA >= 10 && entityA < 0x2800)
        {
            int mapped = m_handleMap[entityA];
            if (mapped >= 0 && mapped < m_entityCount && m_entities[mapped] != 0)
            {
                ENGINE_ENTITY *resolvedA = m_entities[m_handleMap[entityA]];
                if (resolvedA != 0)
                    resolvedA->m.m_flags2 |= 2;
            }
        }
        int entityB = m_cameras[index].m_entityB;
        if (m_entityCount != 0 && entityB >= 10 && entityB < 0x2800)
        {
            int mapped = m_handleMap[entityB];
            if (mapped >= 0 && mapped < m_entityCount && m_entities[mapped] != 0)
            {
                ENGINE_ENTITY *resolvedB = m_entities[m_handleMap[entityB]];
                if (resolvedB != 0)
                    resolvedB->m.m_flags2 |= 2;
            }
        }
    }
    if (flags & 0x10)
    {
        m_cameras[index].m_unk_40 = desc->m_unk_40;
        m_cameras[index].m_unk_14 = desc->m_unk_14;
    }
    if (flags & 1)
        memcpy(&m_cameras[index].m_rect, &desc->m_rect, sizeof(m_cameras[index].m_rect));
    if (flags & 2)
    {
        memcpy(&m_cameras[index].m_vecB, &desc->m_vecB, sizeof(m_cameras[index].m_vecB));
        memcpy(&m_cameras[index].m_vecA, &desc->m_vecA, sizeof(m_cameras[index].m_vecA));
    }
    if (flags & 8)
        m_cameras[index].m_fov = desc->m_fov;

    float fov = m_cameras[index].m_fov;
    float tangent = (float)tan(1.570000f - fov * g_f_half);
    m_cameras[index].m_width = m_cameras[index].m_rect.right - m_cameras[index].m_rect.left;
    m_cameras[index].m_height = m_cameras[index].m_rect.bottom - m_cameras[index].m_rect.top;
    m_cameras[index].m_centerX = m_cameras[index].m_rect.left + m_cameras[index].m_width / 2;
    m_cameras[index].m_centerY = m_cameras[index].m_rect.top + m_cameras[index].m_height / 2;
    m_cameras[index].m_tan = tangent;
    if (tangent != g_f_zero && m_cameras[index].m_width != 0)
    {
        m_cameras[index].m_aspect = (float)m_cameras[index].m_height / (float)m_cameras[index].m_width / tangent;
    }
    return 1;
}

int LAYER::MoveCamera(int slot, int direction)
{
    int index = GetCameraIndexBySlot(slot);
    if (index < 0)
        return 0;

    switch (direction)
    {
        case 0:
        {
            ENGINE_CAMERA_RECORD temp = m_cameras[index];
            for (int i = index; i > 0; --i)
            {
                m_cameras[i] = m_cameras[i - 1];
                m_cameraIndexMap[m_cameras[i].m_slot] = i;
            }
            m_cameras[0] = temp;
            m_cameraIndexMap[temp.m_slot] = 0;
            break;
        }
        case 1:
        {
            ENGINE_CAMERA_RECORD temp = m_cameras[index];
            for (int i = index; i < m_cameraCount - 1; ++i)
            {
                m_cameras[i] = m_cameras[i + 1];
                m_cameraIndexMap[m_cameras[i].m_slot] = i;
            }
            m_cameras[m_cameraCount - 1] = temp;
            m_cameraIndexMap[temp.m_slot] = m_cameraCount - 1;
            break;
        }
    }
    return 1;
}

int LAYER::SetCameraVectors(int slot, const float *vecA, const float *vecB)
{
    int index = GetCameraIndexBySlot(slot);
    if (index < 0)
        return 0;
    memcpy(&m_cameras[index].m_vecA, vecA, sizeof(m_cameras[index].m_vecA));
    memcpy(&m_cameras[index].m_vecB, vecB, sizeof(m_cameras[index].m_vecB));
    return 1;
}
