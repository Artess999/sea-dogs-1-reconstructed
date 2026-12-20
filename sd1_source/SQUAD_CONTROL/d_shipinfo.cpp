#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

SQC_SHIP_INFO::~SQC_SHIP_INFO()
{
    if ((int)m_font > 0)
        m_api->v89((dword)m_font);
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

    m_texture = service->v06(aIconsShipInfoT);
    RECT rcA = {0, 0, 320, 50};
    RECT rcC = {0, 0, 256, 50};
    RECT rcB = {0, 0, 256, 256};
    m_quad.SetupEx(m_texture, rcA, service, rcB, rcC);
    m_font = api->v87(aArial, 10, 0);
    return 1;
}

void SQC_SHIP_INFO::SetSystem(SQC_SYSTEM *system)
{
    m_system = system;
}

void SQC_SHIP_INFO::Draw(RECT *rc)
{
    unsigned char weapon = (unsigned char)m_system->m_534;
    int v3 = 0;
    int v4 = 0;
    int v5 = 0;
    int v6 = 0;
    switch (weapon)
    {
        case 'C':
            v3 = 0;
            v4 = 256;
            v5 = 0;
            v6 = 50;
            break;
        case 'G':
            v3 = 0;
            v4 = 256;
            v5 = 50;
            v6 = 100;
            break;
        case 'K':
            v3 = 0;
            v4 = 256;
            v5 = 100;
            v6 = 150;
            break;
        case 'B':
            v3 = 0;
            v4 = 256;
            v5 = 150;
            v6 = 200;
            break;
        default:
            v3 = 0;
            v4 = 0;
            v5 = 0;
            v6 = 0;
            break;
    }

    RECT srcRect = {v3, v5, v4, v6};
    RECT texRect = {0, 0, 256, 256};
    m_quad.SetupEx(m_texture, *rc, m_service, texRect, srcRect);
    m_quad.SetRect(rc);
    m_api->v88((dword)m_font);

    RECT_F box;
    box.left = (float)rc->left;
    box.right = (float)rc->right;
    box.bottom = (float)rc->bottom;
    box.top = (float)rc->top;
    m_api->v23(box, 0);

    float x = (float)rc->left + 15.0f;
    float y = (float)rc->top + 6.0f;
    wsprintfA(g_sqzTextBuffer, m_format, (int)(m_system->m_7F4 * 100.0f), m_system->m_52C, m_system->m_51C);
    m_api->v22(0);
    m_api->v90(255, 255, 255);
    m_api->v94(TruncToDword(x), TruncToDword(y), g_sqzTextBuffer);

    dword count = m_system->GetByNameA(aCannonballs);
    wsprintfA(g_sqzTextBuffer, aD, count);
    x = (float)(rc->left + 30);
    y = (float)(rc->top + 28);
    if (weapon == 'C')
        m_api->v90(0, 0, 0);
    else
        m_api->v90(255, 255, 255);
    m_api->v94(TruncToDword(x), TruncToDword(y), g_sqzTextBuffer);

    count = m_system->GetByNameA(aGrapes);
    wsprintfA(g_sqzTextBuffer, aD_0, count);
    x = (float)(rc->left + 92);
    y = (float)(rc->top + 28);
    if (weapon == 'G')
        m_api->v90(0, 0, 0);
    else
        m_api->v90(255, 255, 255);
    m_api->v94(TruncToDword(x), TruncToDword(y), g_sqzTextBuffer);

    count = m_system->GetByNameA(aKnippels);
    wsprintfA(g_sqzTextBuffer, aD_1, count);
    x = (float)(rc->left + 154);
    y = (float)(rc->top + 28);
    if (weapon == 'K')
        m_api->v90(0, 0, 0);
    else
        m_api->v90(255, 255, 255);
    m_api->v94(TruncToDword(x), TruncToDword(y), g_sqzTextBuffer);

    count = m_system->GetByNameA(aBombs);
    wsprintfA(g_sqzTextBuffer, aD_2, count);
    x = (float)(rc->left + 216);
    y = (float)(rc->top + 28);
    if (weapon == 'B')
        m_api->v90(0, 0, 0);
    else
        m_api->v90(255, 255, 255);
    m_api->v94(TruncToDword(x), TruncToDword(y), g_sqzTextBuffer);
}

void SQC_SHIP_INFO::SetFormat(const char *text)
{
    if (text)
        strcpy(m_format, text);
}
