#include <windows.h>
#include "g_view.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "g10_render3d.h"

// Counters incremented by the per-vertex light passes (0x44D6EC, 0x44D6F0).
int g_lightPassCounterA = 0;
int g_lightPassCounterB = 0;

// ---------------------------------------------------------------------------
// ENGINE_LIGHT_CACHE (global object at 0x77DD20) methods 0x415D00 .. 0x416740.
// ---------------------------------------------------------------------------

// 0x415D00: initialise the cache header and the 64 empty light clusters.
ENGINE_LIGHT_CACHE::ENGINE_LIGHT_CACHE(void *contextPtr, void *cachePtr)
{
    context = contextPtr;
    cache = ViewAs<G04_CACHE>(cachePtr);
    for (int i = 0; i < 64; ++i)
    {
        clusters[i].count = 0;
        for (int j = 0; j < 64; ++j)
            clusters[i].ids[j] = -1;
    }
}

ENGINE_LIGHT_CACHE::~ENGINE_LIGHT_CACHE()
{
}

// 0x415D40: drop all cached geometry bindings of one layer slot and refresh
// the lights attached to the layer's renderable nodes.
void ENGINE_LIGHT_CACHE::ResetLayer(int layerSlot)
{
    int layerIndex = G10_Server()->GetCoreIndex(layerSlot);
    if (layerIndex < 0)
        return;

    G10_RENDER_CLUSTER *cluster = &clusters[layerSlot];
    for (int i = cluster->count - 1; i >= 0; --i)
        cluster->items[i]->FreeData();

    LAYER *layer = ViewAs<ENGINE_LAYER>(g_server.m_layerPtrs[layerIndex]);
    if (!layer)
        return;
    if ((layer->m_flags & 1) == 0)
        return;
    if (layer->m_entityCount <= 0)
        return;

    for (int n = 0; n < layer->m_entityCount; ++n)
    {
        G10_LAYER_NODE *node = (G10_LAYER_NODE *)layer->m_nodes[n];
        if (node->u.f.flags & 0x0C00)
        {
            node->oldMatrix[2][1] = 0.0f;
            node->oldMatrix[2][0] = 100.0f;
            InitLight(node, layerSlot);
            layer = ViewAs<ENGINE_LAYER>(g_server.m_layerPtrs[layerIndex]);
        }
    }
}

// 0x415E10: realize one render node into the light cluster of layerSlot.
void ENGINE_LIGHT_CACHE::RealizeNode(G10_LAYER_NODE *node, int, int layerSlot)
{
    int layerIndex = G10_Server()->GetCoreIndex(layerSlot);
    if (layerIndex < 0)
        return;

    int i;
    LAYER *layer = ViewAs<ENGINE_LAYER>(g_server.m_layerPtrs[layerIndex]);
    int red = (int)(layer->m_layerData.m_lightR * layer->m_layerData.m_lightScale * 255.0f);
    int green = (int)(layer->m_layerData.m_lightG * layer->m_layerData.m_lightScale * 255.0f);
    int blue = (int)(layer->m_layerData.m_lightB * layer->m_layerData.m_lightScale * 255.0f);
    dword layerColor = (dword)(((red << 8) | green) << 8 | blue);
    color = layerColor;

    if (node->u.f.flags & 0x40)
    {
        G10_MESH *mesh = node->u.f.meshRef.mesh;
        if (mesh->flags & 0x10)
            return;
        for (i = 0; i < mesh->count; ++i)
        {
            G10_MESH_VERTEX *v = &mesh->vertices[i];
            if ((v->color2 & 0x1000000) == 0)
            {
                v->color1 = layerColor;
                v->color2 = 0x2000000;
                mesh->flags |= 0x20;
            }
        }

        G10_RENDER_CLUSTER *cluster = &clusters[layerSlot];
        int count = cluster->count;
        for (i = 0; i < count; ++i)
            cluster->items[i]->ApplyMesh(0, layerSlot, node);
        return;
    }

    G10_RENDER_CLUSTER *cluster = &clusters[layerSlot];
    int count = cluster->count;
    if (count > 0)
    {
        int meshId = node->u.f.meshRef.meshId;
        for (i = count - 1; i >= 0; --i)
            cluster->items[i]->RemoveMesh(meshId);

        for (i = 0; i < cluster->count; ++i)
        {
            ENGINE_LIGHT_ITEM *item = cluster->items[i];
            if (node->u.f.flags & 0x400)
            {
                item->ApplyDiffuse(1, layerSlot, node);
            }
            else if (cache->m_records[meshId].m_frames[0]->m_length <= 0)
            {
                item->ApplyDiffuse(2, layerSlot, node);
            }
            else
            {
                item->ApplySpecular(layerSlot, node);
            }
        }
    }
}

