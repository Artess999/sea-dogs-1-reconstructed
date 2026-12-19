#include <windows.h>
#include "face.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "L_FLARE.h"

// l_flare.dll: derived lens-flare entity and its 17-entry layout table
// (second translation unit).

static LFLARE_RECORD g_records[17] =
{
    { 2,  1.5f,  0.35f,  60.0f,  40.0f,  40.0f, 0.0f },
    { 3,  1.3f,  0.041f, 70.0f,  50.0f,  25.0f, 0.0f },
    { 2,  1.0f,  0.2f,  120.0f, 40.0f,  40.0f, 0.0f },
    { 3,  1.0f,  0.1f,  120.0f, 40.0f,  20.0f, 0.0f },
    { 2,  1.0f,  0.04f, 100.0f, 100.0f, 100.0f, 0.0f },
    { 0,  0.51f, 0.025f, 10.0f,  10.0f,  32.0f, 0.0f },
    { 0,  0.45f, 0.06f,  10.0f,  10.0f,  32.0f, 0.0f },
    { 0,  0.41f, 0.03f,  10.0f,  10.0f,  32.0f, 0.0f },
    { 0,  0.2f,  0.02f,  60.0f,  20.0f,  10.0f, 0.0f },
    { 2,  0.01f, 0.005f, 90.0f,  210.0f, 160.0f, 0.0f },
    { 2, -0.27f, 0.01f,  90.0f,  210.0f, 160.0f, 0.0f },
    { 1, -0.41f, 0.07f,  60.0f,  20.0f,  10.0f, 0.0f },
    { 0, -0.45f, 0.12f,  60.0f,  20.0f,  10.0f, 0.0f },
    { 1, -0.47f, 0.02f,  60.0f,  20.0f,  10.0f, 0.0f },
    { 2, -0.65f, 0.03f,  40.0f,  40.0f,  128.0f, 0.0f },
    { 0, -0.67f, 0.04f,  20.0f,  20.0f,  64.0f, 0.0f },
    { 3, -1.31f, 0.19f,  80.0f,  25.0f,  10.0f, 0.0f }
};

dword L_FLARE::Init(void * api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_0C = 0x11;
    m_renderer = (SERVICE *)m_api->v59(m_api->v50(), 2);

    if (!m_renderer)
        return 0;

    m_view = (LFLARE_VIEW *)m_api->v75(0);

    if (!m_view)
        return 0;

    char name[256];
    for (int i = 0; i < 4; i++)
    {
        wsprintfA(name, "lensflare%d.tf", i);
        m_tex[i] = (long)m_renderer->v06(name);
        if (m_tex[i] < 0)
            return 0;
    }

    m_base = 0.5f;
    memcpy(m_records, g_records, sizeof(m_records));
    m_step = 0.0f;
    m_alpha = 0.0f;
    m_fade = 0.0f;
    return 1;
}

dword L_FLARE::f4(dword a, dword b)
{
    (void)a;
    (void)b;

    LFLARE_VIEW * view = m_view;
    long width = view->right - view->left;
    long height = view->bottom - view->top;
    LFLARE_VEC3 pos = view->pos;
    LFLARE_VEC3 angle = view->angle;

    float cy = (float)cos(angle.y);
    float sy = (float)sin(angle.y);
    float cx = (float)cos(angle.x);
    float sx = (float)sin(angle.x);
    float cz = (float)cos(angle.z);
    float sz = (float)sin(angle.z);

    float widthf = (float)width;
    float scale = view->project * widthf * 0.5f;

    float dx = m_sun.x - pos.x;
    float dy = m_sun.y - pos.y;
    float dz = m_sun.z - pos.z;

    float zdir = cx * cy * dz;
    zdir = zdir + cx * sy * dx;
    zdir = zdir + (-sx) * dy;
    float invZ = 1.0f / zdir;

    float halfW = width / 2;
    float halfH = height / 2;

    LFLARE_VEC3 proj;
    proj.z = 0.0f;
    proj.x = ((sz * sx * cy - cz * sy) * dz +
              (sz * sx * sy + cz * cy) * dx +
              sz * cx * dy) * invZ * scale + halfW;
    proj.y = halfH - ((sx * cz * cy + sz * sy) * dz +
              (sx * cz * sy - sz * cy) * dx +
              cz * cx * dy) * invZ * scale;

    LFLARE_VEC3 center = proj;

    LFLARE_VEC3 start = pos;
    LFLARE_VEC3 sun = m_sun;
    LFLARE_VEC3 delta = sun - pos;

    float len = (float)sqrt(delta.z * delta.z + delta.y * delta.y +
                            delta.x * delta.x);
    LFLARE_VEC3 end = pos + delta * (1000.0f / len);

    float probe;
    float out[6];

    if (m_sun.y < 0.0f || zdir < 0.0f || proj.x < 0.0f ||
        proj.x > widthf || proj.y < 0.0f || height < proj.y ||
        m_renderer->v32(start.f, end.f, &probe, &probe,
                        &probe, out, 3, 0) <= 1.0f)
    {
        m_fade = m_fade - m_step * 3.0f;
        if (m_fade < 0.0f)
            m_fade = 0.0f;
        m_visible = 0;
        center = m_center;
    }
    else
    {
        m_fade = m_fade + m_step * 3.0f;
        if (m_fade > 1.0f)
            m_fade = 1.0f;
        m_visible = 1;
        m_center = proj;
    }

    m_alpha = m_base * m_fade;
    if (m_alpha != 0.0f)
    {
        m_screenCenter = LFLARE_VEC3(halfW, halfH, 0.0f);
        m_sunOffset.x = center.x - m_screenCenter.x;
        m_sunOffset.y = center.y - m_screenCenter.y;
        m_sunOffset.z = -m_screenCenter.z;

        for (int i = 0; i < 17; ++i)
        {
            LFLARE_RECORD * rec = &m_records[i];
            float px = rec->pos;
            float x = px * m_sunOffset.x + m_screenCenter.x;
            float y = px * m_sunOffset.y + m_screenCenter.y;
            float size = widthf * rec->size;
    
            LFLARE_VEC3 color;
            color.x = rec->r * m_alpha;
            color.y = rec->g * m_alpha;
            color.z = rec->b * m_alpha;
    
            m_renderer->v27(0x1B, 1);
            m_renderer->v27(0x13, 2);
            m_renderer->v27(0x14, 2);
            m_renderer->v27(0x0E, 0);
    
            long colorR = (long)color.x;
            long colorG = (long)color.y;
            long colorB = (long)color.z;
            dword packed = ((dword)colorR << 16) |
                           ((dword)colorG << 8) |
                           (dword)colorB;
    
            dword tex = (dword)rec->texture;
            DrawQuad((long)x, (long)y, (long)size, packed, m_tex[tex]);
    
            m_renderer->v27(0x1B, 0);
            m_renderer->v27(0x0E, 1);
        }
    }

    return 1;
}

