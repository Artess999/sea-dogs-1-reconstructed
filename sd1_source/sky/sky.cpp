#include <windows.h>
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

    m_service = (SERVICE *)((VAPI *)m_api)->v59(((VAPI *)m_api)->v50(2));
    if (!m_service)
        return 0;

    m_flags = 1;
    return 1;
}

SKY::SKY()
{
    m_8C = 0.5f;
    m_98 = 0.5f;
    m_handle = -1;
    m_84 = 0.0f;
    m_88 = 0.0f;
    m_9C = 0.002f;
    m_A0 = 0.0f;
    m_A4 = 1.0f;

    SKY_VEC3 light = { 0.0f, 0.0f, 1.0f };
    m_C0 = light.x;
    m_C4 = light.y;
    m_C8 = light.z;

    m_A8 = 0xFF;
    m_AC = 0;
    m_B0 = 0xFF;
    m_B4 = 0xFFFFFF;
    m_B8 = 0;
    m_BC = 0;
    m_CC = 0;
    m_D0 = 0;
    m_D4 = 0;
}

// Fill the shade/rendering part of one sky face vertex. The position and
// shade are computed in the unshifted dome space, then the camera translation
// is applied to x/z.
#define SKY_FACE_Y(vface) (*((volatile float *)&((vface).y)))

#define SKY_SET_SHADE(vface, ring, with_color)                             \
    do {                                                                     \
        tmpLen = (float)sqrt((vface).x * (vface).x +                         \
                             SKY_FACE_Y(vface) * SKY_FACE_Y(vface) +         \
                             (vface).z * (vface).z);                         \
        tmpDot = (vface).x * m_C0 + SKY_FACE_Y(vface) * m_C4 +               \
                 (vface).z * m_C8;                                           \
        tmpP = pow((1.0f / tmpLen * tmpDot + 1.0f) * 0.5f, m_A4);            \
        (vface).x += camPos.x;                                               \
        (vface).z += camPos.z;                                               \
        if (with_color)                                                      \
            (vface).color = (dword)m_B4;                                     \
        tmpElev = (int)(fabs(atan((ring) / SKY_FACE_Y(vface)) *              \
                              0.6366385484641095) *                          \
                         (float)(m_A8 - m_B0) + (float)m_B0);                \
        (vface).shade = ((dword)tmpElev << 24) |                             \
                    ((dword)(long)(tmpP * (float)m_CC) << 16) |              \
                    ((dword)(long)(tmpP * (float)m_D0) << 8) |               \
                    (dword)(long)(tmpP * (float)m_D4);                       \
    } while (0)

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
    float viewbuf[4];
    m_service->v28(0x17, (dword *)viewbuf);

    SKY_VEC3 camPos;
    SKY_VIEW * view = (SKY_VIEW *)((VAPI *)m_api)->v75(0);
    if (view)
    {
        camPos = view->pos;
        viewbuf[1] = view->dir.x;
        viewbuf[2] = view->dir.y;
        viewbuf[3] = view->dir.z;
    }

    float angle = -viewbuf[2];
    float ca = (float)cos(angle);
    float sa = (float)sin(angle);

    int row = 0;
    int cols = 8;
    int step = 0x10;
    int total = 0;
    float tmpLen;
    float tmpDot;
    double tmpP;
    int tmpElev;

    do
    {
        int j = 0;
        float half = (float)cols * 60.0f;
        total += step;

        float r0 = (float)row * 0.2f;
        r0 = r0 * r0 * 1100.0f - 200.0f;
        float r1 = (float)(row + 1) * 0.2f;
        r1 = r1 * r1 * 1100.0f - 200.0f;

        float s0 = r0 * sa;
        float c0 = r0 * ca;
        float y0 = 125.0f - r0 * 0.1f;
        float s1 = r1 * sa;
        float y1 = 125.0f - r1 * 0.1f;
        float c1 = r1 * ca;

        if (cols > 0)
        {
            do
            {
                float a0 = (float)j * 120.0f - half;
                float ax = a0 * ca;
                float az = a0 * sa;
                a0 = a0 + 120.0f;
                float bz = a0 * sa;
                a0 = a0 * ca;
                SKY_FACE face[3];

                face[0].y = y0;
                face[0].x = ax - s0;
                face[0].z = c0 + az;
                face[0].tw = face[0].x * m_9C + m_84;
                face[0].th = face[0].z * m_9C + m_84;
                SKY_SET_SHADE(face[0], r0, 1);

                face[1].y = y0;
                face[1].x = a0 - s0;
                face[1].z = c0 + bz;
                face[1].tw = face[1].x * m_9C + m_84;
                face[1].th = face[1].z * m_9C + m_84;
                SKY_SET_SHADE(face[1], r0, 1);

                face[2].y = y1;
                face[2].x = ax - s1;
                face[2].z = c1 + az;
                face[2].tw = face[2].x * m_9C + m_84;
                face[2].th = face[2].z * m_9C + m_84;
                SKY_SET_SHADE(face[2], r1, 1);

                m_service->v10((dword)m_handle, &face[0], 0);

                face[0].y = y1;
                face[0].x = a0 - s1;
                face[0].z = c1 + bz;
                face[0].tw = face[0].x * m_9C + m_84;
                face[0].th = face[0].z * m_9C + m_84;
                SKY_SET_SHADE(face[0], r1, 0);

                m_service->v10((dword)m_handle, &face[0], 0);

                ++j;
            } while (j < cols);
        }

        row++;
        cols += 2;
        step += 4;
    } while (step < 0x28);

    m_service->v27(0x0E, 1);
    m_service->v27(0x17, ((dword *)viewbuf)[0]);
    return 1;
}

dword SKY::Realize(dword delta)
{
    double t = (double)delta * m_A0 + m_84;
    long whole = (long)t;

    m_84 = (float)(t - (double)whole);
    return 1;
}

dword SKY::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;
    dword * values = (dword *)&message->reserved;

    if (head.type == 0x0E)
    {
        m_9C = *(float *)values++;
        m_A0 = *(float *)values++;

        dword v2 = *values++;
        dword v3 = *values++;
        m_AC = v3;
        m_B0 = v2 >> 24;
        m_CC = (v3 >> 16) & 0xFF;
        m_D4 = v3 & 0xFF;
        m_D0 = (v3 >> 8) & 0xFF;

        dword v4 = *values++;
        m_A8 = v4 >> 24;

        m_B4 = *values++;
        m_BC = ((long)m_B4 >> 24) & 1;
        m_B4 &= 0xFFFFFF;

        m_C0 = *(float *)values++;
        m_C4 = *(float *)values++;
        *((volatile float *)&m_C8) = *(float *)values++;
        m_A4 = *(float *)values++;

        float len = (float)sqrt(m_C0 * m_C0 + m_C4 * m_C4 + m_C8 * m_C8);
        float inv = 1.0f / len;

        m_C0 *= inv;
        m_C4 *= inv;
        *((volatile float *)&m_C8) =
            inv * *((volatile float *)&m_C8);
    }
    return 1;
}