// 0x415FC0: realize one layer slot's nodes into its light cluster.
void ENGINE_LIGHT_CACHE::RealizeLayer(int layerSlot, int, int)
{
    int layerIndex = G10_Server()->GetCoreIndex(layerSlot);
    if (layerIndex < 0)
        return;

    int i;
    int j;
    int n;
    G10_RENDER_CLUSTER *cluster = &clusters[layerSlot];

    // First pass: swap every dynamic (bit 2) item with following non-dynamic
    // items, keeping the slot-to-item id table in sync.
    for (i = 0; i < cluster->count; ++i)
    {
        if ((cluster->items[i]->flags & 2) == 0)
            continue;
        int count = cluster->count;
        for (j = i + 1; j < count; ++j)
        {
            if (cluster->items[j]->flags & 2)
                continue;

            int slotIndex1 = 0;
            while (slotIndex1 < 64 && cluster->ids[slotIndex1] != i)
                ++slotIndex1;
            int slotIndex2 = 0;
            while (slotIndex2 < 64 && cluster->ids[slotIndex2] != j)
                ++slotIndex2;

            ENGINE_LIGHT_ITEM *tmp = cluster->items[i];
            cluster->items[i] = cluster->items[j];
            cluster->items[j] = tmp;
            cluster->ids[slotIndex1] = j;
            cluster->ids[slotIndex2] = i;
            count = cluster->count;
        }
    }

    // Find the first settled item that has to stay dynamic.
    int dynamicStart = 0;
    {
        int count = cluster->count;
        i = 0;
        if (count > 0)
        {
            for (; i < count; ++i)
            {
                ENGINE_LIGHT_ITEM *item = cluster->items[i];
                if ((item->flags & 2) == 0)
                    continue;
                float dx = item->unk_50 - item->x;
                float dy = item->unk_54 - item->y;
                float dz = item->unk_58 - item->z;
                float dist = (float)sqrt((double)(dz * dz + dy * dy + dx * dx));
                if (dist > 0.029999999f)
                    break;
                if (fabs(item->unk_44 - item->scale) > 0.05000000074505806)
                    break;
                float dot = item->unk_70 * item->unk_20 + item->unk_6C * item->unk_1C + item->unk_68 * item->unk_18;
                if (dot < 0.995f)
                    break;
            }
        }
        dynamicStart = i;
    }

    LAYER *layer = ViewAs<ENGINE_LAYER>(g_server.m_layerPtrs[layerIndex]);
    int nodeCount = layer->m_entityCount;
    for (n = 0; n < nodeCount; ++n)
    {
        G10_LAYER_NODE *node = (G10_LAYER_NODE *)layer->m_nodes[n];
        dword flags = node->u.f.flags;
        if ((flags & 2) == 0 || (flags & 0x0C00) == 0 || (flags & 0x2000) == 0 || node->u.f.meshRef.meshId == -1)
            continue;

        if (node->oldMatrix[2][1] == 100.0f)
            InitLight(node, layerSlot);

        bool update = false;
        if (node->oldMatrix[2][0] == 100.0f || node->oldMatrix[2][1] == 100.0f)
        {
            update = true;
        }
        else
        {
            float dot = node->oldMatrix[2][2] * node->matrix[2][2] + node->matrix[2][1] * node->oldMatrix[2][1]
                        + node->matrix[2][0] * node->oldMatrix[2][0];
            if (dot <= 0.9996f)
            {
                update = true;
            }
            else
            {
                float dx = node->oldMatrix[3][0] - node->matrix[3][0];
                float dy = node->oldMatrix[3][1] - node->matrix[3][1];
                float dz = node->oldMatrix[3][2] - node->matrix[3][2];
                float dist = (float)sqrt((double)(dz * dz + dy * dy + dx * dx));
                if (dist >= 0.029999999f)
                    update = true;
            }
        }

        if (!update)
            continue;

        memcpy(node->oldMatrix, node->matrix, 0x40);
        int meshId = node->u.f.meshRef.meshId;
        for (i = cluster->count - 1; i >= 0; --i)
            cluster->items[i]->RemoveMesh(meshId);

        for (i = 0; i < cluster->count; ++i)
        {
            ENGINE_LIGHT_ITEM *item = cluster->items[i];
            if (node->u.f.flags & 0x400)
            {
                item->ApplyDiffuse(1, layerSlot, node);
            }
            else if (cache->m_records[meshId].m_frames[0]->m_length <= 0)
            {
                item->ApplyDiffuse(2, layerSlot, node);
            }
            else
            {
                item->ApplySpecular(layerSlot, node);
            }
        }
    }

    // Discard outdated items at and after dynamicStart.
    int count = cluster->count;
    if (count - 1 > dynamicStart - 1)
    {
        for (i = count - 1; i >= dynamicStart; --i)
            cluster->items[i]->FreeData();
    }

    // Refresh the remaining dynamic items and snapshot their state.
    layer = ViewAs<ENGINE_LAYER>(g_server.m_layerPtrs[layerIndex]);
    nodeCount = layer->m_entityCount;
    for (n = 0; n < nodeCount; ++n)
    {
        G10_LAYER_NODE *node = (G10_LAYER_NODE *)layer->m_nodes[n];
        dword flags = node->u.f.flags;
        if ((flags & 2) == 0 || node->u.f.meshRef.meshId == -1 || (flags & 0x0C00) == 0 || (flags & 0x2000) == 0)
            continue;

        node->u.f.flags = flags & ~0x2000u;
        int k = dynamicStart;
        for (i = dynamicStart; i < cluster->count; ++i, ++k)
        {
            ENGINE_LIGHT_ITEM *item = cluster->items[i];
            if (node->u.f.flags & 0x400)
            {
                item->ApplyDiffuse(1, layerSlot, node);
            }
            else if (cache->m_records[node->u.f.meshRef.meshId].m_frames[0]->m_length <= 0)
            {
                item->ApplyDiffuse(2, layerSlot, node);
            }
            else
            {
                item->ApplySpecular(layerSlot, node);
            }
            item->unk_50 = item->x;
            item->unk_54 = item->y;
            item->unk_58 = item->z;
            item->unk_68 = item->unk_18;
            item->unk_6C = item->unk_1C;
            item->unk_70 = item->unk_20;
            item->unk_44 = item->scale;
        }
    }
}

