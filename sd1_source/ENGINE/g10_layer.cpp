#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "g10_render3d.h"
static const char g_strTraceLayerLink[] = "LAYER::Link(long child_id,long parent_id)";
static const char g_strTraceLayerUnlink[] = "LAYER::Unlink(long child_id)";
static const char g_strTraceLayerBuildChainList[] = "LAYER::Build_ChainList(long root_id)";
static const char g_strTraceLayerFindRoot[] = "LAYER::FindRoot(long child_id)";
static const char g_strTraceLayerAddChainNode[] = "LAYER::Add_ChainNode(long root_id)";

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

inline ENGINE_LAYER_NODE *LAYER::FindNodeInline(int handle)
{
    if (IsValidNode(handle))
        return m_nodes[m_handleMap[handle]];
    return 0;
}

int LAYER::Link(long child_id, long parent_id)
{
    try
    {
        ENGINE_LAYER_NODE *child = FindNodeInline(child_id);
        if (!child)
            return 0;
        ENGINE_LAYER_NODE *parent = FindNodeInline(parent_id);
        if (!parent)
            return 0;

        child->u.m_fields.parentId = (int)parent_id;
        int first = parent->u.m_fields.firstChild;
        if (first == -1)
        {
            parent->u.m_fields.firstChild = (int)child_id;
            child->u.m_fields.prevSibling = (int)parent_id;
            child->u.m_fields.nextSibling = -1;
            return 1;
        }

        ENGINE_LAYER_NODE *cur = FindNodeInline(first);
        if (!cur)
            return 0;

        m_chainCount = 0;
        m_chain[m_chainCount++] = cur->u.m_fields.id;
        while (cur->u.m_fields.nextSibling != -1)
        {
            if (m_chainCount < ENGINE_LAYER_CHAIN_CAPACITY)
            {
                for (int i = 0; i < m_chainCount; ++i)
                {
                    if (m_chain[i] == cur->u.m_fields.nextSibling)
                        throw "infinity cycle";
                }
                m_chain[m_chainCount++] = cur->u.m_fields.nextSibling;
            }
            cur = FindNodeInline(cur->u.m_fields.nextSibling);
            if (!cur)
                return 0;
        }

        cur->u.m_fields.nextSibling = (int)child_id;
        child->u.m_fields.prevSibling = cur->u.m_fields.id;
        child->u.m_fields.nextSibling = -1;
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

int LAYER::Unlink(long child_id)
{
    try
    {
        ENGINE_LAYER_NODE *child = FindNodeInline((int)child_id);
        if (!child)
            return 0;

        int parentId = child->u.m_fields.parentId;
        if (parentId < 0)
            return 1;

        ENGINE_LAYER_NODE *parent = FindNodeInline(parentId);
        if (!parent)
            return 0;

        if (child->u.m_fields.prevSibling == parent->u.m_fields.id)
        {
            int next = child->u.m_fields.nextSibling;
            parent->u.m_fields.firstChild = next;
            ENGINE_LAYER_NODE *nextNode = FindNodeInline(next);
            if (nextNode)
                nextNode->u.m_fields.prevSibling = parent->u.m_fields.id;
            child->u.m_fields.parentId = -1;
            child->u.m_fields.prevSibling = -1;
            child->u.m_fields.nextSibling = -1;
            return 1;
        }

        ENGINE_LAYER_NODE *prev = FindNodeInline(child->u.m_fields.prevSibling);
        if (!prev)
            return 0;

        int next = child->u.m_fields.nextSibling;
        prev->u.m_fields.nextSibling = next;
        int nextIndex = GetHandleSlot(next);
        if (nextIndex >= 0 && nextIndex < m_entityCount && m_nodes[nextIndex])
        {
            ENGINE_LAYER_NODE *nextNode = m_nodes[m_handleMap[next]];
            if (nextNode)
                nextNode->u.m_fields.prevSibling = prev->u.m_fields.id;
        }

        child->u.m_fields.parentId = -1;
        child->u.m_fields.prevSibling = -1;
        child->u.m_fields.nextSibling = -1;
        Build_ChainList(parent->u.m_fields.id);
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

int LAYER::FindRoot(long child_id)
{
    try
    {
        ENGINE_LAYER_NODE *node = FindNodeInline((int)child_id);
        if (!node)
            return -1;

        int parent = node->u.m_fields.parentId;
        if (parent == child_id)
            return -1;
        if (parent < 0)
            return -1;

        m_chainCount = 0;
        m_chain[m_chainCount++] = parent;

        while (parent > 0)
        {
            ENGINE_LAYER_NODE *parentNode = FindNodeInline(parent);
            if (!parentNode)
                return -1;

            if (parentNode->u.m_fields.parentId == parent)
                return -1;
            parent = parentNode->u.m_fields.parentId;
            if (parent < 0)
                return parentNode->u.m_fields.id;

            int chainLen = m_chainCount;
            if (chainLen < ENGINE_LAYER_CHAIN_CAPACITY)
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

int LAYER::Add_ChainNode(long root_id)
{
    try
    {
        if (!IsValidNode((int)root_id))
            return 0;
        ENGINE_LAYER_NODE *node = m_nodes[m_handleMap[root_id]];
        if (!node)
            return 0;

        m_chain[m_chainCount] = node->u.m_fields.id;
        int first = node->u.m_fields.firstChild;
        ++m_chainCount;
        if (first == -1)
            return 1;

        if (!IsValidNode(first))
            return 0;
        ENGINE_LAYER_NODE *child = m_nodes[m_handleMap[first]];
        if (!child)
            return 0;

        Add_ChainNode(child->u.m_fields.id);
        int next = child->u.m_fields.nextSibling;
        int firstNext = next;
        while (next != -1)
        {
            if (!IsValidNode(next))
                return 0;
            ENGINE_LAYER_NODE *sibling = m_nodes[m_handleMap[next]];
            if (!sibling)
                return 0;

            Add_ChainNode(sibling->u.m_fields.id);
            int after = sibling->u.m_fields.nextSibling;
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

int LAYER::ExecuteChain(long rootId)
{
    Build_ChainList(rootId);
    for (int i = 1; i < m_chainCount; ++i)
    {
        int id = m_chain[i];
        if (id == m_executingId1)
        {
            m_baseApi.Send_Command(MSG_ENGINE_DELETE_ENTITY, 0, id, 0);
        }
        else
        {
            _DeleteEntity(id, 1);
        }
    }
    return 1;
}

int LAYER::SetChainField(long rootId, int field, dword value, int mode)
{
    if (field >= ENGINE_LAYER_NODE_FIELD_COUNT)
        return 0;
    Build_ChainList(rootId);
    for (int i = 0; i < m_chainCount; ++i)
    {
        int id = m_chain[i];
        if (!IsValidNode(id))
            continue;
        ENGINE_LAYER_NODE *node = m_nodes[m_handleMap[id]];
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

int LAYER::MoveInOrder(long id, int down)
{
    if (!IsValidNode((int)id))
        return 1;
    int index = m_handleMap[id];
    ENGINE_LAYER_NODE *node = m_nodes[index];
    if (index < 0)
        return 0;

    int group = node->u.m_fields.group;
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
            ENGINE_LAYER_NODE *next = m_nodes[index + 1];
            m_nodes[index] = next;
            m_handleMap[next->u.m_fields.id] = index;
            m_nodes[index + 1] = node;
            m_handleMap[node->u.m_fields.id] = index + 1;
            return 1;
        }
        if (index == m_scanIndex)
            return 0;
        ENGINE_LAYER_NODE *prev = m_nodes[index - 1];
        m_nodes[index] = prev;
        m_handleMap[prev->u.m_fields.id] = index;
        m_nodes[index - 1] = node;
        m_handleMap[node->u.m_fields.id] = index - 1;
        return 1;
    }

    if (group < 0 || group > m_currentPriority || !m_slots[group].m_used)
        return 0;
    if (down)
    {
        if (index == m_slots[group].m_last)
            return 0;
        ENGINE_LAYER_NODE *next = m_nodes[index + 1];
        m_nodes[index] = next;
        m_handleMap[next->u.m_fields.id] = index;
        m_nodes[index + 1] = node;
        m_handleMap[node->u.m_fields.id] = index + 1;
        return 1;
    }
    if (index == m_slots[group].m_first)
        return 0;
    ENGINE_LAYER_NODE *prev = m_nodes[index - 1];
    m_nodes[index] = prev;
    m_handleMap[prev->u.m_fields.id] = index;
    m_nodes[index - 1] = node;
    m_handleMap[node->u.m_fields.id] = index - 1;
    return 1;
}

int LAYER::MoveToEdge(long id, int down)
{
    while (MoveInOrder(id, down))
        ;
    return 1;
}
