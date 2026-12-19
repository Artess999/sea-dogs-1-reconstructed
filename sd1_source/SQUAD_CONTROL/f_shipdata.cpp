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
        m_api->v89((dword)m_font);
}

int SQC_SHIP_DATA::Init(SQC_SHIP_OBJECT * ship, SERVICE * service, SQC_API * api)
{
    SQC_IDF idf;
    m_api = api;
    if (!api)
        return 0;

    m_330 = 0;
    if (!service)
        return 0;
    m_service = service;
    if (!ship)
        return 0;
    m_ship = ship;

    m_class[0] = 0;
    char buf[260];
    RECT rc = { 0 };
    rc.right = 64;
    rc.bottom = 50;
    RECT texRect = { 0 };
    texRect.right = 64;
    texRect.bottom = 64;
    RECT srcRect = { 0 };
    srcRect.right = 64;
    srcRect.bottom = 51;
    m_font = api->v87(aArial_1, 10, 0);

    if (idf.Open(FileName))
    {
        int record = idf.FindRecord(String1, ship->m_4F8);
        if (record >= 0)
        {
            const char * cls = idf.FindField(record, aClass);
            if (cls)
                strcpy(m_class, cls);
            else
                strcpy(m_class, a0);

            const char * icon = idf.FindField(record, aIcon);
            if (icon)
            {
                wsprintfA(buf, aIconsS1Tf, icon);
                int tex = service->v06(buf);
                if (tex >= 0)
                {
                    m_quad1.SetupEx(tex, rc, service, texRect, srcRect);
                }
                else
                {
                    int t = service->v06(aIconsUnk1Tf_1);
                    m_quad1.SetupEx(t, rc, service, texRect, srcRect);
                }
                wsprintfA(buf, aIconsS2Tf, icon);
                int tex2 = service->v06(buf);
                if (tex2 < 0)
                    tex2 = service->v06(aIconsUnk2Tf);
                m_quad2.SetupEx(tex2, rc, service, texRect, srcRect);
            }
            else
            {
                int t = service->v06(aIconsUnk1Tf_0);
                m_quad1.SetupEx(t, rc, service, texRect, srcRect);
            }
        }
        else
        {
            int t = service->v06(aIconsUnk1Tf);
            m_quad1.SetupEx(t, rc, service, texRect, srcRect);
        }

        idf.Close();
        int flag = ship->m_iconIndex;
        if (flag < 0)
            flag = 0;
        wsprintfA(buf, aIconsTflagDTf, flag);
        int tex = service->v06(buf);
        RECT rcFlag = { 0, 0, 19, 17 };
        RECT texFlag = { 0, 0, 32, 32 };
        m_quad3.SetupEx(tex, rcFlag, service, texFlag, rcFlag);
    }
    else
    {
        int t = service->v06(aIconsItUnkTf);
        m_quad1.SetupEx(t, rc, service, texRect, srcRect);
    }
    return 1;
}

int SQC_SHIP_DATA::Draw(RECT * rc)
{
    m_api->v88((dword)m_font);
    if (!m_ship)
        return 0;

    if (m_330)
    {
        m_quad2.SetColor(0x00FF1F1F);
        m_quad1.SetColor(0x00FF1F1F);
        m_quad3.SetColor(0x00FF1F1F);
    }
    else if (m_selected)
    {
        m_quad2.SetColor(0x00FFFFFF);
        m_quad1.SetColor(0x00FFFFFF);
        m_quad3.SetColor(0x00FFFFFF);
        m_api->v90(255, 255, 255);
    }
    else
    {
        m_quad2.SetColor(0x008F8F8F);
        m_quad1.SetColor(0x008F8F8F);
        m_quad3.SetColor(0x008F8F8F);
        m_api->v90(0, 0, 0);
    }

    if ((m_ship->m_AC & 2) == 0)
    {
        m_quad1.SetColor(0x000000FF);
        m_quad2.SetColor(0x000000FF);
        m_quad3.SetColor(0x000000FF);
    }

    if (m_selected)
        m_quad1.SetRect(rc);
    else
        m_quad2.SetRect(rc);

    RECT rcFlag = { 0 };
    rcFlag.right = 19;
    rcFlag.bottom = 17;
    OffsetRect(&rcFlag, rc->left + 2, rc->top + 2);
    m_quad3.SetRect(&rcFlag);

    float x = (float)rc->left;
    float y = (float)rc->top;
    m_api->v22(0);
    m_api->v94((dword)(int)(x + 6.0f), (dword)(int)(y + 27.0f), m_class);
    return 0;
}

dword SQC_SHIP_DATA::SetSelected(dword selected)
{
    m_selected = selected;
    return selected;
}
