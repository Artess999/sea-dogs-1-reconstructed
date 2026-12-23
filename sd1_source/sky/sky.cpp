#include <windows.h>
#include "cvector.h"
#include <stdlib.h>
#include <math.h>
#include "sky.h"
#include "message_cursor.h"

// sky.dll: procedural sky dome (one translation unit).

__declspec(dllexport) Entity *CreateEntity()
{
    return new SKY;
}

dword SKY::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)((VAPI *)m_api)->GetService(((VAPI *)m_api)->GetLayerId(), 2);
    if (!m_service)
        return 0;

    m_flags = 1;
    return 1;
}

SKY::SKY()
{
    m_phase = 0.0f;
    unk_8C = 0.5f;
    unk_98 = 0.5f;
    m_handle = -1;
    m_texelScale = 0.002f;
    m_phaseSpeed = 0.0f;
    m_exponent = 1.0f;

    CVECTOR initialLight(0.0f, 0.0f, 1.0f);
    m_light = initialLight;

    unk_88 = 0.0f;
    m_randomEnabled = 0;
    m_randomTimer = 0;
    m_rangeLow = 0xFF;
    m_colorPacked = 0;
    m_redScale = 0;
    m_greenScale = 0;
    m_blueScale = 0;
    m_rangeHigh = 0xFF;
    m_color = 0xFFFFFF;
}

// Fill the shade/rendering part of one sky face vertex. The position and
// shade are computed in the unshifted dome space, then the camera translation
// is applied to x/z.
#define SKY_SET_SHADE(faceVertex, radius)                                                                              \
    {                                                                                                                  \
        float dot = (faceVertex).x * m_light.x;                                                                        \
        dot += (faceVertex).z * m_light.z;                                                                             \
        dot += (faceVertex).y * m_light.y;                                                                             \
        float lightPower =                                                                                             \
            pow((1.0f                                                                                                  \
                     / (float)sqrt(((faceVertex).x * (faceVertex).x                                                    \
                                    + ((faceVertex).z * (faceVertex).z + (faceVertex).y * (faceVertex).y)))            \
                     * dot                                                                                             \
                 + 1.0f)                                                                                               \
                    * 0.5f,                                                                                            \
                m_exponent);                                                                                           \
        (faceVertex).x += camPos.x;                                                                                    \
        (faceVertex).z += camPos.z;                                                                                    \
        (faceVertex).color = (dword)m_color;                                                                           \
        float faceY = (faceVertex).y;                                                                                  \
        int alpha = (int)(fabs(atan((radius) / faceY) * 0.6366385484641095) * (float)(m_rangeHigh - m_rangeLow)        \
                          + (float)m_rangeLow);                                                                        \
        long red = (long)(lightPower * (float)m_redScale);                                                             \
        long green = (long)(lightPower * (float)m_greenScale);                                                         \
        long blue = (long)(lightPower * (float)m_blueScale);                                                           \
        (faceVertex).shade = ((dword)alpha << 24) | ((dword)red << 16) | ((dword)green << 8) | (dword)blue;            \
    }

