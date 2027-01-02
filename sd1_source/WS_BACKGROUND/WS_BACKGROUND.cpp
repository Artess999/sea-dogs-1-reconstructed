#include <windows.h>
#include <math.h>
#include <string.h>
#include "WS_BACKGROUND.h"
#include "ENGINE/ENGINE_SERVER_TYPES.h"
#include "message_cursor.h"

__declspec(dllexport) Entity *CreateEntity(char *name)
{

    WS_BACKGROUND *item = new WS_BACKGROUND;

    if (!item)
        return 0;

    return item;
}

WS_BACKGROUND::WS_BACKGROUND()
{
    m_id = 0;
    m_unused08 = 0;
    m_visible = 0;
    m_level = -1;
    m_api = 0;
    m_service = 0;
    m_width = 0;
    m_height = 0;
    m_texture0 = INVALID_TEXTURE;
    m_texture1 = INVALID_TEXTURE;
    m_texture2 = INVALID_TEXTURE;
    m_border = INVALID_TEXTURE;
    m_font = 0;
    m_k = 0.0f;
    m_textOn = 0;
    m_flags = 0;
    m_altTexture = 0;
    m_current = -1;
    m_enabled = 1;
    m_widget = 0;
    memset(&m_area, 0, sizeof(m_area));
    memset(m_face, 0, sizeof(m_face));
    memset(m_face2, 0, sizeof(m_face2));
    memset(m_face3, 0, sizeof(m_face3));
    memset(m_quad, 0, sizeof(m_quad));
    memset(m_text, 0, sizeof(m_text));
}

BOOL WS_BACKGROUND::Init(void *api)
{
    m_api = (VAPI *)api;
    m_flags = 0;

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

    for (int i = 0; i < (int)(TEXTURED_QUAD_FACE_COUNT); ++i)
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

long WS_BACKGROUND::ProcessMessage(dword iMsg, dword wParam, dword lParam)
{

    return 0;
}

long WS_BACKGROUND::Realize(dword deltaTime, long viewportCode)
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

long WS_BACKGROUND::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return -1;

    MESSAGE_HEAD msg = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_PAYLOAD_CURSOR cursor;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);

    switch (msg.type)
    {
        case MSG_XWINDOWS_SET_ENABLED:
            m_enabled = cursor.PeekWord();
            break;

        case MSG_XWINDOWS_SET_ALTERNATE_TEXTURE:
            if (cursor.PeekWord() == 0)
                m_altTexture = 0;
            else
                m_altTexture = 1;
            break;

        case MSG_XWINDOWS_SET_FLAGS:
            m_flags = cursor.PeekWord();
            break;

        case MSG_XWINDOWS_SET_AREA:
            m_area = cursor.PeekPayloadRect();
            QuadBand();
            break;

        case MSG_XWINDOWS_SET_SCALE:
            m_k = cursor.PeekFloat(0);
            break;

        case MSG_XWINDOWS_SET_RECT:
        {
            m_area = cursor.PeekPayloadRect();

            long size[WS_BACKGROUND_SCREEN_SIZE_COMPONENT_COUNT];
            m_api->GetScreenSize(size);

            m_area.left = m_area.left * (float)size[0];
            m_area.right = m_area.right * (float)size[0];
            m_area.top = m_area.top * (float)size[1];
            m_area.bottom = m_area.bottom * (float)size[1];
            m_area.Floor();

            QuadBand();
            break;
        }

        case MSG_XWINDOWS_SET_TEXT:
        {
            long length = (long)cursor.PeekWord();
            cursor.SkipWords(1);

            if (length < 0)
            {
                length = 0;
            }
            else if (length >= UI_WIDGET_TEXT_CAPACITY)
            {
                length = UI_WIDGET_TEXT_CAPACITY - 1;
            }

            memset(m_text, 0, sizeof(m_text));
            memcpy(m_text, cursor.PeekText(), length);

            m_textOn = 1;
            break;
        }

        case MSG_XWINDOWS_SET_TEXTURE:
            if ((long)cursor.PeekWord() > 0)
                m_texture0 = m_service->LoadTextureResource((dword)cursor.PeekText(4));
            break;

        case MSG_XWINDOWS_SET_BORDER_TEXTURE:
            if ((long)cursor.PeekWord() > 0)
                m_border = m_service->LoadTextureResource((dword)cursor.PeekText(4));
            break;

        case MSG_XWINDOWS_SET_NOTIFY_TARGET:
            m_level = cursor.PeekWord();
            break;

        case MSG_XWINDOWS_SET_FONT:
            m_font = cursor.PeekWord(1);
            break;
    }

    return 0;
}

