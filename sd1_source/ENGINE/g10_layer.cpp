#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "g10_render3d.h"

// ---------------------------------------------------------------------------
// LAYER tree / chain-list methods (reference 0x415120 .. 0x415CD0).
// ---------------------------------------------------------------------------

// 0x415120: link childId below parentId at the end of the parent's child list.
int ENGINE_LAYER::Link(long child_id, long parent_id)
{
    try
    {
        int count = m_entityCount;
        if (!count)
            return 0;
        if (child_id < 0x0A || child_id >= 0x2800)
            return 0;
        int *map = m_handleMap;
        int childIndex = map[child_id];
        if (childIndex < 0 || childIndex >= count)
            return 0;
        G10_LAYER_NODE **list = m_nodes;
        G10_LAYER_NODE *child = list[childIndex];
        if (!child)
            return 0;

        if (parent_id < 0x0A || parent_id >= 0x2800)
            return 0;
        int parentIndex = map[parent_id];
        if (parentIndex < 0 || parentIndex >= count)
            return 0;
        G10_LAYER_NODE *parent = list[parentIndex];
        if (!parent)
            return 0;

        child->u.f.parentId = (int)parent_id;
        int first = parent->u.f.firstChild;
        if (first == -1)
        {
            parent->u.f.firstChild = (int)child_id;
            child->u.f.prevSibling = (int)parent_id;
        }
        else
        {
            if (first < 0x0A || first >= 0x2800)
                return 0;
            int firstIndex = map[first];
            if (firstIndex < 0 || firstIndex >= m_entityCount)
                return 0;
            G10_LAYER_NODE *cur = list[firstIndex];
            if (!cur)
                return 0;

            m_chainCount = 0;
            m_chain[0] = cur->u.f.id;
            m_chainCount = 1;

            for (;;)
            {
                int next = cur->u.f.nextSibling;
                if (next == -1)
                    break;
                int chainLen = m_chainCount;
                if (chainLen < 0x400)
                {
                    for (int i = 0; i < chainLen; ++i)
                    {
                        if (m_chain[i] == next)
                            throw g_strInfinityCycle;
                    }
                    m_chain[chainLen] = next;
                    m_chainCount = chainLen + 1;
                }

                count = m_entityCount;
                if (!count)
                    return 0;
                if (next < 0x0A || next >= 0x2800)
                    return 0;
                int nextIndex = m_handleMap[next];
                if (nextIndex < 0 || nextIndex >= count)
                    return 0;
                G10_LAYER_NODE *nextNode = m_nodes[nextIndex];
                if (!nextNode)
                    return 0;
                cur = nextNode;
            }

            int lastId = cur->u.f.id;
            cur->u.f.nextSibling = (int)child_id;
            child->u.f.prevSibling = lastId;
        }
        child->u.f.nextSibling = -1;
        return 1;
    }
    catch (char *errorText)
    {
        g_logPointer->AppendTrace(errorText);
        g_logPointer->AppendTrace(g_strTraceLayerLink);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->AppendTrace(g_strTraceLayerLink);
        throw;
    }
}

// 0x415390: unlink childId from its parent and sibling chain.
int ENGINE_LAYER::Unlink(long child_id)
{
    try
    {
        int count = m_entityCount;
        if (!count)
            return 0;
        if (child_id < 0x0A || child_id >= 0x2800)
            return 0;
        G10_LAYER_NODE **list = m_nodes;
        int *map = m_handleMap;
        int index = map[child_id];
        if (index < 0 || index >= count)
            return 0;
        G10_LAYER_NODE *child = list[index];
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
        G10_LAYER_NODE *parent = list[parentIndex];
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
                    G10_LAYER_NODE *nextNode = list[nextIndex];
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
        G10_LAYER_NODE *prevNode = list[prevIndex];
        if (!prevNode)
            return 0;

        int next = child->u.f.nextSibling;
        prevNode->u.f.nextSibling = next;
        int nextIndex = G10_Layer(this)->GetHandleSlot(next);
        if (nextIndex >= 0 && nextIndex < m_entityCount && m_nodes[nextIndex])
        {
            int mapIndex = m_handleMap[next];
            G10_LAYER_NODE *nextNode = m_nodes[mapIndex];
            if (nextNode)
                nextNode->u.f.prevSibling = prevNode->u.f.id;
        }

        child->u.f.parentId = -1;
        child->u.f.prevSibling = -1;
        child->u.f.nextSibling = -1;
        Build_ChainList(parent->u.f.id);
        return 1;
    }
    catch (char *errorText)
    {
        g_logPointer->AppendTrace(errorText);
        g_logPointer->AppendTrace(g_strTraceLayerUnlink);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->AppendTrace(g_strTraceLayerUnlink);
        throw;
    }
}

