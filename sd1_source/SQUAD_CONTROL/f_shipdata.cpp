#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

SQC_SHIP_DATA::SQC_SHIP_DATA()
{
    m_service = 0;
    m_api = 0;
    m_ship = 0;
    m_selected = 0;
    m_font = INVALID_FONT;
    m_class[0] = 0;
    m_redHighlight = 0;
    m_actionIndex = 0;
    m_target = 0;
}

SQC_SHIP_DATA::~SQC_SHIP_DATA()
{
    if (m_api && m_font > 0)
    {
        m_api->ReleaseFontPage(m_font);
    }
}

int SQC_SHIP_DATA::Init(PLAYER *ship, SERVICE *service, VAPI *api)
{
    IDF idf;
    m_api = api;
    if (!api)
        return 0;

    m_redHighlight = 0;
    m_service = service;
    if (!service)
        return 0;
    m_ship = ship;
    if (!ship)
        return 0;

    m_class[0] = 0;
    char texturePath[MAX_PATH];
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
    srcRect.bottom = 51;
    m_font = api->LoadFontPage("arial", 10, 0);

    if (!idf.Open("resource\\worlds\\ships.idf"))
    {
        m_quad1.SetupEx(m_service->LoadTextureResource((dword) "icons\\it_unk.tf"), rect, m_service, texRect, srcRect);
    }
    else
    {
        int record = idf.FindRecord("filename", m_ship->m_ship.m_model);
        if (record < 0)
        {
            m_quad1.SetupEx(m_service->LoadTextureResource((dword) "icons\\unk1.tf"), rect, m_service, texRect,
                            srcRect);
        }
        else
        {
            const char *cls = idf.FindField(record, "class");
            if (!cls)
                strcpy(m_class, "0");
            else
                strcpy(m_class, cls);

            const char *icon = idf.FindField(record, "icon");
            if (!icon)
            {
                m_quad1.SetupEx(m_service->LoadTextureResource((dword) "icons\\unk1.tf"), rect, m_service, texRect,
                                srcRect);
            }
            else
            {
                wsprintfA(texturePath, "icons\\%s1.tf", icon);
                int texSelected = m_service->LoadTextureResource((dword)texturePath);
                if (texSelected < 0)
                {
                    m_quad1.SetupEx(m_service->LoadTextureResource((dword) "icons\\unk1.tf"), rect, m_service, texRect,
                                    srcRect);
                }
                else
                {
                    m_quad1.SetupEx(texSelected, rect, m_service, texRect, srcRect);
                }
                wsprintfA(texturePath, "icons\\%s2.tf", icon);
                int texNormal = m_service->LoadTextureResource((dword)texturePath);
                if (texNormal < 0)
                {
                    m_quad2.SetupEx(m_service->LoadTextureResource((dword) "icons\\unk2.tf"), rect, m_service, texRect,
                                    srcRect);
                }
                else
                {
                    m_quad2.SetupEx(texNormal, rect, m_service, texRect, srcRect);
                }
            }
        }

        idf.Close();
        memset(&rect, 0, sizeof(rect));
        rect.right = 19;
        rect.bottom = 17;
        memset(&texRect, 0, sizeof(texRect));
        texRect.right = 32;
        texRect.bottom = 32;
        memset(&srcRect, 0, sizeof(srcRect));
        srcRect.right = 19;
        srcRect.bottom = 17;
        int flagIcon = m_ship->m_profile.m_nation;
        if (flagIcon < 0)
            flagIcon = 0;
        wsprintfA(texturePath, "icons\\tflag%d.tf", flagIcon);
        m_quad3.SetupEx(m_service->LoadTextureResource((dword)texturePath), rect, m_service, texRect, srcRect);
    }
    return 1;
}

int SQC_SHIP_DATA::Draw(RECT *rect)
{
    if (!m_api)
    {
        return 0;
    }
    m_api->SetCurrentFontPage(m_font);
    if (m_ship)
    {
        if (m_redHighlight)
        {
            m_quad2.SetColor(0x00FF1F1F);
            m_quad1.SetColor(0x00FF1F1F);
            m_quad3.SetColor(0x00FF1F1F);
        }
        else if (!m_selected)
        {
            m_quad2.SetColor(0x008F8F8F);
            m_quad1.SetColor(0x008F8F8F);
            m_quad3.SetColor(0x008F8F8F);
            m_api->SetFontColor(0, 0, 0);
        }
        else
        {
            m_quad2.SetColor(0x00FFFFFF);
            m_quad1.SetColor(0x00FFFFFF);
            m_quad3.SetColor(0x00FFFFFF);
            m_api->SetFontColor(255, 255, 255);
        }

        if ((m_ship->m_state & 2) == 0)
        {
            m_quad1.SetColor(0x000000FF);
            m_quad2.SetColor(0x000000FF);
            m_quad3.SetColor(0x000000FF);
        }

        if (!m_selected)
            m_quad2.SetRect(rect);
        else
            m_quad1.SetRect(rect);

        RECT rcFlag;
        memset(&rcFlag, 0, sizeof(rcFlag));
        rcFlag.right = 19;
        rcFlag.bottom = 17;
        OffsetRect(&rcFlag, rect->left + 2, rect->top + 2);
        m_quad3.SetRect(&rcFlag);

        RECT_F pos;
        pos.left = (float)rect->left;
        pos.top = (float)rect->top;
        m_api->SetFontCacheClipRect(0);
        pos.left += 6.0f;
        pos.top += 27.0f;
        return m_api->DrawCurrentPageText(TruncToDword(pos.left), TruncToDword(pos.top), m_class);
    }
    return 0;
}

dword SQC_SHIP_DATA::SetSelected(dword selected)
{
    m_selected = selected;
    return selected;
}
