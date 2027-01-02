#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Boarding.h"

CBOARDING_HUD::CBOARDING_HUD()
{
    m_api = 0;
    m_service = 0;
    m_texBg = INVALID_TEXTURE;
    m_font = INVALID_FONT;
    m_alpha = 0.0f;
}

CBOARDING_HUD::~CBOARDING_HUD()
{
}

byte CBOARDING_HUD::Setup(VAPI *api, SERVICE *service, PLAYER *player, float x, float y, byte isLeft)
{
    if (!api || !service || !player)
        return 0;

    m_isLeft = isLeft;
    m_api = api;
    m_service = service;
    m_player = player;

    m_texBg = m_service->LoadTextureResource((dword)(isLeft ? "boarding\\brd_left.tf" : "boarding\\brd_right.tf"));
    m_texMask = m_service->LoadTextureResource((dword) "boarding\\brd_mask.tf");
    m_texEnergy = m_service->LoadTextureResource((dword) "boarding\\engybrr.tf");
    m_font = m_api->LoadFont("fonts\\_font10h.tf", "fonts\\_font10h.tff");
    if (m_font == INVALID_FONT || m_texBg == INVALID_TEXTURE)
        return 0;

    for (int i = 0; i < (int)(BOARDING_PANEL_FACE_COUNT); ++i)
    {
        m_panelFaces[i].color = 0x00FFFFFF;
        m_panelFaces[i].back = 0xFF000000;
        m_panelFaces[i].u = 0.5f;
        m_panelFaces[i].v = 2.0f;
        m_energyFaces[i] = m_panelFaces[i];
        m_healthFaces[i].back = 0xFF000000;
        m_healthFaces[i].u = 0.5f;
        m_healthFaces[i].v = 2.0f;
        m_powerFaces[i].back = 0xFF000000;
        m_powerFaces[i].u = 0.5f;
        m_powerFaces[i].v = 2.0f;
    }

    m_panelFaces[0].x = x;
    m_panelFaces[0].y = y;
    m_panelFaces[0].a = 0.0f;
    m_panelFaces[0].b = 0.0f;
    m_panelFaces[1].x = x + 256.0f;
    m_panelFaces[1].y = y;
    m_panelFaces[1].a = 1.0f;
    m_panelFaces[1].b = 0.0f;
    m_panelFaces[2].x = x;
    m_panelFaces[2].y = y + 64.0f;
    m_panelFaces[2].a = 0.0f;
    m_panelFaces[2].b = 1.0f;
    m_panelFaces[3].x = x + 256.0f;
    m_panelFaces[3].y = y + 64.0f;
    m_panelFaces[3].a = 1.0f;
    m_panelFaces[3].b = 1.0f;

    for (int j = 0; j < (int)(BOARDING_SHADOW_FACE_COUNT); ++j)
    {
        m_shadowFaces[j] = m_panelFaces[j];
        m_shadowFaces[j].color = 0;
    }

    m_healthFaces[0].a = 0.0f;
    m_healthFaces[0].b = 0.0f;
    m_healthFaces[1].a = 1.0f;
    m_healthFaces[1].b = 0.0f;
    m_healthFaces[2].a = 0.0f;
    m_healthFaces[2].b = 1.0f;
    m_healthFaces[3].a = 1.0f;
    m_healthFaces[3].b = 1.0f;

    m_powerFaces[0].a = 0.0f;
    m_powerFaces[0].b = 0.0f;
    m_powerFaces[1].a = 1.0f;
    m_powerFaces[1].b = 0.0f;
    m_powerFaces[2].a = 0.0f;
    m_powerFaces[2].b = 1.0f;
    m_powerFaces[3].a = 1.0f;
    m_powerFaces[3].b = 1.0f;

    sprintf(m_maxCrewText, "%i", m_player->GetStat(6));
    ENGINE_FONT_DATA *fontObj = (ENGINE_FONT_DATA *)m_api->GetFont(m_font);
    if (!fontObj)
    {
        return 0;
    }
    int width = m_api->MeasureText(m_font, m_maxCrewText);
    float leftOffset = m_isLeft ? 238.0f : 46.0f;
    m_maxCrew = m_player->m_ship.m_crewCur;
    m_maxCrewRect.left = leftOffset + x;
    m_maxCrewRect.top = y + 48.0f;
    m_maxCrewRect.right = (float)width + m_maxCrewRect.left;
    m_maxCrewRect.bottom = (float)fontObj->m_fontHeight + m_maxCrewRect.top;

    float fontHeight = (float)fontObj->m_fontHeight;
    m_crewRect.top = (32.0f - fontHeight) * 0.5f + y;
    m_crewRect.bottom = m_crewRect.top + fontHeight;

    SetHealth(1.0f);
    SetPower(1.0f, 0);
    return 1;
}

