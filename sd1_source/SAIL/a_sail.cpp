#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <fstream.h>
#include "SAIL.h"
#include "vapi.h"
#include "message_cursor.h"

void InitNoise()
{
    for (unsigned int sampleIndex = 0; sampleIndex < 0x4000; ++sampleIndex)
    {
        g_noise[sampleIndex] = (signed char)(((rand() + rand()) & 7) - 2);
    }
}

// ---------------------------------------------------------------------------
// PLAYER helpers
// ---------------------------------------------------------------------------

int PLAYER::GetStat(int index)
{
    if (index == 9)
        return m_block.m_level;
    if (index < 0 || index >= 9)
        return 1;
    int result = m_block.m_stats[index];
    PLAYER **officer = m_slots;
    int count = 6;
    do
    {
        if (*officer)
            result += (*officer)->m_block.m_stats[index];
        ++officer;
    } while (--count);
    result -= m_block.m_level;
    if (result < 0)
        result = 0;
    return result;
}

int PLAYER::GetGoods(const char *name)
{
    if (m_goodsTypeNames)
    {
        for (int itemIndex = 0; itemIndex < 0x80 && m_goodsTypeNames + itemIndex; ++itemIndex)
        {
            if (_strcmpi(name, m_goodsTypeNames[itemIndex]) == 0)
            {
                if (itemIndex < 0 || itemIndex >= 0x80)
                    return 0;
                return m_ship.m_goods[itemIndex];
            }
        }
    }
    return 0;
}

int PLAYER::ConsumeItem(const char *name, int count)
{
    if (m_goodsTypeNames)
    {
        for (int itemIndex = 0; itemIndex < 0x80 && m_goodsTypeNames + itemIndex; ++itemIndex)
        {
            if (_strcmpi(name, m_goodsTypeNames[itemIndex]) == 0)
            {
                if (itemIndex < 0 || itemIndex >= 0x80)
                    return 0;
                int stock = m_ship.m_goods[itemIndex];
                if (stock >= count)
                {
                    m_ship.m_goods[itemIndex] = stock - count;
                    return count;
                }
                m_ship.m_goods[itemIndex] = 0;
                return stock;
            }
        }
    }
    return 0;
}

// ---------------------------------------------------------------------------
// GAME_ENTITY
// ---------------------------------------------------------------------------

GAME_ENTITY::GAME_ENTITY()
{
    memset(&m_matrix, 0, sizeof(m_matrix));
    memset(m_angles.v, 0, sizeof(m_angles.v));
    memset(m_value, 0, sizeof(m_value));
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

long GAME_ENTITY::Realize(dword delta, long viewIndex)
{
    return 1;
}

long GAME_ENTITY::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword GAME_ENTITY::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

dword GAME_ENTITY::SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5)
{
    m_value[0] = value0;
    m_value[1] = value1;
    m_value[2] = value2;
    m_value[3] = value3;
    m_value[4] = value4;
    m_value[5] = value5;
    return 1;
}

// ---------------------------------------------------------------------------
// SAIL lifecycle
// ---------------------------------------------------------------------------

SAIL::SAIL()
{
    m_ownerHandle = -1;
    m_lastCoordinatorState = -1;
    m_furlTimer = 1.0f;
    m_api = 0;
    m_renderService = 0;
    m_soundService = 0;
    m_coordinator = 0;
    m_cloth = 0;
    unk_1D8 = 0;
    m_windTimer = 0;
    m_active = 0;
    m_sections = 0;
    m_clothReleased = 0;
    m_wearAccum = 0.0;
    m_lastDate = 0.0;
    m_lodTimer = 0;
    m_colorRefreshTimer = 20;
    m_clothValueBias = 0.0625f;
    m_clothValueScale = 1.06666672f;
}

__declspec(dllexport) Entity *CreateEntity()
{
    InitNoise();
    return new SAIL;
}

SAIL::~SAIL()
{
    if (m_cloth)
        operator delete(m_cloth);
    if (m_sections)
    {
        for (int sectionIndex = 0; sectionIndex < m_sectionCount; ++sectionIndex)
        {
            if (m_sections[sectionIndex].m_verts)
                operator delete(m_sections[sectionIndex].m_verts);
            if (m_sections[sectionIndex].m_faces)
                operator delete(m_sections[sectionIndex].m_faces);
        }
    }
    operator delete(m_sections);
}

