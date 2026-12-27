#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

SQC_SHIP_INFO::~SQC_SHIP_INFO()
{
    if ((int)m_font > 0)
        m_api->ReleaseFontPage((dword)m_font);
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

    m_texture = service->LoadTextureResource((dword)g_strIconsShipInfoTf);
    RECT rc;
    memset(&rc, 0, sizeof(rc));
    rc.right = 320;
    rc.bottom = 50;
    RECT texRect;
    memset(&texRect, 0, sizeof(texRect));
    texRect.right = 256;
    texRect.bottom = 256;
    RECT srcRect;
    memset(&srcRect, 0, sizeof(srcRect));
    srcRect.right = 256;
    srcRect.bottom = 50;
    m_quad.SetupEx(m_texture, rc, m_service, texRect, srcRect);
    m_font = m_api->LoadFontPage(g_strArial_2, 10, 0);
    return 1;
}

void SQC_SHIP_INFO::SetSystem(PLAYER *system)
{
    m_system = system;
}

void SQC_SHIP_INFO::Draw(RECT *rc)
{
    RECT texRect;
    memset(&texRect, 0, sizeof(texRect));
    texRect.right = 256;
    texRect.bottom = 256;
    RECT srcRect;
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

    m_quad.SetupEx(m_texture, *rc, m_service, texRect, srcRect);
    m_quad.SetRect(rc);
    m_api->SetCurrentFontPage((dword)m_font);

    RECT_F box;
    box.left = (float)rc->left;
    box.right = (float)rc->right;
    box.top = (float)rc->top;
    box.bottom = (float)rc->bottom;
    m_api->SetFontClipRect(box, 0);

    box.left += 15.0f;
    box.top += 6.0f;
    wsprintfA(g_textBuffer, m_format, (int)(m_system->m_rig.m_curRig * 100.0f), m_system->m_ship.m_crewCur,
              m_system->m_ship.m_hullCur);
    m_api->SetFontCacheClipRect(0);
    m_api->SetFontColor(255, 255, 255);
    m_api->DrawCurrentPageText(TruncToDword(box.left), TruncToDword(box.top), g_textBuffer);

    dword count = m_system->GetGoodCountByName(g_strCannonballs);
    wsprintfA(g_textBuffer, g_strFormatInt, count);
    box.top = (float)(rc->top + 28);
    box.left = (float)(rc->left + 30);
    if (weapon == 'C')
        m_api->SetFontColor(0, 0, 0);
    else
        m_api->SetFontColor(255, 255, 255);
    m_api->DrawCurrentPageText(TruncToDword(box.left), TruncToDword(box.top), g_textBuffer);

    count = m_system->GetGoodCountByName(g_strGrapes);
    wsprintfA(g_textBuffer, g_strFormatInt_2, count);
    box.top = (float)(rc->top + 28);
    box.left = (float)(rc->left + 92);
    if (weapon == 'G')
        m_api->SetFontColor(0, 0, 0);
    else
        m_api->SetFontColor(255, 255, 255);
    m_api->DrawCurrentPageText(TruncToDword(box.left), TruncToDword(box.top), g_textBuffer);

    count = m_system->GetGoodCountByName(g_strKnippels);
    wsprintfA(g_textBuffer, g_strFormatInt_3, count);
    box.top = (float)(rc->top + 28);
    box.left = (float)(rc->left + 154);
    if (weapon == 'K')
        m_api->SetFontColor(0, 0, 0);
    else
        m_api->SetFontColor(255, 255, 255);
    m_api->DrawCurrentPageText(TruncToDword(box.left), TruncToDword(box.top), g_textBuffer);

    count = m_system->GetGoodCountByName(g_strBombs);
    wsprintfA(g_textBuffer, g_strFormatInt_4, count);
    box.top = (float)(rc->top + 28);
    box.left = (float)(rc->left + 216);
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
