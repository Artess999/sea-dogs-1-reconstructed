#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "NAVIGATOR.h"
#include "NAVIGATOR_data.h"

NAVIGATOR::NAVIGATOR()
{
}

NAVIGATOR::~NAVIGATOR()
{
    m_api->a62(0, m_id, 0);
    if (m_map.m_o73118 >= 0)
        m_service2->s02((dword)m_map.m_o73118);
    m_api->a89((dword)m_map.m_o7E070);
}

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new NAVIGATOR;
}

// Temporary placeholders, replaced by their real translation units.
dword NAVIGATOR::Init(void * api)
{
    int i, j;
    m_api = (NAVIGATOR_API *)api;
    if (!api)
        return 0;

    m_service2 = (NAV_SERVICE2 *)m_api->a59(m_api->a50(2));
    if (!m_service2)
        return 0;
    m_168 = (NAV_SERVICE1 *)m_api->a59(m_api->a50(1));
    if (!m_168)
        return 0;
    m_service3 = (NAV_SERVICE3 *)m_api->a59(m_api->a50(3));
    if (!m_service3)
        return 0;
    m_dispatch = m_api->a60((dword)-1);
    if (!m_dispatch)
        return 0;
    g_keyTable = (NAVIGATOR_KEYTABLE *)m_dispatch->a46(3028, 5, 0, 0);
    m_world.LoadAll();

    m_flags = 1;
    memset(m_value, 0, sizeof(m_value));
    memset(m_map.m_o7B5F0, 0, sizeof(m_map.m_o7B5F0));
    m_map.m_o7B540 = 0;
    m_ui.m_o7F2B8 = 0;
    m_world.m_o565B0 = 700;
    m_map.m_o72810 = 0;
    m_ui.m_currentShip = 0;
    m_ui.m_o7F2BC = -1;
    m_world.m_o565B4 = 1500;
    m_ui.m_o7F420 = 0;
    m_ui.m_o7F41C = 1000.0f;
    m_ui.m_o7F424 = 0;
    m_ui.m_o7F3B8 = 0;
    m_ui.m_o7F3B4 = 0;
    m_map.m_o72814 = 1;
    m_map.m_o7E094 = 1;
    m_ui.m_o7F2CC = 0;
    m_ui.m_o7F418 = 1;
    m_ui.m_o7F3E8 = 0;
    m_ui.m_o7F3E4 = 0;
    m_ui.m_o7F3BC = 0;
    m_map.m_o72F50 = 0;
    m_map.m_o7B544 = 0;
    m_map.m_o72F54 = 0;
    m_map.m_o72F44 = -1;
    m_map.m_o72F48 = -1;
    m_ui.m_o7F410 = 0;
    m_ui.m_o7F3B0 = 0;
    m_world.m_o66700 = -1;
    m_world.m_o66704 = -1;
    m_map.m_o72724 = -1;
    m_map.m_o72804 = 0;
    m_map.m_o7272C = -1;
    m_map.m_o72728 = -1;
    memset(m_map.m_o72730, 0xFF, sizeof(m_map.m_o72730));
    m_ui.m_o7F2C8 = 0.0f;
    m_map.m_o72F3C = -1;
    m_ui.m_zoom = (flt_10015084 + 2.2f) * 0.5f;
    m_map.m_o72F4C = 0;
    m_api->a62(1, m_id, 0);
    m_map.m_o7280C = 7;
    m_map.m_o72F38 = 0;
    {
        dword id = m_api->a42(aCoordinator_0, (dword)aCoordinator);
        if ((int)id >= 0)
            m_map.m_o72F38 = m_api->a40(id);
    }
    m_api->a29(&m_ui.m_width);
    m_map.m_o072F58 = 0.0f;
    m_map.m_o072F5C = 64.0f;
    m_map.m_o072F60 = 64.0f;
    m_ui.m_o7F2B4 = (float)((double)m_ui.m_width * 0.0009765625);
    srand(GetTickCount());
    m_map.m_scale = (float)(256.0 / (double)m_map.m_o072F5C);
    m_map.m_o072F78 = 0.0f;
    m_map.m_o072F7C = 0.0f;
    m_map.m_o072F80 = 0.0f;
    m_map.m_o072F84 = 0.0f;
    m_map.m_o072F7C = (float)((double)m_map.m_o072F5C * 5.0 * 0.0099999998);
    m_map.m_o072F80 = (float)((double)m_map.m_o072F60 * 5.0 * 0.0099999998);
    m_api->a64(1, m_id, 1, 15, 4);
    m_api->a64(1, m_id, 2, 15, 4);
    m_api->a64(1, m_id, 1, 15, 8);
    m_api->a64(1, m_id, 2, 15, 8);

    m_map.m_targetCount = 0;
    for (i = 0; i < 256; ++i)
    {
        m_map.m_targets[i].id = 0;
        m_map.m_targets[i].timer8 = 0;
        m_map.m_targets[i].flag6C = 0;
        memset(m_map.m_targets[i].name, 0, sizeof(m_map.m_targets[i].name));
    }
    memset(m_map.m_buf, 0, sizeof(m_map.m_buf));
    m_world.m_o666FC = 0.3125f;
    m_map.m_o7312C = 0.3125f;
    m_ui.m_o7F414 = 1.5f;
    m_map.m_o73120 = 256;
    m_map.m_o73124 = 256;
    {
        int count = (int)m_api->a38();
        for (i = 0; i < count; ++i)
        {
            NAV_ENTITY_DESC * d = m_api->a39((dword)i);
            if (d && (d->flags & 0xC))
                AddTarget((int)d->id);
        }
    }
    m_world.m_o565B8[0] = 0;
    m_map.InitMap(m_world.m_o566FC, 256, 256);
    m_map.m_waypointCount = 0;
    m_map.m_o728A4 = 0;
    if (m_idf.Open(aResourceWorlds))
    {
        m_map.m_o728A4 = m_idf.m_recordCount;
        if (m_map.m_o728A4 >= 32)
            m_map.m_o728A4 = 32;
    }
    m_map.m_o7E074 = (int)m_service2->s06(aToolbarGunsSta);
    m_map.m_o7E078 = (int)m_service2->s06(aToolbarGunsInf);
    m_map.m_o728A0 = (int)m_service2->s06(aToolbarSelecti);
    m_map.m_o7B5EC = (int)m_service2->s06(aToolbarEnemySe);
    m_map.m_o7E09C = (int)m_service2->s06(aToolbarObjectL);
    for (i = 0; i < m_map.m_o728A4; ++i)
    {
        const char * music = m_idf.GetField(i, aMusic);
        if (music)
            strcpy(m_world.m_o55DB0[i], music);
        const char * color = m_idf.GetField(i, aColor);
        if (color)
            m_map.m_o7281C[i] = (int)m_service2->s06(color);
        else
            m_map.m_o7281C[i] = (int)m_service2->s06(aToolbarChecker);
    }
    m_idf.Close();

    m_ui.m_o7F42C = 5;
    m_ui.m_o7F430 = 5;
    m_ui.m_o7F434 = 30;
    if (m_idf.Open(aResourceWorlds_0))
    {
        int record = m_idf.FindKey(aHooking);
        if (record >= 0)
        {
            const char * value = m_idf.GetField(record, aUpgradePerPoin);
            if (value)
                sscanf(value, "%d", &m_ui.m_o7F42C);
            value = m_idf.GetField(record, aMinValue);
            if (value)
                sscanf(value, "%d", &m_ui.m_o7F430);
            value = m_idf.GetField(record, aMaxValue);
            if (value)
                sscanf(value, "%d", &m_ui.m_o7F434);
        }
        m_idf.Close();
    }
    for (i = 0; i < 4; ++i)
    {
        NAV_PANEL_BAR * bar = &m_map.m_panelBars[i];
        float x = (float)((double)m_ui.m_width * (double)i * 0.25);
        bar->m_f0 = 0.0f;
        bar->m_f1 = 1.0f;
        bar->m_f2 = 1.0f;
        bar->m_f3 = 0.0f;
        bar->m_x0 = x;
        bar->m_x1 = (float)((double)m_ui.m_width * 0.25 + x);
        bar->m_y0 = (float)m_ui.m_height;
        bar->m_y1 = (float)((double)m_ui.m_height -
                            (double)m_ui.m_height * 17.0 * 0.0099999998);
    }
    m_map.m_o7C068 = (int)m_service2->s06(aToolbarCompasN);
    m_map.m_o7C06C = (int)m_service2->s06(aToolbarObrooch);
    m_map.m_o7E07C = 63.0f;
    for (i = 0; i < 28; ++i)
    {
        for (j = 0; j < 3; ++j)
        {
            NAV_VERTEX * v = &m_map.m_compassA[i * 3 + j];
            v->unk_08 = 0x3F7FFF58;
            v->unk_0C = 0x3F000000;
            v->color = 0x00FFFFFF;
            v->color2 = 0xFF000000;
        }
        double angle = (double)i * 0.22439948;
        NAV_VERTEX * v0 = &m_map.m_compassA[i * 3 + 0];
        NAV_VERTEX * v1 = &m_map.m_compassA[i * 3 + 1];
        NAV_VERTEX * v2 = &m_map.m_compassA[i * 3 + 2];
        v0->x = 0.0f;
        v0->y = 0.0f;
        v0->u = 0.0f;
        v0->v = 0.0f;
        double c = cos(angle);
        double s = sin(angle);
        v1->x = (float)(c * 63.0);
        v1->y = (float)(s * 63.0);
        v1->u = (float)(c * 0.5);
        v1->v = (float)(s * 0.5);
        double a2 = angle + 0.22439948;
        double c2 = cos(a2);
        double s2 = sin(a2);
        v2->x = (float)(c2 * 63.0);
        v2->y = (float)(s2 * 63.0);
        v2->u = (float)(c2 * 0.5);
        v2->v = (float)(s2 * 0.5);
    }
    g_babaTopTexture = (int)m_service2->s06(aToolbarBabaTf);
    g_babaBottomTexture = (int)m_service2->s06(aToolbarBabaNiz);
    m_map.m_o7B5E8 = (int)m_service2->s06(aToolbarWindTf);
    {
        const float us[4] = { 0.0f, 1.0f, 1.0f, 0.0f };
        const float vs[4] = { 0.0f, 0.0f, 1.0f, 1.0f };
        for (i = 0; i < 4; ++i)
        {
            NAV_VERTEX * v = &m_map.m_compassVerts[i];
            v->unk_08 = 0x3F7FFF58;
            v->unk_0C = 0x3F000000;
            v->color = 0x00FFFFFF;
            v->color2 = 0xFF000000;
            v->u = us[i];
            v->v = vs[i];
        }
    }
    m_map.m_o72F88 = m_ui.m_width - 64 - 5;
    m_map.m_o72F8C = 69;
    for (i = 0; i < 84; ++i)
    {
        NAV_VERTEX * v = &m_map.m_compassA[i];
        v->x += (float)m_map.m_o72F88;
        v->y += (float)m_map.m_o72F8C;
        v->u += 0.5f;
        v->v += 0.5f;
        m_map.m_compassSrc[i] = *v;
        m_map.m_compassB[i] = *v;
    }
    m_idf.Open(aResourceWorlds_1);
    {
        int record = m_idf.FindKey(aDamagePanel);
        m_idf.GetField(record, aEmpty);
        m_idf.GetField(record, aFull);
        float left = 0.0f;
        float right = 0.0f;
        float dheight = 0.0f;
        char * text = (char *)m_idf.GetField(record, aLeft);
        if (text)
            NavParseFloat(&left, text);
        text = (char *)m_idf.GetField(record, aRight);
        if (text)
            NavParseFloat(&right, text);
        text = (char *)m_idf.GetField(record, aCenter);
        if (text)
            sscanf(text, "%d,%d", &m_map.m_o7E05C, &m_map.m_o7E060);
        float quarter = (float)((double)m_ui.m_width * 0.25);
        float heightStep = (float)((double)m_ui.m_height * 17.0 * 0.0099999998);
        text = (char *)m_idf.GetField(record, aDheight);
        if (text)
            NavParseFloat(&dheight, text);
        float leftPix = quarter * left;
        float rightPix = quarter * right;
        m_map.m_o7E0A8 = leftPix;
        m_map.m_o7E0AC = rightPix;
        m_map.m_o7E0B8 = left;
        m_map.m_o7E0BC = right;
        m_map.m_o7E0C8 = leftPix;
        m_map.m_o7E0CC = rightPix;
        m_map.m_o7E0D8 = left;
        m_map.m_o7E0DC = right;
        m_map.m_o7E0E8 = leftPix;
        m_map.m_o7E0EC = rightPix;
        m_map.m_o7E0F8 = left;
        m_map.m_o7E0FC = right;
        float d = 0.0f;
        text = (char *)m_idf.GetField(record, aD1);
        if (text)
            NavParseFloat(&d, text);
        float y1 = (float)((double)m_ui.m_height - d * heightStep);
        m_map.m_o7E0B4 = y1;
        float v1 = 1.0f - d;
        m_map.m_o7E0C4 = v1;
        m_map.m_o7E0B0 = dheight * heightStep + y1;
        m_map.m_o7E0C0 = v1 + dheight;

        text = (char *)m_idf.GetField(record, aD2);
        if (text)
            NavParseFloat(&d, text);
        float y2 = (float)((double)m_ui.m_height - d * heightStep);
        m_map.m_o7E0CC = y2;
        float v2 = 1.0f - d;
        m_map.m_o7E0DC = v2;
        m_map.m_o7E0C8 = dheight * heightStep + y2;
        m_map.m_o7E0D8 = v2 + dheight;

        text = (char *)m_idf.GetField(record, aD3);
        if (text)
            NavParseFloat(&d, text);
        float y3 = (float)((double)m_ui.m_height - d * heightStep);
        m_map.m_o7E0E4 = y3;
        float v3 = 1.0f - d;
        m_map.m_o7E0F4 = v3;
        m_map.m_o7E0E0 = dheight * heightStep + y3;
        m_map.m_o7E0F0 = v3 + dheight;
    }
    m_map.m_o7E068 = (int)m_service2->s06(aToolbarWhiteZa);
    {
        int record = m_idf.FindKey(aCannonSide);
        const char * text = m_idf.GetField(record, aCoordinates);
        if (text)
            sscanf(text, "%f,%f,%f,%f,%f,%f",
                   &m_map.m_o7DFF4, &m_map.m_o7E000,
                   &m_map.m_o7DFF8, &m_map.m_o7E004,
                   &m_map.m_o7DFFC, &m_map.m_o7E008);
    }
    {
        int record = m_idf.FindKey(aSpecialForOrze);
        const char * text = m_idf.GetField(record, aMinDistanceToE);
        if (text)
            sscanf(text, "%f", &flt_1001508c);
        text = m_idf.GetField(record, aDistanceBetwee);
        if (text)
            sscanf(text, "%f", &flt_10015090);
    }
    {
        char leftName[256];
        char backName[256];
        char rightName[256];
        memset(leftName, 0, sizeof(leftName));
        memset(backName, 0, sizeof(backName));
        memset(rightName, 0, sizeof(rightName));
        strcpy(leftName, "left_charge");
        strcpy(backName, "back_charge");
        strcpy(rightName, "right_charge");
        int record = m_idf.FindKey(aChargeIndicato);
        char * names[3] = { leftName, backName, rightName };
        for (i = 0; i < 3; ++i)
        {
            const char * text = m_idf.GetField(record, names[i]);
            if (text)
                sscanf(text, "%f,%f,%f,%f",
                       &m_map.m_o7E01C[i][0], &m_map.m_o7E01C[i][3],
                       &m_map.m_o7E01C[i][1], &m_map.m_o7E01C[i][2]);
        }
    }
    memset(m_map.m_o7BD48, 0, 0x200);
    {
        int record = m_idf.FindKey(aOurShip);
        const char * text = m_idf.GetField(record, aTxt1);
        if (text)
            strcpy(m_map.m_o7BD48, text);
        text = m_idf.GetField(record, aTxt2);
        if (text)
            strcpy(m_map.m_o7BE48, text);
    }
    m_map.m_o7E194 = -1;
    {
        int record = m_idf.FindKey(aCharges);
        for (i = 0; i < 4; ++i)
        {
            NAV_CHARGE_BAR * bar = &m_map.m_chargeBars[i];
            bar->m_x0 = m_map.m_panelBars[1].m_x0;
            bar->m_x1 = m_map.m_panelBars[1].m_x1;
            bar->m_y0 = m_map.m_panelBars[1].m_y0;
            bar->m_y1 = m_map.m_panelBars[1].m_y1;
            bar->m_y1 = (float)((double)m_ui.m_height -
                ((double)m_map.m_panelBars[1].m_y0 -
                 (double)m_map.m_panelBars[1].m_y1) * 0.5);
            bar->m_u0 = m_map.m_panelBars[1].m_f0;
            bar->m_v0 = m_map.m_panelBars[1].m_f1;
            bar->m_u1 = m_map.m_panelBars[1].m_f2;
            bar->m_v1 = m_map.m_panelBars[1].m_f3;
        }
        char number[16];
        for (i = 0; i < 4; ++i)
        {
            wsprintfA(number, "%d", i + 1);
            const char * text = m_idf.GetField(record, number);
            if (text)
            {
                int value = 0;
                char * rest = NavParseInt(&value, (char *)text);
                float u = (float)((double)value * 0.00390625);
                m_map.m_chargeBars[i].m_x0 =
                    (float)((double)m_ui.m_width * 0.25 * u +
                            m_map.m_panelBars[1].m_x0);
                m_map.m_chargeBars[i].m_u0 = u;
                NavParseInt(&value, rest);
                float v = (float)((double)value * 0.00390625);
                m_map.m_chargeBars[i].m_x1 =
                    (float)((double)m_ui.m_width * 0.25 * v +
                            m_map.m_panelBars[1].m_x0);
                m_map.m_chargeBars[i].m_v0 = v;
            }
        }
    }
    m_ui.m_o7F2A4 = -1;
    m_ui.m_o7F2A8 = -1;
    {
        int record = m_idf.FindKey(aCommand);
        m_idf.GetField(record, aOurPas);
        m_idf.GetField(record, aOurAct);
        m_idf.GetField(record, aPartyPas);
        m_idf.GetField(record, aPartyAct);
        char * lineHeightText = (char *)m_idf.GetField(record, aLineHeight);
        NavParseInt(&m_ui.m_o7F2AC, lineHeightText);
        m_ui.m_o7F194 = 0;
        m_ui.m_o7F1A0 = 0;
        m_ui.m_o7F198 = 1.0f;
        m_ui.m_o7F19C = 1.0f;
        m_ui.m_o7F184 = m_map.m_panelBars[0].m_x0;
        m_ui.m_o7F188 = m_map.m_panelBars[0].m_x1;
        m_ui.m_o7F18C = m_map.m_panelBars[0].m_y0;
        m_ui.m_o7F190 = m_map.m_panelBars[0].m_y1;
        float left = 0.0f;
        float topDelta = 0.0f;
        char * text = (char *)m_idf.GetField(record, aLeft_0);
        if (text)
            NavParseFloat(&left, text);
        text = (char *)m_idf.GetField(record, aTopDelta);
        if (text)
            NavParseFloat(&topDelta, text);
        float leftPix = (float)((double)m_ui.m_width * left);
        m_ui.m_o7F184 = leftPix;
        m_ui.m_o7F188 = (float)((double)m_ui.m_width * 128.0 * 0.0009765625 + leftPix);
        for (i = 0; i < 6; ++i)
        {
            NAV_UI_ROW * row = &m_ui.m_rows[i];
            double lh = (double)m_ui.m_o7F2AC;
            row->m_f4 = 0.0f;
            row->m_f5 = 1.0f;
            row->m_f0 = m_ui.m_o7F184;
            row->m_f1 = m_ui.m_o7F188;
            row->m_f3 = (float)((lh * (double)i + topDelta) *
                                (double)m_ui.m_o7F2B4 +
                                (double)m_map.m_panelBars[0].m_y1);
            row->m_f2 = (float)((lh * (double)(i + 1) + topDelta) *
                                (double)m_ui.m_o7F2B4 +
                                (double)m_map.m_panelBars[0].m_y1);
            row->m_f7 = (float)(((lh - 0.28999999) * (double)i + topDelta) *
                                0.0078125);
            row->m_f6 = (float)(((lh - 0.28999999) * (double)(i + 1) + topDelta) *
                                0.0078125);
        }
    }
    {
        int record = m_idf.FindKey(aMainButton);
        const char * text = m_idf.GetField(record, aMap);
        if (text)
            m_ui.m_o7F2D4 = (int)m_service2->s06(text);
        text = m_idf.GetField(record, aGorod);
        if (text)
            m_ui.m_o7F2D8 = (int)m_service2->s06(text);
        text = m_idf.GetField(record, aBoard);
        if (text)
            m_ui.m_o7F2DC = (int)m_service2->s06(text);
        m_ui.m_o7F2E0 = (int)m_service2->s06(aIconsAssaultAT);
        m_ui.m_o7F2FC = 0.0f;
        m_ui.m_o7F300 = 1.0f;
        m_ui.m_o7F308 = 0.0f;
        m_ui.m_o7F304 = 1.0f;
        float left = 0.0f;
        char * value = (char *)m_idf.GetField(record, aLeft_1);
        if (value)
            NavParseFloat(&left, value);
        float leftPix = (float)((double)m_ui.m_width * left);
        m_ui.m_o7F2EC = m_map.m_panelBars[0].m_x0;
        m_ui.m_o7F2F0 = m_map.m_panelBars[0].m_x1;
        m_ui.m_o7F2F4 = m_map.m_panelBars[0].m_y0;
        m_ui.m_o7F2F8 = m_map.m_panelBars[0].m_y1;
        m_ui.m_o7F2EC = leftPix;
        value = (char *)m_idf.GetField(record, aRight_0);
        if (value)
            NavParseFloat(&left, value);
        m_ui.m_o7F2F0 = (float)((double)m_ui.m_width * left);
        m_ui.m_o7F3C4 = 0.0f;
        m_ui.m_o7F3C8 = 0.0f;
        m_ui.m_o7F3CC = 0.0f;
        m_ui.m_o7F3D0 = 0.0f;
        m_ui.m_o7F3D4 = 0.0f;
        m_ui.m_o7F3D8 = 0.0f;
        m_ui.m_o7F3DC = 0.0f;
        m_ui.m_o7F3E0 = 0.0f;
    }
    {
        int record = m_idf.FindKey(aZoom);
        float size = 0.0f;
        char * value = (char *)m_idf.GetField(record, aSize);
        if (value)
            NavParseFloat(&size, value);
        float sizePix = (float)((double)m_ui.m_width * size);
        m_ui.m_o7F3C8 = sizePix;
        m_ui.m_o7F3CC = sizePix;
        m_ui.m_o7F3D8 = sizePix;
        m_ui.m_o7F3DC = sizePix;
        float x = 0.0f;
        float y = 0.0f;
        value = (char *)m_idf.GetField(record, aZoomIn);
        if (value)
        {
            char * rest = NavParseFloat(&x, value);
            if (rest)
                NavParseFloat(&y, rest);
        }
        float xin = (float)((double)m_ui.m_width * x);
        float yin = (float)((double)m_ui.m_height * y);
        m_ui.m_o7F3C4 += xin;
        m_ui.m_o7F3C8 += xin;
        m_ui.m_o7F3D0 += yin;
        m_ui.m_o7F3CC += yin;
        value = (char *)m_idf.GetField(record, aZoomOut);
        if (value)
        {
            char * rest = NavParseFloat(&x, value);
            if (rest)
                NavParseFloat(&y, rest);
        }
        float xo = (float)((double)m_ui.m_width * x);
        float yo = (float)((double)m_ui.m_height * y);
        m_ui.m_o7F3D4 += xo;
        m_ui.m_o7F3D8 += xo;
        m_ui.m_o7F3E0 += yo;
        m_ui.m_o7F3DC += yo;
    }
    {
        int record = m_idf.FindKey(aChargesQuant);
        m_ui.m_o7F3FC = 0.0f;
        m_ui.m_o7F400 = 0.0f;
        m_ui.m_o7F404 = 0.0f;
        m_ui.m_o7F408 = 0.0f;
        float x = 0.0f;
        float y = 0.0f;
        char * value = (char *)m_idf.GetField(record, aPos);
        if (value)
        {
            char * rest = NavParseFloat(&x, value);
            if (rest)
                NavParseFloat(&y, rest);
        }
        float xp = (float)((double)m_ui.m_width * x);
        float yp = (float)((double)m_ui.m_height * y);
        m_ui.m_o7F3FC = xp;
        m_ui.m_o7F400 = xp;
        m_ui.m_o7F408 = yp;
        m_ui.m_o7F404 = yp;
    }
    m_idf.Close();

    m_map.m_o7E080 = -1;
    m_map.m_o7E084 = (int)m_api->a42(aCamera, 0);
    m_map.m_o7E088 = 0;
    m_map.m_o7E08C = 0;
    m_map.m_currentId = -1;
    m_map.m_currentIndex = -1;
    m_map.m_o7B540 = 1;
    m_map.m_o7E090 = 1;
    m_map.m_o7E098 = -1;
    wsprintfA(m_map.m_o7BB48, aUnknown);
    m_map.m_o7E070 = (int)m_api->a87(aArial, 8, 0);
    m_ui.m_camX = 0.0f;
    m_ui.m_camY = 0.0f;
    m_ui.m_camZ = 0.0f;
    return 1;
}