BOOL SAIL::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;
    m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_renderService)
        return 0;
    m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
    if (!m_soundService)
        return 0;
    dword coordinatorId = m_api->FindEntityByName(g_coordinator, g_coordinatorInit);
    if ((int)coordinatorId >= 0)
        m_coordinator = (COORDINATOR *)m_api->GetEntity(coordinatorId);
    VAPI_DISPATCH_OBJECT *dispatch = (VAPI_DISPATCH_OBJECT *)m_api->GetCoreInterface(-1);
    m_timeObj = (PLAYER *)VAPI_SEND_MESSAGE_OF(dispatch)(dispatch, 0xBC5, 0, -1, 0);
    return 1;
}

// ---------------------------------------------------------------------------
// Resource loader (binary sail descriptor)
// ---------------------------------------------------------------------------

char SAIL::LoadResource(const char *name, int key)
{
    char FileName[256];
    SAIL_FILE_VERTEX vertRec;
    SAIL_FILE_SECTION secRec;
    SAIL_FILE_FACE faceRec;
    long material;
    memcpy(FileName, g_resourceDesc, 15);
    memset(&FileName[15], 0, 0xF0);
    strcat(FileName, name);
    ifstream file(FileName, 0xA0, filebuf::openprot);
    if (!file)
        return 0;

    while (file.peek() != -1)
    {
        file.read((char *)&m_desc, 0x40);
        if (m_desc.m_key == (dword)key)
        {
            if (m_desc.m_sectionCount > 0)
            {
                m_sectionCount = m_desc.m_sectionCount;
                m_sections = (SAIL_SECTION *)operator new(28 * m_desc.m_sectionCount);
                if (!m_sections)
                    return 0;
                memset(m_sections, 0, 28 * m_sectionCount);
                for (int sectionIndex = 0; sectionIndex < m_desc.m_sectionCount; ++sectionIndex)
                {
                    file.read((char *)&secRec, 0x28);
                    m_sections[sectionIndex].unk_14 = 0;
                    m_sections[sectionIndex].unk_18 = -1;
                    m_sections[sectionIndex].m_flags = 0;
                    m_sections[sectionIndex].m_vertCount = secRec.m_vertCount;
                    m_sections[sectionIndex].m_faceCount = secRec.m_faceCount;
                    m_sections[sectionIndex].m_verts = new SAIL_DESC_VERTEX[secRec.m_vertCount];
                    m_sections[sectionIndex].m_faces = new SAIL_DESC_FACE[secRec.m_faceCount];
                    if (!m_sections[sectionIndex].m_verts || !m_sections[sectionIndex].m_faces)
                    {
                        for (int cleanupSection = 0; cleanupSection < m_sectionCount; ++cleanupSection)
                        {
                            if (m_sections[cleanupSection].m_verts)
                                operator delete(m_sections[cleanupSection].m_verts);
                            if (m_sections[cleanupSection].m_faces)
                                operator delete(m_sections[cleanupSection].m_faces);
                        }
                        operator delete(m_sections);
                        return 0;
                    }
                    material = m_renderService->LoadTextureResource((dword)secRec.m_name);
                    for (int vertexIndex = 0; vertexIndex < secRec.m_vertCount; ++vertexIndex)
                    {
                        file.read((char *)&vertRec, 0x1C);
                        ((SAIL_DESC_VERTEX *)m_sections[sectionIndex].m_verts)[vertexIndex].x = vertRec.x;
                        ((SAIL_DESC_VERTEX *)m_sections[sectionIndex].m_verts)[vertexIndex].y = vertRec.y;
                        ((SAIL_DESC_VERTEX *)m_sections[sectionIndex].m_verts)[vertexIndex].z = vertRec.z;
                        ((SAIL_DESC_VERTEX *)m_sections[sectionIndex].m_verts)[vertexIndex].m_normalX =
                            vertRec.m_normalX;
                        ((SAIL_DESC_VERTEX *)m_sections[sectionIndex].m_verts)[vertexIndex].m_normalY =
                            vertRec.m_normalY;
                        ((SAIL_DESC_VERTEX *)m_sections[sectionIndex].m_verts)[vertexIndex].m_normalZ =
                            vertRec.m_normalZ;
                        ((SAIL_DESC_VERTEX *)m_sections[sectionIndex].m_verts)[vertexIndex].color = vertRec.color;
                        ((SAIL_DESC_VERTEX *)m_sections[sectionIndex].m_verts)[vertexIndex].specular = 0;
                    }
                    for (int faceIndex = 0; faceIndex < secRec.m_faceCount; ++faceIndex)
                    {
                        file.read((char *)&faceRec, 0x20);
                        ((SAIL_DESC_FACE *)m_sections[sectionIndex].m_faces)[faceIndex].m_i0 = faceRec.m_i0;
                        ((SAIL_DESC_FACE *)m_sections[sectionIndex].m_faces)[faceIndex].m_i1 = faceRec.m_i1;
                        ((SAIL_DESC_FACE *)m_sections[sectionIndex].m_faces)[faceIndex].m_i2 = faceRec.m_i2;
                        ((SAIL_DESC_FACE *)m_sections[sectionIndex].m_faces)[faceIndex].m_tex = material;
                        ((SAIL_DESC_VERTEX *)m_sections[sectionIndex].m_verts)[faceRec.m_i0].u = faceRec.m_uv[0];
                        ((SAIL_DESC_VERTEX *)m_sections[sectionIndex].m_verts)[faceRec.m_i0].u = faceRec.m_uv[1];
                        ((SAIL_DESC_VERTEX *)m_sections[sectionIndex].m_verts)[faceRec.m_i1].u = faceRec.m_uv[2];
                        ((SAIL_DESC_VERTEX *)m_sections[sectionIndex].m_verts)[faceRec.m_i1].u = faceRec.m_uv[3];
                        ((SAIL_DESC_VERTEX *)m_sections[sectionIndex].m_verts)[faceRec.m_i2].u = faceRec.m_uv[4];
                        ((SAIL_DESC_VERTEX *)m_sections[sectionIndex].m_verts)[faceRec.m_i2].u = faceRec.m_uv[5];
                    }
                }
            }
            return 1;
        }
        if (m_desc.m_sectionCount > 0)
        {
            for (int skipIndex = 0; skipIndex < m_desc.m_sectionCount; ++skipIndex)
            {
                file.read((char *)&secRec, 0x28);
                file.seekg(32 * secRec.m_faceCount + 28 * secRec.m_vertCount, ios::cur);
            }
        }
    }
    return 0;
}

