#include <windows.h>
#include "g_view.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "g10_render3d.h"
static const char g_strTraceRemoveLight[38] = "RemoveLight(long Layer_code, long id)";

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
    int i;
    int layerIndex;
    LAYER *layer;
    G10_LAYER_NODE *node;

    layerIndex = G10_Server()->GetCoreIndex(layerSlot);
    if (layerIndex < 0)
        return;

    for (i = clusters[layerSlot].count - 1; i > -1; --i)
        clusters[layerSlot].items[i]->FreeData();

    layer = g_server.m_layerPtrs[layerIndex];
    if (!layer)
        return;
    if ((layer->m_flags & 1) == 0)
        return;

    for (i = 0; i < layer->m_entityCount; ++i)
    {
        node = (G10_LAYER_NODE *)layer->m_nodes[i];
        if (node->u.f.flags & 0x0C00)
        {
            node->oldMatrix.m4[2][1] = 0.0f;
            node->oldMatrix.m4[2][0] = 100.0f;
            InitLight(node, layerSlot);
        }
        layer = g_server.m_layerPtrs[layerIndex];
    }
}

// 0x415E10: realize one render node into the light cluster of layerSlot.
void ENGINE_LIGHT_CACHE::RealizeNode(G10_LAYER_NODE *node, int, int layerSlot)
{
    int layerIndex = G10_Server()->GetCoreIndex(layerSlot);
    if (layerIndex < 0)
        return;

    LAYER *layer = g_server.m_layerPtrs[layerIndex];
    int red = (int)(layer->m_layerData.m_lightR * layer->m_layerData.m_lightScale * 255.0f);
    int green = (int)(layer->m_layerData.m_lightG * layer->m_layerData.m_lightScale * 255.0f);
    int blue = (int)(layer->m_layerData.m_lightB * layer->m_layerData.m_lightScale * 255.0f);
    dword layerColor = (dword)(((red << 8) | green) << 8 | blue);
    color = layerColor;

    int i;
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

        ENGINE_LIGHT_ITEM **items = clusters[layerSlot].items;
        for (i = 0; i < clusters[layerSlot].count; ++i)
            items[i]->ApplyMesh(0, layerSlot, node);
        return;
    }

    ENGINE_LIGHT_ITEM **items = clusters[layerSlot].items;
    for (i = clusters[layerSlot].count - 1; i > -1; --i)
        items[i]->RemoveMesh(node->u.f.meshRef.meshId);

    for (i = 0; i < clusters[layerSlot].count; ++i)
    {
        if (node->u.f.flags & 0x400)
        {
            items[i]->ApplyDiffuse(1, layerSlot, node);
        }
        else if (cache->m_records[node->u.f.meshRef.meshId].m_frames[0]->m_length > 0)
        {
            items[i]->ApplySpecular(layerSlot, node);
        }
        else
        {
            items[i]->ApplyDiffuse(2, layerSlot, node);
        }
    }
}

