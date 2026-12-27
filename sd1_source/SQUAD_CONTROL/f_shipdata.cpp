#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

SQC_SHIP_DATA::SQC_SHIP_DATA()
{
    m_selected = 0;
    m_ship = 0;
}

SQC_SHIP_DATA::~SQC_SHIP_DATA()
{
    if ((int)m_font > 0)
        m_api->ReleaseFontPage((dword)m_font);
}

int SQC_SHIP_DATA::Init(PLAYER *ship, SERVICE *service, VAPI *api)
{
    IDF idf;
    m_api = api;
    if (!api)
        return 0;

    unk_330 = 0;
    m_service = service;
    if (!service)
        return 0;
    m_ship = ship;
    if (!ship)
        return 0;

    m_class[0] = 0;
    char buf[260];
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
    srcRect.bottom = 51;
    m_font = api->LoadFontPage(g_strArial_3, 10, 0);

    if (!idf.Open(g_strResourceWorldsShipsIdf))
    {
        m_quad1.SetupEx(m_service->LoadTextureResource((dword)g_strIconsItemUnknownTf), rc, m_service, texRect,
                        srcRect);
    }
    else
    {
        int record = idf.FindRecord(g_strFieldFilename, m_ship->m_ship.m_model);
        if (record < 0)
        {
            m_quad1.SetupEx(m_service->LoadTextureResource((dword)g_strIconsUnknown1Tf), rc, m_service, texRect,
                            srcRect);
        }
        else
        {
            const char *cls = idf.FindField(record, g_strFieldClass);
            if (!cls)
                strcpy(m_class, g_strZero);
            else
                strcpy(m_class, cls);

            const char *icon = idf.FindField(record, g_strFieldIcon);
            if (!icon)
            {
                m_quad1.SetupEx(m_service->LoadTextureResource((dword)g_strIconsUnknown1Tf_2), rc, m_service, texRect,
                                srcRect);
            }
            else
            {
                wsprintfA(buf, g_strIconsShipSelectedTfFormat, icon);
                int texSelected = m_service->LoadTextureResource((dword)buf);
                if (texSelected < 0)
                {
                    m_quad1.SetupEx(m_service->LoadTextureResource((dword)g_strIconsUnknown1Tf_3), rc, m_service,
                                    texRect, srcRect);
                }
                else
                {
                    m_quad1.SetupEx(texSelected, rc, m_service, texRect, srcRect);
                }
                wsprintfA(buf, g_strIconsShipNormalTfFormat, icon);
                int texNormal = m_service->LoadTextureResource((dword)buf);
                if (texNormal < 0)
                {
                    m_quad2.SetupEx(m_service->LoadTextureResource((dword)g_strIconsUnknown2Tf), rc, m_service, texRect,
                                    srcRect);
                }
                else
                {
                    m_quad2.SetupEx(texNormal, rc, m_service, texRect, srcRect);
                }
            }
        }

        idf.Close();
        memset(&rc, 0, sizeof(rc));
        rc.right = 19;
        rc.bottom = 17;
        memset(&texRect, 0, sizeof(texRect));
        texRect.right = 32;
        texRect.bottom = 32;
        memset(&srcRect, 0, sizeof(srcRect));
        srcRect.right = 19;
        srcRect.bottom = 17;
        int flagIcon = m_ship->m_profile.m_nation;
        if (flagIcon < 0)
            flagIcon = 0;
        wsprintfA(buf, g_strIconsFlagTfFormat, flagIcon);
        m_quad3.SetupEx(m_service->LoadTextureResource((dword)buf), rc, m_service, texRect, srcRect);
    }
    return 1;
}

int SQC_SHIP_DATA::Draw(RECT *rc)
{
    m_api->SetCurrentFontPage((dword)m_font);
    if (m_ship)
    {
        if (unk_330)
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
            m_quad2.SetRect(rc);
        else
            m_quad1.SetRect(rc);

        RECT rcFlag;
        memset(&rcFlag, 0, sizeof(rcFlag));
        rcFlag.right = 19;
        rcFlag.bottom = 17;
        OffsetRect(&rcFlag, rc->left + 2, rc->top + 2);
        m_quad3.SetRect(&rcFlag);

        RECT_F pos;
        pos.left = (float)rc->left;
        pos.top = (float)rc->top;
        m_api->SetFontCacheClipRect(0);
        pos.left += 6.0f;
        pos.top += 27.0f;
        return m_api->DrawCurrentPageText(TruncToDword(pos.left), TruncToDword(pos.top), m_class);
    }
}

dword SQC_SHIP_DATA::SetSelected(dword selected)
{
    m_selected = selected;
    return selected;
}
