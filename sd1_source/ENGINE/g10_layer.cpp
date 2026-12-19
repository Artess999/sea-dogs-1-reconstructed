#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "g10_render3d.h"

// ---------------------------------------------------------------------------
// LAYER tree / chain-list methods (reference 0x415120 .. 0x415CD0).
// ---------------------------------------------------------------------------

// 0x415120: link childId below parentId at the end of the parent's child list.
int ENGINE_LAYER::Link(long childId, long parentId)
{
    try
    {
        int count = nodeCount;
        if (!count)
            return 0;
        if (childId < 0x0A || childId >= 0x2800)
            return 0;
        int* map = idMap;
        int childIndex = map[childId];
        if (childIndex < 0 || childIndex >= count)
            return 0;
        G10_LAYER_NODE** list = nodes;
        G10_LAYER_NODE* child = list[childIndex];
        if (!child)
            return 0;

        if (parentId < 0x0A || parentId >= 0x2800)
            return 0;
        int parentIndex = map[parentId];
        if (parentIndex < 0 || parentIndex >= count)
            return 0;
        G10_LAYER_NODE* parent = list[parentIndex];
        if (!parent)
            return 0;

        child->u.f.parentId = (int)parentId;
        int first = parent->u.f.firstChild;
        if (first == -1)
        {
            parent->u.f.firstChild = (int)childId;
            child->u.f.prevSibling = (int)parentId;
        }
        else
        {
            if (first < 0x0A || first >= 0x2800)
                return 0;
            int firstIndex = map[first];
            if (firstIndex < 0 || firstIndex >= nodeCount)
                return 0;
            G10_LAYER_NODE* cur = list[firstIndex];
            if (!cur)
                return 0;

            chainCount = 0;
            chain[0] = cur->u.f.id;
            chainCount = 1;

            for (;;)
            {
                int next = cur->u.f.nextSibling;
                if (next == -1)
                    break;
                int chainLen = chainCount;
                if (chainLen < 0x400)
                {
                    for (int i = 0; i < chainLen; ++i)
                    {
                        if (chain[i] == next)
                            throw aInfinityCycle;
                    }
                    chain[chainLen] = next;
                    chainCount = chainLen + 1;
                }

                count = nodeCount;
                if (!count)
                    return 0;
                if (next < 0x0A || next >= 0x2800)
                    return 0;
                int nextIndex = idMap[next];
                if (nextIndex < 0 || nextIndex >= count)
                    return 0;
                G10_LAYER_NODE* nextNode = nodes[nextIndex];
                if (!nextNode)
                    return 0;
                cur = nextNode;
            }

            int lastId = cur->u.f.id;
            cur->u.f.nextSibling = (int)childId;
            child->u.f.prevSibling = lastId;
        }
        child->u.f.nextSibling = -1;
        return 1;
    }
    catch (char *e)
    {
        g_logPointer->v01(e);
        g_logPointer->v01(aLayerLinkLongC);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->v01(aLayerLinkLongC);
        throw;
    }
}

// 0x415390: unlink childId from its parent and sibling chain.
int ENGINE_LAYER::Unlink(long childId)
{
    try
    {
        int count = nodeCount;
        if (!count)
            return 0;
        if (childId < 0x0A || childId >= 0x2800)
            return 0;
        G10_LAYER_NODE** list = nodes;
        int* map = idMap;
        int index = map[childId];
        if (index < 0 || index >= count)
            return 0;
        G10_LAYER_NODE* child = list[index];
        if (!child)
            return 0;

        int parentId = child->u.f.parentId;
        if (parentId < 0)
            return 1;
        if (parentId < 0x0A || parentId >= 0x2800)
            return 0;
        int parentIndex = map[parentId];
        if (parentIndex < 0 || parentIndex >= count)
            return 0;
        G10_LAYER_NODE* parent = list[parentIndex];
        if (!parent)
            return 0;

        int prev = child->u.f.prevSibling;
        int parentNodeId = parent->u.f.id;
        if (prev == parentNodeId)
        {
            int next = child->u.f.nextSibling;
            parent->u.f.firstChild = next;
            if (next >= 0x0A && next < 0x2800)
            {
                int nextIndex = map[next];
                if (nextIndex >= 0 && nextIndex < count)
                {
                    G10_LAYER_NODE* nextNode = list[nextIndex];
                    if (nextNode)
                        nextNode->u.f.prevSibling = parentNodeId;
                }
            }
            child->u.f.parentId = -1;
            child->u.f.prevSibling = -1;
            child->u.f.nextSibling = -1;
            return 1;
        }

        if (prev < 0x0A || prev >= 0x2800)
            return 0;
        int prevIndex = map[prev];
        if (prevIndex < 0 || prevIndex >= count)
            return 0;
        G10_LAYER_NODE* prevNode = list[prevIndex];
        if (!prevNode)
            return 0;

        int next = child->u.f.nextSibling;
        prevNode->u.f.nextSibling = next;
        int nextIndex = G10_Layer(this)->GetHandleSlot(next);
        if (nextIndex >= 0 && nextIndex < nodeCount && nodes[nextIndex])
        {
            int mapIndex = idMap[next];
            G10_LAYER_NODE* nextNode = nodes[mapIndex];
            if (nextNode)
                nextNode->u.f.prevSibling = prevNode->u.f.id;
        }

        child->u.f.parentId = -1;
        child->u.f.prevSibling = -1;
        child->u.f.nextSibling = -1;
        BuildChainList(parent->u.f.id);
        return 1;
    }
    catch (char *e)
    {
        g_logPointer->v01(e);
        g_logPointer->v01(aLayerUnlinkLon);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->v01(aLayerUnlinkLon);
        throw;
    }
}