SAIL_CLOTH *SAIL::CreateCloth(char create, char startExpanded)
{
    switch (m_desc.m_type)
    {
        case 0:
        case 1:
        case 2:
        case 4:
            if (!create)
                return 0;
            return new SAIL_MESH_LOD0(&m_desc, (int)m_colorA, (int)m_colorB, startExpanded);
        case 3:
            if (!create)
                return 0;
            return new SAIL_MESH_LOD1_LOW(&m_desc, (int)m_colorA, (int)m_colorB, startExpanded);
        default:
            return 0;
    }
}

void SAIL::ReleaseCloth()
{
    PLAYER *player = m_owner;
    if (player)
    {
        float clothValue;
        if (m_cloth && !m_clothReleased)
        {
            dword mask = m_cloth->m_mask;
            unsigned int unblockedCount = 0;
            int bitCount = 32;
            do
            {
                unblockedCount += (~mask) & 1;
                mask >>= 1;
            } while (--bitCount);
            clothValue = ((float)unblockedCount * 0.03125f - m_clothValueBias) * m_clothValueScale;
            if (clothValue < 0.0f)
                clothValue = 0.0f;
        }
        else
        {
            clothValue = 0.0f;
        }
        float newRig = player->m_rig.m_curRig - clothValue;
        player->m_rig.m_curRig = newRig;
        if (newRig < 0.0f)
            player->m_rig.m_curRig = 0.0f;
        player->m_rig.m_rigRatio = player->m_rig.m_curRig / (float)player->m_rig.m_maxRig;
        player->m_rig.m_rigDamage[m_slotIndex] = m_cloth->m_mask;
        m_clothReleased = 1;
    }
    else
    {
        m_clothReleased = 1;
    }
}

