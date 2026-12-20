#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Boarding.h"

CBOARDING_HUD::CBOARDING_HUD()
{
    m_api = 0;
    m_service = 0;
    m_texBg = (dword)-1;
    m_font = (dword)-1;
    m_alpha = 0.0f;
}

CBOARDING_HUD::~CBOARDING_HUD()
{
}

byte CBOARDING_HUD::Setup(VAPI *api, BRD_SERVICE *service, PLAYER *player, float x, float y, byte left)
{
    if (!api || !service || !player)
        return 0;

    m_api = api;
    m_left = left;
    m_service = service;
    m_player = player;

    m_texBg = service->s06(left ? aBoardingBrdLef : aBoardingBrdRig);
    m_texMask = service->s06(aBoardingBrdMas);
    m_texEnergy = service->s06(aBoardingEngybr);
    m_font = api->v16(aFontsFont10hTf_0, aFontsFont10hTf);
    if (m_font == (dword)-1 || m_texBg == (dword)-1)
        return 0;

    for (int i = 0; i < 4; ++i)
    {
        m_facesA[i].color = 0x00FFFFFF;
        m_facesA[i].back = 0xFF000000;
        m_facesA[i].u = 0.5f;
        m_facesA[i].v = 2.0f;
        m_facesE[i] = m_facesA[i];
        m_facesC[i].back = 0xFF000000;
        m_facesC[i].u = 0.5f;
        m_facesC[i].v = 2.0f;
        m_facesD[i].back = 0xFF000000;
        m_facesD[i].u = 0.5f;
        m_facesD[i].v = 2.0f;
    }

    m_facesA[0].x = x;
    m_facesA[0].y = y;
    m_facesA[0].a = 0.0f;
    m_facesA[0].b = 0.0f;
    m_facesA[1].x = x + 256.0f;
    m_facesA[1].y = y;
    m_facesA[1].a = 1.0f;
    m_facesA[1].b = 0.0f;
    m_facesA[2].x = x;
    m_facesA[2].y = y + 64.0f;
    m_facesA[2].a = 0.0f;
    m_facesA[2].b = 1.0f;
    m_facesA[3].x = x + 256.0f;
    m_facesA[3].y = y + 64.0f;
    m_facesA[3].a = 1.0f;
    m_facesA[3].b = 1.0f;

    for (int j = 0; j < 4; ++j)
    {
        m_facesB[j] = m_facesA[j];
        m_facesB[j].color = 0;
    }

    m_facesC[0].a = 0.0f;
    m_facesC[0].b = 0.0f;
    m_facesC[1].a = 1.0f;
    m_facesC[1].b = 0.0f;
    m_facesC[2].a = 0.0f;
    m_facesC[2].b = 1.0f;
    m_facesC[3].a = 1.0f;
    m_facesC[3].b = 1.0f;

    m_facesD[0].a = 0.0f;
    m_facesD[0].b = 0.0f;
    m_facesD[1].a = 1.0f;
    m_facesD[1].b = 0.0f;
    m_facesD[2].a = 0.0f;
    m_facesD[2].b = 1.0f;
    m_facesD[3].a = 1.0f;
    m_facesD[3].b = 1.0f;

    sprintf(m_textB, "%i", player->GetStat(6));
    BRD_FONT_OBJECT *fontObj = (BRD_FONT_OBJECT *)api->v13(m_font);
    int width = api->v17(m_font, m_textB);
    float leftOffset = left ? 238.0f : 46.0f;
    m_maxValue = player->m_ship.m_crewCur;
    m_rectB.left = leftOffset + x;
    m_rectB.top = y + 48.0f;
    m_rectB.right = (float)width + m_rectB.left;
    m_rectB.bottom = (float)fontObj->fontHeight + m_rectB.top;

    float fh = (float)fontObj->fontHeight;
    m_rectA.top = (32.0f - fh) * 0.5f + y;
    m_rectA.bottom = m_rectA.top + fh;

    SetHealth(1.0f);
    SetPower(1.0f, 0);
    return 1;
}

void CBOARDING_HUD::SetPosition(float x, float y)
{
    m_facesE[0].x = x;
    m_facesE[1].x = x + 64.0f;
    m_facesE[2].x = x;
    m_facesE[0].y = y;
    m_facesE[0].a = 0.0f;
    m_facesE[0].b = 0.0f;
    m_facesE[1].y = y;
    m_facesE[1].b = 0.0f;
    m_facesE[2].y = y + 50.0f;
    m_facesE[2].a = 0.0f;
    m_facesE[3].x = x + 64.0f;
    m_facesE[3].y = y + 50.0f;
    m_facesE[1].a = 1.0f;
    m_facesE[2].b = 0.78125f;
    m_facesE[3].a = 1.0f;
    m_facesE[3].b = 0.78125f;
}