// 0x4155A0: clear the chain list and fill it depth-first from rootId.
int ENGINE_LAYER::BuildChainList(long rootId)
{
    try
    {
        chainCount = 0;
        AddChainNode(rootId);
        return 1;
    }
    catch (char *e)
    {
        g_logPointer->v01(e);
        g_logPointer->v01(aLayerBuildChai);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->v01(aLayerBuildChai);
        throw;
    }
}

// 0x415640: walk parent links from childId and return the root node id.
int ENGINE_LAYER::FindRoot(long childId)
{
    try
    {
        int count = nodeCount;
        if (!count)
            return -1;
        if (childId < 0x0A || childId >= 0x2800)
            return -1;
        int index = idMap[childId];
        if (index < 0 || index >= count)
            return -1;
        G10_LAYER_NODE* node = nodes[index];
        if (!node)
            return -1;

        int parent = node->u.f.parentId;
        if (parent == childId)
            return -1;
        if (parent < 0)
            return -1;

        chainCount = 0;
        chain[0] = parent;
        chainCount = 1;

        for (;;)
        {
            if (parent <= 0)
                return -1;
            count = nodeCount;
            if (!count)
                return -1;
            if (parent < 0x0A || parent >= 0x2800)
                return -1;
            int parentIndex = idMap[parent];
            if (parentIndex < 0 || parentIndex >= count)
                return -1;
            G10_LAYER_NODE* parentNode = nodes[parentIndex];
            if (!parentNode)
                return -1;

            int grand = parentNode->u.f.parentId;
            if (grand == parent)
                return -1;
            parent = grand;
            if (parent < 0)
                return parentNode->u.f.id;

            int chainLen = chainCount;
            if (chainLen < 0x400)
            {
                for (int i = 0; i < chainLen; ++i)
                {
                    if (chain[i] == parent)
                        throw aInfinityCycle_0;
                }
                chain[chainLen] = parent;
                chainCount = chainLen + 1;
            }
        }
    }
    catch (char *e)
    {
        g_logPointer->v01(e);
        g_logPointer->v01(aLayerFindrootL);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->v01(aLayerFindrootL);
        throw;
    }
}

// 0x415820: recursively append rootId, its first child and the child's
// following siblings to the chain list.
int ENGINE_LAYER::AddChainNode(long rootId)
{
    try
    {
        int count = nodeCount;
        if (!count)
            return 0;
        if (rootId < 0x0A || rootId >= 0x2800)
            return 0;
        int index = idMap[rootId];
        if (index < 0 || index >= count)
            return 0;
        G10_LAYER_NODE* node = nodes[index];
        if (!node)
            return 0;

        int chainLen = chainCount;
        int first = node->u.f.firstChild;
        chain[chainLen] = node->u.f.id;
        chainCount = chainLen + 1;
        if (first == -1)
            return 1;

        count = nodeCount;
        if (!count)
            return 0;
        if (first < 0x0A || first >= 0x2800)
            return 0;
        int firstIndex = idMap[first];
        if (firstIndex < 0 || firstIndex >= count)
            return 0;
        G10_LAYER_NODE* child = nodes[firstIndex];
        if (!child)
            return 0;

        AddChainNode(child->u.f.id);
        int next = child->u.f.nextSibling;
        int firstNext = next;
        while (next != -1)
        {
            count = nodeCount;
            if (!count)
                return 0;
            if (next < 0x0A || next >= 0x2800)
                return 0;
            int nextIndex = idMap[next];
            if (nextIndex < 0 || nextIndex >= count)
                return 0;
            G10_LAYER_NODE* sibling = nodes[nextIndex];
            if (!sibling)
                return 0;

            AddChainNode(sibling->u.f.id);
            int after = sibling->u.f.nextSibling;
            if (firstNext == after)
                throw aInfinityCycle_1;
            next = after;
        }
        return 1;
    }
    catch (char *e)
    {
        g_logPointer->v01(e);
        g_logPointer->v01(aLayerAddChainn);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->v01(aLayerAddChainn);
        throw;
    }
}