long SKY::Realize(dword, long)
{

    if (m_randomEnabled)
    {
        if (!m_randomTimer && (rand() & 0x3F) == 0x3F)
            m_randomTimer = rand() & 0x1F;

        if (m_randomTimer > 0)
        {
            --m_randomTimer;
            rand();
        }
    }

    m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);

    union SKY_VIEW_BUFFER
    {
        float f[4];
        dword d[4];
    };

    SKY_VIEW_BUFFER viewBuffer;
    m_service->GetRenderState(RENDER_STATE_ZFUNC, (dword)viewBuffer.d);

    CVECTOR camPos;
    SKY_VIEW *view = (SKY_VIEW *)((VAPI *)m_api)->GetCamera(0);
    if (view)
    {
        camPos = view->pos;
        viewBuffer.f[1] = view->dir.x;
        viewBuffer.f[2] = view->dir.y;
        viewBuffer.f[3] = view->dir.z;
    }

    float angle = -viewBuffer.f[2];
    float cosAngle = (float)cos(angle);
    float sinAngle = (float)sin(angle);

    int accumulatedStep = 0;
    int ring = 0;
    int columnCount = 8;
    int step = 0x10;

    do
    {
        int column = 0;

        if (columnCount > 0)
        {
            float halfAngle = (float)columnCount * 60.0f;

            float radius0 = (float)ring * 0.2f;
            radius0 = radius0 * radius0 * 1100.0f - 200.0f;

            float radius1Raw = (float)(ring + 1) * 0.2f;
            radius1Raw = radius1Raw * radius1Raw * 1100.0f - 200.0f;
            accumulatedStep += step;
            float radiusDelta = radius1Raw - radius0;
            float radius1 = radius0 + radiusDelta;
            float sin0 = radius0 * sinAngle;
            float cos0 = radius0 * cosAngle;
            float sin1 = radius1 * sinAngle;
            float cos1 = radius1 * cosAngle;

            do
            {
                SKY_FACE face[3];
                face[0].y = 125.0f - radius0 * 0.1f;
                float angle0 = (float)column * 120.0f - halfAngle;

                face[0].x = angle0 * cosAngle - sin0;
                face[0].z = cos0 + angle0 * sinAngle;
                face[0].tw = face[0].x * m_texelScale + m_phase;
                face[0].th = face[0].z * m_texelScale + m_phase;
                SKY_SET_SHADE(face[0], radius0);

                float angle1 = angle0 + 120.0f;
                face[1].y = 125.0f - radius0 * 0.1f;
                face[1].x = angle1 * cosAngle - sin0;
                face[1].z = cos0 + angle1 * sinAngle;
                face[1].tw = face[1].x * m_texelScale + m_phase;
                face[1].th = face[1].z * m_texelScale + m_phase;
                SKY_SET_SHADE(face[1], radius0);

                face[2].y = 125.0f - radius1 * 0.1f;
                face[2].x = angle0 * cosAngle - sin1;
                face[2].z = cos1 + angle0 * sinAngle;
                face[2].tw = face[2].x * m_texelScale + m_phase;
                face[2].th = face[2].z * m_texelScale + m_phase;
                SKY_SET_SHADE(face[2], radius1);

                m_service->DrawClippedPolygon((dword)m_handle, (dword)&face[0], 0);

                face[0].y = 125.0f - radius1 * 0.1f;
                face[0].x = angle1 * cosAngle - sin1;
                face[0].z = cos1 + angle1 * sinAngle;
                face[0].tw = face[0].x * m_texelScale + m_phase;
                face[0].th = face[0].z * m_texelScale + m_phase;
                SKY_SET_SHADE(face[0], radius1);

                m_service->DrawClippedPolygon((dword)m_handle, (dword)&face[0], 0);

                ++column;
            } while (column < columnCount);
        }

        ring++;
        step += 4;
        columnCount += 2;
    } while (step < 0x28);

    m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_ZFUNC, viewBuffer.d[0]);
    return 1;
}

dword SKY::Execute(dword delta)
{
    float phase = (float)delta * m_phaseSpeed + m_phase;
    long wholePhase = (long)phase;
    float phaseFraction = phase - (float)wholePhase;

    m_phase = phaseFraction;
    return 1;
}

dword SKY::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;

    if (head.type == 0x0E)
    {
        SKY_MESSAGE_PAYLOAD *payload = (SKY_MESSAGE_PAYLOAD *)&((MESSAGE_CURSOR *)pData)->payload.word.word0;
        m_texelScale = payload->texelScale;
        m_phaseSpeed = payload->phaseSpeed;

        dword colorPacked = payload->colorPacked;
        m_colorPacked = colorPacked;
        dword rangeLowPacked = payload->rangeLowPacked;
        m_rangeLow = rangeLowPacked >> 24;
        m_redScale = (colorPacked >> 16) & 0xFF;
        m_greenScale = (colorPacked >> 8) & 0xFF;
        m_blueScale = colorPacked & 0xFF;

        dword rangeHighPacked = payload->rangeHighPacked;
        m_rangeHigh = rangeHighPacked >> 24;

        dword packedColor = payload->color;
        m_color = packedColor;
        m_randomEnabled = ((long)m_color >> 24) & 1;
        m_color = packedColor & 0xFFFFFF;

        m_light.x = payload->light.x;
        m_light.y = payload->light.y;
        m_light.z = payload->light.z;
        m_exponent = payload->exponent;

        float invLength = 1.0f / (float)sqrt(m_light.x * m_light.x + m_light.y * m_light.y + m_light.z * m_light.z);

        m_light.x *= invLength;
        m_light.y *= invLength;
        m_light.z = invLength * m_light.z;
    }
    return 1;
}
