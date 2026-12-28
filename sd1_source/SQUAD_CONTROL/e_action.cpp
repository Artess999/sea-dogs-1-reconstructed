#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

SQC_ACTION_ICON::SQC_ACTION_ICON()
{
    m_active = 0;
}

int SQC_ACTION_ICON::Setup(VAPI *api, SERVICE *service, const char *name)
{
    m_api = api;
    if (!api)
        return 0;
    m_service = service;
    if (!service)
        return 0;

    char buf[260];
    wsprintfA(buf, g_strIconsActionActiveTfFormat, name);
    m_texActive = m_service->LoadTextureResource((dword)buf);
    wsprintfA(buf, g_strIconsActionNormalTfFormat, name);
    m_texNormal = m_service->LoadTextureResource((dword)buf);
    RECT rc;
    memset(&rc, 0, sizeof(rc));
    rc.right = 64;
    rc.bottom = 50;
    RECT texRect;
    memset(&texRect, 0, sizeof(texRect));
    texRect.right = 64;
    texRect.bottom = 64;
    RECT srcRect;
    memset(&srcRect, 0, sizeof(srcRect));
    srcRect.right = 64;
    srcRect.bottom = 50;
    m_quad.SetupEx(m_texNormal, rc, m_service, texRect, srcRect);
    return 1;
}

dword SQC_ACTION_ICON::SetActive(dword active)
{
    m_active = active;
    return active;
}

void SQC_ACTION_ICON::Draw(RECT *rc)
{
    RECT texRect;
    memset(&texRect, 0, sizeof(texRect));
    texRect.right = 64;
    texRect.bottom = 64;
    RECT srcRect;
    srcRect.left = 0;
    srcRect.top = 0;
    srcRect.right = 64;
    srcRect.bottom = 50;
    if (m_active)
    {
        m_quad.SetupEx(m_texActive, *rc, m_service, texRect, srcRect);
        m_quad.SetColor(0x00FFFFFF);
    }
    else
    {
        m_quad.SetupEx(m_texNormal, *rc, m_service, texRect, srcRect);
        m_quad.SetColor(0x008F8F8F);
    }
    m_quad.SetRect(rc);
}

SQC_COMMAND::SQC_COMMAND()
{
    m_visible = 0;
    m_font = INVALID_FONT;
}

SQC_COMMAND::~SQC_COMMAND()
{
    if ((int)m_font > 0)
        m_api->ReleaseFontPage((dword)m_font);
}

int SQC_COMMAND::Setup(VAPI *api, SERVICE *service)
{
    m_api = api;
    if (!api)
        return 0;
    m_service = service;
    if (!service)
        return 0;

    strcpy(m_text, g_strNoCommand);
    m_texture = m_service->LoadTextureResource((dword)g_strIconsCommandTextTf);
    RECT rc;
    memset(&rc, 0, sizeof(rc));
    rc.right = 128;
    rc.bottom = 20;
    RECT texRect;
    memset(&texRect, 0, sizeof(texRect));
    texRect.right = 128;
    texRect.bottom = 128;
    RECT srcRect;
    memset(&srcRect, 0, sizeof(srcRect));
    srcRect.right = 128;
    srcRect.bottom = 20;
    m_quad.SetupEx(m_texture, rc, m_service, texRect, srcRect);
    m_font = m_api->LoadFontPage(g_strArial, 10, 0);
    m_api->SetCurrentFontPage((dword)m_font);
    m_textWidth = m_api->MeasureCurrentText(m_text);
    return 1;
}

dword SQC_COMMAND::SetText(const char *text)
{
    strcpy(m_text, text);
    m_api->SetCurrentFontPage((dword)m_font);
    m_textWidth = m_api->MeasureCurrentText(m_text);
    return m_textWidth;
}

void SQC_COMMAND::Draw(RECT *rc)
{
    m_visible = 1;
    RECT texRect;
    memset(&texRect, 0, sizeof(texRect));
    texRect.right = 128;
    texRect.bottom = 32;
    RECT srcRect = {0, 0, 128, 20};
    m_quad.SetupEx(m_texture, *rc, m_service, texRect, srcRect);
    m_quad.SetRect(rc);
    RECT_F pos;
    pos.left = (float)rc->left;
    pos.top = (float)rc->top;
    pos.left += (float)(128 - (int)m_textWidth) * 0.5f;
    pos.top += 2.0f;
    m_api->SetCurrentFontPage((dword)m_font);
    m_api->SetFontColor(0, 0, 0);
    m_api->SetFontCacheClipRect(0);
    m_api->DrawCurrentPageText(TruncToDword(pos.left), TruncToDword(pos.top), m_text);
}
