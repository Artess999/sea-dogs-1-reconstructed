#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "WATER_TRAIL.h"

struct TRAIL_MESSAGE_D
{
    MESSAGE_HEAD head;          // +0x00 .. +0x0F
    dword selector;             // +0x10
    float value;                // +0x14
};

struct TRAIL_MESSAGE_E
{
    MESSAGE_HEAD head;          // +0x00 .. +0x0F
    float f_10;                 // +0x10
    float f_14;                 // +0x14
    float f_18;                 // +0x18
    float f_1C;                 // +0x1C
    float f_20;                 // +0x20
    float f_24;                 // +0x24
};

dword WATER_TRAIL::Init(void * _API)
{
    m_api = (WATER_TRAIL_API *)_API;
    if (!m_api)
        return 0;

    m_service2 = (SERVICE *)m_api->v59(m_api->v50(2));
    if (!m_service2)
        return 0;

    dword coordId = m_api->v42(g_coordinatorClass, g_coordinatorType);
    if ((int)coordId >= 0)
        m_service3 = (WATER_TRAIL_COORDINATOR *)m_api->v40(coordId);

    m_flags = 1;
    dword seaId = m_api->v42(g_seaName, 0);
    void * seaObject = (void *)m_api->v40(seaId);
    g_seaObject = (TRAIL_SEA *)seaObject;
    g_sea = (TRAIL_SEA *)seaObject;
    m_134 = 1.0f;

    float v = (float)rand() * 6.1037021e-8f + 0.001f;
    for (int i = 0; i < 32; ++i)
        m_particles[i].m_3C = v;
    return 1;
}

dword WATER_TRAIL::ProcessMessage(MESSAGE * message)
{
    MESSAGE_HEAD head = message->head;
    switch (head.type)
    {
    case 0x0D:
    {
        if (!m_4CA4 || head.id != 0x18)
            break;
        TRAIL_MESSAGE_D * msg = (TRAIL_MESSAGE_D *)message;
        if (msg->selector == 0)
        {
            m_4CC4 = msg->value;
            m_core.SetField34(msg->value);
            return 0;
        }
        m_4CC8 = msg->value;
        m_core.SetField28(msg->value);
        break;
    }
    case 0x0E:
    {
        if (m_4CA4 || head.id != 0x28)
            break;
        TRAIL_MESSAGE_E * msg = (TRAIL_MESSAGE_E *)message;
        m_4CAC = msg->f_14;
        m_4CA8 = 0.0f;
        m_4CB0 = msg->f_18;
        m_4CB4 = 0.0f;
        m_4CB8 = msg->f_20;
        m_4CBC = msg->f_24;
        m_4CA4 = 1;
        if (msg->f_10 > 0.0f && msg->f_1C > 0.0f
            && msg->f_10 < 1.5f && msg->f_1C < 100.0f)
        {
            m_core.SetField34(msg->f_10);
            m_core.SetField28(msg->f_1C);
            m_4CC4 = msg->f_10;
            m_4CC8 = msg->f_1C;
        }
        break;
    }
    case 0x1F:
        ResetTrail();
        break;
    }
    return 0;
}

dword WATER_TRAIL::f4(dword a, dword b)
{
    (void)a;
    if (!m_4C84)
        return 0;
    if (m_4C84->flags & 0x1000)
        return 0;

    dword viewId = m_api->v73(b);
    TRAIL_VIEW * cam = (TRAIL_VIEW *)m_api->v75(viewId);
    float dz = cam->z - m_value[2];
    float dx = cam->x - m_value[0];
    float v19 = (dx * dx + dz * dz) * cam->i54 / cam->f44;
    if (!(v19 < 80000.0f))
        return 0;

    float color[3];
    color[0] = 255.0f;
    color[1] = 255.0f;
    color[2] = 255.0f;
    if (m_service3)
    {
        (void)m_service3->GetValue(3);
        m_service3->SetValue(0);
        m_service3->GetColor(2, color);
        float f = m_service3->GetValue(2) * 255.0f;
        color[0] = f * color[0];
        color[1] = f * color[1];
        color[2] = f * color[2];
        color[0] += 10.0f;
        color[1] += 10.0f;
        color[2] += 10.0f;
        if (color[0] > 255.0f)
            color[0] = 255.0f;
        if (color[1] > 255.0f)
            color[1] = 255.0f;
        if (color[2] > 255.0f)
            color[2] = 255.0f;
    }

    float alpha = 1.0f - v19 * 0.0000125f;
    m_service2->v27(22, 1);
    m_service2->v27(19, 2);
    m_service2->v27(20, 2);
    m_service2->v27(27, 1);
    m_service2->v27(14, 0);
    float scale = m_4C80->speed * 10.0f;
    if (scale > 1.0f)
        scale = 1.0f;
    m_particles[0].Render(m_service2, alpha, color);
    if (m_4CA4)
        m_core.Render(m_service2, scale * alpha, color);
    m_service2->v27(14, 1);
    m_service2->v27(27, 0);
    m_service2->v27(22, 3);
    return 0;
}

