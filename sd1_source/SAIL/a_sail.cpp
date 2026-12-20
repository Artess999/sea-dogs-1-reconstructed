#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <fstream.h>
#include "SAIL.h"
#include "vapi.h"

void InitNoise()
{
    for (unsigned int i = 0; i < 0x4000; ++i)
    {
        g_noise[i] = (signed char)(((rand() + rand()) & 7) - 2);
    }
}

// ---------------------------------------------------------------------------
// SAIL_PLAYER helpers
// ---------------------------------------------------------------------------

int SAIL_PLAYER::GetStat(int index)
{
    if (index == 9)
        return m_statPenalty;
    if (index < 0 || index >= 9)
        return 1;
    int result = m_stats[index];
    SAIL_PLAYER **officer = m_officers;
    int count = 6;
    do
    {
        if (*officer)
            result += (*officer)->m_stats[index];
        ++officer;
    } while (--count);
    result -= m_statPenalty;
    if (result < 0)
        result = 0;
    return result;
}

int SAIL_PLAYER::FindItem(char *name)
{
    if (m_names)
    {
        for (int i = 0; i < 0x80 && m_names + i; ++i)
        {
            if (_strcmpi(name, m_names[i].name) == 0)
            {
                if (i < 0 || i >= 0x80)
                    return 0;
                return m_values[i];
            }
        }
    }
    return 0;
}

int SAIL_PLAYER::ConsumeItem(char *name, int count)
{
    if (m_names)
    {
        for (int i = 0; i < 0x80 && m_names + i; ++i)
        {
            if (_strcmpi(name, m_names[i].name) == 0)
            {
                if (i < 0 || i >= 0x80)
                    return 0;
                int value = m_values[i];
                if (value >= count)
                {
                    m_values[i] = value - count;
                    return count;
                }
                m_values[i] = 0;
                return value;
            }
        }
    }
    return 0;
}

// ---------------------------------------------------------------------------
// SAIL_BASE
// ---------------------------------------------------------------------------

SAIL_BASE::SAIL_BASE()
{
    memset(m_matrix, 0, sizeof(m_matrix));
    m_104[0] = 0;
    m_104[1] = 0;
    m_104[2] = 0;
    memset(m_value, 0, sizeof(m_value));
    m_18 = 1;
    m_10 = (void *)-1;
}

dword SAIL_BASE::Init(void *api)
{
    (void)api;
    m_0C = 0x10;
    return 1;
}

dword SAIL_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword SAIL_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

dword SAIL_BASE::ProcessMessage(MESSAGE *message)
{
    (void)message;
    return 0;
}

dword SAIL_BASE::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

dword SAIL_BASE::Set6(float v0, float v1, float v2, float v3, float v4, float v5)
{
    m_value[0] = v0;
    m_value[1] = v1;
    m_value[2] = v2;
    m_value[3] = v3;
    m_value[4] = v4;
    m_value[5] = v5;
    return 1;
}

// ---------------------------------------------------------------------------
// SAIL lifecycle
// ---------------------------------------------------------------------------

SAIL::SAIL()
{
    m_1B4 = -1;
    m_1AC = -1;
    m_1C4 = 1.0f;
    m_1C8 = 0.0;
    m_1D0 = 0.0;
    m_api = 0;
    m_service2 = 0;
    m_service3 = 0;
    m_coordinator = 0;
    m_cloth = 0;
    m_1D8 = 0;
    m_1E4 = 0;
    m_18 = 0;
    m_sections = 0;
    m_1FC = 0;
    m_1DC = 0;
    m_1E0 = 20;
    m_1BC = 0.0625f;
    m_1C0 = 1.06666672f;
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
        for (int i = 0; i < m_sectionCount; ++i)
        {
            if (m_sections[i].m_verts)
                operator delete(m_sections[i].m_verts);
            if (m_sections[i].m_faces)
                operator delete(m_sections[i].m_faces);
        }
    }
    operator delete(m_sections);
}

