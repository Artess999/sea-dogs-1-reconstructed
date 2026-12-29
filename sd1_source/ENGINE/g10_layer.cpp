#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "g10_render3d.h"
static const char g_strTraceLayerLink[42] = "LAYER::Link(long child_id,long parent_id)";
static const char g_strTraceLayerUnlink[29] = "LAYER::Unlink(long child_id)";
static const char g_strTraceLayerBuildChainList[37] = "LAYER::Build_ChainList(long root_id)";
static const char g_strTraceLayerFindRoot[31] = "LAYER::FindRoot(long child_id)";
static const char g_strTraceLayerAddChainNode[35] = "LAYER::Add_ChainNode(long root_id)";

// ---------------------------------------------------------------------------
// LAYER tree / chain-list methods (reference 0x415120 .. 0x415CD0).
// ---------------------------------------------------------------------------

inline int LAYER::IsValidNode(int handle)
{
    if (m_entityCount != 0 && handle >= 10 && handle < 0x2800)
    {
        int index = m_handleMap[handle];
        if (index >= 0 && index < m_entityCount)
        {
            if (m_nodes[index] != 0)
                return 1;
        }
    }
    return 0;
}

inline G10_LAYER_NODE *LAYER::FindNodeInline(int handle)
{
    if (IsValidNode(handle))
        return m_nodes[m_handleMap[handle]];
    return 0;
}