// 0x4155A0: clear the chain list and fill it depth-first from rootId.
int ENGINE_LAYER::Build_ChainList(long root_id)
{
    try
    {
        m_chainCount = 0;
        Add_ChainNode(root_id);
        return 1;
    }
    catch (char *errorText)
    {
        g_logPointer->AppendTrace(errorText);
        g_logPointer->AppendTrace(g_strTraceLayerBuildChainList);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->AppendTrace(g_strTraceLayerBuildChainList);
        throw;
    }
}

// 0x415640: walk parent links from childId and return the root node id.
int ENGINE_LAYER::FindRoot(long child_id)
{
    try
    {
        int count = m_entityCount;
        if (!count)
            return -1;
        if (child_id < 0x0A || child_id >= 0x2800)
            return -1;
        int index = m_handleMap[child_id];
        if (index < 0 || index >= count)
            return -1;
        G10_LAYER_NODE *node = m_nodes[index];
        if (!node)
            return -1;

        int parent = node->u.f.parentId;
        if (parent == child_id)
            return -1;
        if (parent < 0)
            return -1;

        m_chainCount = 0;
        m_chain[0] = parent;
        m_chainCount = 1;

        for (;;)
        {
            if (parent <= 0)
                return -1;
            count = m_entityCount;
            if (!count)
                return -1;
            if (parent < 0x0A || parent >= 0x2800)
                return -1;
            int parentIndex = m_handleMap[parent];
            if (parentIndex < 0 || parentIndex >= count)
                return -1;
            G10_LAYER_NODE *parentNode = m_nodes[parentIndex];
            if (!parentNode)
                return -1;

            int grand = parentNode->u.f.parentId;
            if (grand == parent)
                return -1;
            parent = grand;
            if (parent < 0)
                return parentNode->u.f.id;

            int chainLen = m_chainCount;
            if (chainLen < 0x400)
            {
                for (int i = 0; i < chainLen; ++i)
                {
                    if (m_chain[i] == parent)
                        throw g_strInfinityCycleAlt1;
                }
                m_chain[chainLen] = parent;
                m_chainCount = chainLen + 1;
            }
        }
    }
    catch (char *errorText)
    {
        g_logPointer->AppendTrace(errorText);
        g_logPointer->AppendTrace(g_strTraceLayerFindRoot);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->AppendTrace(g_strTraceLayerFindRoot);
        throw;
    }
}

// 0x415820: recursively append rootId, its first child and the child's
// following siblings to the chain list.
int ENGINE_LAYER::Add_ChainNode(long root_id)
{
    try
    {
        int count = m_entityCount;
        if (!count)
            return 0;
        if (root_id < 0x0A || root_id >= 0x2800)
            return 0;
        int index = m_handleMap[root_id];
        if (index < 0 || index >= count)
            return 0;
        G10_LAYER_NODE *node = m_nodes[index];
        if (!node)
            return 0;

        int chainLen = m_chainCount;
        int first = node->u.f.firstChild;
        m_chain[chainLen] = node->u.f.id;
        m_chainCount = chainLen + 1;
        if (first == -1)
            return 1;

        count = m_entityCount;
        if (!count)
            return 0;
        if (first < 0x0A || first >= 0x2800)
            return 0;
        int firstIndex = m_handleMap[first];
        if (firstIndex < 0 || firstIndex >= count)
            return 0;
        G10_LAYER_NODE *child = m_nodes[firstIndex];
        if (!child)
            return 0;

        Add_ChainNode(child->u.f.id);
        int next = child->u.f.nextSibling;
        int firstNext = next;
        while (next != -1)
        {
            count = m_entityCount;
            if (!count)
                return 0;
            if (next < 0x0A || next >= 0x2800)
                return 0;
            int nextIndex = m_handleMap[next];
            if (nextIndex < 0 || nextIndex >= count)
                return 0;
            G10_LAYER_NODE *sibling = m_nodes[nextIndex];
            if (!sibling)
                return 0;

            Add_ChainNode(sibling->u.f.id);
            int after = sibling->u.f.nextSibling;
            if (firstNext == after)
                throw g_strInfinityCycleAlt2;
            next = after;
        }
        return 1;
    }
    catch (char *errorText)
    {
        g_logPointer->AppendTrace(errorText);
        g_logPointer->AppendTrace(g_strTraceLayerAddChainNode);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->AppendTrace(g_strTraceLayerAddChainNode);
        throw;
    }
}

