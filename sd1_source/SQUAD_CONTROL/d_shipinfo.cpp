#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

SQC_SHIP_INFO::SQC_SHIP_INFO()
{
    m_api = 0;
    m_service = 0;
    m_format[0] = 0;
    m_system = 0;
    m_texture = 0;
    m_font = INVALID_FONT;
}

SQC_SHIP_INFO::~SQC_SHIP_INFO()
{
    if (m_api && m_font > 0)
    {
        m_api->ReleaseFontPage(m_font);
    }
}

int SQC_SHIP_INFO::Init(VAPI *api, SERVICE *service)
{
    m_api = api;
    if (!api)
        return 0;

    m_format[0] = 0;
    m_service = service;
    if (!service)
        return 0;

    m_texture = service->LoadTextureResource((dword) "icons\\ship_info.tf");
    RECT rect;
    memset(&rect, 0, sizeof(rect));
    rect.right = 320;
    rect.bottom = 50;
    RECT texRect;
    memset(&texRect, 0, sizeof(texRect));
    texRect.right = 256;
    texRect.bottom = 256;
    RECT srcRect;
    memset(&srcRect, 0, sizeof(srcRect));
    srcRect.right = 256;
    srcRect.bottom = 50;
    m_quad.SetupEx(m_texture, rect, m_service, texRect, srcRect);
    m_font = m_api->LoadFontPage("arial", 10, 0);
    return 1;
}

void SQC_SHIP_INFO::SetSystem(PLAYER *system)
{
    m_system = system;
}

void SQC_SHIP_INFO::Draw(RECT *rect)
{
    RECT texRect;
    memset(&texRect, 0, sizeof(texRect));
    texRect.right = 256;
    texRect.bottom = 256;
    RECT srcRect;
    memset(&srcRect, 0, sizeof(srcRect));
    char weapon = m_system->m_ship.m_ammoName[0];
    switch (weapon)
    {
        case 'C':
            srcRect.left = 0;
            srcRect.right = 256;
            srcRect.top = 0;
            srcRect.bottom = 50;
            break;
        case 'G':
            srcRect.left = 0;
            srcRect.right = 256;
            srcRect.top = 50;
            srcRect.bottom = 100;
            break;
        case 'K':
            srcRect.left = 0;
            srcRect.right = 256;
            srcRect.top = 100;
            srcRect.bottom = 150;
            break;
        case 'B':
            srcRect.left = 0;
            srcRect.right = 256;
            srcRect.top = 150;
            srcRect.bottom = 200;
            break;
    }

    m_quad.SetupEx(m_texture, *rect, m_service, texRect, srcRect);
    m_quad.SetRect(rect);
    m_api->SetCurrentFontPage(m_font);

    RECT_F box;
    box.left = (float)rect->left;
    box.right = (float)rect->right;
    box.top = (float)rect->top;
    box.bottom = (float)rect->bottom;
    m_api->SetFontClipRect(box, 0);

    box.left += 15.0f;
    box.top += 6.0f;
    wsprintfA(g_textBuffer, m_format, (int)(m_system->m_rig.m_curRig * 100.0f), m_system->m_ship.m_crewCur,
              m_system->m_ship.m_hullCur);
    m_api->SetFontCacheClipRect(0);
    m_api->SetFontColor(255, 255, 255);
    m_api->DrawCurrentPageText(TruncToDword(box.left), TruncToDword(box.top), g_textBuffer);

    dword count = m_system->GetGoodCountByName("Cannonballs");
    wsprintfA(g_textBuffer, "%d", count);
    box.top = (float)(rect->top + 28);
    box.left = (float)(rect->left + 30);
    if (weapon == 'C')
        m_api->SetFontColor(0, 0, 0);
    else
        m_api->SetFontColor(255, 255, 255);
    m_api->DrawCurrentPageText(TruncToDword(box.left), TruncToDword(box.top), g_textBuffer);

    count = m_system->GetGoodCountByName("Grapes");
    wsprintfA(g_textBuffer, "%d", count);
    box.top = (float)(rect->top + 28);
    box.left = (float)(rect->left + 92);
    if (weapon == 'G')
        m_api->SetFontColor(0, 0, 0);
    else
        m_api->SetFontColor(255, 255, 255);
    m_api->DrawCurrentPageText(TruncToDword(box.left), TruncToDword(box.top), g_textBuffer);

    count = m_system->GetGoodCountByName("Knippels");
    wsprintfA(g_textBuffer, "%d", count);
    box.top = (float)(rect->top + 28);
    box.left = (float)(rect->left + 154);
    if (weapon == 'K')
        m_api->SetFontColor(0, 0, 0);
    else
        m_api->SetFontColor(255, 255, 255);
    m_api->DrawCurrentPageText(TruncToDword(box.left), TruncToDword(box.top), g_textBuffer);

    count = m_system->GetGoodCountByName("Bombs");
    wsprintfA(g_textBuffer, "%d", count);
    box.top = (float)(rect->top + 28);
    box.left = (float)(rect->left + 216);
    if (weapon == 'B')
        m_api->SetFontColor(0, 0, 0);
    else
        m_api->SetFontColor(255, 255, 255);
    m_api->DrawCurrentPageText(TruncToDword(box.left), TruncToDword(box.top), g_textBuffer);
}

void SQC_SHIP_INFO::SetFormat(const char *text)
{
    if (text)
        strcpy(m_format, text);
}