dword SAIL::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;
    m_service2 = (SAIL_SERVICE *)m_api->v59(m_api->v50(), 2);
    if (!m_service2)
        return 0;
    m_service3 = (SAIL_SERVICE *)m_api->v59(m_api->v50(), 3);
    if (!m_service3)
        return 0;
    dword id = m_api->v42(g_coordinator, g_coordinatorInit);
    if ((int)id >= 0)
        m_coordinator = (SAIL_COORDINATOR *)m_api->v40(id);
    VAPI_DISPATCH_OBJECT *dispatch = (VAPI_DISPATCH_OBJECT *)m_api->v60((dword)-1);
    m_timeObj = (SAIL_TIME_OBJECT *)VAPI_EVENT_OF(dispatch)(dispatch, 0xBC5, 0, (dword)-1, 0);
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
    int material;
    memcpy(FileName, g_resourceDesc, 15);
    memset(&FileName[15], 0, 0xF0);
    strcat(FileName, name);
    ifstream f(FileName, 0xA0, filebuf::openprot);
    if (!f)
        return 0;

    while (f.peek() != -1)
    {
        f.read((char *)&m_desc, 0x40);
        if (m_desc.m_key == (dword)key)
        {
            if (m_desc.m_sectionCount > 0)
            {
                m_sectionCount = m_desc.m_sectionCount;
                m_sections = (SAIL_SECTION *)operator new(28 * m_desc.m_sectionCount);
                if (!m_sections)
                    return 0;
                memset(m_sections, 0, 28 * m_sectionCount);
                for (int s = 0; s < m_desc.m_sectionCount; ++s)
                {
                    f.read((char *)&secRec, 0x28);
                    m_sections[s].m_14 = 0;
                    m_sections[s].m_18 = -1;
                    m_sections[s].m_00 = 0;
                    m_sections[s].m_vertCount = secRec.m_vertCount;
                    m_sections[s].m_faceCount = secRec.m_faceCount;
                    m_sections[s].m_verts = new SAIL_DESC_VERTEX[secRec.m_vertCount];
                    m_sections[s].m_faces = new SAIL_DESC_FACE[secRec.m_faceCount];
                    if (!m_sections[s].m_verts || !m_sections[s].m_faces)
                    {
                        for (int k = 0; k < m_sectionCount; ++k)
                        {
                            if (m_sections[k].m_verts)
                                operator delete(m_sections[k].m_verts);
                            if (m_sections[k].m_faces)
                                operator delete(m_sections[k].m_faces);
                        }
                        operator delete(m_sections);
                        return 0;
                    }
                    material = (int)m_service2->s06(secRec.m_name);
                    for (int v = 0; v < secRec.m_vertCount; ++v)
                    {
                        f.read((char *)&vertRec, 0x1C);
                        ((SAIL_DESC_VERTEX *)m_sections[s].m_verts)[v].m_00 = vertRec.m_00;
                        ((SAIL_DESC_VERTEX *)m_sections[s].m_verts)[v].m_04 = vertRec.m_04;
                        ((SAIL_DESC_VERTEX *)m_sections[s].m_verts)[v].m_08 = vertRec.m_08;
                        ((SAIL_DESC_VERTEX *)m_sections[s].m_verts)[v].m_0C = vertRec.m_0C;
                        ((SAIL_DESC_VERTEX *)m_sections[s].m_verts)[v].m_10 = vertRec.m_10;
                        ((SAIL_DESC_VERTEX *)m_sections[s].m_verts)[v].m_14 = vertRec.m_14;
                        ((SAIL_DESC_VERTEX *)m_sections[s].m_verts)[v].m_20 = vertRec.m_20;
                        ((SAIL_DESC_VERTEX *)m_sections[s].m_verts)[v].m_24 = 0;
                    }
                    for (int t = 0; t < secRec.m_faceCount; ++t)
                    {
                        f.read((char *)&faceRec, 0x20);
                        ((SAIL_DESC_FACE *)m_sections[s].m_faces)[t].m_i0 = faceRec.m_i0;
                        ((SAIL_DESC_FACE *)m_sections[s].m_faces)[t].m_i1 = faceRec.m_i1;
                        ((SAIL_DESC_FACE *)m_sections[s].m_faces)[t].m_i2 = faceRec.m_i2;
                        ((SAIL_DESC_FACE *)m_sections[s].m_faces)[t].m_tex = (dword)material;
                        ((SAIL_DESC_VERTEX *)m_sections[s].m_verts)[faceRec.m_i0].m_18 = faceRec.m_uv[0];
                        ((SAIL_DESC_VERTEX *)m_sections[s].m_verts)[faceRec.m_i0].m_18 = faceRec.m_uv[1];
                        ((SAIL_DESC_VERTEX *)m_sections[s].m_verts)[faceRec.m_i1].m_18 = faceRec.m_uv[2];
                        ((SAIL_DESC_VERTEX *)m_sections[s].m_verts)[faceRec.m_i1].m_18 = faceRec.m_uv[3];
                        ((SAIL_DESC_VERTEX *)m_sections[s].m_verts)[faceRec.m_i2].m_18 = faceRec.m_uv[4];
                        ((SAIL_DESC_VERTEX *)m_sections[s].m_verts)[faceRec.m_i2].m_18 = faceRec.m_uv[5];
                    }
                }
            }
            return 1;
        }
        if (m_desc.m_sectionCount > 0)
        {
            for (int i = 0; i < m_desc.m_sectionCount; ++i)
            {
                f.read((char *)&secRec, 0x28);
                f.seekg(32 * secRec.m_faceCount + 28 * secRec.m_vertCount, ios::cur);
            }
        }
    }
    return 0;
}

