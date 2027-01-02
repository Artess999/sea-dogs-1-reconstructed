#include <windows.h>
#include "face.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "L_FLARE.h"
#include "message_cursor.h"

static LFLARE_RECORD g_records[LFLARE_RECORD_COUNT] = {
    {2, 1.5f, 0.35f, 60.0f, 40.0f, 40.0f, 0.0f},     {3, 1.3f, 0.041f, 70.0f, 50.0f, 25.0f, 0.0f},
    {2, 1.0f, 0.2f, 120.0f, 40.0f, 40.0f, 0.0f},     {3, 1.0f, 0.1f, 120.0f, 40.0f, 20.0f, 0.0f},
    {2, 1.0f, 0.04f, 100.0f, 100.0f, 100.0f, 0.0f},  {0, 0.51f, 0.025f, 10.0f, 10.0f, 32.0f, 0.0f},
    {0, 0.45f, 0.06f, 10.0f, 10.0f, 32.0f, 0.0f},    {0, 0.41f, 0.03f, 10.0f, 10.0f, 32.0f, 0.0f},
    {0, 0.2f, 0.02f, 60.0f, 20.0f, 10.0f, 0.0f},     {2, 0.01f, 0.005f, 90.0f, 210.0f, 160.0f, 0.0f},
    {2, -0.27f, 0.01f, 90.0f, 210.0f, 160.0f, 0.0f}, {1, -0.41f, 0.07f, 60.0f, 20.0f, 10.0f, 0.0f},
    {0, -0.45f, 0.12f, 60.0f, 20.0f, 10.0f, 0.0f},   {1, -0.47f, 0.02f, 60.0f, 20.0f, 10.0f, 0.0f},
    {2, -0.65f, 0.03f, 40.0f, 40.0f, 128.0f, 0.0f},  {0, -0.67f, 0.04f, 20.0f, 20.0f, 64.0f, 0.0f},
    {3, -1.31f, 0.19f, 80.0f, 25.0f, 10.0f, 0.0f}};

BOOL L_FLARE::Init(void *api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_flags = 0x11;
    m_renderer = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);

    if (!m_renderer)
        return 0;

    m_view = (ENGINE_CAMERA_RECORD *)m_api->GetCamera(0);

    if (!m_view)
        return 0;

    char textureName[LFLARE_TEXTURE_NAME_CAPACITY];
    for (int i = 0; i < (int)(LFLARE_TEXTURE_COUNT); i++)
    {
        wsprintfA(textureName, "lensflare%d.tf", i);
        m_tex[i] = m_renderer->LoadTextureResource((dword)textureName);
        if (m_tex[i] < 0)
            return 0;
    }

    m_baseAlpha = 0.5f;
    memcpy(m_records, g_records, sizeof(m_records));
    m_deltaSeconds = 0.0f;
    m_alpha = 0.0f;
    m_fade = 0.0f;
    return 1;
}