// 0x415FC0: realize one layer slot's nodes into its light cluster.
void ENGINE_LIGHT_CACHE::RealizeLayer(int layerSlot, int, int)
{
    int i;
    int j;
    int n;
    int layerIndex = G10_Server()->GetCoreIndex(layerSlot);
    if (layerIndex < 0)
        return;

    G10_RENDER_CLUSTER *cluster = &clusters[layerSlot];
    ENGINE_LIGHT_ITEM **items = cluster->items;

    // First pass: swap every dynamic (bit 2) item with following non-dynamic
    // items, keeping the slot-to-item id table in sync.
    for (i = 0; i < cluster->count; ++i)
    {
        if ((items[i]->flags & 2) == 0)
            continue;
        for (j = i + 1; j < cluster->count; ++j)
        {
            if (items[j]->flags & 2)
                continue;

            int slotIndex1 = 0;
            while (slotIndex1 < 64 && clusters[layerSlot].ids[slotIndex1] != i)
                ++slotIndex1;
            int slotIndex2 = 0;
            while (slotIndex2 < 64 && clusters[layerSlot].ids[slotIndex2] != j)
                ++slotIndex2;

            ENGINE_LIGHT_ITEM *tmp = items[i];
            items[i] = items[j];
            items[j] = tmp;
            clusters[layerSlot].ids[slotIndex1] = j;
            clusters[layerSlot].ids[slotIndex2] = i;
        }
    }

    // Find the first settled item that has to stay dynamic.
    for (i = 0; i < cluster->count; ++i)
    {
        ENGINE_LIGHT_ITEM *item = items[i];
        if ((item->flags & 2) == 0)
            continue;
        float dx = item->m_oldX - item->x;
        float dy = item->m_oldY - item->y;
        float dz = item->m_oldZ - item->z;
        float dist = (float)sqrt((double)(dz * dz + dy * dy + dx * dx));
        if (dist > 0.029999999f)
            break;
        if (fabs(item->m_oldScale - item->scale) > 0.05000000074505806)
            break;
        float dot = item->m_oldDirZ * item->m_dirZ + item->m_oldDirY * item->m_dirY + item->m_oldDirX * item->m_dirX;
        if (dot < 0.995f)
            break;
    }
    int dynamicStart = i;

    for (n = 0; n < g_server.m_layerPtrs[layerIndex]->m_entityCount; ++n)
    {
        G10_LAYER_NODE *node = g_server.m_layerPtrs[layerIndex]->m_nodes[n];
        dword flags = node->u.f.flags;
        if ((flags & 2) == 0 || (flags & 0x0C00) == 0 || (flags & 0x2000) == 0 || node->u.f.meshRef.meshId == -1)
            continue;

        if (node->oldMatrix.m4[2][1] == 100.0f)
            InitLight(node, layerSlot);

        bool update = false;
        if (node->oldMatrix.m4[2][0] == 100.0f || node->oldMatrix.m4[2][1] == 100.0f)
        {
            update = true;
        }
        else
        {
            float dx = node->oldMatrix.m4[3][0] - node->matrix.m4[3][0];
            float dy = node->oldMatrix.m4[3][1] - node->matrix.m4[3][1];
            float dz = node->oldMatrix.m4[3][2] - node->matrix.m4[3][2];
            float dot = node->oldMatrix.m4[2][2] * node->matrix.m4[2][2]
                        + node->matrix.m4[2][1] * node->oldMatrix.m4[2][1]
                        + node->matrix.m4[2][0] * node->oldMatrix.m4[2][0];
            if (dot <= 0.9996f)
            {
                update = true;
            }
            else
            {
                float dist = (float)sqrt((double)(dz * dz + dy * dy + dx * dx));
                if (dist >= 0.029999999f)
                    update = true;
            }
        }

        if (!update)
            continue;

        memcpy(&node->oldMatrix, &node->matrix, 0x40);
        for (j = cluster->count - 1; j > -1; --j)
            items[j]->RemoveMesh(node->u.f.meshRef.meshId);

        for (j = 0; j < cluster->count; ++j)
        {
            if (node->u.f.flags & 0x400)
            {
                items[j]->ApplyDiffuse(1, layerSlot, node);
            }
            else if (cache->m_records[node->u.f.meshRef.meshId].m_frames[0]->m_length > 0)
            {
                items[j]->ApplySpecular(layerSlot, node);
            }
            else
            {
                items[j]->ApplyDiffuse(2, layerSlot, node);
            }
        }
    }

    // Discard outdated items at and after dynamicStart.
    for (i = cluster->count - 1; i > dynamicStart - 1; --i)
        items[i]->FreeData();

    // Refresh the remaining dynamic items and snapshot their state.
    for (n = 0; n < g_server.m_layerPtrs[layerIndex]->m_entityCount; ++n)
    {
        G10_LAYER_NODE *node = g_server.m_layerPtrs[layerIndex]->m_nodes[n];
        dword flags = node->u.f.flags;
        if ((flags & 2) == 0 || node->u.f.meshRef.meshId == -1 || (flags & 0x0C00) == 0 || (flags & 0x2000) == 0)
            continue;

        node->u.f.flags = flags & ~0x2000u;
        for (j = dynamicStart; j < cluster->count; ++j)
        {
            if (node->u.f.flags & 0x400)
            {
                items[j]->ApplyDiffuse(1, layerSlot, node);
            }
            else if (cache->m_records[node->u.f.meshRef.meshId].m_frames[0]->m_length > 0)
            {
                items[j]->ApplySpecular(layerSlot, node);
            }
            else
            {
                items[j]->ApplyDiffuse(2, layerSlot, node);
            }
            memcpy(&items[j]->m_oldX, &items[j]->x, 12);
            memcpy(&items[j]->m_oldDirX, &items[j]->m_dirX, 12);
            items[j]->m_oldScale = items[j]->scale;
        }
    }
}

