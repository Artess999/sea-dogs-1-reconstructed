#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "BALLISTIC.h"

static long g_textures[6] = { -1, -1, -1, -1, -1, -1 };

class BALLISTIC_RESOURCE
{
public:
    BALLISTIC_RESOURCE()
    {
        m_api = 0;
    }

    ~BALLISTIC_RESOURCE()
    {
        if (m_api && g_textures[4] >= 0)
            m_api->v08((dword)g_textures[4]);
        g_textures[4] = -1;
    }

    VAPI *m_api;
};

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new BALLISTIC;
}

static BALLISTIC_RESOURCE g_resource;

BALLISTIC::~BALLISTIC()
{
}

dword BALLISTIC::Init(void * api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->v59(m_api->v50(2));

    m_flags = 0x13;
    m_18 = 0;
    m_160 = -1;
    m_16C = 0;

    if (g_textures[0] == -1)
        g_textures[0] = (long)m_service->v06((char *)"cannonball.tf");
    if (g_textures[1] == -1)
        g_textures[1] = (long)m_service->v06((char *)"bl_plsm.tf");
    if (g_textures[2] == -1)
        g_textures[2] = (long)m_service->v06((char *)"shrapnel.tf");
    if (g_textures[3] == -1)
        g_textures[3] = (long)m_service->v06((char *)"bl_shrp.tf");
    if (g_textures[4] == -1)
    {
        g_textures[4] = (long)m_api->v06(1, (char *)"gantel.cff");
        g_resource.m_api = m_api;
    }
    if (g_textures[5] == -1)
        g_textures[5] = (long)m_service->v06((char *)"fire.tf");

    return 1;
}

dword BALLISTIC::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;

    if (head.type == 0x0E)
    {
        dword * values = (dword *)&message->reserved;
        m_34 = *values++;
        memcpy(m_value, values, 5 * sizeof(float));
        values += 5;

        float power = *(float *)values++;
        m_198 = *(float *)values;
        m_180 = 0.0f;

        long coordHandle = m_api->v42((char *)"coordinator",
                                      (char *)"coordinator");
        BALLISTIC_COORD * coord = 0;
        if (coordHandle >= 0)
            coord = (BALLISTIC_COORD *)m_api->v40(coordHandle);

        if (coord)
            m_184 = coord->GetFloat(5) * -0.5f;
        else
            m_184 = -4.9f;

        m_188 = m_value[0];
        m_18C = m_value[1];
        m_190 = m_value[2];
        m_178 = (float)cos(m_value[4]);
        m_17C = (float)sin(m_value[4]);
        m_170 = (float)cos(m_value[3]);
        m_174 = (float)sin(m_value[3]);

        BALLISTIC_ENTITY * entity =
            (BALLISTIC_ENTITY *)m_api->v40(head.command);
        m_50 = 0;
        if (entity)
        {
            BALLISTIC_SHIP * ship = entity->m_50;
            m_50 = ship;
            if (ship)
            {
                switch (ship->m_534)
                {
                case 0x6E6E6143:
                    m_16C = 0;
                    break;
                case 0x70617247:
                    m_16C = 1;
                    break;
                case 0x70696E4B:
                    m_16C = 2;
                    break;
                case 0x626D6F42:
                    m_16C = 3;
                    break;
                }

                if (ship->m_1C4 == 1)
                {
                    if (coord)
                        m_2B4 = (byte)((coord->GetInt(13) >> 1) & 1);
                }

                if (coord)
                {
                    if (coord->GetInt(13) & 0x40)
                        m_198 = 0.0f;
                }
            }
        }

        float v24 = m_174 * m_170;
        float v37 = -m_184;
        float v38 = power * power;
        float term = v37 * m_18C;
        term = term * m_170;
        term = term * m_170;
        term = term * 4.0f;
        term = term / v38;
        m_194 = (float)((sqrt(term + v24 * v24) + v24) /
                        ((v37 + v37) / v38));

        m_170 = power * m_170;
        m_174 = power * m_174;

        switch (m_16C)
        {
        case 0:
            m_168 = 1;
            if (m_2B4)
            {
                m_164 = g_textures[1];
                m_2B4 = 1;
                m_198 *= 100.0f;
            }
            else
            {
                m_164 = g_textures[0];
            }
            m_handle = -1;
            break;
        case 1:
            m_16A = 1;
            if (m_2B4)
            {
                m_160 = g_textures[3];
                m_2B4 = 1;
                m_198 *= 100.0f;
            }
            else
            {
                m_160 = g_textures[2];
            }
            m_handle = -1;
            break;
        case 2:
            m_169 = 1;
            m_handle = g_textures[4];
            break;
        case 3:
            m_168 = 1;
            m_16B = 1;
            if (m_2B4)
            {
                m_198 *= 100.0f;
                m_164 = (long)m_service->v06((char *)"bl_plsm.tf");
                m_2B4 = 1;
            }
            else
            {
                m_164 = g_textures[0];
            }
            m_160 = g_textures[5];
            m_handle = -1;
            break;
        default:
            return 0;
        }

        if (m_handle != -1)
            m_134 = (float)m_service->v19(m_handle, m_11C, m_110);
        else
            m_134 = 0.4f;

        if (m_16B)
        {
            m_trail.Add(1000, m_value[0], m_value[1], m_value[2]);
            m_trail.Add(1000, m_value[0], m_value[1], m_value[2]);
        }

        m_18 = 1;
        return 1;
    }

    if (head.type == 0xBABA)
    {
        m_16C = message->reserved;
        return 1;
    }

    return 1;
}