long L_FLARE::Realize(dword, long)
{
    if (!m_sunValid)
    {
        return 0;
    }
    if (!m_view || !m_renderer)
    {
        return 0;
    }

    CVECTOR viewPos, viewAngles;
    ENGINE_CAMERA_RECORD *view = m_view;
    long height = view->m_rect.bottom - view->m_rect.top;
    long width = view->m_rect.right - view->m_rect.left;
    memcpy(&viewPos, &view->m_vecA, sizeof(viewPos));
    memcpy(&viewAngles, &view->m_vecB, sizeof(viewAngles));

    float cosYaw = (float)cos(viewAngles.y);
    float sinYaw = (float)sin(viewAngles.y);
    float cosPitch = (float)cos(viewAngles.x);
    float sinPitch = (float)sin(viewAngles.x);
    float cosRoll = (float)cos(viewAngles.z);
    float sinRoll = (float)sin(viewAngles.z);

    float widthFloat = (float)width;
    float projectionScale = (view->m_tan * 0.5f) * widthFloat;

    float sunDx = m_sun.x - viewPos.x;
    float sunDz = m_sun.z - viewPos.z;
    float sunDy = m_sun.y - viewPos.y;

    float viewDepth = (cosPitch * cosYaw) * sunDz;
    viewDepth = viewDepth + (cosPitch * sinYaw) * sunDx;
    viewDepth = viewDepth + (-sinPitch) * sunDy;
    float invDepth = 1.0f / viewDepth;

    float halfHeight = height / 2;
    float halfWidth = width / 2;

    CVECTOR projected;
    projected.z = 0.0f;
    projected.x = ((sinRoll * sinPitch * cosYaw - cosRoll * sinYaw) * sunDz
                   + (sinRoll * sinPitch * sinYaw + cosRoll * cosYaw) * sunDx + (sinRoll * cosPitch) * sunDy)
                      * invDepth * projectionScale
                  + halfWidth;
    projected.y = halfHeight
                  - ((sinPitch * cosRoll * cosYaw + sinRoll * sinYaw) * sunDz
                     + (sinPitch * cosRoll * sinYaw - sinRoll * cosYaw) * sunDx + (cosRoll * cosPitch) * sunDy)
                        * invDepth * projectionScale;

    CVECTOR flareCenter = projected;

    CVECTOR start = viewPos;
    CVECTOR sunPos = m_sun;
    CVECTOR sunDelta = sunPos - viewPos;

    float distance = (float)sqrt(sunDelta.z * sunDelta.z + sunDelta.y * sunDelta.y + sunDelta.x * sunDelta.x);
    CVECTOR rayEnd = viewPos + sunDelta * (1000.0f / distance);

    float hitParam;
    float traceResult[3];

    if (m_sun.y < 0.0f || viewDepth < 0.0f || projected.x < 0.0f || projected.x > widthFloat || projected.y < 0.0f
        || height < projected.y
        || m_renderer->TraceModel((dword)start.v, (dword)rayEnd.v, (dword)&hitParam, (dword)&hitParam, (dword)&hitParam,
                                  (dword)traceResult, 3, (dword)0)
               <= 1.0f)
    {
        m_fade = m_fade - m_deltaSeconds * LFLARE_FADE_RATE;
        if (m_fade < 0.0f)
            m_fade = 0.0f;
        m_visible = 0;
        flareCenter = m_lastCenter;
    }
    else
    {
        m_fade = m_fade + m_deltaSeconds * LFLARE_FADE_RATE;
        if (m_fade > 1.0f)
            m_fade = 1.0f;
        m_visible = 1;
        m_lastCenter = projected;
    }

    m_alpha = m_baseAlpha * m_fade;
    if (m_alpha != 0.0f)
    {
        m_screenCenter = CVECTOR(halfWidth, halfHeight, 0.0f);
        m_sunOffset.x = flareCenter.x - m_screenCenter.x;
        m_sunOffset.y = flareCenter.y - m_screenCenter.y;
        m_sunOffset.z = -m_screenCenter.z;

        for (int i = 0; i < (int)(LFLARE_RECORD_COUNT); ++i)
        {
            LFLARE_RECORD *record = &m_records[i];
            float recordPos = record->pos;
            float screenX = recordPos * m_sunOffset.x + m_screenCenter.x;
            float screenY = recordPos * m_sunOffset.y + m_screenCenter.y;
            float quadSize = widthFloat * record->size;

            CVECTOR color;
            color.x = record->red * m_alpha;
            color.y = record->green * m_alpha;
            color.z = record->blue * m_alpha;

            m_renderer->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
            m_renderer->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ONE);
            m_renderer->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);
            m_renderer->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);

            long colorR = (long)color.x;
            long colorG = (long)color.y;
            long colorB = (long)color.z;
            dword packedColor = ((dword)colorR << 16) | ((dword)colorG << 8) | (dword)colorB;

            dword textureIndex = (dword)record->texture;
            DrawQuad((long)screenX, (long)screenY, (long)quadSize, packedColor, m_tex[textureIndex]);

            m_renderer->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
            m_renderer->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
        }
    }

    return 1;
}