SAIL_CLOTH *SAIL::CreateCloth(char a2, char a3)
{
    switch (m_desc.m_type)
    {
        case 0:
        case 1:
        case 2:
        case 4:
            if (!a2)
                return 0;
            return new SAIL_MESH_LOD0(&m_desc, (int)m_198, (int)m_19C, a3);
        case 3:
            if (!a2)
                return 0;
            return new SAIL_MESH_LOD1_LOW(&m_desc, (int)m_198, (int)m_19C, a3);
        default:
            return 0;
    }
}

void SAIL::ReleaseCloth()
{
    SAIL_PLAYER *player = m_player;
    if (!player)
    {
        m_1FC = 1;
    }
    else
    {
        float value = 0.0f;
        if (m_cloth && !m_1FC)
        {
            dword mask = m_cloth->m_mask;
            unsigned int zeros = 0;
            int count = 32;
            do
            {
                zeros += (~mask) & 1;
                mask >>= 1;
            } while (--count);
            value = ((float)zeros * 0.03125f - m_1BC) * m_1C0;
            if (value < 0.0f)
                value = 0.0f;
        }
        float rest = player->m_7F4 - value;
        player->m_7F4 = rest;
        if (rest < 0.0f)
            player->m_7F4 = 0.0f;
        player->m_7F8 = player->m_7F4 / (float)player->m_7F0;
        m_1FC = 1;
        player->m_7FC[m_1B8] = m_cloth->m_mask;
    }
}

float SAIL::BlockRandom(int index)
{
    float before;
    if (m_cloth && !m_1FC)
    {
        dword mask = m_cloth->m_mask;
        unsigned int zeros = 0;
        int count = 32;
        do
        {
            zeros += (~mask) & 1;
            mask >>= 1;
        } while (--count);
        before = ((float)zeros * 0.03125f - m_1BC) * m_1C0;
        if (before < 0.0f)
            before = 0.0f;
    }
    else
    {
        before = 0.0f;
    }
    m_cloth->Block(index);
    float after;
    if (m_cloth && !m_1FC)
    {
        dword mask = m_cloth->m_mask;
        unsigned int zeros = 0;
        int count = 32;
        do
        {
            zeros += (~mask) & 1;
            mask >>= 1;
        } while (--count);
        after = ((float)zeros * 0.03125f - m_1BC) * m_1C0;
        if (after < 0.0f)
            after = 0.0f;
    }
    else
    {
        after = 0.0f;
    }
    if (m_player)
    {
        m_player->m_7F4 -= (float)fabs(before - after);
        if (m_player->m_7F4 < 0.0f)
            m_player->m_7F4 = 0.0f;
        m_player->m_7F8 = m_player->m_7F4 / (float)m_player->m_7F0;
        m_player->m_7FC[m_1B8] = m_cloth->m_mask;
    }
    return after;
}