float SAIL::BlockRandom(int index)
{
    float beforeValue;
    if (m_cloth && !m_clothReleased)
    {
        dword mask = m_cloth->m_mask;
        unsigned int unblockedCount = 0;
        int bitCount = 32;
        do
        {
            unblockedCount += (~mask) & 1;
            mask >>= 1;
        } while (--bitCount);
        float clothValue = ((float)unblockedCount * 0.03125f - m_clothValueBias) * m_clothValueScale;
        if (clothValue < 0.0f)
            clothValue = 0.0f;
        beforeValue = clothValue;
    }
    else
    {
        beforeValue = 0.0f;
    }
    m_cloth->Block(index);
    float afterValue;
    if (m_cloth && !m_clothReleased)
    {
        dword mask = m_cloth->m_mask;
        unsigned int unblockedCount = 0;
        int bitCount = 32;
        do
        {
            unblockedCount += (~mask) & 1;
            mask >>= 1;
        } while (--bitCount);
        float clothValue = ((float)unblockedCount * 0.03125f - m_clothValueBias) * m_clothValueScale;
        if (clothValue < 0.0f)
            clothValue = 0.0f;
        afterValue = clothValue;
    }
    else
    {
        afterValue = 0.0f;
    }
    if (m_owner)
    {
        m_owner->m_rig.m_curRig -= (float)fabs(beforeValue - afterValue);
        if (m_owner->m_rig.m_curRig < 0.0f)
            m_owner->m_rig.m_curRig = 0.0f;
        m_owner->m_rig.m_rigRatio = m_owner->m_rig.m_curRig / (float)m_owner->m_rig.m_maxRig;
        m_owner->m_rig.m_rigDamage[m_slotIndex] = m_cloth->m_mask;
    }
    return afterValue;
}

// ---------------------------------------------------------------------------
// SAIL::ProcessMessage
// ---------------------------------------------------------------------------

static __inline float SailEdgeLengthSquared(const float *from, const float *to)
{
    float squaredZ = (from[2] - to[2]) * (from[2] - to[2]);
    float squaredY = (from[1] - to[1]) * (from[1] - to[1]);
    float squaredX = (from[0] - to[0]) * (from[0] - to[0]);
    return squaredZ + squaredY + squaredX;
}

