#include <windows.h>
#include "Linker.h"
#include "message_cursor.h"

LINKER_BASE::LINKER_BASE()
{
    memset(m_matrix, 0, 0x40);
    memset(unk_104, 0, 0x0C);
    memset(&m_pos, 0, 0x18);
    unk_18 = 1;
    m_handle = -1;
}

dword LINKER_BASE::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

dword LINKER_BASE::Execute(dword delta)
{
    return 0;
}

dword LINKER_BASE::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword LINKER_BASE::SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5)
{
    m_pos.x = value0;
    m_pos.y = value1;
    m_pos.z = value2;
    m_dir.x = value3;
    m_dir.y = value4;
    m_dir.z = value5;
    return 1;
}

dword LINKER_BASE::SetValue(dword index, float value)
{
    m_pos.v[index] = value;
    return 1;
}

long LINKER_BASE::Realize(dword, long)
{
    return 1;
}

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new LINKER;
}

dword LINKER::Init(void *api)
{
    m_api = api;
    m_service = (SERVICE *)((VAPI *)m_api)->GetService(((VAPI *)m_api)->GetLayerId(), 2);

    m_texture = -1;
    m_nodeId = 0xFFFFFFFF;
    m_frameIndex = 0xFFFFFFFF;
    m_flags = 0x11;
    m_offset.z = 0.0f;
    m_offset.y = 0.0f;
    m_offset.x = 0.0f;
    return 1;
}

dword LINKER::ProcessMessage(LPBYTE pData)
{
    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    LINKER_MESSAGE_CURSOR cursor = {&((MESSAGE_CURSOR *)pData)->payload.word.word0};

    if (head.type == 0x0E)
    {
        m_nodeId = *cursor.words++;
        m_frameIndex = *cursor.words++;
        m_offset.x = *cursor.floats++;
        m_offset.y = *cursor.floats++;
        m_offset.z = *cursor.floats;

        LINKER_NODE *node = (LINKER_NODE *)((VAPI *)m_api)->GetEntity(m_nodeId);

        if (node)
            m_texture = node->m_texture;

        Update();
    }
    return 1;
}

void LINKER::Update()
{
    float frameScale;
    float frameParam;
    float x = m_offset.x;
    float y = m_offset.y;
    float z = m_offset.z;
    LINKER_MATRIX *matrix =
        (LINKER_MATRIX *)m_service->GetTrack((dword)&frameScale, (dword)&frameParam, (dword)m_texture, m_frameIndex);

    if (!matrix)
        return;

    x -= matrix->x;
    y -= matrix->y;
    z -= matrix->z;

    m_offset.x = x * matrix->m00 + y * matrix->m01 + z * matrix->m02;
    m_offset.y = x * matrix->m10 + y * matrix->m11 + z * matrix->m12;
    m_offset.z = x * matrix->m20 + y * matrix->m21 + z * matrix->m22;
}

dword LINKER::Execute(dword delta)
{

    if (m_texture < 0)
        return 0;
    if ((long)m_frameIndex < 0)
        return 0;

    float frameScale;
    float frameParam;
    LINKER_MATRIX *matrix =
        (LINKER_MATRIX *)m_service->GetTrack((dword)&frameScale, (dword)&frameParam, (dword)m_texture, m_frameIndex);

    if (!matrix)
        return 0;

    float dot;

    dot = m_offset.y * matrix->m10;
    dot += m_offset.z * matrix->m20;
    m_pos.x = dot + m_offset.x * matrix->m00 + matrix->x;

    dot = m_offset.y * matrix->m11;
    dot += m_offset.x * matrix->m01;
    m_pos.y = dot + m_offset.z * matrix->m21 + matrix->y;

    dot = m_offset.y * matrix->m12;
    dot += m_offset.x * matrix->m02;
    m_pos.z = dot + m_offset.z * matrix->m22 + matrix->z;
    return 1;
}