dword NAVIGATOR::Realize(dword delta)
{
    int i, k;

    if (!m_ui.m_currentShip)
        m_ui.m_currentShip = (NAVIGATOR_SHIP_DATA *)m_dispatch->a46(3013, 5, 0, 0);
    NAVIGATOR_SHIP_DATA * ship = m_ui.m_currentShip;
    if (ship)
    {
        dword v4 = ship->m_4B8;
        dword v5 = ship->m_1BC;
        int v6 = m_map.m_currentId;
        m_map.m_o7280C = (int)(unsigned char)v4;
        if (v5 != (dword)v6)
            m_map.m_currentId = (int)v5;

        if (m_map.m_targetCount > 0)
        {
            for (i = 0; i < m_map.m_targetCount; ++i)
            {
                NAV_TARGET_RECORD * t = &m_map.m_targets[i];
                if (t->id != m_map.m_currentId)
                {
                    float v = t->m_70 - (float)((double)delta * 0.00035714285);
                    if (v < 0.0f)
                        v = 0.0f;
                    t->m_70 = v;
                }
            }
        }

        if (m_map.m_targetCount > 0)
        {
            for (i = 0; i < m_map.m_targetCount; ++i)
            {
                NAV_TARGET_RECORD * t = &m_map.m_targets[i];
                NAV_ENTITY_OBJ * e = m_api->a40((dword)t->id);
                if (e)
                {
                    dword flags = e->m_flags40;
                    if ((flags & 4) && (flags & 9) == 0)
                    {
                        NAVIGATOR_SHIP_DATA * ts = e->m_ship;
                        if (ts)
                        {
                            if ((ts->m_AC & 2) == 0)
                            {
                                if (ts->m_1C4 != 1 || (t->flag6C & 1) != 0)
                                {
                                    if (m_ui.m_o7F2C0 > 220.0f)
                                    {
                                        if ((t->flag6C & 1) == 0)
                                        {
                                            t->flag6C |= 1;
                                            UpdateModeText(2, 0);
                                        }
                                    }
                                }
                                else
                                {
                                    m_service3->s06(500);
                                }
                            }
                            if (m_dispatch)
                            {
                                if ((ts->m_AC & 2) == 0)
                                {
                                    if ((t->flag6C & 2) == 0)
                                    {
                                        t->flag6C |= 2;
                                        if (ship->m_90 && ts->m_1C8 != 1)
                                        {
                                            int found = 0;
                                            for (k = 0; k < 8; ++k)
                                            {
                                                if (ship->m_12C[k] == ts->m_8C)
                                                {
                                                    found = 1;
                                                    break;
                                                }
                                            }
                                            if (ts->m_8C == ship || found)
                                                ship->m_90[ts->m_1C8] = 2;
                                        }
                                        if (ts->m_1C4 != 2)
                                            m_dispatch->a46(21, 5, 0, aLl_1, 2011, ts);
                                    }
                                }
                            }
                            if ((ts->m_AC & 1) == 0)
                            {
                                m_api->a83(ts->m_1BC);
                                m_api->a37(ts->m_1BC);
                            }
                        }
                    }
                }
            }
        }

        m_world.m_o565B0 -= (int)delta;
        int currentIndex = -1;
        for (i = 0; i < m_map.m_targetCount; ++i)
        {
            if (m_map.m_targets[i].id == m_map.m_currentId)
            {
                currentIndex = i;
                break;
            }
        }
        m_map.m_currentIndex = currentIndex;
        if (m_map.m_o72F48 < 0)
            m_map.m_o72F48 = (int)m_api->a42(aFort_1, 0);
        if (m_map.m_o72F44 < 0)
        {
            int id = (int)m_api->a42(aFortCannon_0, 0);
            m_map.m_o72F44 = id;
            if (CanTarget(id))
                ship->m_94 |= 0x20;
        }
        int v25 = m_map.m_o72F54 - (int)delta;
        m_map.m_o72F54 = v25;
        if (v25 < 0 && m_map.m_o72F44 > 0)
        {
            int fortCannon = m_map.m_o72F44;
            dword v27 = m_dispatch->a46(51916, (dword)fortCannon,
                                        (dword)m_map.m_currentId, 0);
            m_map.m_o72F50 = (int)v27;
            NAV_ENTITY_OBJ * fortEnt = m_api->a40((dword)fortCannon);
            if (fortEnt && fortEnt->m_ship)
            {
                int idx = fortEnt->m_ship->m_1C8;
                if (idx >= 0)
                {
                    if (ship->m_90 && ship->m_90[idx] != 2)
                        m_map.m_o72F50 = 1;
                }
            }
            else
            {
                m_map.m_o72F50 = 1;
            }
            m_map.m_o72F54 = 1500;
        }
        if (m_map.m_o72F44 < 0)
            m_map.m_o72F50 = 1;

        if (m_ui.m_o7F3E8)
        {
            float v = m_ui.m_zoom + (float)((double)delta * 0.00040000002);
            m_ui.m_zoom = v;
            float base = 1.0f;
            if (m_world.m_o666FC != 0.0f)
                base = 0.3125f / m_world.m_o666FC;
            if (m_ui.m_zoom > base * 2.2f)
                m_ui.m_zoom = base * 2.2f;
            float low = base * flt_10015084;
            if (low > m_ui.m_zoom)
                m_ui.m_zoom = low;
        }
        if (m_ui.m_o7F3E4)
        {
            float v = m_ui.m_zoom - (float)((double)delta * 0.00040000002);
            m_ui.m_zoom = v;
            float base = 1.0f;
            if (m_world.m_o666FC != 0.0f)
                base = 0.3125f / m_world.m_o666FC;
            if (m_ui.m_zoom > base * 2.2f)
                m_ui.m_zoom = base * 2.2f;
            float low = base * flt_10015084;
            if (low > m_ui.m_zoom)
                m_ui.m_zoom = low;
        }
        for (i = 0; i < m_map.m_targetCount; ++i)
        {
            NAV_TARGET_RECORD * t = &m_map.m_targets[i];
            if (t->timer10 > 0)
            {
                t->timer10 -= (int)delta;
                if (t->timer10 < 0)
                    t->timer10 = 0;
            }
        }

        if (m_world.m_o565B0 <= 0 && m_map.m_currentId > 0)
        {
            m_ui.m_o7F2C0 = 220.0f;
            m_ui.m_o7F2C4 = 220.0f;
            m_ui.m_o7F3B0 = -1;
            m_ui.m_o7F410 = 0;
            NAV_ENTITY_OBJ * cur = m_api->a40((dword)m_map.m_currentId);
            if (cur)
            {
                float v125 = cos(cur->m_150) * cur->m_19C;
                float v126 = sin(cur->m_150) * cur->m_19C;
                for (i = 0; i < m_map.m_targetCount; ++i)
                {
                    NAV_TARGET_RECORD * t = &m_map.m_targets[i];
                    if (!CanTarget(t->id) || t->id == m_map.m_currentId)
                    {
                        if (t->id != m_map.m_currentId)
                        {
                            NAV_ENTITY_OBJ * e = m_api->a40((dword)t->id);
                            if (e && (e->m_flags40 & 0xC))
                            {
                                int found = 0;
                                for (k = 0; k < 8; ++k)
                                {
                                    if (ship->m_12C[k] == e->m_ship)
                                    {
                                        found = 1;
                                        break;
                                    }
                                }
                                if (!found)
                                {
                                    float dz = e->m_148 - cur->m_148;
                                    float dx = e->m_140 - cur->m_140;
                                    float dist = dz * dz + dx * dx;
                                    if (dist < m_ui.m_o7F2C4)
                                        m_ui.m_o7F2C4 = dist;
                                }
                            }
                        }
                    }
                    else
                    {
                        NAV_ENTITY_OBJ * e = m_api->a40((dword)t->id);
                        if (e && (e->m_flags40 & 0xC))
                        {
                            NAVIGATOR_SHIP_DATA * ts = e->m_ship;
                            if (ts && ts->m_7C0 != 7)
                            {
                                float dz = e->m_148 - cur->m_148;
                                float dx = e->m_140 - cur->m_140;
                                float dist = dz * dz + dx * dx;
                                if (((e->m_flags40 & 4) ||
                                     (ship->m_94 & 0x10) == 0) &&
                                    m_ui.m_o7F2C0 > dist)
                                {
                                    m_ui.m_o7F2C0 = dist;
                                }
                                if (m_ui.m_o7F2C0 < 220.0f &&
                                    m_world.m_o565B0 <= 0)
                                {
                                    UpdateModeText(1, (int)ts->m_1C8);
                                    m_world.m_o565B0 = 700;
                                    m_ui.m_o7F428 = 0;
                                    if (ship)
                                        m_ui.m_o7F428 = ship->GetSkill(8);
                                    double v55 = (double)(m_ui.m_o7F428 *
                                                          m_ui.m_o7F42C);
                                    float low = (float)m_ui.m_o7F430;
                                    if (v55 < low)
                                        v55 = low;
                                    float high = (float)m_ui.m_o7F434;
                                    if (v55 > high)
                                        v55 = high;
                                    if (!m_map.m_o7B544 &&
                                        v55 * 0.0125 + cur->m_11C +
                                        e->m_11C + 0.14 > dist &&
                                        (e->m_flags40 & 4))
                                    {
                                        float v56 = cos(e->m_150) * e->m_19C;
                                        float v127 = sin(e->m_150) * e->m_19C;
                                        float v119 = v125 - v56;
                                        float v115 = v126 - v127;
                                        float len = (float)sqrt((double)v126 * v126 +
                                                                (double)v125 * v125);
                                        float vec[3];
                                        vec[0] = v125 / len;
                                        vec[1] = 0.0f / len;
                                        vec[2] = v126 / len;
                                        if (v115 * v115 + v119 * v119 < 0.039999999f)
                                        {
                                            NAVIGATOR_SHIP_DATA * tship = e->m_ship;
                                            m_ui.m_o7F3B0 = 2;
                                            m_ui.m_o7F410 = tship;
                                            if (tship && CanTarget(tship->m_1BC))
                                            {
                                                float v116 = (float)(ship->m_52C *
                                                    (ship->GetSkill(6) + 1));
                                                double v64 = (double)(tship->m_52C *
                                                    (tship->GetSkill(6) + 1)) * 1.2;
                                                if (tship->m_1C8 == 1)
                                                    v64 = v64 + v64;
                                                if (v64 >= v116)
                                                {
                                                    m_api->a46(17, 0, 2, aS_8,
                                                               strlen(aAbordageLoader) + 1,
                                                               aAbordageLoader_0);
                                                    m_api->a46(14, 3, 0, aLl_2,
                                                               ship->m_1BC,
                                                               tship->m_1BC);
                                                    m_map.m_o7B544 = 1;
                                                }
                                            }
                                        }
                                    }
                                    if (m_dispatch)
                                    {
                                        m_dispatch->a46(3005, 2, m_id,
                                                        g_str_100159E0, e->m_ship);
                                    }
                                }
                            }
                        }
                    }
                }

                if (m_map.m_o72F38)
                {
                    if (m_map.m_o72F38->c13(11) & 4)
                    {
                        float vec[3];
                        m_map.m_o72F38->c15(3, vec);
                        float dz = vec[2] - cur->m_148;
                        float dx = vec[0] - cur->m_140;
                        float dist = dz * dz + dx * dx;
                        if (dist * 0.033333335f < m_ui.m_o7F2C0)
                            m_ui.m_o7F2C0 = dist * 0.033333335f;
                    }
                }
            }
            if (m_ui.m_o7F2C4 < 220.0f || m_ui.m_o7F2C0 < 220.0f)
                m_api->a46(12, 3, 0, 0);

            ship->m_94 &= ~0x40u;
            NAV_ENTITY_OBJ * camEnt = m_api->a40((dword)m_map.m_currentId);
            if (camEnt && !m_ui.m_o7F418)
            {
                float dz = m_ui.m_camZ - camEnt->m_y;
                float dx = m_ui.m_camX - camEnt->m_x;
                if (dz * dz + dx * dx >= 48.0)
                {
                    if (m_ui.m_o7F3B0 < 0 && m_ui.m_o7F2C0 > 220.0f)
                        m_ui.m_o7F3B0 = 0;
                }
                else
                {
                    m_ui.m_o7F3B0 = 1;
                    ship->m_94 |= 0x40u;
                }
            }
            else
            {
                if (m_ui.m_o7F3B0 < 0 && m_ui.m_o7F2C0 > 220.0f)
                    m_ui.m_o7F3B0 = 0;
            }
        }
        else
        {
            if (m_ui.m_o7F3B0 < 0 && m_ui.m_o7F2C0 > 220.0f)
                m_ui.m_o7F3B0 = 0;
        }

        int state = m_ui.m_o7F3B0;
        dword v84 = ship->m_94 & 0xFFFFFFFAu;
        ship->m_94 = v84;
        if (state == 0)
            ship->m_94 = v84 | 1;
        else if (state == 1)
        {
            if (m_ui.m_o7F2C0 > 220.0f && dword_10015148[0] != 1)
                ship->m_94 = v84 | 1;
        }
        else if (state == 2)
        {
            ship->m_94 = v84 | 4;
            ship->m_98 = (dword)m_ui.m_o7F410;
        }

        int v86 = (int)delta + m_world.m_o565B4;
        m_world.m_o565B4 = v86;
        if (v86 >= 1500)
        {
            UpdateTargets(v86);
            m_world.m_o565B4 = 0;
        }
        if (m_map.m_waypointCount)
        {
            NAV_POINT p0;
            NAV_POINT p1;
            NAV_POINT out;
            p0.x = (int)(m_map.m_waypoints[0].x1 / m_map.m_o7312C);
            p0.y = (int)(m_map.m_waypoints[0].z1 / m_map.m_o7312C);
            p1.x = (int)(m_map.m_waypoints[0].x2 / m_map.m_o7312C);
            p1.y = (int)(m_map.m_waypoints[0].z2 / m_map.m_o7312C);
            bool clear = m_map.FindPath2(p0.x, p0.y, p1.x, p1.y) != 0;
            if (!clear)
            {
                NAV_POINT * r = m_map.StepToClear(&out, &p0);
                p0 = *r;
                clear = m_map.FindPath2(p0.x, p0.y, p1.x, p1.y) != 0;
                if (!clear)
                {
                    r = m_map.StepToClear(&out, &p1);
                    p1 = *r;
                    clear = m_map.FindPath2(p0.x, p0.y, p1.x, p1.y) != 0;
                }
            }
            if (clear)
            {
                if (m_map.m_pathCount >= 64)
                    m_map.m_pathCount = 64;
                for (i = 0; i < m_map.m_pathCount; ++i)
                {
                    m_map.m_routes[i].x = (float)m_map.m_path[i].x *
                                          m_map.m_o7312C;
                    m_map.m_routes[i].y = (float)m_map.m_path[i].y *
                                          m_map.m_o7312C;
                }
                m_dispatch->a46(2021, (dword)m_map.m_waypoints[0].id,
                                m_id, aS_9, 12 * m_map.m_pathCount,
                                m_map.m_routes);
            }
            else
            {
                m_dispatch->a46(3, (dword)m_map.m_waypoints[0].id,
                                m_id, 0);
            }
            m_map.m_waypointCount--;
            for (i = 0; i < m_map.m_waypointCount; ++i)
                m_map.m_waypoints[i] = m_map.m_waypoints[i + 1];
        }
        return 0;
    }
    return 0;
}

