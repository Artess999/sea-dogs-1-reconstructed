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
    RECT rc = {0, 0, 320, 50};
    RECT srcRect = {0, 0, 256, 50};
    RECT texRect = {0, 0, 256, 256};
    m_quad.SetupEx(m_texture, rc, service, texRect, srcRect);
    m_font = api->LoadFontPage(g_strArial_2, 10, 0);
    return 1;
}

void SQC_SHIP_INFO::SetSystem(SQC_SYSTEM *system)
{
    m_system = system;
}

void SQC_SHIP_INFO::Draw(RECT *rc)
{
    unsigned char weapon = (unsigned char)m_system->m_cannonType;
    int srcLeft = 0;
    int srcRight = 0;
    int srcTop = 0;
    int srcBottom = 0;
    switch (weapon)
    {
        case 'C':
            srcLeft = 0;
            srcRight = 256;
            srcTop = 0;
            srcBottom = 50;
            break;
        case 'G':
            srcLeft = 0;
            srcRight = 256;
            srcTop = 50;
            srcBottom = 100;
            break;
        case 'K':
            srcLeft = 0;
            srcRight = 256;
            srcTop = 100;
            srcBottom = 150;
            break;
        case 'B':
            srcLeft = 0;
            srcRight = 256;
            srcTop = 150;
            srcBottom = 200;
            break;
        default:
            srcLeft = 0;
            srcRight = 0;
            srcTop = 0;
            srcBottom = 0;
            break;
    }

    RECT srcRect = {srcLeft, srcTop, srcRight, srcBottom};
    RECT texRect = {0, 0, 256, 256};
    m_quad.SetupEx(m_texture, *rc, m_service, texRect, srcRect);
    m_quad.SetRect(rc);
    m_api->SetCurrentFontPage((dword)m_font);

    RECT_F box;
    box.left = (float)rc->left;
    box.right = (float)rc->right;
    box.bottom = (float)rc->bottom;
    box.top = (float)rc->top;
    m_api->SetFontClipRect(box, 0);

    float x = (float)rc->left + 15.0f;
    float y = (float)rc->top + 6.0f;
    wsprintfA(g_textBuffer, m_format, (int)(m_system->m_curRig * 100.0f), m_system->m_crewCur, m_system->m_hullCur);
    m_api->SetFontCacheClipRect(0);
    m_api->SetFontColor(255, 255, 255);
    m_api->DrawCurrentPageText(TruncToDword(x), TruncToDword(y), g_textBuffer);

    dword count = m_system->GetGoodCountByName(g_strCannonballs);
    wsprintfA(g_textBuffer, g_strFormatInt, count);
    x = (float)(rc->left + 30);
    y = (float)(rc->top + 28);
    if (weapon == 'C')
        m_api->SetFontColor(0, 0, 0);
    else
        m_api->SetFontColor(255, 255, 255);
    m_api->DrawCurrentPageText(TruncToDword(x), TruncToDword(y), g_textBuffer);

    count = m_system->GetGoodCountByName(g_strGrapes);
    wsprintfA(g_textBuffer, g_strFormatInt_2, count);
    x = (float)(rc->left + 92);
    y = (float)(rc->top + 28);
    if (weapon == 'G')
        m_api->SetFontColor(0, 0, 0);
    else
        m_api->SetFontColor(255, 255, 255);
    m_api->DrawCurrentPageText(TruncToDword(x), TruncToDword(y), g_textBuffer);

    count = m_system->GetGoodCountByName(g_strKnippels);
    wsprintfA(g_textBuffer, g_strFormatInt_3, count);
    x = (float)(rc->left + 154);
    y = (float)(rc->top + 28);
    if (weapon == 'K')
        m_api->SetFontColor(0, 0, 0);
    else
        m_api->SetFontColor(255, 255, 255);
    m_api->DrawCurrentPageText(TruncToDword(x), TruncToDword(y), g_textBuffer);

    count = m_system->GetGoodCountByName(g_strBombs);
    wsprintfA(g_textBuffer, g_strFormatInt_4, count);
    x = (float)(rc->left + 216);
    y = (float)(rc->top + 28);
    if (weapon == 'B')
        m_api->SetFontColor(0, 0, 0);
    else
        m_api->SetFontColor(255, 255, 255);
    m_api->DrawCurrentPageText(TruncToDword(x), TruncToDword(y), g_textBuffer);
}

void SQC_SHIP_INFO::SetFormat(const char *text)
{
    if (text)
        strcpy(m_format, text);
}