// 0x416480: allocate a light item and register it in a free slot of the
// layerSlot cluster; returns the slot index.
int ENGINE_LIGHT_CACHE::AddLight(int layerSlot, int)
{
    if (clusters[layerSlot].count == 64)
        return -1;

    int slot = 0;
    while (slot < 64 && clusters[layerSlot].ids[slot] != -1)
        ++slot;

    ENGINE_LIGHT_ITEM *item = new ENGINE_LIGHT_ITEM();
    clusters[layerSlot].items[clusters[layerSlot].count] = item;
    clusters[layerSlot].ids[slot] = clusters[layerSlot].count;
    clusters[layerSlot].count++;
    return slot;
}

// 0x416530: remove the light registered in slot of layerSlot.
void ENGINE_LIGHT_CACHE::RemoveLight(long Layer_code, long id)
{
    try
    {
        if (id >= 0)
        {
            if (clusters[Layer_code].count <= 0)
                throw "RemoveLight(long Layer_code, long id < 0)";
            clusters[Layer_code].count--;
            int i = clusters[Layer_code].count;
            while (i > clusters[Layer_code].ids[id] - 1)
            {
                clusters[Layer_code].items[i]->FreeData();
                --i;
            }
            if (clusters[Layer_code].items[clusters[Layer_code].ids[id]])
                delete clusters[Layer_code].items[clusters[Layer_code].ids[id]];
            int freeSlot = 0;
            while (freeSlot < 64 && clusters[Layer_code].ids[freeSlot] != clusters[Layer_code].count)
                ++freeSlot;
            clusters[Layer_code].items[clusters[Layer_code].ids[id]] =
                clusters[Layer_code].items[clusters[Layer_code].count];
            clusters[Layer_code].ids[freeSlot] = clusters[Layer_code].ids[id];
            clusters[Layer_code].ids[id] = -1;
        }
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
    return clusters[layerSlot].items[clusters[layerSlot].ids[slot]];
}

// 0x4166E0: drop the cached bindings for one geometry id from every cluster.
void ENGINE_LIGHT_CACHE::RemoveMeshLights(int meshId)
{
    for (int clusterIndex = 0; clusterIndex < 64; ++clusterIndex)
    {
        for (int i = clusters[clusterIndex].count - 1; i > -1; --i)
            clusters[clusterIndex].items[i]->RemoveMesh(meshId);
    }
}

// 0x416740: reset a node's geometry vertex colours for the given layer.
void ENGINE_LIGHT_CACHE::InitLight(G10_LAYER_NODE *node, int layerSlot)
{
    int layerIndex = G10_Server()->GetCoreIndex(layerSlot);
    if (layerIndex < 0)
        return;

    LAYER *layer = g_server.m_layerPtrs[layerIndex];
    int red = (int)(layer->m_layerData.m_lightR * layer->m_layerData.m_lightScale * 255.0f);
    int green = (int)(layer->m_layerData.m_lightG * layer->m_layerData.m_lightScale * 255.0f);
    int blue = (int)(layer->m_layerData.m_lightB * layer->m_layerData.m_lightScale * 255.0f);
    color = (dword)(((red << 8) | green) << 8 | blue);

    if ((node->u.f.flags & 2) == 0 || (node->u.f.flags & 0x0C00) == 0)
        return;
    int meshId = node->u.f.meshRef.meshId;
    if (meshId == -1)
        return;

    int maxCount = cache->SetAnimIndex(meshId, -1);
    int i = 0;
    if (maxCount <= 0)
        return;
    for (; i < maxCount; ++i)
    {
        cache->SetAnimIndex(meshId, i);
        int subCount = cache->GetFrameCount(meshId);
        for (int j = 0; j < subCount; ++j)
        {
            void *keyBase;
            void *keyBase2;
            G04_TRACK *sub = cache->GetTrack(&keyBase, &keyBase2, meshId, j);
            if ((sub->m_flags & 0x10) == 0)
            {
                int vertexCount = sub->m_frameBase;
                if (vertexCount > 0)
                {
                    for (int k = 0; k < vertexCount; ++k)
                    {
                        if ((ViewAs<G10_GEOM_VERTEX>(keyBase)[k].color2 & 0x1000000) == 0)
                        {
                            ViewAs<G10_GEOM_VERTEX>(keyBase)[k].color1 = color;
                            ViewAs<G10_GEOM_VERTEX>(keyBase)[k].color2 = 0;
                        }
                    }
                }
            }
        }
    }
}