void WS_BACKGROUND::Faces(dword, float height)
{
    float areaWidth = (m_area.right - m_area.left) * 0.00390625f;
    height = (m_area.bottom - m_area.top) * 0.00390625f;

    m_face[0].a = 0;
    m_face[0].b = 0;
    m_face[1].a = 0;
    m_face[2].b = 0;
    m_face[3].b = 0;
    m_face[4].a = 0;

    m_face[1].b = height;
    m_face[2].a = areaWidth;
    m_face[3].a = areaWidth;
    m_face[4].b = height;
    m_face[5].a = areaWidth;
    m_face[5].b = height;
}

void WS_BACKGROUND::QuadInit()
{
    memset(m_quad, 0, sizeof(m_quad));

    for (int b = 0; b < (int)(BACKGROUND_BAND_COUNT); ++b)
    {
        for (int i = 0; i < (int)(TEXTURED_QUAD_FACE_COUNT); ++i)
        {
            m_quad[b][i].color = 0x0FFFFFF;
            m_quad[b][i].back = 0xFF000000;
            m_quad[b][i].v = 0.5f;
            m_quad[b][i].u = 0.99999f;
        }
    }

    RECT_F base;
    memset(&base, 0, sizeof(base));
    base.right = 0.25f;
    base.bottom = 0.25f;
    RECT_F rect;

    for (int band = 0; band < BACKGROUND_BAND_COUNT; ++band)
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

        m_quad[band][0].a = rect.left;
        m_quad[band][1].a = rect.left;
        m_quad[band][2].a = rect.right;
        m_quad[band][0].b = rect.top;
        m_quad[band][1].b = rect.bottom;
        m_quad[band][2].b = rect.top;
        m_quad[band][3].a = rect.right;
        m_quad[band][4].a = rect.left;
        m_quad[band][5].a = rect.right;
        m_quad[band][3].b = rect.top;
        m_quad[band][4].b = rect.bottom;
        m_quad[band][5].b = rect.bottom;
    }
}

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

    long fontSpan = 0;

    if (m_widget)
        fontSpan = m_widget->m_fontHeight * 2;

    m_face2[0].x = m_area.left;
    m_face2[0].y = m_area.top;
    m_face2[1].x = m_area.left;
    m_face2[1].y = (float)fontSpan + m_area.top;
    m_face2[2].x = m_area.right;
    m_face2[2].y = m_area.top;
    m_face2[3].x = m_area.right;
    m_face2[3].y = m_area.top;
    m_face2[4].x = m_area.left;
    m_face2[4].y = (float)fontSpan + m_area.top;
    m_face2[5].x = m_area.right;
    m_face2[5].y = (float)fontSpan + m_area.top;

    m_face3[0].x = (float)m_width * m_k * 0.5f + m_area.left;
    m_face3[0].y = ((float)fontSpan + m_area.top) - (float)m_width * m_k;
    m_face3[1].x = (float)m_width * m_k * 0.5f + m_area.left;
    m_face3[1].y = (float)fontSpan + m_area.top;
    m_face3[2].x = m_area.right - (float)m_width * m_k * 0.5f;
    m_face3[2].y = ((float)fontSpan + m_area.top) - (float)m_width * m_k;
    m_face3[3].x = m_area.right - (float)m_width * m_k * 0.5f;
    m_face3[3].y = ((float)fontSpan + m_area.top) - (float)m_width * m_k;
    m_face3[4].x = (float)m_width * m_k * 0.5f + m_area.left;
    m_face3[4].y = (float)fontSpan + m_area.top;
    m_face3[5].x = m_area.right - (float)m_width * m_k * 0.5f;
    m_face3[5].y = (float)fontSpan + m_area.top;

    float band_fw = (float)floor(m_area.right - m_area.left);
    float band_fh = (float)floor(m_area.bottom - m_area.top);

    for (long band = 0; band < BACKGROUND_BAND_COUNT; ++band)
    {
        RECT_F bandRect;

        switch (band)
        {
            case 2:
                bandRect.left = 0;
                bandRect.right = band_fw;
                bandRect.bottom = band_w;
                bandRect.top = 0;
                bandRect.Offset(m_area.left, m_area.top);
                break;
            case 3:
                bandRect.left = 0;
                bandRect.right = band_fw;
                bandRect.bottom = band_w;
                bandRect.top = 0;
                bandRect.Offset(m_area.left, (float)floor(m_area.bottom - (float)m_width * m_k));
                break;
            case 0:
                bandRect.left = 0;
                bandRect.right = band_w;
                bandRect.bottom = band_fh;
                bandRect.top = 0;
                bandRect.Offset(m_area.left, m_area.top);
                break;
            case 1:
                bandRect.left = 0;
                bandRect.right = band_w;
                bandRect.bottom = band_fh;
                bandRect.top = 0;
                bandRect.Offset((float)floor(m_area.right - (float)m_width * m_k), m_area.top);
                break;
            case 4:
                bandRect.left = 0;
                bandRect.right = (float)m_width * m_k;
                bandRect.bottom = (float)m_width * m_k;
                bandRect.top = 0;
                bandRect.Offset(m_area.left, m_area.top);
                break;
            case 7:
                bandRect.left = 0;
                bandRect.right = (float)m_width * m_k;
                bandRect.bottom = (float)m_width * m_k;
                bandRect.top = 0;
                bandRect.Offset(m_area.left, (float)floor(m_area.bottom - (float)m_width * m_k));
                break;
            case 5:
                bandRect.left = 0;
                bandRect.right = (float)m_width * m_k;
                bandRect.bottom = (float)m_width * m_k;
                bandRect.top = 0;
                bandRect.Offset((float)floor(m_area.right - (float)m_width * m_k), m_area.top);
                break;
            case 6:
                bandRect.left = 0;
                bandRect.right = (float)m_width * m_k;
                bandRect.bottom = (float)m_width * m_k;
                bandRect.top = 0;
                bandRect.Offset((float)floor(m_area.right - (float)m_width * m_k),
                                (float)floor(m_area.bottom - (float)m_width * m_k));
                break;
        }

        TEXTURED_FACE *quad = m_quad[band];

        quad[0].x = bandRect.left;
        quad[1].x = bandRect.left;
        quad[2].x = bandRect.right;
        quad[0].y = bandRect.top;
        quad[1].y = bandRect.bottom;
        quad[2].y = bandRect.top;
        quad[3].x = bandRect.right;
        quad[4].x = bandRect.left;
        quad[5].x = bandRect.right;
        quad[3].y = bandRect.top;
        quad[4].y = bandRect.bottom;
        quad[5].y = bandRect.bottom;
    }
}

