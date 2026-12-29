#include <windows.h>
#include <math.h>
#include <string.h>
#include "WS_BACKGROUND.h"
#include "ENGINE/ENGINE_SERVER_TYPES.h"
#include "message_cursor.h"

// vapi slot 0xB8 takes the interface pointer as its first stack argument and a
// printf-style format ("l", "ll", "s"); it is reached through the interface's
// own table, not as a thiscall member.

__declspec(dllexport) Entity *CreateEntity(char *name)
{

    WS_BACKGROUND *item = new WS_BACKGROUND;

    if (!item)
        return 0;

    item->m_texture0 = INVALID_TEXTURE;

    memset(&item->m_area, 0, sizeof(item->m_area));
    memset(item->m_face, 0, sizeof(item->m_face));
    memset(item->m_face2, 0, sizeof(item->m_face2));
    memset(item->m_text, 0, sizeof(item->m_text));

    item->m_current = -1;
    item->m_enabled = 1;

    return item;
}

BOOL WS_BACKGROUND::Init(void *api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);

    if (!m_service)
        return 0;

    m_visible = 1;
    m_level = -1;
    m_api->GetScreenSize(&m_width);

    m_textOn = 0;
    m_texture0 = INVALID_TEXTURE;

    memset(&m_area, 0, sizeof(m_area));

    memset(m_face, 0, sizeof(m_face));
    memset(m_face2, 0, sizeof(m_face2));

    for (int i = 0; i < 6; ++i)
    {
        m_face[i].color = 0x0FFFFFF;
        m_face[i].back = 0xFF000000;
        m_face[i].v = 0.5f;
        m_face[i].u = 0.99999f;

        m_face2[i].color = 0x0FFFFFF;
        m_face2[i].back = 0xFF000000;
        m_face2[i].v = 0.5f;
        m_face2[i].u = 0.99999f;

        m_face3[i].color = 0x0FFFFFF;
        m_face3[i].back = 0xFF000000;
        m_face3[i].v = 0.5f;
        m_face3[i].u = 0.99999f;
    }

    m_face[1].b = 1.0f;
    m_face[2].a = 1.0f;
    m_face[3].a = 1.0f;
    m_face[4].b = 1.0f;
    m_face[5].a = 1.0f;
    m_face[5].b = 1.0f;

    m_face2[1].b = 1.0f;
    m_face2[2].a = 1.0f;
    m_face2[3].a = 1.0f;
    m_face2[4].b = 1.0f;
    m_face2[5].a = 1.0f;
    m_face2[5].b = 1.0f;

    m_face[0].a = 0;
    m_face[0].b = 0;
    m_face[1].a = 0;
    m_face[2].b = 0;
    m_face[3].b = 0;
    m_face[4].a = 0;

    m_face2[0].a = 0;
    m_face2[0].b = 0;
    m_face2[1].a = 0;
    m_face2[2].b = 0;
    m_face2[3].b = 0;
    m_face2[4].a = 0;

    m_face3[0].a = 0.25f;
    m_face3[0].b = 0;
    m_face3[1].a = 0.25f;
    m_face3[1].b = 0.25f;
    m_face3[2].a = 0.25f;
    m_face3[2].b = 0;
    m_face3[3].a = 0.25f;
    m_face3[3].b = 0;
    m_face3[4].a = 0.25f;
    m_face3[4].b = 0.25f;
    m_face3[5].a = 0.25f;
    m_face3[5].b = 0.25f;

    m_texture0 = m_service->LoadTextureResource((dword) "sle\\tan105.tf");
    m_texture1 = m_service->LoadTextureResource((dword) "cloud843.tf");
    m_texture2 = m_service->LoadTextureResource((dword) "gold429.tf");
    m_border = m_service->LoadTextureResource((dword) "sle\\border.tf");

    m_font = m_api->LoadFont("fonts\\_font12h.tf", "fonts\\_font12.tff");
    m_widget = (ENGINE_FONT_DATA *)m_api->GetFont(m_font);

    m_k = 0.0027f;

    QuadInit();

    m_altTexture = 0;

    return 1;
}

// 0x100013F0: the two textured boxes, with the palette switch the flag byte 8
// asks for.
void WS_BACKGROUND::DrawBorders()
{
    dword old;
    dword old1B;

    dword state = m_service->GetRenderState(RENDER_STATE_ZFUNC, (dword)&old);
    dword state1B = m_service->GetRenderState(RENDER_STATE_ALPHABLENDENABLE, (dword)&old1B);

    m_service->SetRenderState(RENDER_STATE_ZFUNC, RENDER_COMPARE_ALWAYS);

    if (m_flags & 8)
    {
        m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
        m_service->SetRenderState(RENDER_STATE_TEXTUREMAPBLEND, RENDER_TBLEND_MODULATE);
        m_service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ONE);
        m_service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_SRCCOLOR);
    }

    m_service->DrawProjectedTriangles((dword)&m_face[0], m_texture0);
    m_service->DrawProjectedTriangles((dword)&m_face[3], m_texture0);

    if (!state)
        m_service->SetRenderState(RENDER_STATE_ZFUNC, old);

    if (!state1B)
        m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, old1B);
}