// 0x416480: allocate a light item and register it in a free slot of the
// layerSlot cluster; returns the slot index.
int ENGINE_LIGHT_CACHE::AddLight(int layerSlot, int)
{
    G10_RENDER_CLUSTER *cluster = &clusters[layerSlot];
    if (cluster->count == 64)
        return -1;

    int slot = 0;
    while (slot < 64 && cluster->ids[slot] != -1)
        ++slot;

    ENGINE_LIGHT_ITEM *item = new ENGINE_LIGHT_ITEM();
    int index = cluster->count;
    cluster->items[index] = item;
    cluster->ids[slot] = index;
    cluster->count = index + 1;
    return slot;
}

// 0x416530: remove the light registered in slot of layerSlot.
int ENGINE_LIGHT_CACHE::RemoveLight(int Layer_code, int id)
{
    try
    {
        if (id < 0)
            return id;

        G10_RENDER_CLUSTER *cluster = &clusters[Layer_code];
        int count = cluster->count;
        if (count <= 0)
            throw g_strTraceRemoveLightNegativeId;

        int last = count - 1;
        cluster->count = last;
        int removeIndex = cluster->ids[id];
        int i = last;
        while (i >= removeIndex)
        {
            cluster->items[i]->FreeData();
            --i;
        }

        int lightId = cluster->ids[id];
        int target = lightId;
        ENGINE_LIGHT_ITEM *removed = cluster->items[target];
        if (removed)
            delete removed;

        int freeSlot = 0;
        while (freeSlot < 64 && cluster->ids[freeSlot] != cluster->count)
            ++freeSlot;

        cluster->items[target] = cluster->items[cluster->count];
        cluster->ids[freeSlot] = target;
        cluster->ids[id] = -1;
        return target;
    }
    catch (char *errorText)
    {
        g_logPointer->AppendTrace(errorText);
        g_logPointer->AppendTrace(g_strTraceRemoveLight);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->AppendTrace(g_strTraceRemoveLight);
        throw;
    }
}

