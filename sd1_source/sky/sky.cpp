#include <windows.h>
#include "cvector.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "camera.h"
#include "sky.h"
#include "message_cursor.h"

__declspec(dllexport) Entity *CreateEntity()
{
    return new SKY;
}

BOOL SKY::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;

    m_flags = 1;
    return 1;
}

SKY::SKY()
{
    m_texture = -1;
    m_phase = 0.0f;
    unk_8C = 0.5f;
    unk_98 = 0.5f;
    m_texelScale = 0.002f;
    m_phaseSpeed = 0.0f;
    m_exponent = 1.0f;

    unk_88 = 0.0f;
    m_randomEnabled = 0;
    m_randomTimer = 0;

    CVECTOR initialLight(0.0f, 0.0f, 1.0f);
    m_light = initialLight;

    m_rangeLow = 0xFF;
    m_colorPacked = 0;
    m_redScale = 0;
    m_greenScale = 0;
    m_blueScale = 0;
    m_rangeHigh = 0xFF;
    m_color = 0xFFFFFF;
}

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
        float floatValue[4];
        dword dwordValue[4];
    };

    SKY_VIEW_BUFFER viewBuffer;
    viewBuffer.floatValue[0] = 0.0f;
    viewBuffer.floatValue[1] = 0.0f;
    viewBuffer.floatValue[2] = 0.0f;
    viewBuffer.floatValue[3] = 0.0f;
    m_service->GetRenderState(RENDER_STATE_ZFUNC, (dword)viewBuffer.dwordValue);

    CVECTOR camPos(0.0f, 0.0f, 0.0f);
    ENGINE_CAMERA_RECORD *view = (ENGINE_CAMERA_RECORD *)m_api->GetCamera(0);
    if (view)
    {
        memcpy(&camPos, &view->m_vecA, sizeof(camPos));
        viewBuffer.floatValue[1] = view->m_vecB.x;
        viewBuffer.floatValue[2] = view->m_vecB.y;
        viewBuffer.floatValue[3] = view->m_vecB.z;
    }

    float angle = -viewBuffer.floatValue[2];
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
            float sinInnerFactor = radius0 * sinAngle;
            float cosNear = radius0 * cosAngle;
            float sinOuterFactor = radius1 * sinAngle;
            float cosOuterProduct = radius1 * cosAngle;

            do
            {
                SKY_FACE face[3];
                float angle0 = (float)column * 120.0f - halfAngle;
                face[0].x = angle0 * cosAngle - sinInnerFactor;
                face[0].y = 125.0f - radius0 * 0.1f;
                face[0].z = cosNear + angle0 * sinAngle;
                face[0].tw = face[0].x * m_texelScale + m_phase;
                face[0].th = face[0].z * m_texelScale + m_phase;
                SKY_SET_SHADE(face[0], radius0);

                float angle1 = angle0 + 120.0f;
                face[1].x = angle1 * cosAngle - sinInnerFactor;
                face[1].y = 125.0f - radius0 * 0.1f;
                face[1].z = cosNear + angle1 * sinAngle;
                face[1].tw = face[1].x * m_texelScale + m_phase;
                face[1].th = face[1].z * m_texelScale + m_phase;
                SKY_SET_SHADE(face[1], radius0);

                face[2].x = angle0 * cosAngle - sinOuterFactor;
                face[2].y = 125.0f - radius1 * 0.1f;
                face[2].z = cosOuterProduct + angle0 * sinAngle;
                face[2].tw = face[2].x * m_texelScale + m_phase;
                face[2].th = face[2].z * m_texelScale + m_phase;
                SKY_SET_SHADE(face[2], radius1);

                m_service->DrawClippedPolygon((dword)m_texture, (dword)&face[0], 0);

                face[0].y = 125.0f - radius1 * 0.1f;
                face[0].x = angle1 * cosAngle - sinOuterFactor;
                face[0].z = cosOuterProduct + angle1 * sinAngle;
                face[0].tw = face[0].x * m_texelScale + m_phase;
                face[0].th = face[0].z * m_texelScale + m_phase;
                SKY_SET_SHADE(face[0], radius1);

                m_service->DrawClippedPolygon((dword)m_texture, (dword)&face[0], 0);

                ++column;
            } while (column < columnCount);
        }

        ring++;
        step += 4;
        columnCount += 2;
    } while (step < 0x28);

    m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_ZFUNC, viewBuffer.dwordValue[0]);
    return 1;
}

long SKY::Execute(dword delta)
{
    float phase = (float)delta * m_phaseSpeed + m_phase;
    long wholePhase = (long)phase;
    float phaseFraction = phase - (float)wholePhase;

    m_phase = phaseFraction;
    return 1;
}

long SKY::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_PAYLOAD_CURSOR cursor;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);

    if (head.type == MSG_ENGINE_SET_DATA)
    {
        m_texelScale = cursor.PeekFloat();
        cursor.SkipWords(1);
        m_phaseSpeed = cursor.PeekFloat();
        cursor.SkipWords(1);
        dword rangeLowPacked = cursor.PeekWord();
        cursor.SkipWords(1);
        m_colorPacked = cursor.PeekWord();
        cursor.SkipWords(1);
        m_rangeLow = rangeLowPacked >> 24;
        m_redScale = (m_colorPacked >> 16) & 0xFF;
        m_greenScale = (m_colorPacked >> 8) & 0xFF;
        m_blueScale = m_colorPacked & 0xFF;
        m_rangeHigh = (cursor.PeekWord()) >> 24;
        cursor.SkipWords(1);
        m_color = cursor.PeekWord();
        cursor.SkipWords(1);
        m_randomEnabled = ((long)m_color >> 24) & 1;
        m_color &= 0xFFFFFF;
        m_light.x = cursor.PeekFloat();
        cursor.SkipWords(1);
        m_light.y = cursor.PeekFloat();
        cursor.SkipWords(1);
        m_exponent = cursor.PeekFloat(1);
        m_light.z = cursor.PeekFloat();

        float lengthSquared = m_light.x * m_light.x + m_light.y * m_light.y + m_light.z * m_light.z;
        if (lengthSquared > 0.0f)
        {
            float invLength = 1.0f / (float)sqrt(lengthSquared);
            m_light *= invLength;
        }
    }
    return 1;
}