dword NAVIGATOR::f4(dword a, dword b)
{
    (void)a;
    int i;
    int k;

    if (m_ui.m_currentShip && !m_api->a73(b))
    {
        float width = (float)m_ui.m_width;
        float height = (float)m_ui.m_height;
        m_api->a23(0.0f, width, height, 0.0f, 0);
        int ids[4];
        int modes[4];
        ids[0] = 23; ids[1] = 27; ids[2] = 18; ids[3] = 17;
        modes[0] = 8; modes[1] = 0; modes[2] = 1; modes[3] = 1;
        m_api->a22(0);
        int v76[11];
        for (i = 0; i < 11; ++i)
            v76[i] = 0;
        for (i = 0; i < 4; ++i)
        {
            int v7 = ids[i];
            int v8 = (int)m_service2->s28((dword)v7, &v76[i + 7]);
            v76[i + 3] = v8;
            m_service2->s27((dword)v7, (dword)modes[i]);
        }
        m_service2->s27(3, 3);
        m_service2->s27(23, 8);
        m_service2->s27(27, 0);
        m_service2->s27(15, 0);
        m_service2->s27(19, 1);
        m_service2->s27(20, 3);

        if (!m_ui.m_o7F3BC)
        {
            if (m_ui.m_currentShip)
            {
                dword v10 = (dword)m_map.m_o7280C;
                if (v10 & 4)
                {
                    float barX = (v10 & 1) ? 138.0f : 5.0f;
                    float panelLeft = (float)m_ui.m_width - 128.0f - 5.5f;
                    float panelRight = panelLeft + 128.0f;
                    float barTop = barX + 14.0f;
                    BuildQuadColor(panelLeft, panelRight, barTop, barX,
                                   0.0f, 1.0f, 0.4140625f, 0.2109375f,
                                   m_map.m_verts);
                    m_service2->s12(&m_map.m_verts[0], (dword)m_map.m_o7E074);
                    m_service2->s12(&m_map.m_verts[3], (dword)m_map.m_o7E074);
                    for (int j = 1; j < 4; ++j)
                    {
                        NAVIGATOR_SHIP_DATA * ship = m_ui.m_currentShip;
                        float top = barX;
                        float bottom = barX + 14.0f;
                        float x0;
                        float x1;
                        float u0;
                        float u1;
                        if (j == 1)
                        {
                            x0 = panelLeft + 4.0f;
                            x1 = ship->m_gauges[1].m_ratio * 39.0f + x0;
                            u0 = 0.03125f;
                            u1 = ship->m_gauges[1].m_ratio * 0.3046875f + 0.03125f;
                        }
                        else if (j == 2)
                        {
                            x0 = panelLeft + 44.0f;
                            x1 = ship->m_gauges[2].m_ratio * 40.0f + x0;
                            u0 = 0.34375f;
                            u1 = ship->m_gauges[2].m_ratio * 0.3125f + 0.34375f;
                        }
                        else
                        {
                            x0 = panelLeft + 85.0f;
                            x1 = ship->m_gauges[3].m_ratio * 40.0f + x0;
                            u0 = 0.6640625f;
                            u1 = ship->m_gauges[3].m_ratio * 0.3125f + 0.6640625f;
                        }
                        float v0;
                        float v1;
                        if (ship->m_gauges[j].m_ratio <= 0.99000001f)
                        {
                            v0 = 0.2109375f;
                            v1 = 0.0078125f;
                        }
                        else
                        {
                            v0 = 0.6171875f;
                            v1 = 0.4140625f;
                        }
                        BuildQuadColor(x0, x1, bottom, top, u0, u1, v0, v1,
                                       m_map.m_verts);
                        m_service2->s12(&m_map.m_verts[0], (dword)m_map.m_o7E074);
                        m_service2->s12(&m_map.m_verts[3], (dword)m_map.m_o7E074);
                    }
                }
            }
            if (!m_ui.m_o7F3BC)
            {
                if (m_ui.m_currentShip)
                {
                    dword flags = (dword)m_map.m_o7280C;
                    if (flags & 2)
                    {
                        float yoff = (flags & 4) ? 13.0f : 0.0f;
                        float barX = (flags & 1) ? 138.0f : 5.0f;
                        float panelLeft = (float)m_ui.m_width - 128.0f - 5.5f;
                        float panelRight = panelLeft + 128.0f;
                        float y0 = barX + yoff + 2.0f;
                        float y1 = y0 + 58.0f;
                        BuildQuadColor(panelLeft, panelRight, y1, y0,
                                       0.0f, 1.0f, 0.921875f, 0.0f,
                                       m_map.m_verts);
                        m_service2->s12(&m_map.m_verts[0], (dword)m_map.m_o7E078);
                        m_service2->s12(&m_map.m_verts[3], (dword)m_map.m_o7E078);
                        const float xoff[3] = { 13.0f, 64.0f, 114.0f };
                        const float yoffText[3] = { 24.0f, 5.0f, 24.0f };
                        char buffer[256];
                        for (i = 0; i < 3; ++i)
                        {
                            m_api->a88((dword)m_map.m_o7E070);
                            sprintf(buffer, "%d",
                                    m_ui.m_currentShip->m_gauges[i + 1].m_value);
                            float x = panelLeft + xoff[i] + 2.0f;
                            int textWidth = (int)m_api->a93(buffer);
                            int drawX = (int)(x - (float)textWidth * 0.5f);
                            int drawY = (int)(barX + yoffText[i] + yoff);
                            m_api->a94((dword)drawX, (dword)drawY, buffer);
                        }
                    }
                }
            }
        }

        m_service2->s27(27, 0);
        m_service2->s27(3, 1);
        m_service2->s27(23, 7);
        NAV_ENTITY_OBJ * current = m_api->a40((dword)m_map.m_currentId);
        m_service2->s27(3, 3);
        m_service2->s27(23, 8);
        m_service2->s27(27, 0);
        m_service2->s27(15, 0);
        m_service2->s27(19, 1);
        m_service2->s27(20, 3);
        if (m_map.m_currentId > 0 && m_ui.m_currentShip)
        {
            m_ui.m_o7F3EC = m_ui.m_currentShip->GetItemCount(aCannonballs);
            m_ui.m_o7F3F0 = m_ui.m_currentShip->GetItemCount(aGrapes);
            m_ui.m_o7F3F4 = m_ui.m_currentShip->GetItemCount(aKnippels);
            m_ui.m_o7F3F8 = m_ui.m_currentShip->GetItemCount(aBombs);
        }
        float buttonX = 5.0f;
        if (!m_ui.m_o7F3BC)
        {
            if (m_ui.m_currentShip)
            {
                dword flags = m_ui.m_currentShip->m_94;
                if ((flags & 2) && (flags & 0x40))
                {
                    BuildQuadColor(5.0f, 69.0f, 55.0f, 5.0f,
                                   0.0062500001f, 1.0f,
                                   0.7875000238f, 0.0062500001f,
                                   m_map.m_verts);
                    dword tex = (dword)m_ui.m_o7F2D8;
                    m_service2->s12(&m_map.m_verts[0], tex);
                    m_service2->s12(&m_map.m_verts[3], tex);
                    buttonX = 74.0f;
                }
            }
        }
        if (!m_ui.m_o7F3BC)
        {
            if (m_ui.m_currentShip && (m_ui.m_currentShip->m_94 & 4))
            {
                BuildQuadColor(buttonX, buttonX + 64.0f, 55.0f, 5.0f,
                               0.0062500001f, 1.0f,
                               0.7875000238f, 0.0062500001f,
                               m_map.m_verts);
                dword tex = (dword)m_ui.m_o7F2DC;
                m_service2->s12(&m_map.m_verts[0], tex);
                m_service2->s12(&m_map.m_verts[3], tex);
                buttonX += 69.0f;
            }
            if (!m_ui.m_o7F3BC)
            {
                if (m_ui.m_currentShip)
                {
                    dword flags = m_ui.m_currentShip->m_94;
                    if ((flags & 0x10) && (flags & 0x40))
                    {
                        BuildQuadColor(buttonX, buttonX + 64.0f, 55.0f, 5.0f,
                                       0.0062500001f, 1.0f,
                                       0.7875000238f, 0.0062500001f,
                                       m_map.m_verts);
                        dword tex = (dword)m_ui.m_o7F2E0;
                        m_service2->s12(&m_map.m_verts[0], tex);
                        m_service2->s12(&m_map.m_verts[3], tex);
                    }
                }
            }
        }
        m_service2->s27(27, 0);
        m_service2->s27(23, 8);
        if (!m_ui.m_o7F3BC && (m_map.m_o7280C & 1))
        {
            if (m_map.m_o7B540)
            {
                int idx = m_map.m_currentIndex;
                if (idx >= 0)
                    UpdateCompassUV(m_map.m_targets[idx].id, m_map.m_verts,
                                    m_ui.m_zoom);
            }
            for (i = 0; i < 28; ++i)
                m_service2->s12(&m_map.m_compassA[i * 3],
                                (dword)m_map.m_o73110);
            DrawMap();
            UpdateCompass();
            RotateCompassUV(m_map.m_targets[m_map.m_currentIndex].id,
                            m_map.m_verts);
            m_service2->s27(18, 6);
            m_service2->s27(17, 6);
            m_service2->s27(15, 0);
            m_service2->s27(27, 1);
            m_service2->s27(19, 6);
            m_service2->s27(20, 5);
            for (i = 0; i < 28; ++i)
                m_service2->s12(&m_map.m_compassB[i * 3],
                                (dword)m_map.m_o7C068);
            for (i = 0; i < 4; ++i)
                m_service2->s27((dword)ids[i], (dword)modes[i]);
            m_service2->s27(15, 1);
            m_service2->s27(27, 0);
            int px = m_map.m_o72F88;
            int py = m_map.m_o72F8C;
            BuildQuad((float)(px - 64), (float)(px + 64),
                      (float)(py + 64), (float)(py - 64),
                      m_map.m_verts);
            dword compassTex = (dword)m_map.m_o7C06C;
            m_service2->s12(&m_map.m_verts[0], compassTex);
            m_service2->s12(&m_map.m_verts[3], compassTex);
            if (m_map.m_o72F38)
            {
                m_api->a88((dword)m_map.m_o7E070);
                double heading = m_map.m_o72F38->GetValue(0);
                double speed = current ? (double)current->m_19C * 33.0 : -1.0;
                sprintf(m_map.m_o7BB48, "%.1f", speed);
                sprintf(m_map.m_o7BC48, "%.1f", heading * 12.0);
                int w1 = (int)m_api->a93(m_map.m_o7BB48);
                int x1 = (int)((double)(m_map.m_o72F88 - 46) -
                               (double)w1 * 0.5);
                int y1 = (int)((double)(m_map.m_o72F8C + 49));
                m_api->a94((dword)x1, (dword)y1, m_map.m_o7BB48);
                int w2 = (int)m_api->a93(m_map.m_o7BC48);
                int x2 = (int)((double)(m_map.m_o72F88 + 47) -
                               (double)w2 * 0.5);
                int y2 = (int)((double)(m_map.m_o72F8C + 49));
                m_api->a94((dword)x2, (dword)y2, m_map.m_o7BC48);
            }
        }
        m_service2->s27(27, 0);
        m_service2->s27(15, 0);
        for (k = 0; k < 4; ++k)
        {
            if (!v76[k + 3])
                m_service2->s27((dword)ids[k], (dword)v76[k + 7]);
        }
        m_service2->s27(3, 1);
        m_service2->s27(23, 7);
    }
    return 0;
}