void CBOARDING_HUD::SetPosition(float x, float y)
{
    m_energyFaces[0].x = x;
    m_energyFaces[0].y = y;
    m_energyFaces[0].a = 0.0f;
    m_energyFaces[0].b = 0.0f;

    m_energyFaces[1].x = x + 64.0f;
    m_energyFaces[1].y = y;
    m_energyFaces[1].a = 1.0f;
    m_energyFaces[1].b = 0.0f;

    m_energyFaces[2].x = x;
    m_energyFaces[2].y = y + 50.0f;
    m_energyFaces[2].a = 0.0f;
    m_energyFaces[2].b = 0.78125f;

    m_energyFaces[3].x = x + 64.0f;
    m_energyFaces[3].y = y + 50.0f;
    m_energyFaces[3].a = 1.0f;
    m_energyFaces[3].b = 0.78125f;
}

void CBOARDING_HUD::Draw()
{
    m_service->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_NONE);
    m_service->SetRenderState(RENDER_STATE_ZENABLE, 0);
    m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    m_service->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
    m_service->DrawProjectedTriangles((dword)&m_shadowFaces[0], -1);
    m_service->DrawProjectedTriangles((dword)&m_shadowFaces[1], -1);
    m_service->DrawProjectedTriangles((dword)&m_healthFaces[0], m_texMask);
    m_service->DrawProjectedTriangles((dword)&m_healthFaces[1], m_texMask);
    m_service->DrawProjectedTriangles((dword)&m_powerFaces[0], m_texMask);
    m_service->DrawProjectedTriangles((dword)&m_powerFaces[1], m_texMask);
    m_service->DrawProjectedTriangles((dword)&m_panelFaces[0], m_texBg);
    m_service->DrawProjectedTriangles((dword)&m_panelFaces[1], m_texBg);

    if (m_alpha != 0.0f)
    {
        m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
        m_service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_SRCALPHA);
        m_service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_INVSRCALPHA);
        m_service->DrawProjectedTriangles((dword)&m_energyFaces[0], m_texEnergy);
        m_service->DrawProjectedTriangles((dword)&m_energyFaces[1], m_texEnergy);
        m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    }

    m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_ZENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_CCW);

    m_api->SetFontClipRect(m_maxCrewRect, 0);
    m_api->DrawFontText(m_font, &m_maxCrewRect, m_maxCrewText, 0);

    sprintf(m_crewText, "%i", m_player->m_ship.m_crewCur);
    int textWidth = m_api->MeasureText(m_font, m_crewText);
    float width = (float)textWidth;
    m_crewRect.right = width;
    float sideOffset = m_isLeft ? 4.0f : 227.0f;
    float textLeft = ((25.0f - width) * 0.5f + m_panelFaces[0].x) + sideOffset;
    m_crewRect.left = textLeft;
    m_crewRect.right = textLeft + width;

    m_api->SetFontClipRect(m_crewRect, 0);
    m_api->DrawFontText(m_font, &m_crewRect, m_crewText, 0);
}