// 0x100014E0: the panel body, its border and the one-line text.
void WS_BACKGROUND::DrawFrame()
{
    dword old;

    dword state = m_service->GetRenderState(RENDER_STATE_ZFUNC, (dword)&old);
    m_service->SetRenderState(RENDER_STATE_ZFUNC, RENDER_COMPARE_ALWAYS);

    if (m_altTexture)
    {
        m_service->DrawProjectedTriangles((dword)&m_face2[0], m_texture2);
        m_service->DrawProjectedTriangles((dword)&m_face2[3], m_texture2);
    }
    else
    {
        m_service->DrawProjectedTriangles((dword)&m_face2[0], m_texture1);
        m_service->DrawProjectedTriangles((dword)&m_face2[3], m_texture1);
    }

    m_service->DrawProjectedTriangles((dword)&m_face3[0], m_border);
    m_service->DrawProjectedTriangles((dword)&m_face3[3], m_border);

    if (!state)
        m_service->SetRenderState(RENDER_STATE_ZFUNC, old);

    if (m_textOn && m_widget)
    {
        long width = (long)m_api->MeasureText(m_font, m_text);

        RECT_F rect;
        rect.left = (m_area.right - m_area.left - (float)width) * 0.5f + m_area.left;
        rect.top = (float)(m_widget->m_fontHeight / 2) + m_area.top + 1.0f;
        rect.right = m_area.right;
        rect.bottom = m_area.bottom;

        m_api->SetFontClipRect(rect, 0);
        m_api->DrawFontText(m_font, &rect, m_text, 0);
    }
}

// Slot 5 is a stub in this module.
long WS_BACKGROUND::ProcessMessage(dword a, dword b, dword c)
{

    return 0;
}

// Slot 4: draw by flag.
long WS_BACKGROUND::Realize(dword a, long b)
{

    if (m_enabled)
    {
        if (m_flags & 1)
            DrawBorders();

        if (m_flags & 4)
            DrawFrame();

        if (m_flags & 2)
            DrawQuads();
    }

    return 0;
}

// The ten handlers the widget answers, in the reference's emission order:
// 0x398, 0x397, 0x385, 0x386, 0x399, 0x387, 0x388, 0x389, 0x39A, 0x38A,
// 0x38C.
long WS_BACKGROUND::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return -1;

    MESSAGE_HEAD msg = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_CURSOR_PTR cursor = {&((MESSAGE_CURSOR *)pData)->payload.word.word0};

    switch (msg.type)
    {
        case 0x398:
            m_enabled = *cursor.words;
            break;

        case 0x397:
            if (*cursor.words == 0)
                m_altTexture = 0;
            else
                m_altTexture = 1;
            break;

        case 0x385:
            m_flags = *cursor.words;
            break;

        case 0x386:
            m_area = cursor.rectPayload->rect;
            QuadBand();
            break;

        case 0x399:
            m_k = cursor.floats[0];
            break;

        case 0x387:
        {
            m_area = cursor.rectPayload->rect;

            long size[2];
            m_api->GetScreenSize(size);

            m_area.left = m_area.left * (float)size[0];
            m_area.right = m_area.right * (float)size[0];
            m_area.top = m_area.top * (float)size[1];
            m_area.bottom = m_area.bottom * (float)size[1];
            m_area.Floor();

            QuadBand();
            break;
        }

        case 0x388:
        {
            long len = (long)*cursor.words++;

            if (len >= 0x104)
                len = 0x103;

            memset(m_text, 0, sizeof(m_text));
            memcpy(m_text, cursor.text, len);

            m_textOn = 1;
            break;
        }

        case 0x389:
            if ((long)*cursor.words > 0)
                m_texture0 = m_service->LoadTextureResource((dword)cursor.text + 4);
            break;

        case 0x39A:
            if ((long)*cursor.words > 0)
                m_border = m_service->LoadTextureResource((dword)cursor.text + 4);
            break;

        case 0x38A:
            m_level = *cursor.words;
            break;

        case 0x38C:
            m_font = cursor.words[1];
            break;
    }

    return 0;
}

// 0x10001960: the six faces of the first box, expanded by the screen scale.
void WS_BACKGROUND::Faces(dword a, float b)
{
    float w = (m_area.right - m_area.left) * 0.00390625f;
    b = (m_area.bottom - m_area.top) * 0.00390625f;

    m_face[0].a = 0;
    m_face[0].b = 0;
    m_face[1].a = 0;
    m_face[2].b = 0;
    m_face[3].b = 0;
    m_face[4].a = 0;

    m_face[1].b = b;
    m_face[2].a = w;
    m_face[3].a = w;
    m_face[4].b = b;
    m_face[5].a = w;
    m_face[5].b = b;
}