dword NAVIGATOR::f5(dword iMsg, dword wParam, dword lParam)
{
    if (!m_ui.m_o7F3BC)
        return 0;
    if (iMsg == 256)
    {
        switch (g_keyTable->Find(0, wParam))
        {
        case 5:
            SelectAmmo(aCannonballs_1);
            return 1;
        case 6:
            SelectAmmo(aGrapes_0);
            return 1;
        case 7:
            SelectAmmo(aKnippels_0);
            return 1;
        case 8:
            SelectAmmo(aBombs_0);
            return 1;
        case 16:
            m_ui.m_o7F3E4 = 1;
            return 1;
        case 17:
            m_ui.m_o7F3E8 = 1;
            return 1;
        case 18:
        {
            int v10 = m_map.m_o7280C + 1;
            m_map.m_o7280C = v10;
            if (v10 == 8)
                m_map.m_o7280C = 0;
            NAVIGATOR_SHIP_DATA * ship = m_ui.m_currentShip;
            dword v12 = ship->m_4B8;
            v12 &= 0xFFFFFF00u;
            ship->m_4B8 = (dword)m_map.m_o7280C + v12;
            return 1;
        }
        case 21:
            m_ui.m_o7F3B8 = 1;
            return 1;
        case 88:
            m_ui.m_o7F2CC ^= 1;
            return 1;
        default:
            return 1;
        }
    }
    if (iMsg == 257)
    {
        int v8 = (int)g_keyTable->Find(0, wParam) - 16;
        if (v8 == 0)
        {
            m_ui.m_o7F3E4 = 0;
            return 1;
        }
        int v9 = v8 - 1;
        if (v9 == 0)
        {
            m_ui.m_o7F3E8 = 0;
            return 1;
        }
        if (v9 == 4)
        {
            m_ui.m_o7F3B8 = 0;
            return 1;
        }
    }
    else if (iMsg == 522)
    {
        POINT point;
        GetCursorPos(&point);
        float v14 = (float)(short)((lParam >> 16) & 0xFFFF) * 0.0083333338f *
                    0.039999999f + m_ui.m_zoom;
        m_ui.m_zoom = v14;
        double v6 = 1.0;
        if (m_world.m_o666FC != 0.0f)
            v6 = 0.3125 / m_world.m_o666FC;
        if (v14 > v6 * 2.2)
            m_ui.m_zoom = (float)(v6 * 2.2);
        double v7 = v6 * flt_10015084;
        if (v7 > (double)m_ui.m_zoom)
        {
            m_ui.m_zoom = (float)v7;
            return 1;
        }
    }
    return 1;
}