dword WATER_TRAIL::Realize(dword delta)
{
    if (!m_4C80)
    {
        if (m_20 != 0xFFFFFFFF)
        {
            m_4C84 = (TRAIL_WORLD_ENTITY *)m_api->v40(m_20);
            m_4C80 = (TRAIL_WORLD_ENTITY *)m_api->v40(m_api->v86(m_20));
        }
        if (!m_4C80)
            return 0;

        m_4CA0 = m_4C80->f124 * 0.4f;
        m_4C98 = m_4C80->z;
        m_4C94 = m_4C80->x;
        m_4C88 = 0;
        m_4C9C = m_4C80->f124 * 0.2f + m_4C80->f118;
        float w = (m_4C80->f120 * 0.1f + m_4C80->f11C) * 2.0f;
        m_particles[0].m_28 = w;
        if (m_particles[0].m_28 > 1.1f)
            m_particles[0].m_28 = 1.1f;
        float a = m_4C80->f124 * 0.8f;
        m_particles[0].m_2C = a;
        if (m_particles[0].m_2C > 1.0f)
            m_particles[0].m_2C = 1.0f;
        m_particles[0].m_2C = (float)pow((double)m_particles[0].m_2C, 0.3f);
        m_core.m_4108 = m_4C84->f11C;
        ResetTrail();
    }
    else
    {
        UpdateTrail(delta);
    }
    return 0;
}

void WATER_TRAIL::ResetTrail()
{
    float speed = 30000.0f;
    TRAIL_WORLD_ENTITY * obj = m_4C80;
    float x = obj->x;
    float z = obj->z;
    float sinA = (float)sin(obj->angle);
    float cosA = (float)cos(obj->angle);
    float v = obj->speed * 30000.0f;
    m_4C94 = x - v * sinA * 0.001f;
    m_4C98 = z - v * cosA * 0.001f;
    int count = 301;
    do
    {
        obj = m_4C80;
        obj->x = x - speed * obj->speed * sinA * 0.001f;
        obj->z = z - speed * obj->speed * cosA * 0.001f;
        UpdateTrail(100);
        speed -= 100.0f;
        --count;
    }
    while (count);
    obj = m_4C80;
    obj->x = x;
    obj->z = z;
}