// 0x4166B0: locate the light item stored in the given cluster slot.
ENGINE_LIGHT_ITEM *ENGINE_LIGHT_CACHE::GetLight(int layerSlot, int slot)
{
    if (slot < 0)
        return 0;
    G10_RENDER_CLUSTER *cluster = &clusters[layerSlot];
    return cluster->items[cluster->ids[slot]];
}

// 0x4166E0: drop the cached bindings for one geometry id from every cluster.
void ENGINE_LIGHT_CACHE::RemoveMeshLights(int meshId)
{
    for (int clusterIndex = 0; clusterIndex < 64; ++clusterIndex)
    {
        G10_RENDER_CLUSTER *cluster = &clusters[clusterIndex];
        for (int i = cluster->count - 1; i >= 0; --i)
            cluster->items[i]->RemoveMesh(meshId);
    }
}

// 0x416740: reset a node's geometry vertex colours for the given layer.
void ENGINE_LIGHT_CACHE::InitLight(G10_LAYER_NODE *node, int layerSlot)
{
    int layerIndex = G10_Server()->GetCoreIndex(layerSlot);
    if (layerIndex < 0)
        return;

    LAYER *layer = ViewAs<ENGINE_LAYER>(g_server.m_layerPtrs[layerIndex]);
    int red = (int)(layer->m_layerData.m_lightR * layer->m_layerData.m_lightScale * 255.0f);
    int green = (int)(layer->m_layerData.m_lightG * layer->m_layerData.m_lightScale * 255.0f);
    int blue = (int)(layer->m_layerData.m_lightB * layer->m_layerData.m_lightScale * 255.0f);
    color = (dword)(((red << 8) | green) << 8 | blue);

    dword flags = node->u.f.flags;
    if ((flags & 2) == 0 || (flags & 0x0C00) == 0)
        return;
    int meshId = node->u.f.meshRef.meshId;
    if (meshId == -1)
        return;

    int maxCount = cache->SetAnimIndex(meshId, -1);
    if (maxCount <= 0)
        return;
    for (int i = 0; i < maxCount; ++i)
    {
        cache->SetAnimIndex(meshId, i);
        int subCount = cache->GetFrameCount(meshId);
        for (int j = 0; j < subCount; ++j)
        {
            void *keyBase;
            void *keyBase2;
            G04_TRACK *sub = cache->GetTrack(&keyBase, &keyBase2, meshId, j);
            if ((sub->m_flags & 0x10) == 0 && sub->m_frameBase > 0)
            {
                G10_GEOM_VERTEX *vertices = ViewAs<G10_GEOM_VERTEX>(keyBase);
                for (int k = 0; k < sub->m_frameBase; ++k)
                {
                    if ((vertices[k].color2 & 0x1000000) == 0)
                    {
                        vertices[k].color1 = color;
                        vertices[k].color2 = 0;
                    }
                }
            }
        }
    }
}
