#include <windows.h>
#include "g_view.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "g10_render3d.h"
static const char g_strTraceRemoveLight[] = "RemoveLight(long Layer_code, long id)";

int g_lightPassCounterA = 0;
int g_lightPassCounterB = 0;

ENGINE_LIGHT_CACHE::ENGINE_LIGHT_CACHE(void *contextPtr, GEOMETRY *cachePtr)
{
    context = contextPtr;
    cache = cachePtr;
    for (int i = 0; i < (int)(ENGINE_LIGHT_CLUSTER_COUNT); ++i)
    {
        clusters[i].count = 0;
        for (int j = 0; j < (int)(ENGINE_LIGHT_CLUSTER_ITEM_CAPACITY); ++j)
            clusters[i].ids[j] = -1;
    }
}

ENGINE_LIGHT_CACHE::~ENGINE_LIGHT_CACHE()
{
}

void ENGINE_LIGHT_CACHE::ResetLayer(int layerSlot)
{
    int i;
    int layerIndex;
    LAYER *layer;
    ENGINE_LAYER_NODE *node;

    layerIndex = g_server.GetCoreIndex(layerSlot);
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
        node = (ENGINE_LAYER_NODE *)layer->m_nodes[i];
        if (node->m_fields.flags & 0x0C00)
        {
            node->oldMatrix.m4[2][1] = 0.0f;
            node->oldMatrix.m4[2][0] = 100.0f;
            InitLight(node, layerSlot);
        }
        layer = g_server.m_layerPtrs[layerIndex];
    }
}