// 0x415120: link childId below parentId at the end of the parent's child list.
int LAYER::Link(long child_id, long parent_id)
{
    try
    {
        G10_LAYER_NODE *child = FindNodeInline(child_id);
        if (!child)
            return 0;
        G10_LAYER_NODE *parent = FindNodeInline(parent_id);
        if (!parent)
            return 0;

        child->u.f.parentId = (int)parent_id;
        int first = parent->u.f.firstChild;
        if (first == -1)
        {
            parent->u.f.firstChild = (int)child_id;
            child->u.f.prevSibling = (int)parent_id;
            child->u.f.nextSibling = -1;
            return 1;
        }

        G10_LAYER_NODE *cur = FindNodeInline(first);
        if (!cur)
            return 0;

        m_chainCount = 0;
        m_chain[m_chainCount++] = cur->u.f.id;
        while (cur->u.f.nextSibling != -1)
        {
            if (m_chainCount < 0x400)
            {
                for (int i = 0; i < m_chainCount; ++i)
                {
                    if (m_chain[i] == cur->u.f.nextSibling)
                        throw "infinity cycle";
                }
                m_chain[m_chainCount++] = cur->u.f.nextSibling;
            }
            cur = FindNodeInline(cur->u.f.nextSibling);
            if (!cur)
                return 0;
        }

        cur->u.f.nextSibling = (int)child_id;
        child->u.f.prevSibling = cur->u.f.id;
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
int LAYER::Unlink(long child_id)
{
    try
    {
        G10_LAYER_NODE *child = FindNodeInline((int)child_id);
        if (!child)
            return 0;

        int parentId = child->u.f.parentId;
        if (parentId < 0)
            return 1;

        G10_LAYER_NODE *parent = FindNodeInline(parentId);
        if (!parent)
            return 0;

        if (child->u.f.prevSibling == parent->u.f.id)
        {
            int next = child->u.f.nextSibling;
            parent->u.f.firstChild = next;
            G10_LAYER_NODE *nextNode = FindNodeInline(next);
            if (nextNode)
                nextNode->u.f.prevSibling = parent->u.f.id;
            child->u.f.parentId = -1;
            child->u.f.prevSibling = -1;
            child->u.f.nextSibling = -1;
            return 1;
        }

        G10_LAYER_NODE *prev = FindNodeInline(child->u.f.prevSibling);
        if (!prev)
            return 0;

        int next = child->u.f.nextSibling;
        prev->u.f.nextSibling = next;
        int nextIndex = GetHandleSlot(next);
        if (nextIndex >= 0 && nextIndex < m_entityCount && m_nodes[nextIndex])
        {
            G10_LAYER_NODE *nextNode = m_nodes[m_handleMap[next]];
            if (nextNode)
                nextNode->u.f.prevSibling = prev->u.f.id;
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
int LAYER::Build_ChainList(long root_id)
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
int LAYER::FindRoot(long child_id)
{
    try
    {
        G10_LAYER_NODE *node = FindNodeInline((int)child_id);
        if (!node)
            return -1;

        int parent = node->u.f.parentId;
        if (parent == child_id)
            return -1;
        if (parent < 0)
            return -1;

        m_chainCount = 0;
        m_chain[m_chainCount++] = parent;

        while (parent > 0)
        {
            G10_LAYER_NODE *parentNode = FindNodeInline(parent);
            if (!parentNode)
                return -1;

            if (parentNode->u.f.parentId == parent)
                return -1;
            parent = parentNode->u.f.parentId;
            if (parent < 0)
                return parentNode->u.f.id;

            int chainLen = m_chainCount;
            if (chainLen < 0x400)
            {
                for (int i = 0; i < chainLen; ++i)
                {
                    if (m_chain[i] == parent)
                        throw "infinity cycle";
                }
                m_chain[m_chainCount++] = parent;
            }
        }
        return -1;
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
int LAYER::Add_ChainNode(long root_id)
{
    try
    {
        if (!IsValidNode((int)root_id))
            return 0;
        G10_LAYER_NODE *node = m_nodes[m_handleMap[root_id]];
        if (!node)
            return 0;

        m_chain[m_chainCount] = node->u.f.id;
        int first = node->u.f.firstChild;
        ++m_chainCount;
        if (first == -1)
            return 1;

        if (!IsValidNode(first))
            return 0;
        G10_LAYER_NODE *child = m_nodes[m_handleMap[first]];
        if (!child)
            return 0;

        Add_ChainNode(child->u.f.id);
        int next = child->u.f.nextSibling;
        int firstNext = next;
        while (next != -1)
        {
            if (!IsValidNode(next))
                return 0;
            G10_LAYER_NODE *sibling = m_nodes[m_handleMap[next]];
            if (!sibling)
                return 0;

            Add_ChainNode(sibling->u.f.id);
            int after = sibling->u.f.nextSibling;
            if (firstNext == after)
                throw "infinity cycle";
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
int LAYER::ExecuteChain(long rootId)
{
    Build_ChainList(rootId);
    for (int i = 1; i < m_chainCount; ++i)
    {
        int id = m_chain[i];
        if (id == m_executingId1)
        {
            m_baseApi.Send_Command(0x0C, 0, id, 0);
        }
        else
        {
            _DeleteEntity(id, 1);
        }
    }
    return 1;
}

// 0x415AB0: assign / or / and one dword field on every node of the chain.
int LAYER::SetChainField(long rootId, int field, dword value, int mode)
{
    if (field >= 0x20)
        return 0;
    Build_ChainList(rootId);
    for (int i = 0; i < m_chainCount; ++i)
    {
        int id = m_chain[i];
        if (!IsValidNode(id))
            continue;
        G10_LAYER_NODE *node = m_nodes[m_handleMap[id]];
        if (!node)
            continue;
        switch (mode)
        {
            case 0:
                node->u.fields[field] = value;
                break;
            case 1:
                node->u.fields[field] |= value;
                break;
            case 2:
                node->u.fields[field] &= value;
                break;
        }
    }
    return 1;
}

// 0x415B60: swap a node with its next (down != 0) or previous (down == 0)
// neighbour inside its ordering group, unless it is at that group's edge.
int LAYER::MoveInOrder(long id, int down)
{
    if (!IsValidNode((int)id))
        return 1;
    int index = m_handleMap[id];
    G10_LAYER_NODE *node = m_nodes[index];
    // The reference keeps this redundant negative-index guard (returning 0
    // after IsValidNode already returned 1 for a negative index).
    if (index < 0)
        return 0;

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
int LAYER::MoveToEdge(long id, int down)
{
    while (MoveInOrder(id, down))
        ;
    return 1;
}
