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

int SQC_SHIP_DATA::Init(SQC_SHIP_OBJECT *ship, SERVICE *service, VAPI *api)
{
    SQC_IDF idf;
    m_api = api;
    if (!api)
        return 0;

    unk_330 = 0;
    if (!service)
        return 0;
    m_service = service;
    if (!ship)
        return 0;
    m_ship = ship;

    m_class[0] = 0;
    char buf[260];
    RECT rc = {0};
    rc.right = 64;
    rc.bottom = 50;
    RECT texRect = {0};
    texRect.right = 64;
    texRect.bottom = 64;
    RECT srcRect = {0};
    srcRect.right = 64;
    srcRect.bottom = 51;
    m_font = api->LoadFontPage(g_strArial_3, 10, 0);

    if (idf.Open(g_strResourceWorldsShipsIdf))
    {
        int record = idf.FindRecord(g_strFieldFilename, ship->m_model);
        if (record >= 0)
        {
            const char *cls = idf.FindField(record, g_strFieldClass);
            if (cls)
                strcpy(m_class, cls);
            else
                strcpy(m_class, g_strZero);

            const char *icon = idf.FindField(record, g_strFieldIcon);
            if (icon)
            {
                wsprintfA(buf, g_strIconsShipSelectedTfFormat, icon);
                int texSelected = service->LoadTextureResource((dword)buf);
                if (texSelected >= 0)
                {
                    m_quad1.SetupEx(texSelected, rc, service, texRect, srcRect);
                }
                else
                {
                    int fallbackTex = service->LoadTextureResource((dword)g_strIconsUnknown1Tf_3);
                    m_quad1.SetupEx(fallbackTex, rc, service, texRect, srcRect);
                }
                wsprintfA(buf, g_strIconsShipNormalTfFormat, icon);
                int texNormal = service->LoadTextureResource((dword)buf);
                if (texNormal < 0)
                    texNormal = service->LoadTextureResource((dword)g_strIconsUnknown2Tf);
                m_quad2.SetupEx(texNormal, rc, service, texRect, srcRect);
            }
            else
            {
                int fallbackTex = service->LoadTextureResource((dword)g_strIconsUnknown1Tf_2);
                m_quad1.SetupEx(fallbackTex, rc, service, texRect, srcRect);
            }
        }
        else
        {
            int fallbackTex = service->LoadTextureResource((dword)g_strIconsUnknown1Tf);
            m_quad1.SetupEx(fallbackTex, rc, service, texRect, srcRect);
        }

        idf.Close();
        int flagIcon = ship->m_nation;
        if (flagIcon < 0)
            flagIcon = 0;
        wsprintfA(buf, g_strIconsFlagTfFormat, flagIcon);
        int flagTex = service->LoadTextureResource((dword)buf);
        RECT rcFlag = {0, 0, 19, 17};
        RECT texFlag = {0, 0, 32, 32};
        m_quad3.SetupEx(flagTex, rcFlag, service, texFlag, rcFlag);
    }
    else
    {
        int fallbackTex = service->LoadTextureResource((dword)g_strIconsItemUnknownTf);
        m_quad1.SetupEx(fallbackTex, rc, service, texRect, srcRect);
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

        RECT rcFlag = {0};
        rcFlag.right = 19;
        rcFlag.bottom = 17;
        OffsetRect(&rcFlag, rc->left + 2, rc->top + 2);
        m_quad3.SetRect(&rcFlag);

        float x = (float)rc->left;
        float y = (float)rc->top;
        m_api->SetFontCacheClipRect(0);
        return m_api->DrawCurrentPageText(TruncToDword(x + 6.0f), TruncToDword(y + 27.0f), m_class);
    }
}

dword SQC_SHIP_DATA::SetSelected(dword selected)
{
    m_selected = selected;
    return selected;
}
