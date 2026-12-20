#include <windows.h>
#include "vec3.h"
#include <stdlib.h>
#include <math.h>
#include "sky.h"

// sky.dll: procedural sky dome (one translation unit).

__declspec(dllexport) Entity * CreateEntity()
{
    return new SKY;
}

dword SKY::Init(void * api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)((VAPI *)m_api)->v59(((VAPI *)m_api)->v50(), 2);
    if (!m_service)
        return 0;

    m_flags = 1;
    return 1;
}

SKY::SKY()
{
    m_84 = 0.0f;
    m_8C = 0.5f;
    m_98 = 0.5f;
    m_handle = -1;
    m_9C = 0.002f;
    m_A0 = 0.0f;
    m_A4 = 1.0f;

    VEC3 light = { 0.0f, 0.0f, 1.0f };
    m_light = light;

    m_88 = 0.0f;
    m_BC = 0;
    m_B8 = 0;
    m_B0 = 0xFF;
    m_AC = 0;
    m_CC = 0;
    m_D0 = 0;
    m_D4 = 0;
    m_A8 = 0xFF;
    m_B4 = 0xFFFFFF;
}

// Fill the shade/rendering part of one sky face vertex. The position and
// shade are computed in the unshifted dome space, then the camera translation
// is applied to x/z.
#define SKY_SET_SHADE(vface, ring)                                                                                     \
    {                                                                                                                  \
        double p = pow((1.0f / (float)sqrt((vface).z * (vface).z + (vface).y * (vface).y + (vface).x * (vface).x) *    \
                            ((vface).x * m_light.x + (vface).z * m_light.z + (vface).y * m_light.y) +                  \
                        1.0f) *                                                                                        \
                           0.5f,                                                                                       \
                       m_A4);                                                                                          \
        (vface).x += camPos.x;                                                                                         \
        (vface).z += camPos.z;                                                                                         \
        (vface).color = (dword)m_B4;                                                                                   \
        int alpha = (int)(fabs(atan((ring) / (vface).y) * 0.6366385484641095) * (float)(m_A8 - m_B0) + (float)m_B0);   \
        long pr = (long)(p * (float)m_CC);                                                                             \
        long pg = (long)(p * (float)m_D0);                                                                             \
        long pb = (long)(p * (float)m_D4);                                                                             \
        (vface).shade = ((dword)alpha << 24) | ((dword)pr << 16) | ((dword)pg << 8) | (dword)pb;                       \
    }

dword SKY::f4(dword a, dword b)
{
    (void)a;
    (void)b;

    if (m_BC)
    {
        if (!m_B8 && (rand() & 0x3F) == 0x3F)
            m_B8 = rand() & 0x1F;

        if (m_B8 > 0)
        {
            --m_B8;
            rand();
        }
    }

    m_service->v27(0x0E, 0);
    union SKY_VIEWBUF
    {
        float f[4];
        dword d[4];
    };
    SKY_VIEWBUF viewbuf;
    m_service->v28(0x17, viewbuf.d);

    VEC3 camPos;
    SKY_VIEW * view = (SKY_VIEW *)((VAPI *)m_api)->v75(0);
    if (view)
    {
        camPos.x = view->pos.x;
        camPos.y = view->pos.y;
        viewbuf.f[1] = view->dir.x;
        camPos.z = view->pos.z;
        viewbuf.f[2] = view->dir.y;
        viewbuf.f[3] = view->dir.z;
    }

    float angle = -viewbuf.f[2];
    float ca = (float)cos(angle);
    float sa = (float)sin(angle);

    int row = 0;
    int cols = 8;
    int step = 0x10;

    do
    {
        int j = 0;

        if (cols > 0)
        {
            float half = (float)cols * 60.0f;

            float r0 = (float)row * 0.2f;
            r0 = r0 * r0 * 1100.0f - 200.0f;

            float s0 = r0 * sa;
            float c0 = r0 * ca;
            float r1raw = (float)(row + 1) * 0.2f;
            r1raw = r1raw * r1raw * 1100.0f - 200.0f;
            float dr = r1raw - r0;
            float r1 = r0 + dr;
            float s1 = r1 * sa;
            float c1 = r1 * ca;

            do
            {
                float a0 = (float)j * 120.0f - half;
                float ax = a0 * ca;
                float az = a0 * sa;
                SKY_FACE face[3];

                face[0].y = 125.0f - r0 * 0.1f;
                face[0].x = ax - s0;
                face[0].z = c0 + az;
                face[0].tw = face[0].x * m_9C + m_84;
                face[0].th = face[0].z * m_9C + m_84;
                SKY_SET_SHADE(face[0], r0);

                float b0 = a0 + 120.0f;
                float bx = b0 * ca;
                float bz = b0 * sa;
                face[1].y = 125.0f - r0 * 0.1f;
                face[1].x = bx - s0;
                face[1].z = c0 + bz;
                face[1].tw = face[1].x * m_9C + m_84;
                face[1].th = face[1].z * m_9C + m_84;
                SKY_SET_SHADE(face[1], r0);

                face[2].y = 125.0f - r1 * 0.1f;
                face[2].x = ax - s1;
                face[2].z = c1 + az;
                face[2].tw = face[2].x * m_9C + m_84;
                face[2].th = face[2].z * m_9C + m_84;
                SKY_SET_SHADE(face[2], r1);

                m_service->v10((dword)m_handle, &face[0], 0);

                face[0].y = 125.0f - r1 * 0.1f;
                face[0].x = bx - s1;
                face[0].z = c1 + bz;
                face[0].tw = face[0].x * m_9C + m_84;
                face[0].th = face[0].z * m_9C + m_84;
                SKY_SET_SHADE(face[0], r1);

                m_service->v10((dword)m_handle, &face[0], 0);

                ++j;
            } while (j < cols);
        }

        step += 4;
        row++;
        cols += 2;
    } while (step < 0x28);

    m_service->v27(0x0E, 1);
    m_service->v27(0x17, viewbuf.d[0]);
    return 1;
}

dword SKY::Realize(dword delta)
{
    double t = (double)delta * m_A0 + m_84;
    long whole = (long)t;

    double fraction = t - (double)whole;
    m_84 = (float)fraction;
    return 1;
}

dword SKY::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;

    if (head.type == 0x0E)
    {
        SKY_MESSAGE_PAYLOAD * payload = (SKY_MESSAGE_PAYLOAD *)&message->reserved;
        m_9C = payload->m_9C;
        m_A0 = payload->m_A0;

        dword v3 = payload->v3;
        m_AC = v3;
        dword v2 = payload->v2;
        m_B0 = v2 >> 24;
        m_CC = (v3 >> 16) & 0xFF;
        m_D0 = (v3 >> 8) & 0xFF;
        m_D4 = v3 & 0xFF;

        dword v4 = payload->v4;
        m_A8 = v4 >> 24;

        dword color = payload->m_B4;
        m_B4 = color;
        m_BC = ((long)m_B4 >> 24) & 1;
        m_B4 = color & 0xFFFFFF;

        m_light.x = payload->light.x;
        m_light.y = payload->light.y;
        m_light.z = payload->light.z;
        m_A4 = payload->m_A4;

        float inv = 1.0f / (float)sqrt(m_light.x * m_light.x + m_light.y * m_light.y + m_light.z * m_light.z);

        m_light.x *= inv;
        m_light.y *= inv;
        m_light.z = inv * m_light.z;
    }
    return 1;
}