// ---------------------------------------------------------------------------
// SAIL::ProcessMessage
// ---------------------------------------------------------------------------

dword SAIL::ProcessMessage(MESSAGE *message)
{
    MESSAGE_HEAD head = message->head;
    SAIL_PAYLOAD *payload = (SAIL_PAYLOAD *)&message->reserved;
    switch (head.type)
    {
        case 14:
        {
            SAIL_PAYLOAD14 *msg = &payload->m14;
            m_198 = msg->m198;
            m_19C = msg->m19c;
            byte arg1 = ((msg->flags & 1) == 0) ? 1 : 0;
            byte arg2 = ((msg->flags & 2) != 0) ? 1 : 0;
            m_1B8 = msg->m1b8;
            if (!LoadResource(msg->m_name, msg->m_key))
                return 0;
            m_cloth = CreateCloth((char)arg1, (char)arg2);
            if (!m_cloth)
                return 0;
            if (m_desc.m_type == 4)
                m_cloth->SetFlagA(0);
            SAIL_PLAYER *obj = m_player;
            if (obj)
            {
                int idx = m_1B8;
                if (idx < 16)
                {
                    dword mask = obj->m_7FC[idx];
                    unsigned int i = 0;
                    do
                    {
                        if (mask & 1)
                            m_cloth->Block(i);
                        ++i;
                        mask >>= 1;
                    } while (i < 0x20);
                    if (obj->m_7F4 < 0.0f)
                        obj->m_7F4 = 0.0f;
                    float v;
                    if (m_cloth && !m_1FC)
                    {
                        dword m = m_cloth->m_mask;
                        unsigned int zeros = 0;
                        int count = 32;
                        do
                        {
                            zeros += (~m) & 1;
                            m >>= 1;
                        } while (--count);
                        v = ((float)zeros * 0.03125f - m_1BC) * m_1C0;
                        if (v < 0.0f)
                            v = 0.0f;
                    }
                    else
                    {
                        v = 0.0f;
                    }
                    float total = obj->m_7F4 + v;
                    obj->m_7F4 = total;
                    obj->m_7F8 = total / (float)obj->m_7F0;
                }
            }
            float dz = m_desc.m_c[2] - m_desc.m_a[2];
            float dy = m_desc.m_c[1] - m_desc.m_a[1];
            float dx = m_desc.m_c[0] - m_desc.m_a[0];
            m_110 = 0.0f;
            m_114 = 0.0f;
            m_118 = 0.0f;
            m_128 = 0.0f;
            m_12C = 0.0f;
            m_130 = 0.0f;
            float len = (float)sqrt(dz * dz + dy * dy + dx * dx) * 3.2f;
            m_134 = len;
            float size = len + len;
            m_11C = size;
            m_120 = size;
            m_124 = size;
            m_1B0 = (float)m_cloth->GetAngle();
            m_0C = 0x59;
            m_10 = (void *)&m_cloth->m_active;
            unsigned int i;
            for (i = 0; i < 16; ++i)
            {
                if (m_matrix[i] != 0.0f)
                    break;
            }
            if (i >= 16)
                m_service2->s37(m_04);
            m_1C8 = 0.0;
            return 1;
        }
        case 21:
        {
            if (!m_cloth)
                return 1;
            int sub = payload->m21.sub;
            if (sub > 0x2000)
                return 1;
            if (sub == 0x2000)
            {
                SAIL_PAYLOAD21_2000 *msg = &payload->m2000;
                m_19C = msg->a;
                m_198 = msg->b;
                m_cloth->ChangeColors((int)m_198, (int)m_19C);
                return 1;
            }
            switch (sub)
            {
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
                    SAIL_PAYLOAD21_4102 *msg = &payload->m4102;
                    float v = msg->value;
                    if (m_cloth->GetFlagB())
                        v = v * 0.1f;
                    float t = m_1C4 - ((float)rand() * 2.44148086e-05f + 0.5f) * v * 0.5f;
                    m_1C4 = t;
                    if (t > 0.0f)
                        return 1;
                    float data[3];
                    data[0] = m_matrix[12];
                    data[1] = m_matrix[13];
                    data[2] = m_matrix[14];
                    m_service3->s01(g_sailInit, data, 0);
                    while (true)
                    {
                        m_1C4 += 1.0f;
                        if (BlockRandom(rand() & 0x1F) <= 0.0f && !m_1FC)
                            break;
                        if (m_1C4 >= 0.1f)
                            return 1;
                    }
                    ReleaseCloth();
                    m_1C4 = 0.0f;
                    return 1;
                }
                case 4101:
                {
                    SAIL_PAYLOAD21_4101 *msg = &payload->m4101;
                    if (msg->magic != 8)
                        return 1;
                    memcpy(&m_1D0, &msg->a, 8);
                    return 1;
                }
                case 4103:
                    m_cloth->Advance(60000);
                    return 1;
                default:
                    return 1;
            }
        }
        case 25:
        {
            if (m_cloth)
            {
                SAIL_PAYLOAD25 *msg = &payload->m25;
                float data[3];
                data[0] = msg->vec[0];
                data[1] = msg->vec[1];
                data[2] = msg->vec[2];
                int idx = msg->idx;
                float scale = msg->scale * 0.125f;
                switch (msg->key)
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
                m_1C4 = m_1C4 - scale * 4.0f;
                m_service3->s01(g_sail, data, 0);
                if (m_1C4 <= 0.0f)
                {
                    while (true)
                    {
                        m_1C4 += 1.0f;
                        if (BlockRandom(idx) <= 0.0f && !m_1FC)
                            break;
                        idx = rand() & 0x1F;
                        if (m_1C4 >= 0.1f)
                            return 1;
                    }
                    ReleaseCloth();
                    m_1C4 = 0.0f;
                    return 1;
                }
            }
            return 1;
        }
        default:
            return 1;
    }
}