void WS_BACKGROUND::DrawQuads()
{
    dword zFuncStatus, zFuncValue;
    dword alphaResult, alphaSavedValue;
    dword textureAddressStatus, textureAddressSaved;
    dword minFilterResult, minFilterState;
    dword textureMagStateResult, magOldValue;

    zFuncStatus = m_service->GetRenderState(RENDER_STATE_ZFUNC, (dword)&zFuncValue);
    alphaResult = m_service->GetRenderState(RENDER_STATE_ALPHABLENDENABLE, (dword)&alphaSavedValue);
    textureAddressStatus = m_service->GetRenderState(RENDER_STATE_TEXTUREADDRESS, (dword)&textureAddressSaved);
    minFilterResult = m_service->GetRenderState(RENDER_STATE_TEXTUREMIN, (dword)&minFilterState);
    textureMagStateResult = m_service->GetRenderState(RENDER_STATE_TEXTUREMAG, (dword)&magOldValue);

    m_service->SetRenderState(RENDER_STATE_ZFUNC, RENDER_COMPARE_ALWAYS);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    m_service->SetRenderState(RENDER_STATE_TEXTUREADDRESS, RENDER_TADDRESS_CLAMP);
    m_service->SetRenderState(RENDER_STATE_TEXTUREMIN, RENDER_FILTER_NEAREST);
    m_service->SetRenderState(RENDER_STATE_TEXTUREMAG, RENDER_FILTER_NEAREST);

    for (int band = 0; band < (int)(BACKGROUND_BAND_COUNT); ++band)
    {
        m_service->DrawProjectedTriangles((dword)&m_quad[band][0], m_border);
        m_service->DrawProjectedTriangles((dword)&m_quad[band][3], m_border);
    }

    if (!zFuncStatus)
        m_service->SetRenderState(RENDER_STATE_ZFUNC, zFuncValue);

    if (!alphaResult)
        m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, alphaSavedValue);

    if (!textureAddressStatus)
        m_service->SetRenderState(RENDER_STATE_TEXTUREADDRESS, textureAddressSaved);

    if (!minFilterResult)
        m_service->SetRenderState(RENDER_STATE_TEXTUREMIN, minFilterState);

    if (!textureMagStateResult)
        m_service->SetRenderState(RENDER_STATE_TEXTUREMAG, magOldValue);
}