dword BALLISTIC::Realize(dword delta)
{
    float dt = (float)delta * 0.0005f;
    m_180 += dt;
    m_value[3] += dt * 10.0f;
    m_value[4] += dt * 13.0f;
    m_value[5] += dt * 19.0f;

    float time = m_180;
    float v4 = time * m_170;
    if (v4 > m_194)
    {
        v4 = m_194;
        m_180 = v4 / m_170;
    }

    BALLISTIC_VEC3 oldPos;
    oldPos.x = m_value[0];
    oldPos.y = m_value[1];
    oldPos.z = m_value[2];

    BALLISTIC_VEC3 pos;
    pos.x = v4 * m_17C + m_188;
    float v8 = m_184 * m_180;
    float v9 = v8 + m_174;
    pos.y = v9 * m_180 + m_18C;
    pos.z = v4 * m_178 + m_190;

    dword hitId;
    dword hitFlag;
    dword hitParam;
    float out[3];
    dword info[2];
    info[0] = m_34;
    info[1] = 0xFFFFFFFF;

    float frac = m_service->v32((float *)&oldPos, (float *)&pos,
                                &hitId, &hitFlag, &hitParam, out, 0x1B, info);
    if (frac <= 1.0f)
    {
        BALLISTIC_ENTITY * hit = (BALLISTIC_ENTITY *)m_api->v40(hitId);
        if (hit && (*(byte *)((char *)hit + 0x0C) & 0x40))
            hitFlag = 0xFFFFFFFF;

        float dy = pos.y - oldPos.y;
        float dz = pos.z - oldPos.z;
        float sy = dy * frac;
        float sz = dz * frac;
        float colX = (pos.x - oldPos.x) * frac + oldPos.x;
        float colY = sy + oldPos.y;
        float colZ = sz + oldPos.z;

        float nx = oldPos.x - pos.x;
        float ny = oldPos.y - pos.y;
        float nz = oldPos.z - pos.z;
        float len = (float)sqrt(nz * nz + ny * ny + nx * nx);
        float normalX = nx / len;
        float normalY = ny / len;
        float normalZ = nz / len;
        out[0] = normalX;
        out[1] = normalY;
        out[2] = normalZ;

        dword result = (BALLISTIC_EVENT_OF(m_api, 0xB8))(
            m_api, 25, hitId, m_id, (char *)"l_fff_l_ff_fff_l_lf",
            hitFlag, (double)colX, (double)colY, (double)colZ,
            hitParam, 0.0, 0.0,
            (double)normalX, (double)normalY, (double)normalZ,
            m_16C, m_id, (double)m_198);
        if (!result)
        {
            m_handle = -1;
            (BALLISTIC_EVENT_OF(m_api, 0xB4))(m_api, 0x0C, 0, (word)m_id, 0);
            return 1;
        }
    }

    if (pos.y <= 0.001f)
    {
        m_18 = 0;
        (BALLISTIC_EVENT_OF(m_api, 0xB8))(m_api, 0x0E,
            m_api->v42((char *)"fountain", 0), 0, (char *)"ff",
            (double)pos.x, (double)pos.z);
        m_handle = -1;
        (BALLISTIC_EVENT_OF(m_api, 0xB4))(m_api, 0x0C, 0, (word)m_id, 0);
        return 1;
    }

    m_value[0] = pos.x;
    m_value[1] = pos.y;
    m_value[2] = pos.z;
    if (m_16B)
        m_trail.Add((int)delta, pos.x, pos.y, pos.z);
    return 1;
}