// ---------------------------------------------------------------------------
// SAIL::f4
// ---------------------------------------------------------------------------

dword SAIL::f4(dword a2, dword a3)
{
    int v4 = (int)m_api->v73(a3);
    if (m_cloth)
    {
        if (m_1E4 > 0x509)
        {
            m_1E4 = 0;
            m_cloth->RandomWind();
        }
        if (!v4)
        {
            if (m_1DC > 0x64)
                m_1DC = 0;
            if (m_1DC == 0)
            {
                SAIL_TARGET *t = (SAIL_TARGET *)m_api->v75(0);
                float dx = t->m_18 - m_matrix[12];
                float dz = t->m_20 - m_matrix[14];
                float dist = (dx * dx + dz * dz) * t->m_54 / t->m_44;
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
            if (!m_cloth->GetFlagB())
                m_cloth->UpdateLevel(0);
            else
                m_cloth->UpdateLevel(2);
        }
        if (m_1FD && m_matrix[13] > -0.2f)
            m_cloth->Advance((int)a2);
        if (m_matrix[13] < -0.2f && (rand() & 0xF) == 0)
            BlockRandom(rand() & 0x1F);
        m_1FD = 0;
        m_10 = (void *)&m_cloth->m_next;
    }
    m_service2->s27(0x16, 1);
    m_service2->s27(0x1C, 1);
    if (m_cloth)
        m_service2->s26(m_04);
    if (m_sections)
    {
        if (!m_cloth)
            m_0C |= 0x40;
        for (int i = 0; i < m_sectionCount; ++i)
        {
            m_10 = (void *)&m_sections[i];
            m_service2->s26(m_04);
        }
        if (!m_cloth)
            m_0C &= ~0x40;
    }
    if (m_cloth)
        m_10 = (void *)&m_cloth->m_active;
    m_service2->s27(0x16, 3);
    return 1;
}

// ---------------------------------------------------------------------------
// SAIL::Realize
// ---------------------------------------------------------------------------

dword SAIL::Realize(dword delta)
{
    m_1DC += delta;
    m_1E4 += delta;
    m_1FD = 1;
    if (m_1FC)
    {
        if (m_cloth && m_cloth->GetFlagB())
            ReleaseCloth();
    }
    if (m_coordinator && m_cloth)
    {
        if (m_coordinator->GetFloat(6) > 1.4f && !m_cloth->GetFlagB())
        {
            float f = m_coordinator->GetFloat(6);
            float v = m_1C4 - (float)rand() * f * (float)delta * 3.05185099e-10f;
            m_1C4 = v;
            if (v < 0.1f)
            {
                m_1C4 = v + 1.0f;
                if (BlockRandom(rand() & 0x1F) <= 0.0f && !m_1FC)
                {
                    ReleaseCloth();
                    m_1C4 = 0.0f;
                }
            }
        }
        if (m_player)
        {
            float f = (float)m_player->GetStat(0) * 0.111111112f + 0.4f;
            if (f > 2.0f)
                f = 2.0f;
            m_cloth->m_scale = f;
            if (m_timeObj)
            {
                if (m_1D0 == 0.0)
                {
                    unsigned int a = m_timeObj->m_00E8;
                    unsigned int b = m_timeObj->m_00EC;
                    unsigned int c = m_timeObj->m_00F0;
                    unsigned int d = m_timeObj->m_00F4;
                    unsigned int e = m_timeObj->m_00F8;
                    m_1D0 = (((double)a * 0.016666666666666666 + (double)b) * 0.041666666666666664 + (double)c)
                                * 0.03225806451612903
                            + (double)d;
                    m_1D0 = m_1D0 * 0.083333333333333329 + (double)e;
                }
                else
                {
                    unsigned int a = m_timeObj->m_00E8;
                    unsigned int b = m_timeObj->m_00EC;
                    unsigned int c = m_timeObj->m_00F0;
                    unsigned int d = m_timeObj->m_00F4;
                    unsigned int e = m_timeObj->m_00F8;
                    double date = (((double)a * 0.016666666666666666 + (double)b) * 0.041666666666666664 + (double)c)
                                      * 0.03225806451612903
                                  + (double)d;
                    date = date * 0.083333333333333329 + (double)e;
                    double diff = date - m_1D0;
                    if (diff > 0.0)
                    {
                        double v66 = diff * 372.0;
                        v66 = v66 * 0.1;
                        float fs = m_player->m_530 * 3.33333325f;
                        if (fs > 1.0f)
                            fs = 1.0f;
                        float v20 = (float)m_player->GetStat(1) * fs * 0.666666687f;
                        if (v20 > 6.0f)
                            v20 = 6.0f;
                        else if (v20 < 0.0f)
                            v20 = 0.0f;
                        m_1C8 += (double)v20 * v66 * 32.0;
                    }
                    m_1D0 = date;
                }
                if (m_1C8 >= 1.0)
                {
                    for (;;)
                    {
                        if (m_cloth->m_mask == 0)
                        {
                            m_1C8 = 0.0;
                            break;
                        }
                        if (m_player->FindItem(g_sailclothInit))
                        {
                            float before = 0.0f;
                            if (m_cloth && !m_1FC)
                            {
                                dword mask = m_cloth->m_mask;
                                unsigned int zeros = 0;
                                int count = 32;
                                do
                                {
                                    zeros += (~mask) & 1;
                                    mask >>= 1;
                                } while (--count);
                                float v = ((float)zeros * 0.03125f - m_1BC) * m_1C0;
                                if (v >= 0.0f)
                                    before = v;
                            }
                            m_cloth->Release();
                            float after = 0.0f;
                            if (m_cloth && !m_1FC)
                            {
                                dword mask = m_cloth->m_mask;
                                unsigned int zeros = 0;
                                int count = 32;
                                do
                                {
                                    zeros += (~mask) & 1;
                                    mask >>= 1;
                                } while (--count);
                                float v = ((float)zeros * 0.03125f - m_1BC) * m_1C0;
                                if (v >= 0.0f)
                                    after = v;
                            }
                            m_player->m_7F4 += after - before;
                            m_player->m_7F8 = m_player->m_7F4 / (float)m_player->m_7F0;
                            m_player->m_7FC[m_1B8] = m_cloth->m_mask;
                            m_player->ConsumeItem(g_sailcloth, 1);
                        }
                        m_1C8 -= 1.0;
                        if (m_1C8 < 1.0)
                            break;
                    }
                }
            }
        }
    }
    float v68 = 0.0f;
    int handle = m_1B4;
    if (handle < 0)
    {
        m_1B4 = (int)m_api->v86(m_04);
    }
    else
    {
        SAIL_TARGET *obj = (SAIL_TARGET *)m_api->v40(handle);
        if (obj)
        {
            v68 = m_coordinator->GetFloat(1) - obj->m_108;
            if (m_cloth->GetFlagA())
            {
                float a = (v68 + m_1B0) * 0.159154937f;
                float b = (a - (float)(int)a) * 6.28318548f;
                if (b < -3.14159274f)
                    b += 6.28318548f;
                if (b > 3.14159274f)
                    b -= 6.28318548f;
                float diff = b - m_value[4];
                m_value[4] = diff * m_cloth->m_scale * delta * 9.99999975e-05f + m_value[4];
                if (m_value[4] > 0.5f)
                    m_value[4] = 0.5f;
                if (m_value[4] < -0.5f)
                    m_value[4] = -0.5f;
            }
        }
    }
    float f0 = m_coordinator->GetFloat(0);
    m_cloth->UpdateWind(v68, f0);
    int v48 = m_coordinator->GetInt(1);
    if (v48 != m_1AC || m_1E0 != 0)
    {
        if (m_1E0 > 0)
            m_1E0--;
        m_1AC = v48;
        float vb[3];
        float va[3];
        m_coordinator->GetVector(2, vb);
        m_coordinator->GetVector(0, va);
        vb[1] *= 0.5f;
        vb[2] *= 0.5f;
        va[0] *= 0.5f;
        va[1] *= 0.5f;
        va[2] *= 0.5f;
        vb[0] = va[0] + vb[0] * 0.5f;
        vb[1] = va[1] + vb[1];
        vb[2] = va[2] + vb[2];
        m_coordinator->GetVector(1, va);
        float v52 = m_coordinator->GetFloat(2);
        float v69 = (vb[2] * 0.2f + vb[1] * 0.5f + vb[0] * 0.3f) * 0.1f;
        vb[0] = vb[0] * v52;
        vb[1] = vb[1] * v52;
        vb[0] += v69;
        vb[1] += v69;
        vb[2] = v52 * vb[2] + v69;
        if (vb[0] > 1.0f)
            vb[0] = 1.0f;
        if (vb[1] > 1.0f)
            vb[1] = 1.0f;
        if (vb[2] > 1.0f)
            vb[2] = 1.0f;
        dword color =
            ((dword)(int)(vb[0] * 255.0f) << 16) | ((dword)(int)(vb[1] * 255.0f) << 8) | (dword)(int)(vb[2] * 255.0f);
        if (m_sections)
        {
            for (int s = 0; s < m_sectionCount; ++s)
            {
                SAIL_SECTION *sec = &m_sections[s];
                SAIL_DESC_VERTEX *verts = (SAIL_DESC_VERTEX *)sec->m_verts;
                for (int i = 0; i < sec->m_vertCount; ++i)
                    verts[i].m_20 = color;
            }
        }
        m_cloth->ApplyColors(vb, va);
    }
    return 1;
}