void CBOARDING_HUD::Draw()
{
    m_service->s27(0x16, 1);
    m_service->s27(7, 0);
    m_service->s27(0x0E, 0);
    m_service->s27(0x1B, 0);
    m_service->s27(0x0F, 0);
    m_service->s12(&m_facesB[0], (dword)-1);
    m_service->s12(&m_facesB[1], (dword)-1);
    m_service->s12(&m_facesC[0], m_texMask);
    m_service->s12(&m_facesC[1], m_texMask);
    m_service->s12(&m_facesD[0], m_texMask);
    m_service->s12(&m_facesD[1], m_texMask);
    m_service->s12(&m_facesA[0], m_texBg);
    m_service->s12(&m_facesA[1], m_texBg);

    if (m_alpha != 0.0f)
    {
        m_service->s27(0x1B, 1);
        m_service->s27(0x13, 5);
        m_service->s27(0x14, 6);
        m_service->s12(&m_facesE[0], m_texEnergy);
        m_service->s12(&m_facesE[1], m_texEnergy);
        m_service->s27(0x1B, 0);
    }

    m_service->s27(0x0E, 1);
    m_service->s27(7, 1);
    m_service->s27(0x16, 3);

    m_api->v23(m_rectB, 0);
    m_api->v21(m_font, &m_rectB, m_textB, 0);

    sprintf(m_textA, "%i", m_player->m_ship.m_crewCur);
    int width = m_api->v17(m_font, m_textA);
    float offset = m_left ? 4.0f : 227.0f;
    float left = ((25.0f - (float)width) * 0.5f + m_facesA[0].x) + offset;
    m_rectA.left = left;
    m_rectA.right = left + (float)width;

    m_api->v23(m_rectA, 0);
    m_api->v21(m_font, &m_rectA, m_textA, 0);
}

void CBOARDING_HUD::SetHealth(float value)
{
    if (value < 0.0f)
        value = 0.0f;
    else if (value > 1.0f)
        value = 1.0f;

    int newHp = (int)((double)m_maxValue * value);
    m_player->m_ship.m_crewCur = newHp;
    if (newHp == 0 && value > 0.0f)
        m_player->m_ship.m_crewCur = 1;

    float v5 = value + value;
    if (v5 > 1.0f)
        v5 = 1.0f;
    float v15 = (1.0f - v5) * 50.0f;
    dword color = ((dword)((int)((1.0f - v5) * 255.0f)) << 8) | (dword)((int)(v5 * 90.0f + v15));
    color = (color << 8) | (dword)((int)(v5 * 155.0f + v15));

    m_facesC[0].color = color;
    m_facesC[1].color = color;
    m_facesC[2].color = color;
    m_facesC[3].color = color;

    float v8 = m_facesA[0].y + 8.0f;
    m_facesC[0].y = v8;
    m_facesC[1].y = v8;
    float v11 = m_facesA[0].y + 23.0f;
    m_facesC[2].y = v11;
    m_facesC[3].y = v11;

    float v12 = m_facesA[0].x;
    float x0;
    float x1;
    if (m_left)
    {
        x0 = v12 + 35.0f;
        m_facesC[0].x = x0;
        x1 = value * 104.0f + m_facesA[0].x + 35.0f;
        m_facesC[1].x = x1;
    }
    else
    {
        float v14 = v12 + 257.0f;
        float v16 = v14;
        x0 = v14 - 35.0f;
        m_facesC[0].x = x0;
        x1 = v16 - (value * 104.0f + 35.0f);
        m_facesC[1].x = x1;
    }
    m_facesC[2].x = x0;
    m_facesC[3].x = x1;
}

void CBOARDING_HUD::SetPower(float value, int mode)
{
    if (value < 0.0f)
        value = 0.0f;
    else if (value > 1.0f)
        value = 1.0f;

    dword color;
    switch (mode)
    {
        case 1:
            color = 0x009F9F00;
            break;
        case 2:
            color = 0x00FF9F00;
            break;
        case 3:
            color = 0x00FF8020;
            break;
        case 4:
            color = 0x00FF8080;
            break;
        default:
            color = 0x00009F00;
            break;
    }

    float v4 = m_facesA[0].y + 41.0f;
    m_facesD[0].color = color;
    m_facesD[1].color = color;
    m_facesD[2].color = color;
    m_facesD[3].color = color;
    m_facesD[0].y = v4;
    m_facesD[1].y = v4;
    float v6 = m_facesA[0].y + 54.0f;
    m_facesD[2].y = v6;
    m_facesD[3].y = v6;

    float v7 = m_facesA[0].x;
    float x0;
    float x1;
    if (m_left)
    {
        x0 = v7 + 8.0f;
        m_facesD[0].x = x0;
        x1 = value * 133.0f + m_facesA[0].x + 8.0f;
        m_facesD[1].x = x1;
    }
    else
    {
        float v9 = v7 + 257.0f;
        float v11 = v9;
        x0 = v9 - 8.0f;
        m_facesD[0].x = x0;
        x1 = v11 - (value * 133.0f + 8.0f);
        m_facesD[1].x = x1;
    }
    m_facesD[2].x = x0;
    m_facesD[3].x = x1;
}

void CBOARDING_HUD::SetAlpha(float alpha)
{
    if (alpha > 1.0f)
    {
        float v3 = alpha - 1.0f;
        m_alpha = v3;
        if (v3 > 1.0f)
            m_alpha = 1.0f;
        dword v4 = ((dword)(int)(m_alpha * 255.0f)) << 24;
        m_facesE[0].color = v4 | (m_facesE[0].color & 0xFFFFFF);
        m_facesE[1].color = v4 | (m_facesE[1].color & 0xFFFFFF);
        m_facesE[2].color = v4 | (m_facesE[2].color & 0xFFFFFF);
        m_facesE[3].color = v4 | (m_facesE[3].color & 0xFFFFFF);
    }
    else
    {
        m_alpha = 0.0f;
    }
}