void L_FLARE::DrawQuad(long x, long y, long size, dword color, dword texture)
{
    if (!m_view || !m_renderer)
    {
        return;
    }

    ENGINE_CAMERA_RECORD *view = m_view;
    long viewSize[2];
    viewSize[0] = view->m_rect.right - view->m_rect.left;
    viewSize[1] = view->m_rect.bottom - view->m_rect.top;
    float viewWidth = (float)viewSize[0];
    float viewHeight = (float)viewSize[1];

    float centerX = (float)x;
    float halfSize = (float)size * 0.5f;

    TEXTURED_SPRITE_FACE corners[6];

    corners[0].x = centerX - halfSize;
    corners[0].back = 0xFF000000;
    corners[0].u = 0.5f;
    corners[0].v = 0.5f;
    corners[0].color = color;
    corners[0].y = (float)y - halfSize;
    corners[0].tw = 0.0f;
    corners[0].th = 0.0f;

    corners[1].x = centerX + halfSize;
    corners[1].back = 0xFF000000;
    corners[1].u = 0.5f;
    corners[1].v = 0.5f;
    corners[1].color = color;
    corners[1].y = (float)y - halfSize;
    corners[1].tw = 1.0f;
    corners[1].th = 0.0f;

    corners[2].x = centerX + halfSize;
    corners[2].back = 0xFF000000;
    corners[2].u = 0.5f;
    corners[2].v = 0.5f;
    corners[2].color = color;
    corners[2].y = (float)y + halfSize;
    corners[2].tw = 1.0f;
    corners[2].th = 1.0f;

    corners[3].x = centerX - halfSize;
    corners[3].back = 0xFF000000;
    corners[3].u = 0.5f;
    corners[3].v = 0.5f;
    corners[3].color = color;
    corners[3].y = (float)y + halfSize;
    corners[3].tw = 0.0f;
    corners[3].th = 1.0f;
    if (corners[0].y < 0.0f)
    {
        float yFactor = (-corners[0].y) / (corners[3].y - corners[0].y);
        corners[0].y = 0.0f;
        corners[1].y = 0.0f;
        corners[0].th = yFactor;
        corners[1].th = yFactor;
    }

    if (corners[3].y > viewHeight)
    {
        float th = (viewHeight - corners[0].y) * (1.0f - corners[0].th) / (corners[3].y - corners[0].y) + corners[0].th;
        corners[2].y = viewHeight;
        corners[2].th = th;
        corners[3].y = viewHeight;
        corners[3].th = th;
    }

    if (corners[0].x < 0.0f)
    {
        float xFactor = (-corners[0].x) / (corners[1].x - corners[0].x);
        corners[0].x = 0.0f;
        corners[3].x = 0.0f;
        corners[0].tw = xFactor;
        corners[3].tw = xFactor;
    }

    if (corners[1].x > viewWidth)
    {
        float tw = (viewWidth - corners[0].x) * (1.0f - corners[0].tw) / (corners[1].x - corners[0].x) + corners[0].tw;
        corners[1].x = viewWidth;
        corners[1].tw = tw;
        corners[2].x = viewWidth;
        corners[2].tw = tw;
    }

    TEXTURED_SPRITE_FACE triangle[4];

    triangle[0] = corners[0];
    triangle[1] = corners[2];
    triangle[2] = corners[3];
    m_renderer->DrawProjectedTriangles((dword)triangle, texture);

    triangle[0] = corners[0];
    triangle[1] = corners[1];
    triangle[2] = corners[2];
    m_renderer->DrawProjectedTriangles((dword)triangle, texture);
}

long L_FLARE::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return -1;

    MESSAGE_PAYLOAD_CURSOR cursor;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);
    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;

    if (head.type == MSG_ENGINE_SET_DATA)
    {
        cursor.SkipWords(1);
        m_sun.x = cursor.PeekFloat(0);
        cursor.SkipWords(1);
        m_sunValid = 1;
        m_sun.y = cursor.PeekFloat(0);
        m_sun.z = cursor.PeekFloat(1);
    }
    return 1;
}

long L_FLARE::Execute(dword delta)
{
    m_deltaSeconds = (float)delta * 0.001f;
    return 1;
}