// 0x100019E0: the eight band quads, their texture coordinates and the initial
// corner pairs.
void WS_BACKGROUND::QuadInit()
{
    memset(m_quad, 0, sizeof(m_quad));

    for (int b = 0; b < 8; ++b)
    {
        for (int i = 0; i < 6; ++i)
        {
            m_quad[b * 6 + i].color = 0x0FFFFFF;
            m_quad[b * 6 + i].back = 0xFF000000;
            m_quad[b * 6 + i].v = 0.5f;
            m_quad[b * 6 + i].u = 0.99999f;
        }
    }

    RECT_F base;
    memset(&base, 0, sizeof(base));
    base.right = 0.25f;
    base.bottom = 0.25f;
    RECT_F rect;

    for (int band = 0; band < 8; ++band)
    {
        switch (band)
        {
            case 2:
                rect = base;
                rect.Offset(0.25f, 0.0f);
                break;
            case 3:
                rect = base;
                rect.Offset(0.25f, 0.75f);
                break;
            case 0:
                rect = base;
                rect.Offset(0.0f, 0.25f);
                break;
            case 1:
                rect = base;
                rect.Offset(0.75f, 0.25f);
                break;
            case 4:
                rect = base;
                rect.Offset(0.0f, 0.0f);
                break;
            case 7:
                rect = base;
                rect.Offset(0.0f, 0.75f);
                break;
            case 5:
                rect = base;
                rect.Offset(0.75f, 0.0f);
                break;
            case 6:
                rect = base;
                rect.Offset(0.75f, 0.75f);
                break;
        }

        m_quad[band * 6 + 0].a = rect.left;
        m_quad[band * 6 + 1].a = rect.left;
        m_quad[band * 6 + 2].a = rect.right;
        m_quad[band * 6 + 0].b = rect.top;
        m_quad[band * 6 + 1].b = rect.bottom;
        m_quad[band * 6 + 2].b = rect.top;
        m_quad[band * 6 + 3].a = rect.right;
        m_quad[band * 6 + 4].a = rect.left;
        m_quad[band * 6 + 5].a = rect.right;
        m_quad[band * 6 + 3].b = rect.top;
        m_quad[band * 6 + 4].b = rect.bottom;
        m_quad[band * 6 + 5].b = rect.bottom;
    }
}