void ENGINE_LIGHT_CACHE::RealizeNode(ENGINE_LAYER_NODE *node, int, int layerSlot)
{
    int layerIndex = g_server.GetCoreIndex(layerSlot);
    if (layerIndex < 0)
        return;

    LAYER *layer = g_server.m_layerPtrs[layerIndex];
    int red = (int)(layer->m_layerData.m_lightColor.x * layer->m_layerData.m_lightScale * 255.0f);
    int green = (int)(layer->m_layerData.m_lightColor.y * layer->m_layerData.m_lightScale * 255.0f);
    int blue = (int)(layer->m_layerData.m_lightColor.z * layer->m_layerData.m_lightScale * 255.0f);
    dword layerColor = (dword)(((red << 8) | green) << 8 | blue);
    color = layerColor;

    int i;
    if (node->m_fields.flags & 0x40)
    {
        ENGINE_LIGHT_MESH *mesh = node->m_fields.meshRef.mesh;
        if (mesh->flags & 0x10)
            return;
        for (i = 0; i < mesh->count; ++i)
        {
            ENGINE_LIGHT_MESH_VERTEX *vertex = &mesh->vertices[i];
            if ((vertex->color2 & 0x1000000) == 0)
            {
                vertex->color1 = layerColor;
                vertex->color2 = 0x2000000;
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
        items[i]->RemoveMesh(node->m_fields.meshRef.meshId);

    for (i = 0; i < clusters[layerSlot].count; ++i)
    {
        if (node->m_fields.flags & 0x400)
        {
            items[i]->ApplyDiffuse(1, layerSlot, node);
        }
        else if ((int)cache->m_records[node->m_fields.meshRef.meshId].m_lods[0]->m_maxAnimationKeyCount > 0)
        {
            items[i]->ApplySpecular(layerSlot, node);
        }
        else
        {
            items[i]->ApplyDiffuse(2, layerSlot, node);
        }
    }
}

void ENGINE_LIGHT_CACHE::RealizeLayer(int layerSlot, int, int)
{
    int i;
    int j;
    int entityIndex;
    int layerIndex = g_server.GetCoreIndex(layerSlot);
    if (layerIndex < 0)
        return;

    ENGINE_LIGHT_CLUSTER *cluster = &clusters[layerSlot];
    ENGINE_LIGHT_ITEM **items = cluster->items;

    for (i = 0; i < cluster->count; ++i)
    {
        if ((items[i]->flags & 2) == 0)
            continue;
        for (j = i + 1; j < cluster->count; ++j)
        {
            if (items[j]->flags & 2)
                continue;

            int slotIndex1 = 0;
            while (slotIndex1 < (int)(ENGINE_LIGHT_CLUSTER_ITEM_CAPACITY) && clusters[layerSlot].ids[slotIndex1] != i)
                ++slotIndex1;
            int slotIndex2 = 0;
            while (slotIndex2 < (int)(ENGINE_LIGHT_CLUSTER_ITEM_CAPACITY) && clusters[layerSlot].ids[slotIndex2] != j)
                ++slotIndex2;

            ENGINE_LIGHT_ITEM *swappedItem = items[i];
            items[i] = items[j];
            items[j] = swappedItem;
            clusters[layerSlot].ids[slotIndex1] = j;
            clusters[layerSlot].ids[slotIndex2] = i;
        }
    }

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

    for (entityIndex = 0; entityIndex < g_server.m_layerPtrs[layerIndex]->m_entityCount; ++entityIndex)
    {
        ENGINE_LAYER_NODE *node = g_server.m_layerPtrs[layerIndex]->m_nodes[entityIndex];
        dword flags = node->m_fields.flags;
        if ((flags & 2) == 0 || (flags & 0x0C00) == 0 || (flags & 0x2000) == 0 || node->m_fields.meshRef.meshId == -1)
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

        memcpy(&node->oldMatrix, &node->matrix, sizeof(node->oldMatrix));
        for (j = cluster->count - 1; j > -1; --j)
            items[j]->RemoveMesh(node->m_fields.meshRef.meshId);

        for (j = 0; j < cluster->count; ++j)
        {
            if (node->m_fields.flags & 0x400)
            {
                items[j]->ApplyDiffuse(1, layerSlot, node);
            }
            else if ((int)cache->m_records[node->m_fields.meshRef.meshId].m_lods[0]->m_maxAnimationKeyCount > 0)
            {
                items[j]->ApplySpecular(layerSlot, node);
            }
            else
            {
                items[j]->ApplyDiffuse(2, layerSlot, node);
            }
        }
    }

    for (i = cluster->count - 1; i > dynamicStart - 1; --i)
        items[i]->FreeData();

    for (entityIndex = 0; entityIndex < g_server.m_layerPtrs[layerIndex]->m_entityCount; ++entityIndex)
    {
        ENGINE_LAYER_NODE *node = g_server.m_layerPtrs[layerIndex]->m_nodes[entityIndex];
        dword flags = node->m_fields.flags;
        if ((flags & 2) == 0 || node->m_fields.meshRef.meshId == -1 || (flags & 0x0C00) == 0 || (flags & 0x2000) == 0)
            continue;

        node->m_fields.flags = flags & ~0x2000u;
        for (j = dynamicStart; j < cluster->count; ++j)
        {
            if (node->m_fields.flags & 0x400)
            {
                items[j]->ApplyDiffuse(1, layerSlot, node);
            }
            else if ((int)cache->m_records[node->m_fields.meshRef.meshId].m_lods[0]->m_maxAnimationKeyCount > 0)
            {
                items[j]->ApplySpecular(layerSlot, node);
            }
            else
            {
                items[j]->ApplyDiffuse(2, layerSlot, node);
            }
            memcpy(&items[j]->m_oldX, &items[j]->x, sizeof(CVECTOR));
            memcpy(&items[j]->m_oldDirX, &items[j]->m_dirX, sizeof(CVECTOR));
            items[j]->m_oldScale = items[j]->scale;
        }
    }
}

int ENGINE_LIGHT_CACHE::AddLight(int layerSlot, int)
{
    if (clusters[layerSlot].count == (int)(ENGINE_LIGHT_CLUSTER_ITEM_CAPACITY))
        return -1;

    int slot = 0;
    while (slot < (int)(ENGINE_LIGHT_CLUSTER_ITEM_CAPACITY) && clusters[layerSlot].ids[slot] != -1)
        ++slot;

    ENGINE_LIGHT_ITEM *item = new ENGINE_LIGHT_ITEM();
    clusters[layerSlot].items[clusters[layerSlot].count] = item;
    clusters[layerSlot].ids[slot] = clusters[layerSlot].count;
    clusters[layerSlot].count++;
    return slot;
}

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
            while (freeSlot < (int)(ENGINE_LIGHT_CLUSTER_ITEM_CAPACITY)
                   && clusters[Layer_code].ids[freeSlot] != clusters[Layer_code].count)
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

ENGINE_LIGHT_ITEM *ENGINE_LIGHT_CACHE::GetLight(int layerSlot, int slot)
{
    if (slot < 0)
        return 0;
    return clusters[layerSlot].items[clusters[layerSlot].ids[slot]];
}

void ENGINE_LIGHT_CACHE::RemoveMeshLights(int meshId)
{
    for (int clusterIndex = 0; clusterIndex < (int)(ENGINE_LIGHT_CLUSTER_COUNT); ++clusterIndex)
    {
        for (int i = clusters[clusterIndex].count - 1; i > -1; --i)
            clusters[clusterIndex].items[i]->RemoveMesh(meshId);
    }
}

void ENGINE_LIGHT_CACHE::InitLight(ENGINE_LAYER_NODE *node, int layerSlot)
{
    int layerIndex = g_server.GetCoreIndex(layerSlot);
    if (layerIndex < 0)
        return;

    LAYER *layer = g_server.m_layerPtrs[layerIndex];
    int red = (int)(layer->m_layerData.m_lightColor.x * layer->m_layerData.m_lightScale * 255.0f);
    int green = (int)(layer->m_layerData.m_lightColor.y * layer->m_layerData.m_lightScale * 255.0f);
    int blue = (int)(layer->m_layerData.m_lightColor.z * layer->m_layerData.m_lightScale * 255.0f);
    color = (dword)(((red << 8) | green) << 8 | blue);

    if ((node->m_fields.flags & 2) == 0 || (node->m_fields.flags & 0x0C00) == 0)
        return;
    int meshId = node->m_fields.meshRef.meshId;
    if (meshId == -1)
        return;

    int originalIndex = cache->GetAnimIndex(meshId);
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
            GeometryVertex *vertexData;
            void *triangleData;
            GeometryGroup *sub = cache->GetTrack(reinterpret_cast<void **>(&vertexData), &triangleData, meshId, j);
            if ((sub->m_flags & 0x10) == 0)
            {
                int vertexCount = sub->m_vertexCount;
                if (vertexCount > 0)
                {
                    for (int k = 0; k < vertexCount; ++k)
                    {
                        if ((vertexData[k].m_specular & 0x1000000) == 0)
                        {
                            vertexData[k].m_color = color;
                            vertexData[k].m_specular = 0;
                        }
                    }
                }
            }
        }
    }
    if (originalIndex >= 0)
    {
        cache->SetAnimIndex(meshId, originalIndex);
    }
}
