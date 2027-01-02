#include <windows.h>
#include "Linker.h"
#include "message_cursor.h"

GAME_ENTITY::GAME_ENTITY()
{
    memset(&m_matrix, 0, sizeof(m_matrix));
    memset(m_angles.v, 0, sizeof(m_angles.v));
    memset(&m_pos, 0, sizeof(m_pos) + sizeof(m_dir));
    m_active = 1;
    m_handle = -1;
}

BOOL GAME_ENTITY::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

long GAME_ENTITY::Execute(dword delta)
{
    return 0;
}

long GAME_ENTITY::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword GAME_ENTITY::SetAllValues(float posX, float posY, float posZ, float dirX, float dirY, float dirZ)
{
    m_pos.x = posX;
    m_pos.y = posY;
    m_pos.z = posZ;
    m_dir.x = dirX;
    m_dir.y = dirY;
    m_dir.z = dirZ;
    return 1;
}

dword GAME_ENTITY::SetValue(dword componentIndex, float componentValue)
{
    if (componentIndex >= GAME_VECTOR_COMPONENT_COUNT)
    {
        return 0;
    }
    m_pos.v[componentIndex] = componentValue;
    return 1;
}

long GAME_ENTITY::Realize(dword, long)
{
    return 1;
}

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new LINKER;
}

BOOL LINKER::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!m_api)
    {
        return 0;
    }

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
    {
        return 0;
    }

    m_texture = INVALID_TEXTURE;
    m_nodeId = -1;
    m_frameIndex = -1;
    m_flags = 0x11;
    m_offset.z = 0.0f;
    m_offset.y = 0.0f;
    m_offset.x = 0.0f;
    return 1;
}

long LINKER::ProcessMessage(LPBYTE pData)
{
    if (!pData)
    {
        return 0;
    }

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_PAYLOAD_CURSOR cursor;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);

    if (head.type == MSG_ENGINE_SET_DATA)
    {
        m_nodeId = cursor.PeekWord();
        cursor.SkipWords(1);
        m_frameIndex = cursor.PeekWord();
        cursor.SkipWords(1);
        m_offset.x = cursor.PeekFloat();
        cursor.SkipWords(1);
        m_offset.y = cursor.PeekFloat();
        cursor.SkipWords(1);
        m_offset.z = cursor.PeekFloat();

        GAME_ENTITY *node = (GAME_ENTITY *)m_api->GetEntity(m_nodeId);

        if (node)
            m_texture = node->m_handle;

        Update();
    }
    return 1;
}

void LINKER::Update()
{
    void *vertexData;
    void *triangleData;
    float x = m_offset.x;
    float y = m_offset.y;
    float z = m_offset.z;
    GeometryGroup *matrix =
        (GeometryGroup *)m_service->GetTrack((dword)&vertexData, (dword)&triangleData, (dword)m_texture, m_frameIndex);

    if (!matrix)
        return;

    x -= matrix->m_matrix.m[12];
    y -= matrix->m_matrix.m[13];
    z -= matrix->m_matrix.m[14];

    m_offset.x = x * matrix->m_matrix.m[0] + y * matrix->m_matrix.m[1] + z * matrix->m_matrix.m[2];
    m_offset.y = x * matrix->m_matrix.m[4] + y * matrix->m_matrix.m[5] + z * matrix->m_matrix.m[6];
    m_offset.z = x * matrix->m_matrix.m[8] + y * matrix->m_matrix.m[9] + z * matrix->m_matrix.m[10];
}

long LINKER::Execute(dword delta)
{

    if (m_texture < 0)
        return 0;
    if (m_frameIndex < 0)
        return 0;

    void *vertexData;
    void *triangleData;
    GeometryGroup *matrix =
        (GeometryGroup *)m_service->GetTrack((dword)&vertexData, (dword)&triangleData, (dword)m_texture, m_frameIndex);

    if (!matrix)
        return 0;

    float dot;

    dot = m_offset.y * matrix->m_matrix.m[4];
    dot += m_offset.z * matrix->m_matrix.m[8];
    m_pos.x = dot + m_offset.x * matrix->m_matrix.m[0] + matrix->m_matrix.m[12];

    dot = m_offset.y * matrix->m_matrix.m[5];
    dot += m_offset.x * matrix->m_matrix.m[1];
    m_pos.y = dot + m_offset.z * matrix->m_matrix.m[9] + matrix->m_matrix.m[13];

    dot = m_offset.y * matrix->m_matrix.m[6];
    dot += m_offset.x * matrix->m_matrix.m[2];
    m_pos.z = dot + m_offset.z * matrix->m_matrix.m[10] + matrix->m_matrix.m[14];
    return 1;
}