// 0x10001BF0: recompute the three boxes and the eight band quads from m_area.
// The reference keeps the scaled width (screen width * m_k) and twice the widget
// font height in the FP stack, so the expressions are written out where they are
// used instead of in named locals.
void WS_BACKGROUND::QuadBand()
{
    float band_w = (float)m_width * m_k;

    Faces(0, 0);

    m_face[0].x = m_area.left;
    m_face[0].y = m_area.top;
    m_face[1].x = m_area.left;
    m_face[1].y = m_area.bottom;
    m_face[2].x = m_area.right;
    m_face[2].y = m_area.top;
    m_face[3].x = m_area.right;
    m_face[3].y = m_area.top;
    m_face[4].x = m_area.left;
    m_face[4].y = m_area.bottom;
    m_face[5].x = m_area.right;
    m_face[5].y = m_area.bottom;

    long h2 = 0;

    if (m_widget)
        h2 = m_widget->m_fontHeight * 2;

    m_face2[0].x = m_area.left;
    m_face2[0].y = m_area.top;
    m_face2[1].x = m_area.left;
    m_face2[1].y = (float)h2 + m_area.top;
    m_face2[2].x = m_area.right;
    m_face2[2].y = m_area.top;
    m_face2[3].x = m_area.right;
    m_face2[3].y = m_area.top;
    m_face2[4].x = m_area.left;
    m_face2[4].y = (float)h2 + m_area.top;
    m_face2[5].x = m_area.right;
    m_face2[5].y = (float)h2 + m_area.top;

    m_face3[0].x = (float)m_width * m_k * 0.5f + m_area.left;
    m_face3[0].y = ((float)h2 + m_area.top) - (float)m_width * m_k;
    m_face3[1].x = (float)m_width * m_k * 0.5f + m_area.left;
    m_face3[1].y = (float)h2 + m_area.top;
    m_face3[2].x = m_area.right - (float)m_width * m_k * 0.5f;
    m_face3[2].y = ((float)h2 + m_area.top) - (float)m_width * m_k;
    m_face3[3].x = m_area.right - (float)m_width * m_k * 0.5f;
    m_face3[3].y = ((float)h2 + m_area.top) - (float)m_width * m_k;
    m_face3[4].x = (float)m_width * m_k * 0.5f + m_area.left;
    m_face3[4].y = (float)h2 + m_area.top;
    m_face3[5].x = m_area.right - (float)m_width * m_k * 0.5f;
    m_face3[5].y = (float)h2 + m_area.top;

    float band_fw = (float)floor(m_area.right - m_area.left);
    float band_fh = (float)floor(m_area.bottom - m_area.top);

    for (long band = 0; band < 8; ++band)
    {
        RECT_F r;

        switch (band)
        {
            case 2:
                r.left = 0;
                r.right = band_fw;
                r.bottom = band_w;
                r.top = 0;
                r.Offset(m_area.left, m_area.top);
                break;
            case 3:
                r.left = 0;
                r.right = band_fw;
                r.bottom = band_w;
                r.top = 0;
                r.Offset(m_area.left, (float)floor(m_area.bottom - (float)m_width * m_k));
                break;
            case 0:
                r.left = 0;
                r.right = band_w;
                r.bottom = band_fh;
                r.top = 0;
                r.Offset(m_area.left, m_area.top);
                break;
            case 1:
                r.left = 0;
                r.right = band_w;
                r.bottom = band_fh;
                r.top = 0;
                r.Offset((float)floor(m_area.right - (float)m_width * m_k), m_area.top);
                break;
            case 4:
                r.left = 0;
                r.right = (float)m_width * m_k;
                r.bottom = (float)m_width * m_k;
                r.top = 0;
                r.Offset(m_area.left, m_area.top);
                break;
            case 7:
                r.left = 0;
                r.right = (float)m_width * m_k;
                r.bottom = (float)m_width * m_k;
                r.top = 0;
                r.Offset(m_area.left, (float)floor(m_area.bottom - (float)m_width * m_k));
                break;
            case 5:
                r.left = 0;
                r.right = (float)m_width * m_k;
                r.bottom = (float)m_width * m_k;
                r.top = 0;
                r.Offset((float)floor(m_area.right - (float)m_width * m_k), m_area.top);
                break;
            case 6:
                r.left = 0;
                r.right = (float)m_width * m_k;
                r.bottom = (float)m_width * m_k;
                r.top = 0;
                r.Offset((float)floor(m_area.right - (float)m_width * m_k),
                         (float)floor(m_area.bottom - (float)m_width * m_k));
                break;
        }

        TEXTURED_FACE *q = &m_quad[band * 6];

        q[0].x = r.left;
        q[1].x = r.left;
        q[2].x = r.right;
        q[0].y = r.top;
        q[1].y = r.bottom;
        q[2].y = r.top;
        q[3].x = r.right;
        q[4].x = r.left;
        q[5].x = r.right;
        q[3].y = r.top;
        q[4].y = r.bottom;
        q[5].y = r.bottom;
    }
}

// 0x10002070: the band quads, with the full palette save/restore.
void WS_BACKGROUND::DrawQuads()
{
    dword old17, out17;
    dword old1B, out1B;
    dword old03, out03;
    dword old12, out12;
    dword old11, out11;

    old17 = m_service->GetRenderState(RENDER_STATE_ZFUNC, (dword)&out17);
    old1B = m_service->GetRenderState(RENDER_STATE_ALPHABLENDENABLE, (dword)&out1B);
    old03 = m_service->GetRenderState(RENDER_STATE_TEXTUREADDRESS, (dword)&out03);
    old12 = m_service->GetRenderState(RENDER_STATE_TEXTUREMIN, (dword)&out12);
    old11 = m_service->GetRenderState(RENDER_STATE_TEXTUREMAG, (dword)&out11);

    m_service->SetRenderState(RENDER_STATE_ZFUNC, RENDER_COMPARE_ALWAYS);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    m_service->SetRenderState(RENDER_STATE_TEXTUREADDRESS, RENDER_TADDRESS_CLAMP);
    m_service->SetRenderState(RENDER_STATE_TEXTUREMIN, RENDER_FILTER_NEAREST);
    m_service->SetRenderState(RENDER_STATE_TEXTUREMAG, RENDER_FILTER_NEAREST);

    for (int band = 0; band < 8; ++band)
    {
        m_service->DrawProjectedTriangles((dword)&m_quad[band * 6], m_border);
        m_service->DrawProjectedTriangles((dword)&m_quad[band * 6 + 3], m_border);
    }

    if (!old17)
        m_service->SetRenderState(RENDER_STATE_ZFUNC, out17);

    if (!old1B)
        m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, out1B);

    if (!old03)
        m_service->SetRenderState(RENDER_STATE_TEXTUREADDRESS, out03);

    if (!old12)
        m_service->SetRenderState(RENDER_STATE_TEXTUREMIN, out12);

    if (!old11)
        m_service->SetRenderState(RENDER_STATE_TEXTUREMAG, out11);
}