long SAIL::ProcessMessage(LPBYTE pData)
{
    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_CURSOR_PTR cursor;
    cursor.words = &((MESSAGE_CURSOR *)pData)->payload.word.word0;
    switch (head.type)
    {
        case 14:
        {
            char *name = (char *)*cursor.words++;
            int key = (int)*cursor.words++;
            m_colorA = *cursor.words++;
            m_colorB = *cursor.words++;
            byte createFlag = ((cursor.words[0] & 1) == 0) ? 1 : 0;
            byte startExpandedFlag = ((cursor.words[0] & 2) != 0) ? 1 : 0;
            m_slotIndex = cursor.words[1];
            if (!LoadResource(name, key))
                return 0;
            m_cloth = CreateCloth((char)createFlag, (char)startExpandedFlag);
            if (!m_cloth)
                return 0;
            if (m_desc.m_type == 4)
                m_cloth->SetWindAngleEnabled(0);
            PLAYER *playerObj = m_owner;
            if (playerObj)
            {
                int slotIndex = m_slotIndex;
                if (slotIndex < 16)
                {
                    dword savedMask = playerObj->m_rig.m_rigDamage[slotIndex];
                    unsigned int faceIndex = 0;
                    do
                    {
                        if (savedMask & 1)
                            m_cloth->Block(faceIndex);
                        ++faceIndex;
                        savedMask >>= 1;
                    } while (faceIndex < 0x20);
                    if (playerObj->m_rig.m_curRig < 0.0f)
                        playerObj->m_rig.m_curRig = 0.0f;
                    float clothValue;
                    if (m_cloth && !m_clothReleased)
                    {
                        dword mask = m_cloth->m_mask;
                        unsigned int unblockedCount = 0;
                        int bitCount = 32;
                        do
                        {
                            unblockedCount += (~mask) & 1;
                            mask >>= 1;
                        } while (--bitCount);
                        clothValue = ((float)unblockedCount * 0.03125f - m_clothValueBias) * m_clothValueScale;
                        if (clothValue < 0.0f)
                            clothValue = 0.0f;
                    }
                    else
                    {
                        clothValue = 0.0f;
                    }
                    float totalRig = playerObj->m_rig.m_curRig + clothValue;
                    playerObj->m_rig.m_curRig = totalRig;
                    playerObj->m_rig.m_rigRatio = totalRig / (float)playerObj->m_rig.m_maxRig;
                }
            }
            float radiusSquared = SailEdgeLengthSquared(m_desc.m_cornerC.v, m_desc.m_cornerA.v);
            float radius = (float)sqrt(radiusSquared) * 3.2f;
            m_boundsA.x = 0.0f;
            m_boundsA.y = 0.0f;
            m_boundsA.z = 0.0f;
            unk_128.x = 0.0f;
            unk_128.y = 0.0f;
            unk_128.z = 0.0f;
            m_radius = radius;
            float boxSize = radius + radius;
            m_boundsB.x = boxSize;
            m_boundsB.y = boxSize;
            m_boundsB.z = boxSize;
            m_sailAngle = m_cloth->GetAngle();
            m_flags = 0x59;
            m_handle = (long)&m_cloth->m_active;
            unsigned int matrixIndex;
            for (matrixIndex = 0; matrixIndex < 16; ++matrixIndex)
            {
                if (m_matrix.m[matrixIndex] != 0.0f)
                    break;
            }
            if (matrixIndex >= 16)
                m_renderService->UpdateEntityTransform(m_id);
            m_wearAccum = 0.0;
            return 1;
        }
        case 21:
        {
            if (m_cloth)
            {
                int subCommand = *cursor.words++;
                switch (subCommand)
                {
                    case 0x2000:
                        m_colorB = cursor.words[0];
                        m_colorA = cursor.words[1];
                        m_cloth->ChangeColors((int)m_colorA, (int)m_colorB);
                        return 1;
                    case 4097:
                        m_cloth->TransitionForward();
                        return 1;
                    case 4098:
                        m_cloth->TransitionBackward();
                        return 1;
                    case 4099:
                        ReleaseCloth();
                        return 1;
                    case 4102:
                    {
                        float amount = cursor.floats[0];
                        if (m_cloth->IsFurled())
                            amount = amount * 0.1f;
                        float nextTimer = m_furlTimer - ((float)rand() * 2.44148086e-05f + 0.5f) * amount * 0.5f;
                        m_furlTimer = nextTimer;
                        if (nextTimer > 0.0f)
                            return 1;
                        float position[3];
                        position[0] = m_matrix.m[12];
                        position[1] = m_matrix.m[13];
                        position[2] = m_matrix.m[14];
                        m_soundService->PlaySoundByName(g_sailInit, (dword)position, 0);
                        do
                        {
                            m_furlTimer += 1.0f;
                            if (BlockRandom(rand() & 0x1F) <= 0.0f && !m_clothReleased)
                            {
                                ReleaseCloth();
                                m_furlTimer = 0.0f;
                                return 1;
                            }
                        } while (m_furlTimer < 0.1f);
                        return 1;
                    }
                    case 4101:
                    {
                        if (cursor.words[0] != 8)
                            return 1;
                        memcpy(&m_lastDate, &cursor.words[1], 8);
                        return 1;
                    }
                    case 4103:
                        m_cloth->Advance(60000);
                        return 1;
                    default:
                        return 1;
                }
            }
            return 1;
        }
        case 25:
        {
            if (!m_cloth)
                return 1;
            float eventData[3];
            cursor.words++;
            eventData[0] = *cursor.floats++;
            eventData[1] = *cursor.floats++;
            eventData[2] = *cursor.floats++;
            int blockIndex = cursor.words[0];
            cursor.words += 6;
            float scale = cursor.floats[2] * 0.125f;
            switch (cursor.words[0])
            {
                case 0:
                    scale = scale * 0.3f;
                    break;
                case 1:
                    scale = scale * 0.5f;
                    break;
                case 2:
                    scale = scale + scale;
                    break;
                case 3:
                    scale = scale * 0.2f;
                    break;
                default:
                    break;
            }
            m_furlTimer = m_furlTimer - scale * 4.0f;
            m_soundService->PlaySoundByName(g_sail, (dword)eventData, 0);
            if (m_furlTimer > 0.0f)
                return 1;
            do
            {
                m_furlTimer += 1.0f;
                if (BlockRandom(blockIndex) <= 0.0f && !m_clothReleased)
                {
                    ReleaseCloth();
                    m_furlTimer = 0.0f;
                    return 1;
                }
                blockIndex = rand() & 0x1F;
            } while (m_furlTimer < 0.1f);
            return 1;
        }
        default:
            return 1;
    }
}