dword BALLISTIC::f4(dword a, dword b)
{
    (void)a;
    (void)b;

    if (m_168)
    {
        if (!m_2B4)
        {
            m_service->v27(0x0F, 1);
            m_service->v27(0x1B, 0);
        }
        else
        {
            m_service->v27(0x0F, 0);
            m_service->v27(0x1B, 1);
            m_service->v27(0x13, 2);
            m_service->v27(0x14, 4);
        }
        m_service->v27(0x0E, 0);
        m_service->v27(0x07, 1);
        m_service->v11(m_value[0], m_value[1], m_value[2], 0.015f, m_164,
                       1.0f, 1, 1, 0);
        m_service->v27(0x0F, 0);
        m_service->v27(0x1B, 0);
        m_service->v27(0x0E, 1);
        m_service->v27(0x07, 1);
    }

    if (m_169)
        m_service->v26(m_id);

    if (m_16B)
    {
        m_service->v27(0x0F, 0);
        m_service->v27(0x1B, 1);
        m_service->v27(0x13, 5);
        m_service->v27(0x14, 2);
        m_service->v27(0x0E, 0);
        m_service->v27(0x07, 1);

        float alpha = 0.028f;
        for (int i = 0; i < 4; ++i)
        {
            BALLISTIC_VEC3 * p = &m_trail.m_points[i];
            m_service->v11(p->x, p->y, p->z, alpha, m_160, 1.0f, 4, 4,
                           m_trail.m_frameParity + i + 5);
            alpha -= 0.0056000003f;
        }

        m_service->v27(0x1B, 0);
        m_service->v27(0x0E, 1);
        m_service->v27(0x07, 1);
    }

    if (m_16A)
    {
        if (!m_2B4)
        {
            m_service->v27(0x0F, 1);
            m_service->v27(0x1B, 0);
        }
        else
        {
            m_service->v27(0x0F, 0);
            m_service->v27(0x1B, 1);
            m_service->v27(0x13, 2);
            m_service->v27(0x14, 4);
        }
        m_service->v27(0x0E, 0);
        m_service->v27(0x07, 1);

        for (int i = 0; i < 4; ++i)
        {
            BALLISTIC_CLOUD_RECORD * r = &m_cloud.m_rec[i];
            m_service->v11(m_value[0] + r->pos[0],
                           m_value[1] + r->pos[1],
                           m_value[2] + r->pos[2],
                           0.03f, m_160, 1.0f, 1, 1, 0);
        }

        m_service->v27(0x0F, 0);
        m_service->v27(0x1B, 0);
        m_service->v27(0x0E, 1);
        m_service->v27(0x07, 1);
    }

    return 0;
}