// 0x415A30: build the chain from rootId and execute every node after it.
int ENGINE_LAYER::ExecuteChain(long rootId)
{
    BuildChainList(rootId);
    if (chainCount <= 1)
        return 1;
    for (int i = 1; i < chainCount; ++i)
    {
        int id = chain[i];
        if (id == currentId)
        {
            m_dispatch.table->cmd(&m_dispatch, 0x0C, 0, (dword)id, 0);
        }
        else
        {
            G10_Layer(this)->DeleteEntity(id, 1);
        }
    }
    return 1;
}

// 0x415AB0: assign / or / and one dword field on every node of the chain.
int ENGINE_LAYER::SetChainField(long rootId, int field, dword value, int mode)
{
    if (field >= 0x20)
        return 0;
    BuildChainList(rootId);
    int count = chainCount;
    if (count > 0)
    {
        int nodesCount = nodeCount;
        G10_LAYER_NODE** list = nodes;
        int* map = idMap;
        for (int i = 0; i < count; ++i)
        {
            int id = chain[i];
            if (!nodesCount)
                continue;
            if (id < 0x0A || id >= 0x2800)
                continue;
            int index = map[id];
            if (index < 0 || index >= nodesCount)
                continue;
            G10_LAYER_NODE* node = list[index];
            if (!node)
                continue;
            if (mode == 0)
                node->u.fields[field] = value;
            else if (mode == 1)
                node->u.fields[field] |= value;
            else if (mode == 2)
                node->u.fields[field] &= value;
        }
    }
    return 1;
}

// 0x415B60: swap a node with its next (down != 0) or previous (down == 0)
// neighbour inside its ordering group, unless it is at that group's edge.
int ENGINE_LAYER::MoveInOrder(long id, int down)
{
    int count = nodeCount;
    if (!count)
        return 1;
    if (id < 0x0A || id >= 0x2800)
        return 1;
    int* map = idMap;
    int index = map[id];
    if (index < 0 || index >= count)
        return 1;
    G10_LAYER_NODE* node = nodes[index];
    if (!node)
        return 1;

    int group = node->u.f.group;
    if (group == 10000)
        return 0;

    if (group == 0x200)
    {
        if (!m_specialActive)
            return 0;
        if (down)
        {
            if (index == m_specialHigh)
                return 0;
            G10_LAYER_NODE* next = nodes[index + 1];
            nodes[index] = next;
            idMap[next->u.f.id] = index;
            nodes[index + 1] = node;
            idMap[node->u.f.id] = index + 1;
            return 1;
        }
        if (index == m_specialLow)
            return 0;
        G10_LAYER_NODE* prev = nodes[index - 1];
        nodes[index] = prev;
        idMap[prev->u.f.id] = index;
        nodes[index - 1] = node;
        idMap[node->u.f.id] = index - 1;
        return 1;
    }

    if (group < 0 || group > m_maxGroup || !m_groups[group].active)
        return 0;
    if (down)
    {
        if (index == m_groups[group].high)
            return 0;
        G10_LAYER_NODE* next = nodes[index + 1];
        nodes[index] = next;
        idMap[next->u.f.id] = index;
        nodes[index + 1] = node;
        idMap[node->u.f.id] = index + 1;
        return 1;
    }
    if (index == m_groups[group].low)
        return 0;
    G10_LAYER_NODE* prev = nodes[index - 1];
    nodes[index] = prev;
    idMap[prev->u.f.id] = index;
    nodes[index - 1] = node;
    idMap[node->u.f.id] = index - 1;
    return 1;
}

// 0x415CD0: move a node repeatedly in the requested direction until blocked.
int ENGINE_LAYER::MoveToEdge(long id, int down)
{
    while (MoveInOrder(id, down))
        ;
    return 1;
}