// ---------------------------------------------------------------------------
// SAIL::Realize
// ---------------------------------------------------------------------------

long SAIL::Realize(dword delta, long viewIndex)
{
    int viewportId = (int)m_api->GetCameraSlotByIndex(viewIndex);
    if (m_cloth)
    {
        if (m_windTimer > 0x509)
        {
            m_windTimer = 0;
            m_cloth->RandomWind();
        }
        if (!viewportId)
        {
            if (m_lodTimer > 0x64)
                m_lodTimer = 0;
            if (m_lodTimer == 0)
            {
                ENGINE_CAMERA_RECORD *view = (ENGINE_CAMERA_RECORD *)m_api->GetCamera(0);
                float dz = view->m_vecA.z - m_matrix.m[14];
                float dx = view->m_vecA.x - m_matrix.m[12];
                float dist = (dx * dx + dz * dz) * view->m_width / view->m_tan;
                if (dist < 100000.0f)
                    m_cloth->UpdateLevel(0);
                else if (dist < 1000000.0f)
                    m_cloth->UpdateLevel(1);
                else
                    m_cloth->UpdateLevel(2);
            }
        }
        else
        {
            if (m_cloth->IsFurled())
                m_cloth->UpdateLevel(2);
            else
                m_cloth->UpdateLevel(0);
        }
        if (m_advanceRequested && m_matrix.m[13] > -0.2f)
            m_cloth->Advance((int)delta);
        if (m_matrix.m[13] < -0.2f && (rand() & 0xF) == 0)
            BlockRandom(rand() & 0x1F);
        m_advanceRequested = 0;
        m_handle = (long)&m_cloth->m_next;
    }
    m_renderService->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_NONE);
    m_renderService->SetRenderState(RENDER_STATE_FOGENABLE, 1);
    if (m_cloth)
        m_renderService->RenderCoreItem(m_id);
    if (m_sections)
    {
        if (!m_cloth)
            m_flags |= 0x40;
        for (int sectionIndex = 0; sectionIndex < m_sectionCount; ++sectionIndex)
        {
            m_handle = (long)&m_sections[sectionIndex];
            m_renderService->RenderCoreItem(m_id);
        }
        if (!m_cloth)
            m_flags &= ~0x40;
    }
    if (m_cloth)
        m_handle = (long)&m_cloth->m_active;
    m_renderService->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_CCW);
    return 1;
}

// ---------------------------------------------------------------------------
// SAIL::Execute
// ---------------------------------------------------------------------------