void L_FLARE::DrawQuad(long x, long y, long size, dword color, dword texture)
{
    LFLARE_VIEW * view = m_view;
    float w = (float)(view->right - view->left);
    float h = (float)(view->bottom - view->top);

    float half = (float)size * 0.5f;
    float cx = (float)x;
    float cy = (float)y;

    TEXTURED_SPRITE_FACE q[4];

    q[0].u = 0.5f; q[0].v = 0.5f;
    q[1].u = 0.5f; q[1].v = 0.5f;
    q[2].u = 0.5f; q[2].v = 0.5f;
    q[3].u = 0.5f; q[3].v = 0.5f;

    q[0].x = cx - half;
    q[0].y = cy - half;
    q[0].color = color;
    q[0].back = 0xFF000000;
    q[0].tw = 0.0f;
    q[0].th = 0.0f;

    q[1].x = cx + half;
    q[1].y = cy - half;
    q[1].color = color;
    q[1].back = 0xFF000000;
    q[1].tw = 1.0f;
    q[1].th = 0.0f;

    q[2].x = cx + half;
    q[2].y = cy + half;
    q[2].color = color;
    q[2].back = 0xFF000000;
    q[2].tw = 1.0f;
    q[2].th = 1.0f;

    q[3].x = cx - half;
    q[3].y = cy + half;
    q[3].color = color;
    q[3].back = 0xFF000000;
    q[3].tw = 0.0f;
    q[3].th = 1.0f;

    if (q[0].y < 0.0f)
    {
        float f = -q[0].y / (q[3].y - q[0].y);
        q[0].y = 0.0f;
        q[1].y = 0.0f;
        q[0].th = f;
        q[1].th = f;
    }

    if (q[3].y > h)
    {
        q[2].y = h;
        q[2].th = (h - q[0].y) * (1.0f - q[0].th) /
                  (q[3].y - q[0].y) + q[0].th;
        q[3].y = h;
        q[3].th = q[2].th;
    }

    if (q[0].x < 0.0f)
    {
        float f = -q[0].x / (q[1].x - q[0].x);
        q[0].x = 0.0f;
        q[3].x = 0.0f;
        q[0].tw = f;
        q[3].tw = f;
    }

    if (q[1].x > w)
    {
        q[1].tw = (w - q[0].x) * (1.0f - q[0].tw) /
                  (q[1].x - q[0].x) + q[0].tw;
        q[1].x = w;
        q[2].x = w;
        q[2].tw = q[1].tw;
    }

    TEXTURED_SPRITE_FACE tri[3];

    tri[0] = q[0];
    tri[1] = q[2];
    tri[2] = q[3];
    m_renderer->v12(tri, texture);

    tri[0] = q[0];
    tri[1] = q[1];
    tri[2] = q[2];
    m_renderer->v12(tri, texture);
}

dword L_FLARE::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return (dword)-1;

    LFLARE_MESSAGE_CURSOR cursor = { &message->reserved };
    MESSAGE_HEAD head = message->head;

    if (head.type == 0x0E)
    {
        cursor.words++;
        m_sun.x = *(float *)&cursor.words[0];
        cursor.words++;
        m_sunValid = 1;
        m_sun.y = *(float *)&cursor.words[0];
        m_sun.z = *(float *)&cursor.words[1];
    }
    return 1;
}

dword L_FLARE::Realize(dword delta)
{
    m_step = (float)delta * 0.001f;
    return 1;
}
