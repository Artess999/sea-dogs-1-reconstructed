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

    char texturePath[MAX_PATH];
    wsprintfA(texturePath, "icons\\%s_a.tf", name);
    m_texActive = m_service->LoadTextureResource((dword)texturePath);
    wsprintfA(texturePath, "icons\\%s_n.tf", name);
    m_texNormal = m_service->LoadTextureResource((dword)texturePath);
    RECT rect;
    memset(&rect, 0, sizeof(rect));
    rect.right = 64;
    rect.bottom = 50;
    RECT texRect;
    memset(&texRect, 0, sizeof(texRect));
    texRect.right = 64;
    texRect.bottom = 64;
    RECT srcRect;
    memset(&srcRect, 0, sizeof(srcRect));
    srcRect.right = 64;
    srcRect.bottom = 50;
    m_quad.SetupEx(m_texNormal, rect, m_service, texRect, srcRect);
    return 1;
}

dword SQC_ACTION_ICON::SetActive(dword active)
{
    m_active = active;
    return active;
}

void SQC_ACTION_ICON::Draw(RECT *rect)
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
        m_quad.SetupEx(m_texActive, *rect, m_service, texRect, srcRect);
        m_quad.SetColor(0x00FFFFFF);
    }
    else
    {
        m_quad.SetupEx(m_texNormal, *rect, m_service, texRect, srcRect);
        m_quad.SetColor(0x008F8F8F);
    }
    m_quad.SetRect(rect);
}

SQC_COMMAND::SQC_COMMAND()
{
    m_api = 0;
    m_service = 0;
    m_visible = 0;
    m_texture = 0;
    m_font = INVALID_FONT;
    m_textWidth = 0;
    m_text[0] = 0;
}

SQC_COMMAND::~SQC_COMMAND()
{
    if (m_api && m_font > 0)
    {
        m_api->ReleaseFontPage(m_font);
    }
}

int SQC_COMMAND::Setup(VAPI *api, SERVICE *service)
{
    m_api = api;
    if (!api)
        return 0;
    m_service = service;
    if (!service)
        return 0;

    strcpy(m_text, "No command");
    m_texture = m_service->LoadTextureResource((dword) "icons\\command_text.tf");
    RECT rect;
    memset(&rect, 0, sizeof(rect));
    rect.right = 128;
    rect.bottom = 20;
    RECT texRect;
    memset(&texRect, 0, sizeof(texRect));
    texRect.right = 128;
    texRect.bottom = 128;
    RECT srcRect;
    memset(&srcRect, 0, sizeof(srcRect));
    srcRect.right = 128;
    srcRect.bottom = 20;
    m_quad.SetupEx(m_texture, rect, m_service, texRect, srcRect);
    m_font = m_api->LoadFontPage("arial", 10, 0);
    m_api->SetCurrentFontPage(m_font);
    m_textWidth = m_api->MeasureCurrentText(m_text);
    return 1;
}

dword SQC_COMMAND::SetText(const char *text)
{
    if (text)
    {
        strncpy(m_text, text, SQUAD_CONTROL_TEXT_CAPACITY - 1);
        m_text[SQUAD_CONTROL_TEXT_CAPACITY - 1] = 0;
    }
    else
    {
        m_text[0] = 0;
    }
    if (m_api)
    {
        m_api->SetCurrentFontPage(m_font);
        m_textWidth = m_api->MeasureCurrentText(m_text);
    }
    return m_textWidth;
}

void SQC_COMMAND::Draw(RECT *rect)
{
    m_visible = 1;
    RECT texRect;
    memset(&texRect, 0, sizeof(texRect));
    texRect.right = 128;
    texRect.bottom = 32;
    RECT srcRect = {0, 0, 128, 20};
    m_quad.SetupEx(m_texture, *rect, m_service, texRect, srcRect);
    m_quad.SetRect(rect);
    RECT_F pos;
    pos.left = (float)rect->left;
    pos.top = (float)rect->top;
    pos.left += (float)(128 - (int)m_textWidth) * 0.5f;
    pos.top += 2.0f;
    m_api->SetCurrentFontPage(m_font);
    m_api->SetFontColor(0, 0, 0);
    m_api->SetFontCacheClipRect(0);
    m_api->DrawCurrentPageText(TruncToDword(pos.left), TruncToDword(pos.top), m_text);
}