long SAIL::Execute(dword delta)
{
    m_advanceRequested = 1;
    m_lodTimer += delta;
    m_windTimer += delta;
    if (m_clothReleased)
    {
        if (m_cloth && m_cloth->IsFurled())
            ReleaseCloth();
    }
    if (m_coordinator && m_cloth)
    {
        if (m_coordinator->GetFloat(6) > 1.4f && !m_cloth->IsFurled())
        {
            float windStrength = m_coordinator->GetFloat(6);
            float windFactor = (float)rand() * windStrength;
            float nextTimer = m_furlTimer - windFactor * delta * 3.05185099e-10f;
            m_furlTimer = nextTimer;
            if (nextTimer < 0.1f)
            {
                m_furlTimer = nextTimer + 1.0f;
                if (BlockRandom(rand() & 0x1F) <= 0.0f && !m_clothReleased)
                {
                    ReleaseCloth();
                    m_furlTimer = 0.0f;
                }
            }
        }
        if (m_owner)
        {
            float clothScale = (float)m_owner->GetStat(0) * 0.111111112f + 0.4f;
            if (clothScale > 2.0f)
                clothScale = 2.0f;
            m_cloth->m_scale = clothScale;
            if (m_timeObj)
            {
                if (m_lastDate != 0.0)
                {
                    unsigned int minute = m_timeObj->m_date.m_minute;
                    unsigned int hour = m_timeObj->m_date.m_hour;
                    unsigned int day = m_timeObj->m_date.m_day;
                    unsigned int month = m_timeObj->m_date.m_month;
                    unsigned int year = m_timeObj->m_date.m_year;
                    double currentDate =
                        (((double)minute * 0.016666666666666666 + (double)hour) * 0.041666666666666664 + (double)day)
                            * 0.03225806451612903
                        + (double)month;
                    currentDate = currentDate * 0.083333333333333329 + (double)year;
                    double dateDelta = currentDate - m_lastDate;
                    if (dateDelta > 0.0)
                    {
                        double wearInterval = dateDelta * 372.0;
                        wearInterval = wearInterval * 0.1;
                        float crewFactor = m_owner->m_ship.m_crewRatio * 3.33333325f;
                        if (crewFactor > 1.0f)
                            crewFactor = 1.0f;
                        float wearRate = (float)m_owner->GetStat(1) * crewFactor * 0.666666687f;
                        if (wearRate > 6.0f)
                            wearRate = 6.0f;
                        else if (wearRate < 0.0f)
                            wearRate = 0.0f;
                        m_wearAccum += (double)wearRate * wearInterval * 32.0;
                    }
                    m_lastDate = currentDate;
                }
                else
                {
                    unsigned int minute = m_timeObj->m_date.m_minute;
                    unsigned int hour = m_timeObj->m_date.m_hour;
                    unsigned int day = m_timeObj->m_date.m_day;
                    unsigned int month = m_timeObj->m_date.m_month;
                    unsigned int year = m_timeObj->m_date.m_year;
                    m_lastDate =
                        ((((double)minute * 0.016666666666666666 + (double)hour) * 0.041666666666666664 + (double)day)
                             * 0.03225806451612903
                         + (double)month)
                            * 0.083333333333333329
                        + (double)year;
                }
                while (m_wearAccum >= 1.0)
                {
                    if (m_cloth->m_mask == 0)
                    {
                        m_wearAccum = 0.0;
                        break;
                    }
                    if (m_owner->GetGoods(g_sailclothInit))
                    {
                        float before;
                        if (m_cloth && !m_clothReleased)
                        {
                            dword mask = m_cloth->m_mask;
                            unsigned int unblockedCount = 0;
                            int bitCount = 32;
                            do
                            {
                                unblockedCount += (~mask) & 1;
                                mask >>= 1;
                            } while (--bitCount);
                            float clothValue =
                                ((float)unblockedCount * 0.03125f - m_clothValueBias) * m_clothValueScale;
                            if (clothValue < 0.0f)
                                clothValue = 0.0f;
                            before = clothValue;
                        }
                        else
                        {
                            before = 0.0f;
                        }
                        m_cloth->Release();
                        float after;
                        if (m_cloth && !m_clothReleased)
                        {
                            dword mask = m_cloth->m_mask;
                            unsigned int unblockedCount = 0;
                            int bitCount = 32;
                            do
                            {
                                unblockedCount += (~mask) & 1;
                                mask >>= 1;
                            } while (--bitCount);
                            float clothValue =
                                ((float)unblockedCount * 0.03125f - m_clothValueBias) * m_clothValueScale;
                            if (clothValue < 0.0f)
                                clothValue = 0.0f;
                            after = clothValue;
                        }
                        else
                        {
                            after = 0.0f;
                        }
                        m_owner->m_rig.m_curRig += after - before;
                        m_owner->m_rig.m_rigRatio = m_owner->m_rig.m_curRig / (float)m_owner->m_rig.m_maxRig;
                        m_owner->m_rig.m_rigDamage[m_slotIndex] = m_cloth->m_mask;
                        m_owner->ConsumeItem(g_sailcloth, 1);
                    }
                    m_wearAccum -= 1.0;
                }
            }
        }
        float relativeWindAngle = 0.0f;
        int ownerHandle = m_ownerHandle;
        if (ownerHandle >= 0)
        {
            GAME_ENTITY *owner = (GAME_ENTITY *)m_api->GetEntity(ownerHandle);
            if (owner)
            {
                relativeWindAngle = m_coordinator->GetFloat(1) - owner->m_angles.y;
                if (m_cloth->GetWindAngleEnabled())
                {
                    float turns = (relativeWindAngle + m_sailAngle) * 0.159154937f;
                    float wrappedAngle = (turns - TruncToFloat(turns)) * 6.28318548f;
                    if (wrappedAngle < -3.14159274f)
                        wrappedAngle += 6.28318548f;
                    if (wrappedAngle > 3.14159274f)
                        wrappedAngle -= 6.28318548f;
                    float angleDelta = wrappedAngle - m_value[4];
                    m_value[4] = angleDelta * m_cloth->m_scale * delta * 9.99999975e-05f + m_value[4];
                    if (m_value[4] > 0.5f)
                        m_value[4] = 0.5f;
                    if (m_value[4] < -0.5f)
                        m_value[4] = -0.5f;
                }
            }
        }
        else
        {
            m_ownerHandle = (int)m_api->FindRoot(m_id);
        }
        m_cloth->UpdateWind(relativeWindAngle, m_coordinator->GetFloat(0));
        int coordinatorState = m_coordinator->GetInt(1);
        if (coordinatorState != m_lastCoordinatorState || m_colorRefreshTimer != 0)
        {
            if (m_colorRefreshTimer > 0)
                m_colorRefreshTimer--;
            m_lastCoordinatorState = coordinatorState;
            CVECTOR colorVec;
            CVECTOR auxColor;
            m_coordinator->GetVec3(2, &colorVec);
            m_coordinator->GetVec3(0, &auxColor);
            colorVec.x *= 0.5f;
            colorVec.y *= 0.5f;
            colorVec.z *= 0.5f;
            auxColor.x *= 0.5f;
            auxColor.y *= 0.5f;
            auxColor.z *= 0.5f;
            colorVec.x += auxColor.x;
            colorVec.y += auxColor.y;
            colorVec.z += auxColor.z;
            m_coordinator->GetVec3(1, &auxColor);
            float colorGain = m_coordinator->GetFloat(2);
            float colorBias = (colorVec.z * 0.2f + colorVec.y * 0.5f + colorVec.x * 0.3f) * 0.1f;
            float channel;
            channel = colorVec.x;
            colorVec.x = channel * colorGain;
            channel = colorVec.y;
            colorVec.y = channel * colorGain;
            channel = colorVec.z;
            colorVec.z = channel * colorGain;
            channel = colorVec.x;
            colorVec.x = channel + colorBias;
            channel = colorVec.y;
            colorVec.y = channel + colorBias;
            channel = colorVec.z;
            colorVec.z = channel + colorBias;
            if (colorVec.x > 1.0f)
                colorVec.x = 1.0f;
            if (colorVec.y > 1.0f)
                colorVec.y = 1.0f;
            if (colorVec.z > 1.0f)
                colorVec.z = 1.0f;
            if (m_sections)
            {
                dword packedColor = (TruncToDword(colorVec.x * 255.0f) << 16) | (TruncToDword(colorVec.y * 255.0f) << 8)
                                    | TruncToDword(colorVec.z * 255.0f);
                for (int sectionIndex = 0; sectionIndex < m_sectionCount; ++sectionIndex)
                {
                    SAIL_SECTION *section = &m_sections[sectionIndex];
                    SAIL_DESC_VERTEX *descVerts = (SAIL_DESC_VERTEX *)section->m_verts;
                    for (unsigned int vertexIndex = 0; vertexIndex < (unsigned int)section->m_vertCount; ++vertexIndex)
                        descVerts[vertexIndex].color = packedColor;
                }
            }
            m_cloth->ApplyColors(colorVec.v, auxColor.v);
        }
    }
    return 1;
}