// 0x415A30: build the chain from rootId and execute every node after it.
int ENGINE_LAYER::ExecuteChain(long rootId)
{
    Build_ChainList(rootId);
    if (m_chainCount <= 1)
        return 1;
    for (int i = 1; i < m_chainCount; ++i)
    {
        int id = m_chain[i];
        if (id == m_executingId1)
        {
            m_baseApi.Send_Command(0x0C, 0, id, 0);
        }
        else
        {
            G10_Layer(this)->_DeleteEntity(id, 1);
        }
    }
    return 1;
}

// 0x415AB0: assign / or / and one dword field on every node of the chain.
int ENGINE_LAYER::SetChainField(long rootId, int field, dword value, int mode)
{
    if (field >= 0x20)
        return 0;
    Build_ChainList(rootId);
    int count = m_chainCount;
    if (count > 0)
    {
        int m_nodesCount = m_entityCount;
        G10_LAYER_NODE **list = m_nodes;
        int *map = m_handleMap;
        for (int i = 0; i < count; ++i)
        {
            int id = m_chain[i];
            if (!m_nodesCount)
                continue;
            if (id < 0x0A || id >= 0x2800)
                continue;
            int index = map[id];
            if (index < 0 || index >= m_nodesCount)
                continue;
            G10_LAYER_NODE *node = list[index];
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
    int count = m_entityCount;
    if (!count)
        return 1;
    if (id < 0x0A || id >= 0x2800)
        return 1;
    int *map = m_handleMap;
    int index = map[id];
    if (index < 0 || index >= count)
        return 1;
    G10_LAYER_NODE *node = m_nodes[index];
    if (!node)
        return 1;

    int group = node->u.f.group;
    if (group == 10000)
        return 0;

    if (group == 0x200)
    {
        if (!m_active)
            return 0;
        if (down)
        {
            if (index == m_issued)
                return 0;
            G10_LAYER_NODE *next = m_nodes[index + 1];
            m_nodes[index] = next;
            m_handleMap[next->u.f.id] = index;
            m_nodes[index + 1] = node;
            m_handleMap[node->u.f.id] = index + 1;
            return 1;
        }
        if (index == m_scanIndex)
            return 0;
        G10_LAYER_NODE *prev = m_nodes[index - 1];
        m_nodes[index] = prev;
        m_handleMap[prev->u.f.id] = index;
        m_nodes[index - 1] = node;
        m_handleMap[node->u.f.id] = index - 1;
        return 1;
    }

    if (group < 0 || group > m_currentPriority || !m_slots[group].m_used)
        return 0;
    if (down)
    {
        if (index == m_slots[group].m_last)
            return 0;
        G10_LAYER_NODE *next = m_nodes[index + 1];
        m_nodes[index] = next;
        m_handleMap[next->u.f.id] = index;
        m_nodes[index + 1] = node;
        m_handleMap[node->u.f.id] = index + 1;
        return 1;
    }
    if (index == m_slots[group].m_first)
        return 0;
    G10_LAYER_NODE *prev = m_nodes[index - 1];
    m_nodes[index] = prev;
    m_handleMap[prev->u.f.id] = index;
    m_nodes[index - 1] = node;
    m_handleMap[node->u.f.id] = index - 1;
    return 1;
}

// 0x415CD0: move a node repeatedly in the requested direction until blocked.
int ENGINE_LAYER::MoveToEdge(long id, int down)
{
    while (MoveInOrder(id, down))
        ;
    return 1;
}