void CBOARDING_HUD::SetHealth(float value)
{
    if (value < 0.0f)
        value = 0.0f;
    else if (value > 1.0f)
        value = 1.0f;

    int newHp = (int)((double)m_maxCrew * value);
    m_player->m_ship.m_crewCur = newHp;
    if (newHp == 0 && value > 0.0f)
        m_player->m_ship.m_crewCur = 1;

    float brightness = value + value;
    if (brightness > 1.0f)
        brightness = 1.0f;
    float colorOffset = (1.0f - brightness) * 50.0f;
    dword color =
        ((dword)((int)((1.0f - brightness) * 255.0f)) << 8) | (dword)((int)(brightness * 90.0f + colorOffset));
    color = (color << 8) | (dword)((int)(brightness * 155.0f + colorOffset));

    m_healthFaces[0].color = color;
    m_healthFaces[1].color = color;
    m_healthFaces[2].color = color;
    m_healthFaces[3].color = color;

    float topRowY = m_panelFaces[0].y + 8.0f;
    m_healthFaces[0].y = topRowY;
    m_healthFaces[1].y = topRowY;
    float bottomRowY = m_panelFaces[0].y + 23.0f;
    m_healthFaces[2].y = bottomRowY;
    m_healthFaces[3].y = bottomRowY;

    float panelLeft = m_panelFaces[0].x;
    if (m_isLeft)
    {
        float leftEdge = panelLeft + 35.0f;
        m_healthFaces[0].x = leftEdge;
        float rightEdge = value * 104.0f + m_panelFaces[0].x + 35.0f;
        m_healthFaces[1].x = rightEdge;
        m_healthFaces[2].x = leftEdge;
        m_healthFaces[3].x = rightEdge;
        return;
    }
    else
    {
        float panelRight = panelLeft + 257.0f;
        float leftEdge = panelRight - 35.0f;
        m_healthFaces[0].x = leftEdge;
        float rightEdge = panelRight - (value * 104.0f + 35.0f);
        m_healthFaces[1].x = rightEdge;
        m_healthFaces[2].x = leftEdge;
        m_healthFaces[3].x = rightEdge;
        return;
    }
}

void CBOARDING_HUD::SetPower(float value, int mode)
{
    if (value < 0.0f)
        value = 0.0f;
    else if (value > 1.0f)
        value = 1.0f;

    dword color = 0x00009F00;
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
    }

    float topRowY = m_panelFaces[0].y + 41.0f;
    m_powerFaces[0].color = color;
    m_powerFaces[1].color = color;
    m_powerFaces[2].color = color;
    m_powerFaces[3].color = color;
    m_powerFaces[0].y = topRowY;
    m_powerFaces[1].y = topRowY;
    float bottomRowY = m_panelFaces[0].y + 54.0f;
    m_powerFaces[2].y = bottomRowY;
    m_powerFaces[3].y = bottomRowY;

    float panelLeft = m_panelFaces[0].x;
    if (m_isLeft)
    {
        float leftEdge = panelLeft + 8.0f;
        m_powerFaces[0].x = leftEdge;
        float rightEdge = value * 133.0f + m_panelFaces[0].x + 8.0f;
        m_powerFaces[1].x = rightEdge;
        m_powerFaces[2].x = leftEdge;
        m_powerFaces[3].x = rightEdge;
        return;
    }
    else
    {
        float panelRight = panelLeft + 257.0f;
        float leftEdge = panelRight - 8.0f;
        m_powerFaces[0].x = leftEdge;
        float rightEdge = panelRight - (value * 133.0f + 8.0f);
        m_powerFaces[1].x = rightEdge;
        m_powerFaces[2].x = leftEdge;
        m_powerFaces[3].x = rightEdge;
        return;
    }
}

void CBOARDING_HUD::SetAlpha(float alpha)
{
    if (alpha <= 1.0f)
    {
        m_alpha = 0.0f;
        return;
    }

    float excess = alpha - 1.0f;
    m_alpha = excess;
    if (excess > 1.0f)
        m_alpha = 1.0f;
    dword alphaMask = (TruncToDword(m_alpha * 255.0f)) << 24;
    m_energyFaces[0].color = alphaMask | (m_energyFaces[0].color & 0xFFFFFF);
    m_energyFaces[1].color = alphaMask | (m_energyFaces[1].color & 0xFFFFFF);
    m_energyFaces[2].color = alphaMask | (m_energyFaces[2].color & 0xFFFFFF);
    m_energyFaces[3].color = alphaMask | (m_energyFaces[3].color & 0xFFFFFF);
}