void WATER_TRAIL::UpdateTrail(dword delta)
{
    m_value[1] = 0.0f;
    byte valid = 1;
    m_particles[0].life = 1000000.0f;
    m_particles[0].age = 0;
    m_particles[0].m_38 = 0.0f;
    float sinA = (float)sin(m_4C80->angle);
    float cosA = (float)cos(m_4C80->angle);
    float newX = sinA * m_4C9C + m_4C80->x;
    float newZ = cosA * m_4C9C + m_4C80->z;
    m_value[0] = newX;
    m_value[2] = newZ;
    m_particles[0].x = newX;
    m_particles[0].z = newZ;
    m_particles[0].dirSin = sinA;
    m_particles[0].dirCos = cosA;
    float dx = newX - m_4C94;
    float dz = newZ - m_4C98;
    float distSqMinus = dx * dx + dz * dz - 0.01f;

    m_4C88 += delta;
    dword accum = m_4C88;
    if (m_4C84 && m_4C84->system
        && ((TRAIL_WORLD_SYSTEM *)m_4C84->system)->state == 0)
    {
        valid = 0;
    }
    else
    {
        bool spawn = false;
        if ((int)accum > (int)m_4C8C && distSqMinus > 0.01f)
        {
            spawn = true;
        }
        else
        {
            float threshold = m_4CA0 * m_4C80->speed * 5.0f;
            if (distSqMinus > threshold * threshold)
                spawn = true;
        }
        if (spawn)
        {
            float v37 = m_4C80->speed * 4.0f;
            if (v37 < 0.0f)
                v37 = 0.0f;
            else if (v37 > 1.0f)
                v37 = 1.0f;
            float v18 = (float)pow((double)v37, 0.2f) * m_particles[0].m_2C
                        * 20000.0f + 100.0f;
            dword thresholdInt = (dword)(int)v18;
            m_4C8C = thresholdInt;
            float v20 = v18 * 1.2f;
            float v41 = v20;
            if (v20 > 1000.0f)
                v41 = 1000.0f;
            TRAIL_PARTICLE * chosen = 0;
            for (int i = 1; i < 32; ++i)
            {
                TRAIL_PARTICLE * p = &m_particles[i];
                TRAIL_PARTICLE * prev = p->prev;
                if (!prev
                    || ((float)p->age >= p->life
                        && (float)prev->age >= prev->life))
                {
                    chosen = p;
                    break;
                }
            }
            if (!chosen)
            {
                chosen = m_particles[0].next;
                while (chosen && chosen->next)
                    chosen = chosen->next;
                if (chosen)
                {
                    TRAIL_PARTICLE * prev = chosen->prev;
                    if (prev)
                        prev->next = 0;
                    chosen->prev = 0;
                }
            }
            float lifeVal = (float)pow((double)v37, 0.005f)
                            * m_particles[0].m_2C * 15000.0f;
            chosen->life = lifeVal;
            if (lifeVal > 0.0f)
            {
                TRAIL_PARTICLE * oldHead = m_particles[0].next;
                if (oldHead)
                    oldHead->prev = chosen;
                chosen->next = oldHead;
                chosen->x = m_particles[0].x;
                chosen->z = m_particles[0].z;
                chosen->dirSin = m_particles[0].dirSin;
                chosen->dirCos = m_particles[0].dirCos;
                chosen->prev = &m_particles[0];
                m_particles[0].next = chosen;
                chosen->age = 0;
                chosen->m_40 = 0.0f;
                chosen->m_38 = (v37 * 0.6f + 0.4f) * m_particles[0].m_28 * 0.8f;
                chosen->m_44 = 1.0f / (v41 * m_particles[0].m_2C);
            }
            m_4C94 = newX;
            m_4C98 = newZ;
            m_4C88 = 0;
        }
    }

    m_particles[0].Update((int)delta);
    if (!m_4CA4)
        return;

    float A[3];
    float B[3];
    TRAIL_WORLD_ENTITY * mo = m_4C84;
    A[0] = mo->matrix[8] * m_4CB0 + mo->matrix[4] * m_4CAC
         + mo->matrix[0] * m_4CA8 + mo->matrix[12];
    A[1] = mo->matrix[1] * m_4CA8 + mo->matrix[9] * m_4CB0
         + mo->matrix[5] * m_4CAC + mo->matrix[13];
    A[2] = mo->matrix[6] * m_4CAC + mo->matrix[2] * m_4CA8
         + mo->matrix[10] * m_4CB0 + mo->matrix[14];
    B[0] = mo->matrix[4] * m_4CB8 + mo->matrix[8] * m_4CBC
         + mo->matrix[0] * m_4CB4 + mo->matrix[12];
    B[1] = mo->matrix[9] * m_4CBC + mo->matrix[5] * m_4CB8
         + mo->matrix[1] * m_4CB4 + mo->matrix[13];
    B[2] = mo->matrix[2] * m_4CB4 + mo->matrix[10] * m_4CBC
         + mo->matrix[6] * m_4CB8 + mo->matrix[14];
    float power;
    if (valid)
        power = m_4C80->speed;
    else
        power = 0.0f;
    m_core.Update(delta, A, B, sinA, cosA, power);
}

inline void * operator new(unsigned int, void * p)
{
    return p;
}

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    WATER_TRAIL * p = (WATER_TRAIL *)::operator new(sizeof(WATER_TRAIL));
    if (!p)
        return 0;
    return new (p) WATER_TRAIL;
}
