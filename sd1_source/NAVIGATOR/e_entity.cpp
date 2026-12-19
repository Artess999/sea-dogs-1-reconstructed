#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "NAVIGATOR.h"
#include "NAVIGATOR_data.h"

NAVIGATOR::~NAVIGATOR()
{
    m_api->a62(0, m_id, 0);
    if (m_map.m_mapTextureId >= 0)
        m_service2->s02((dword)m_map.m_mapTextureId);
    m_api->a89((dword)m_map.m_font);
}

__declspec(dllexport) Entity * CreateEntity(char *)
{
    return new NAVIGATOR;
}

dword NAVIGATOR::Init(void * api)
{
    int i, j;
    m_api = (NAVIGATOR_API *)api;
    if (!api)
        return 0;

    m_service2 = static_cast<NAV_SERVICE2 *>(m_api->a59(m_api->a50(2)));
    if (!m_service2)
        return 0;
    m_168 = static_cast<NAV_SERVICE1 *>(m_api->a59(m_api->a50(1)));
    if (!m_168)
        return 0;
    m_service3 = static_cast<NAV_SERVICE3 *>(m_api->a59(m_api->a50(3)));
    if (!m_service3)
        return 0;
    m_dispatch = m_api->a60((dword)-1);
    if (!m_dispatch)
        return 0;
    g_keyTable = (NAVIGATOR_KEYTABLE *)m_dispatch->a46(3028, 5, 0, 0);
    m_world.LoadAll();

    m_flags = 1;
    memset(m_value, 0, sizeof(m_value));
    memset(m_map.pad_7B5F0, 0, sizeof(m_map.pad_7B5F0));
    m_map.m_showCompass = 0;
    m_ui.m_showFriendlyNames = 0;
    m_world.m_targetScanTimer = 700;
    m_map.m_combatStarted = 0;
    m_ui.m_currentShip = 0;
    m_ui.m_selectedClass = -1;
    m_world.m_targetsUpdateTimer = 1500;
    m_ui.m_dragX = 0;
    m_ui.m_cameraDistance = 1000.0f;
    m_ui.m_dragY = 0;
    m_ui.m_showLabels = 0;
    m_ui.m_fantomCount = 0;
    m_map.m_skyEventActive = 1;
    m_map.m_targetInfoFlag = 1;
    m_ui.m_filterEnemies = 0;
    m_ui.m_cameraActive = 1;
    m_ui.m_zoomInHeld = 0;
    m_ui.m_zoomOutHeld = 0;
    m_ui.m_interfaceActive = 0;
    m_map.m_fortEventState = 0;
    m_map.m_abordageTriggered = 0;
    m_map.m_fortEventTimer = 0;
    m_map.m_fortCannonId = -1;
    m_map.m_fortId = -1;
    m_ui.m_selectedTargetShip = 0;
    m_ui.m_targetMode = 0;
    m_world.m_islandEntityId = -1;
    m_world.m_auxEntityId = -1;
    m_map.m_skyEvent.m_state = -1;
    m_map.m_skyEvent.m_flags = 0;
    m_map.m_skyEvent.m_nationB = -1;
    m_map.m_skyEvent.m_nationA = -1;
    memset(m_map.m_skyEvent.m_shipSlots, 0xFF, sizeof(m_map.m_skyEvent.m_shipSlots));
    m_ui.m_compassAngle = 0.0f;
    m_map.m_viewportId = -1;
    m_ui.m_zoom = (flt_10015084 + 2.2f) * 0.5f;
    m_map.m_mapActive = 0;
    m_api->a62(1, m_id, 0);
    m_map.m_mapMode = 7;
    m_map.m_coordinator = 0;
    {
        dword id = m_api->a42(aCoordinator_0, (dword)aCoordinator);
        if ((int)id >= 0)
            m_map.m_coordinator = m_api->a40(id);
    }
    m_api->a29(&m_ui.m_width);
    m_map.m_viewBaseX0 = 0.0f;
    m_map.m_viewBaseX1 = 64.0f;
    m_map.m_viewBaseY0 = 64.0f;
    m_ui.m_uiScale = (float)((double)m_ui.m_width * 0.0009765625);
    srand(GetTickCount());
    m_map.m_scale = (float)(256.0 / (double)m_map.m_viewBaseX1);
    m_map.m_viewVelX = 0.0f;
    m_map.m_viewVelY = 0.0f;
    m_map.m_viewVelZ = 0.0f;
    m_map.m_viewVelW = 0.0f;
    m_map.m_viewVelY = (float)((double)m_map.m_viewBaseX1 * 5.0 * 0.0099999998);
    m_map.m_viewVelZ = (float)((double)m_map.m_viewBaseY0 * 5.0 * 0.0099999998);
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
    memset(m_map.m_mapScratch, 0, sizeof(m_map.m_mapScratch));
    m_world.m_worldScale = 0.3125f;
    m_map.m_worldToMapScale = 0.3125f;
    m_ui.m_compassScale = 1.5f;
    m_map.m_gridWidth = 256;
    m_map.m_gridHeight = 256;
    {
        int count = (int)m_api->a38();
        for (i = 0; i < count; ++i)
        {
            NAV_ENTITY_DESC * d = m_api->a39((dword)i);
            if (d && (d->flags & 0xC))
                AddTarget((int)d->id);
        }
    }
    m_world.m_mapName[0] = 0;
    m_map.InitMap(&m_world.m_mapGrid[0][0], 256, 256);
    m_map.m_waypointCount = 0;
    m_map.m_classCount = 0;
    if (m_idf.Open(aResourceWorlds))
    {
        m_map.m_classCount = m_idf.m_recordCount;
        if (m_map.m_classCount >= 32)
            m_map.m_classCount = 32;
    }
    m_map.m_gunsStatusTexture = (int)m_service2->s06(aToolbarGunsSta);
    m_map.m_gunsInfoTexture = (int)m_service2->s06(aToolbarGunsInf);
    m_map.m_selectTexture = (int)m_service2->s06(aToolbarSelecti);
    m_map.m_enemySelectTexture = (int)m_service2->s06(aToolbarEnemySe);
    m_map.m_objectLandTexture = (int)m_service2->s06(aToolbarObjectL);
    for (i = 0; i < m_map.m_classCount; ++i)
    {
        const char * music = m_idf.GetField(i, aMusic);
        if (music)
            strcpy(m_world.m_musicNames[i], music);
        const char * color = m_idf.GetField(i, aColor);
        if (color)
            m_map.m_classTextures[i] = (int)m_service2->s06(color);
        else
            m_map.m_classTextures[i] = (int)m_service2->s06(aToolbarChecker);
    }
    m_idf.Close();

    m_ui.m_boardingUpgradePerPoint = 5;
    m_ui.m_boardingUpgradeMin = 5;
    m_ui.m_boardingUpgradeMax = 30;
    if (m_idf.Open(aResourceWorlds_0))
    {
        int record = m_idf.FindKey(aHooking);
        if (record >= 0)
        {
            const char * value = m_idf.GetField(record, aUpgradePerPoin);
            if (value)
                sscanf(value, aD_31, &m_ui.m_boardingUpgradePerPoint);
            value = m_idf.GetField(record, aMinValue);
            if (value)
                sscanf(value, aD_31, &m_ui.m_boardingUpgradeMin);
            value = m_idf.GetField(record, aMaxValue);
            if (value)
                sscanf(value, aD_31, &m_ui.m_boardingUpgradeMax);
        }
        m_idf.Close();
    }
    for (i = 0; i < 4; ++i)
    {
        NAV_PANEL_BAR * bar = &m_map.m_panelBars[i];
        float x = (float)((double)m_ui.m_width * (double)i * 0.25);
        bar->m_u0 = 0.0f;
        bar->m_v0 = 1.0f;
        bar->m_u1 = 1.0f;
        bar->m_v1 = 0.0f;
        bar->m_x0 = x;
        bar->m_x1 = (float)((double)m_ui.m_width * 0.25 + x);
        bar->m_y0 = (float)m_ui.m_height;
        bar->m_y1 = (float)((double)m_ui.m_height -
                            (double)m_ui.m_height * 17.0 * 0.0099999998);
    }
    m_map.m_compassGearTextureA = (int)m_service2->s06(aToolbarCompasN);
    m_map.m_compassGearTextureB = (int)m_service2->s06(aToolbarObrooch);
    m_map.m_compassRadius = 63.0f;
    for (i = 0; i < 28; ++i)
    {
        for (j = 0; j < 3; ++j)
        {
            NAV_VERTEX * v = &m_map.m_compassA[i * 3 + j];
            v->z = 0.99998999f;
            v->rhw = 0.5f;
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
    m_map.m_windTexture = (int)m_service2->s06(aToolbarWindTf);
    {
        const float us[4] = { 0.0f, 1.0f, 1.0f, 0.0f };
        const float vs[4] = { 0.0f, 0.0f, 1.0f, 1.0f };
        for (i = 0; i < 4; ++i)
        {
            NAV_VERTEX * v = &m_map.m_compassVerts[i];
            v->z = 0.99998999f;
            v->rhw = 0.5f;
            v->color = 0x00FFFFFF;
            v->color2 = 0xFF000000;
            v->u = us[i];
            v->v = vs[i];
        }
    }
    m_map.m_compassCenterX = m_ui.m_width - 64 - 5;
    m_map.m_compassCenterY = 69;
    for (i = 0; i < 84; ++i)
    {
        NAV_VERTEX * v = &m_map.m_compassA[i];
        v->x += (float)m_map.m_compassCenterX;
        v->y += (float)m_map.m_compassCenterY;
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
        const char * text = m_idf.GetField(record, aLeft);
        if (text)
            NavParseFloat(&left, text);
        text = m_idf.GetField(record, aRight);
        if (text)
            NavParseFloat(&right, text);
        text = m_idf.GetField(record, aCenter);
        if (text)
            sscanf(text, aDD, &m_map.m_damagePanelCenterX, &m_map.m_damagePanelCenterY);
        float quarter = (float)((double)m_ui.m_width * 0.25);
        float heightStep = (float)((double)m_ui.m_height * 17.0 * 0.0099999998);
        text = m_idf.GetField(record, aDheight);
        if (text)
            NavParseFloat(&dheight, text);
        float leftPix = quarter * left;
        float rightPix = quarter * right;
        m_map.m_damageLayout.m_bar0Left = leftPix;
        m_map.m_damageLayout.m_bar0Right = rightPix;
        m_map.m_damageLayout.m_bar0AlphaLeft = left;
        m_map.m_damageLayout.m_bar0AlphaRight = right;
        m_map.m_damageLayout.m_bar1Top = leftPix;
        m_map.m_damageLayout.m_bar1Bottom = rightPix;
        m_map.m_damageLayout.m_bar1UVLeft = left;
        m_map.m_damageLayout.m_bar1UVRight = right;
        m_map.m_damageLayout.m_bar2Left = leftPix;
        m_map.m_damageLayout.m_bar2Right = rightPix;
        m_map.m_damageLayout.m_bar2AlphaLeft = left;
        m_map.m_damageLayout.m_bar2AlphaRight = right;
        float d = 0.0f;
        text = m_idf.GetField(record, aD1);
        if (text)
            NavParseFloat(&d, text);
        float y1 = (float)((double)m_ui.m_height - d * heightStep);
        m_map.m_damageLayout.m_bar0Bottom = y1;
        float v1 = 1.0f - d;
        m_map.m_damageLayout.m_bar0UVRight = v1;
        m_map.m_damageLayout.m_bar0Top = dheight * heightStep + y1;
        m_map.m_damageLayout.m_bar0UVLeft = v1 + dheight;

        text = m_idf.GetField(record, aD2);
        if (text)
            NavParseFloat(&d, text);
        float y2 = (float)((double)m_ui.m_height - d * heightStep);
        m_map.m_damageLayout.m_bar1Bottom = y2;
        float v2 = 1.0f - d;
        m_map.m_damageLayout.m_bar1UVRight = v2;
        m_map.m_damageLayout.m_bar1Top = dheight * heightStep + y2;
        m_map.m_damageLayout.m_bar1UVLeft = v2 + dheight;

        text = m_idf.GetField(record, aD3);
        if (text)
            NavParseFloat(&d, text);
        float y3 = (float)((double)m_ui.m_height - d * heightStep);
        m_map.m_damageLayout.m_bar2Bottom = y3;
        float v3 = 1.0f - d;
        m_map.m_damageLayout.m_bar2UVRight = v3;
        m_map.m_damageLayout.m_bar2Top = dheight * heightStep + y3;
        m_map.m_damageLayout.m_bar2UVLeft = v3 + dheight;
    }
    m_map.m_whiteTexture = (int)m_service2->s06(aToolbarWhiteZa);
    {
        int record = m_idf.FindKey(aCannonSide);
        const char * text = m_idf.GetField(record, aCoordinates);
        if (text)
            sscanf(text, aFFFFFF,
                   &m_map.m_cannonSideX0, &m_map.m_cannonSideY0,
                   &m_map.m_cannonSideX1, &m_map.m_cannonSideY1,
                   &m_map.m_cannonSideX2, &m_map.m_mapScaleFactor);
    }
    {
        int record = m_idf.FindKey(aSpecialForOrze);
        const char * text = m_idf.GetField(record, aMinDistanceToE);
        if (text)
            sscanf(text, g_str_10015704, &flt_1001508c);
        text = m_idf.GetField(record, aDistanceBetwee);
        if (text)
            sscanf(text, g_str_10015720, &flt_10015090);
    }
    {
        char leftName[256];
        char backName[256];
        char rightName[256];
        memset(leftName, 0, sizeof(leftName));
        memset(backName, 0, sizeof(backName));
        memset(rightName, 0, sizeof(rightName));
        strcpy(leftName, g_str_10015724);
        strcpy(backName, g_str_10015730);
        strcpy(rightName, g_str_1001573C);
        int record = m_idf.FindKey(aChargeIndicato);
        char * names[3] = { leftName, backName, rightName };
        for (i = 0; i < 3; ++i)
        {
            const char * text = m_idf.GetField(record, names[i]);
            if (text)
                sscanf(text, aFFFF,
                       &m_map.m_chargeIndicator[i].left,
                       &m_map.m_chargeIndicator[i].top,
                       &m_map.m_chargeIndicator[i].right,
                       &m_map.m_chargeIndicator[i].bottom);
        }
    }
    memset(m_map.m_ammoText, 0, 0x200);
    {
        int record = m_idf.FindKey(aOurShip);
        const char * text = m_idf.GetField(record, aTxt1);
        if (text)
            strcpy(m_map.m_ammoText, text);
        text = m_idf.GetField(record, aTxt2);
        if (text)
            strcpy(m_map.m_chargeText, text);
    }
    m_map.m_selectedAmmo = -1;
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
            bar->m_u0 = m_map.m_panelBars[1].m_u0;
            bar->m_v0 = m_map.m_panelBars[1].m_v0;
            bar->m_u1 = m_map.m_panelBars[1].m_u1;
            bar->m_v1 = m_map.m_panelBars[1].m_v1;
        }
        char number[16];
        for (i = 0; i < 4; ++i)
        {
            wsprintfA(number, aD_31, i + 1);
            const char * text = m_idf.GetField(record, number);
            if (text)
            {
                int value = 0;
                const char * rest = NavParseInt(&value, text);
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
    m_ui.m_scrollTop = -1;
    m_ui.m_scrollBottom = -1;
    {
        int record = m_idf.FindKey(aCommand);
        m_idf.GetField(record, aOurPas);
        m_idf.GetField(record, aOurAct);
        m_idf.GetField(record, aPartyPas);
        m_idf.GetField(record, aPartyAct);
        const char * lineHeightText = m_idf.GetField(record, aLineHeight);
        NavParseInt(&m_ui.m_commandLineHeight, lineHeightText);
        m_ui.m_commandState = 0;
        m_ui.m_commandUVRight = 0;
        m_ui.m_commandUVLeft = 1.0f;
        m_ui.m_commandUVTop = 1.0f;
        m_ui.m_commandLeft = m_map.m_panelBars[0].m_x0;
        m_ui.m_commandRight = m_map.m_panelBars[0].m_x1;
        m_ui.m_commandTop = m_map.m_panelBars[0].m_y0;
        m_ui.m_commandBottom = m_map.m_panelBars[0].m_y1;
        float left = 0.0f;
        float topDelta = 0.0f;
        const char * text = m_idf.GetField(record, aLeft_0);
        if (text)
            NavParseFloat(&left, text);
        text = m_idf.GetField(record, aTopDelta);
        if (text)
            NavParseFloat(&topDelta, text);
        float leftPix = (float)((double)m_ui.m_width * left);
        m_ui.m_commandLeft = leftPix;
        m_ui.m_commandRight = (float)((double)m_ui.m_width * 128.0 * 0.0009765625 + leftPix);
        for (i = 0; i < 6; ++i)
        {
            NAV_UI_ROW * row = &m_ui.m_rows[i];
            double lh = (double)m_ui.m_commandLineHeight;
            row->m_u0 = 0.0f;
            row->m_v0 = 1.0f;
            row->m_x0 = m_ui.m_commandLeft;
            row->m_x1 = m_ui.m_commandRight;
            row->m_y0 = (float)((lh * (double)i + topDelta) *
                                (double)m_ui.m_uiScale +
                                (double)m_map.m_panelBars[0].m_y1);
            row->m_y1 = (float)((lh * (double)(i + 1) + topDelta) *
                                (double)m_ui.m_uiScale +
                                (double)m_map.m_panelBars[0].m_y1);
            row->m_v0Next = (float)(((lh - 0.28999999) * (double)i + topDelta) *
                                0.0078125);
            row->m_v1 = (float)(((lh - 0.28999999) * (double)(i + 1) + topDelta) *
                                0.0078125);
        }
    }
    {
        int record = m_idf.FindKey(aMainButton);
        const char * text = m_idf.GetField(record, aMap);
        if (text)
            m_ui.m_mapButtonTexture = (int)m_service2->s06(text);
        text = m_idf.GetField(record, aGorod);
        if (text)
            m_ui.m_cityButtonTexture = (int)m_service2->s06(text);
        text = m_idf.GetField(record, aBoard);
        if (text)
            m_ui.m_boardButtonTexture = (int)m_service2->s06(text);
        m_ui.m_assaultButtonTexture = (int)m_service2->s06(aIconsAssaultAT);
        m_ui.m_mainButtonU0 = 0.0f;
        m_ui.m_mainButtonU1 = 1.0f;
        m_ui.m_mainButtonV1 = 0.0f;
        m_ui.m_mainButtonV0 = 1.0f;
        float left = 0.0f;
        const char * value = m_idf.GetField(record, aLeft_1);
        if (value)
            NavParseFloat(&left, value);
        float leftPix = (float)((double)m_ui.m_width * left);
        m_ui.m_mainButtonX0 = m_map.m_panelBars[0].m_x0;
        m_ui.m_mainButtonX1 = m_map.m_panelBars[0].m_x1;
        m_ui.m_mainButtonY0 = m_map.m_panelBars[0].m_y0;
        m_ui.m_mainButtonY1 = m_map.m_panelBars[0].m_y1;
        m_ui.m_mainButtonX0 = leftPix;
        value = m_idf.GetField(record, aRight_0);
        if (value)
            NavParseFloat(&left, value);
        m_ui.m_mainButtonX1 = (float)((double)m_ui.m_width * left);
        m_ui.m_zoomInX0 = 0.0f;
        m_ui.m_zoomInX1 = 0.0f;
        m_ui.m_zoomInY1 = 0.0f;
        m_ui.m_zoomInY0 = 0.0f;
        m_ui.m_zoomOutX0 = 0.0f;
        m_ui.m_zoomOutX1 = 0.0f;
        m_ui.m_zoomOutY1 = 0.0f;
        m_ui.m_zoomOutY0 = 0.0f;
    }
    {
        int record = m_idf.FindKey(aZoom);
        float size = 0.0f;
        const char * value = m_idf.GetField(record, aSize);
        if (value)
            NavParseFloat(&size, value);
        float sizePix = (float)((double)m_ui.m_width * size);
        m_ui.m_zoomInX1 = sizePix;
        m_ui.m_zoomInY1 = sizePix;
        m_ui.m_zoomOutX1 = sizePix;
        m_ui.m_zoomOutY1 = sizePix;
        float x = 0.0f;
        float y = 0.0f;
        value = m_idf.GetField(record, aZoomIn);
        if (value)
        {
            const char * rest = NavParseFloat(&x, value);
            if (rest)
                NavParseFloat(&y, rest);
        }
        float xin = (float)((double)m_ui.m_width * x);
        float yin = (float)((double)m_ui.m_height * y);
        m_ui.m_zoomInX0 += xin;
        m_ui.m_zoomInX1 += xin;
        m_ui.m_zoomInY0 += yin;
        m_ui.m_zoomInY1 += yin;
        value = m_idf.GetField(record, aZoomOut);
        if (value)
        {
            const char * rest = NavParseFloat(&x, value);
            if (rest)
                NavParseFloat(&y, rest);
        }
        float xo = (float)((double)m_ui.m_width * x);
        float yo = (float)((double)m_ui.m_height * y);
        m_ui.m_zoomOutX0 += xo;
        m_ui.m_zoomOutX1 += xo;
        m_ui.m_zoomOutY0 += yo;
        m_ui.m_zoomOutY1 += yo;
    }
    {
        int record = m_idf.FindKey(aChargesQuant);
        m_ui.m_chargePosX0 = 0.0f;
        m_ui.m_chargePosX1 = 0.0f;
        m_ui.m_chargePosY0 = 0.0f;
        m_ui.m_chargePosY1 = 0.0f;
        float x = 0.0f;
        float y = 0.0f;
        const char * value = m_idf.GetField(record, aPos);
        if (value)
        {
            const char * rest = NavParseFloat(&x, value);
            if (rest)
                NavParseFloat(&y, rest);
        }
        float xp = (float)((double)m_ui.m_width * x);
        float yp = (float)((double)m_ui.m_height * y);
        m_ui.m_chargePosX0 = xp;
        m_ui.m_chargePosX1 = xp;
        m_ui.m_chargePosY1 = yp;
        m_ui.m_chargePosY0 = yp;
    }
    m_idf.Close();

    m_map.m_cameraEntityId = -1;
    m_map.m_cameraViewId = (int)m_api->a42(aCamera, 0);
    m_map.m_cameraMode = 0;
    m_map.m_cameraSubMode = 0;
    m_map.m_currentId = -1;
    m_map.m_currentIndex = -1;
    m_map.m_showCompass = 1;
    m_map.m_trackTargets = 1;
    m_map.m_trackedTargetId = -1;
    wsprintfA(m_map.m_speedText, aUnknown);
    m_map.m_font = (int)m_api->a87(aArial, 8, 0);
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
        dword v4 = ship->m_viewMode;
        dword v5 = ship->m_entityId;
        int v6 = m_map.m_currentId;
        m_map.m_mapMode = (int)(unsigned char)v4;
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
                    dword flags = e->m_flags;
                    if ((flags & 4) && (flags & 9) == 0)
                    {
                        NAVIGATOR_SHIP_DATA * ts = e->m_shipData;
                        if (ts)
                        {
                            if ((ts->m_boardingFlags & 2) == 0)
                            {
                                if (ts->m_shipCategory != 1 || (t->flag6C & 1) != 0)
                                {
                                    if (m_ui.m_nearestTargetDist > 220.0f)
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
                                if ((ts->m_boardingFlags & 2) == 0)
                                {
                                    if ((t->flag6C & 2) == 0)
                                    {
                                        t->flag6C |= 2;
                                        if (ship->m_abordageResults && ts->m_nation != 1)
                                        {
                                            int found = 0;
                                            for (k = 0; k < 8; ++k)
                                            {
                                                if (ship->m_abordageShips[k] == ts->m_flagship)
                                                {
                                                    found = 1;
                                                    break;
                                                }
                                            }
                                            if (ts->m_flagship == ship || found)
                                                ship->m_abordageResults[ts->m_nation] = 2;
                                        }
                                        if (ts->m_shipCategory != 2)
                                            m_dispatch->a46(21, 5, 0, aLl_1, 2011, ts);
                                    }
                                }
                            }
                            if ((ts->m_boardingFlags & 1) == 0)
                            {
                                m_api->a83(ts->m_entityId);
                                m_api->a37(ts->m_entityId);
                            }
                        }
                    }
                }
            }
        }

        m_world.m_targetScanTimer -= (int)delta;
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
        if (m_map.m_fortId < 0)
            m_map.m_fortId = (int)m_api->a42(aFort_1, 0);
        if (m_map.m_fortCannonId < 0)
        {
            int id = (int)m_api->a42(aFortCannon_0, 0);
            m_map.m_fortCannonId = id;
            if (CanTarget(id))
                ship->m_statusFlags |= 0x20;
        }
        int v25 = m_map.m_fortEventTimer - (int)delta;
        m_map.m_fortEventTimer = v25;
        if (v25 < 0 && m_map.m_fortCannonId > 0)
        {
            int fortCannon = m_map.m_fortCannonId;
            dword v27 = m_dispatch->a46(51916, (dword)fortCannon,
                                        (dword)m_map.m_currentId, 0);
            m_map.m_fortEventState = (int)v27;
            NAV_ENTITY_OBJ * fortEnt = m_api->a40((dword)fortCannon);
            if (fortEnt && fortEnt->m_shipData)
            {
                int idx = fortEnt->m_shipData->m_nation;
                if (idx >= 0)
                {
                    if (ship->m_abordageResults && ship->m_abordageResults[idx] != 2)
                        m_map.m_fortEventState = 1;
                }
            }
            else
            {
                m_map.m_fortEventState = 1;
            }
            m_map.m_fortEventTimer = 1500;
        }
        if (m_map.m_fortCannonId < 0)
            m_map.m_fortEventState = 1;

        if (m_ui.m_zoomInHeld)
        {
            float v = m_ui.m_zoom + (float)((double)delta * 0.00040000002);
            m_ui.m_zoom = v;
            float base = 1.0f;
            if (m_world.m_worldScale != 0.0f)
                base = 0.3125f / m_world.m_worldScale;
            if (m_ui.m_zoom > base * 2.2f)
                m_ui.m_zoom = base * 2.2f;
            float low = base * flt_10015084;
            if (low > m_ui.m_zoom)
                m_ui.m_zoom = low;
        }
        if (m_ui.m_zoomOutHeld)
        {
            float v = m_ui.m_zoom - (float)((double)delta * 0.00040000002);
            m_ui.m_zoom = v;
            float base = 1.0f;
            if (m_world.m_worldScale != 0.0f)
                base = 0.3125f / m_world.m_worldScale;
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

        if (m_world.m_targetScanTimer <= 0 && m_map.m_currentId > 0)
        {
            m_ui.m_nearestTargetDist = 220.0f;
            m_ui.m_nearestOtherDist = 220.0f;
            m_ui.m_targetMode = -1;
            m_ui.m_selectedTargetShip = 0;
            NAV_ENTITY_OBJ * cur = m_api->a40((dword)m_map.m_currentId);
            if (cur)
            {
                float v125 = (float)(cos(cur->m_angle) * cur->m_forwardScale);
                float v126 = (float)(sin(cur->m_angle) * cur->m_forwardScale);
                for (i = 0; i < m_map.m_targetCount; ++i)
                {
                    NAV_TARGET_RECORD * t = &m_map.m_targets[i];
                    if (!CanTarget(t->id) || t->id == m_map.m_currentId)
                    {
                        if (t->id != m_map.m_currentId)
                        {
                            NAV_ENTITY_OBJ * e = m_api->a40((dword)t->id);
                            if (e && (e->m_flags & 0xC))
                            {
                                int found = 0;
                                for (k = 0; k < 8; ++k)
                                {
                                    if (ship->m_abordageShips[k] == e->m_shipData)
                                    {
                                        found = 1;
                                        break;
                                    }
                                }
                                if (!found)
                                {
                                    float dz = e->m_worldZ - cur->m_worldZ;
                                    float dx = e->m_worldX - cur->m_worldX;
                                    float dist = dz * dz + dx * dx;
                                    if (dist < m_ui.m_nearestOtherDist)
                                        m_ui.m_nearestOtherDist = dist;
                                }
                            }
                        }
                    }
                    else
                    {
                        NAV_ENTITY_OBJ * e = m_api->a40((dword)t->id);
                        if (e && (e->m_flags & 0xC))
                        {
                            NAVIGATOR_SHIP_DATA * ts = e->m_shipData;
                            if (ts && ts->m_behaviorType != 7)
                            {
                                float dz = e->m_worldZ - cur->m_worldZ;
                                float dx = e->m_worldX - cur->m_worldX;
                                float dist = dz * dz + dx * dx;
                                if (((e->m_flags & 4) ||
                                     (ship->m_statusFlags & 0x10) == 0) &&
                                    m_ui.m_nearestTargetDist > dist)
                                {
                                    m_ui.m_nearestTargetDist = dist;
                                }
                                if (m_ui.m_nearestTargetDist < 220.0f &&
                                    m_world.m_targetScanTimer <= 0)
                                {
                                    UpdateModeText(1, (int)ts->m_nation);
                                    m_world.m_targetScanTimer = 700;
                                    m_ui.m_boardingSkill = 0;
                                    if (ship)
                                        m_ui.m_boardingSkill = ship->GetSkill(8);
                                    double v55 = (double)(m_ui.m_boardingSkill *
                                                          m_ui.m_boardingUpgradePerPoint);
                                    float low = (float)m_ui.m_boardingUpgradeMin;
                                    if (v55 < low)
                                        v55 = low;
                                    float high = (float)m_ui.m_boardingUpgradeMax;
                                    if (v55 > high)
                                        v55 = high;
                                    if (!m_map.m_abordageTriggered &&
                                        v55 * 0.0125 + cur->m_widthRadius +
                                        e->m_widthRadius + 0.14 > dist &&
                                        (e->m_flags & 4))
                                    {
                                        float v56 = (float)(cos(e->m_angle) * e->m_forwardScale);
                                        float v127 = (float)(sin(e->m_angle) * e->m_forwardScale);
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
                                            NAVIGATOR_SHIP_DATA * tship = e->m_shipData;
                                            m_ui.m_targetMode = 2;
                                            m_ui.m_selectedTargetShip = tship;
                                            if (tship && CanTarget(tship->m_entityId))
                                            {
                                                float v116 = (float)(ship->m_crewCount *
                                                    (ship->GetSkill(6) + 1));
                                                double v64 = (double)(tship->m_crewCount *
                                                    (tship->GetSkill(6) + 1)) * 1.2;
                                                if (tship->m_nation == 1)
                                                    v64 = v64 + v64;
                                                if (v64 >= v116)
                                                {
                                                    m_api->a46(17, 0, 2, aS_8,
                                                               strlen(aAbordageLoader) + 1,
                                                               aAbordageLoader_0);
                                                    m_api->a46(14, 3, 0, aLl_2,
                                                               ship->m_entityId,
                                                               tship->m_entityId);
                                                    m_map.m_abordageTriggered = 1;
                                                }
                                            }
                                        }
                                    }
                                    if (m_dispatch)
                                    {
                                        m_dispatch->a46(3005, 2, m_id,
                                                        g_str_100159E0, e->m_shipData);
                                    }
                                }
                            }
                        }
                    }
                }

                if (m_map.m_coordinator)
                {
                    if (m_map.m_coordinator->c13(11) & 4)
                    {
                        float vec[3];
                        m_map.m_coordinator->c15(3, vec);
                        float dz = vec[2] - cur->m_worldZ;
                        float dx = vec[0] - cur->m_worldX;
                        float dist = dz * dz + dx * dx;
                        if (dist * 0.033333335f < m_ui.m_nearestTargetDist)
                            m_ui.m_nearestTargetDist = dist * 0.033333335f;
                    }
                }
            }
            if (m_ui.m_nearestOtherDist < 220.0f || m_ui.m_nearestTargetDist < 220.0f)
                m_api->a46(12, 3, 0, 0);

            ship->m_statusFlags &= ~0x40u;
            NAV_ENTITY_OBJ * camEnt = m_api->a40((dword)m_map.m_currentId);
            if (camEnt && !m_ui.m_cameraActive)
            {
                float dz = m_ui.m_camZ - camEnt->m_screenZ;
                float dx = m_ui.m_camX - camEnt->m_screenX;
                if (dz * dz + dx * dx >= 48.0)
                {
                    if (m_ui.m_targetMode < 0 && m_ui.m_nearestTargetDist > 220.0f)
                        m_ui.m_targetMode = 0;
                }
                else
                {
                    m_ui.m_targetMode = 1;
                    ship->m_statusFlags |= 0x40u;
                }
            }
            else
            {
                if (m_ui.m_targetMode < 0 && m_ui.m_nearestTargetDist > 220.0f)
                    m_ui.m_targetMode = 0;
            }
        }
        else
        {
            if (m_ui.m_targetMode < 0 && m_ui.m_nearestTargetDist > 220.0f)
                m_ui.m_targetMode = 0;
        }

        int state = m_ui.m_targetMode;
        dword v84 = ship->m_statusFlags & 0xFFFFFFFAu;
        ship->m_statusFlags = v84;
        if (state == 0)
            ship->m_statusFlags = v84 | 1;
        else if (state == 1)
        {
            if (m_ui.m_nearestTargetDist > 220.0f && dword_10015148[0] != 1)
                ship->m_statusFlags = v84 | 1;
        }
        else if (state == 2)
        {
            ship->m_statusFlags = v84 | 4;
            ship->m_targetShip = m_ui.m_selectedTargetShip;
        }

        int v86 = (int)delta + m_world.m_targetsUpdateTimer;
        m_world.m_targetsUpdateTimer = v86;
        if (v86 >= 1500)
        {
            UpdateTargets(v86);
            m_world.m_targetsUpdateTimer = 0;
        }
        if (m_map.m_waypointCount)
        {
            NAV_POINT p0;
            NAV_POINT p1;
            NAV_POINT out;
            p0.x = (int)(m_map.m_waypoints[0].x1 / m_map.m_worldToMapScale);
            p0.y = (int)(m_map.m_waypoints[0].z1 / m_map.m_worldToMapScale);
            p1.x = (int)(m_map.m_waypoints[0].x2 / m_map.m_worldToMapScale);
            p1.y = (int)(m_map.m_waypoints[0].z2 / m_map.m_worldToMapScale);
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
                                          m_map.m_worldToMapScale;
                    m_map.m_routes[i].y = (float)m_map.m_path[i].y *
                                          m_map.m_worldToMapScale;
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

dword NAVIGATOR::f4(dword, dword b)
{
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

        if (!m_ui.m_interfaceActive)
        {
            if (m_ui.m_currentShip)
            {
                dword v10 = (dword)m_map.m_mapMode;
                if (v10 & 4)
                {
                    float barX = (v10 & 1) ? 138.0f : 5.0f;
                    float panelLeft = (float)m_ui.m_width - 128.0f - 5.5f;
                    float panelRight = panelLeft + 128.0f;
                    float barTop = barX + 14.0f;
                    BuildQuadColor(panelLeft, panelRight, barTop, barX,
                                   0.0f, 1.0f, 0.4140625f, 0.2109375f,
                                   m_map.m_verts);
                    m_service2->s12(&m_map.m_verts[0], (dword)m_map.m_gunsStatusTexture);
                    m_service2->s12(&m_map.m_verts[3], (dword)m_map.m_gunsStatusTexture);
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
                        m_service2->s12(&m_map.m_verts[0], (dword)m_map.m_gunsStatusTexture);
                        m_service2->s12(&m_map.m_verts[3], (dword)m_map.m_gunsStatusTexture);
                    }
                }
            }
            if (!m_ui.m_interfaceActive)
            {
                if (m_ui.m_currentShip)
                {
                    dword flags = (dword)m_map.m_mapMode;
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
                        m_service2->s12(&m_map.m_verts[0], (dword)m_map.m_gunsInfoTexture);
                        m_service2->s12(&m_map.m_verts[3], (dword)m_map.m_gunsInfoTexture);
                        const float xoff[3] = { 13.0f, 64.0f, 114.0f };
                        const float yoffText[3] = { 24.0f, 5.0f, 24.0f };
                        char buffer[256];
                        for (i = 0; i < 3; ++i)
                        {
                            m_api->a88((dword)m_map.m_font);
                            sprintf(buffer, aD_31,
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
            m_ui.m_ammoCannonballs = m_ui.m_currentShip->GetItemCount(aCannonballs);
            m_ui.m_ammoGrapes = m_ui.m_currentShip->GetItemCount(aGrapes);
            m_ui.m_ammoKnippels = m_ui.m_currentShip->GetItemCount(aKnippels);
            m_ui.m_ammoBombs = m_ui.m_currentShip->GetItemCount(aBombs);
        }
        float buttonX = 5.0f;
        if (!m_ui.m_interfaceActive)
        {
            if (m_ui.m_currentShip)
            {
                dword flags = m_ui.m_currentShip->m_statusFlags;
                if ((flags & 2) && (flags & 0x40))
                {
                    BuildQuadColor(5.0f, 69.0f, 55.0f, 5.0f,
                                   0.0062500001f, 1.0f,
                                   0.7875000238f, 0.0062500001f,
                                   m_map.m_verts);
                    dword tex = (dword)m_ui.m_cityButtonTexture;
                    m_service2->s12(&m_map.m_verts[0], tex);
                    m_service2->s12(&m_map.m_verts[3], tex);
                    buttonX = 74.0f;
                }
            }
        }
        if (!m_ui.m_interfaceActive)
        {
            if (m_ui.m_currentShip && (m_ui.m_currentShip->m_statusFlags & 4))
            {
                BuildQuadColor(buttonX, buttonX + 64.0f, 55.0f, 5.0f,
                               0.0062500001f, 1.0f,
                               0.7875000238f, 0.0062500001f,
                               m_map.m_verts);
                dword tex = (dword)m_ui.m_boardButtonTexture;
                m_service2->s12(&m_map.m_verts[0], tex);
                m_service2->s12(&m_map.m_verts[3], tex);
                buttonX += 69.0f;
            }
            if (!m_ui.m_interfaceActive)
            {
                if (m_ui.m_currentShip)
                {
                    dword flags = m_ui.m_currentShip->m_statusFlags;
                    if ((flags & 0x10) && (flags & 0x40))
                    {
                        BuildQuadColor(buttonX, buttonX + 64.0f, 55.0f, 5.0f,
                                       0.0062500001f, 1.0f,
                                       0.7875000238f, 0.0062500001f,
                                       m_map.m_verts);
                        dword tex = (dword)m_ui.m_assaultButtonTexture;
                        m_service2->s12(&m_map.m_verts[0], tex);
                        m_service2->s12(&m_map.m_verts[3], tex);
                    }
                }
            }
        }
        m_service2->s27(27, 0);
        m_service2->s27(23, 8);
        if (!m_ui.m_interfaceActive && (m_map.m_mapMode & 1))
        {
            if (m_map.m_showCompass)
            {
                int idx = m_map.m_currentIndex;
                if (idx >= 0)
                    UpdateCompassUV(m_map.m_targets[idx].id, m_map.m_verts,
                                    m_ui.m_zoom);
            }
            for (i = 0; i < 28; ++i)
                m_service2->s12(&m_map.m_compassA[i * 3],
                                (dword)m_map.m_compassFanTexture);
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
                                (dword)m_map.m_compassGearTextureA);
            for (i = 0; i < 4; ++i)
                m_service2->s27((dword)ids[i], (dword)modes[i]);
            m_service2->s27(15, 1);
            m_service2->s27(27, 0);
            int px = m_map.m_compassCenterX;
            int py = m_map.m_compassCenterY;
            BuildQuad((float)(px - 64), (float)(px + 64),
                      (float)(py + 64), (float)(py - 64),
                      m_map.m_verts);
            dword compassTex = (dword)m_map.m_compassGearTextureB;
            m_service2->s12(&m_map.m_verts[0], compassTex);
            m_service2->s12(&m_map.m_verts[3], compassTex);
            if (m_map.m_coordinator)
            {
                m_api->a88((dword)m_map.m_font);
                double heading = m_map.m_coordinator->GetValue(0);
                double speed = current ? (double)current->m_forwardScale * 33.0 : -1.0;
                sprintf(m_map.m_speedText, a1f, speed);
                sprintf(m_map.m_headingText, a1f_0, heading * 12.0);
                int w1 = (int)m_api->a93(m_map.m_speedText);
                int x1 = (int)((double)(m_map.m_compassCenterX - 46) -
                               (double)w1 * 0.5);
                int y1 = (int)((double)(m_map.m_compassCenterY + 49));
                m_api->a94((dword)x1, (dword)y1, m_map.m_speedText);
                int w2 = (int)m_api->a93(m_map.m_headingText);
                int x2 = (int)((double)(m_map.m_compassCenterX + 47) -
                               (double)w2 * 0.5);
                int y2 = (int)((double)(m_map.m_compassCenterY + 49));
                m_api->a94((dword)x2, (dword)y2, m_map.m_headingText);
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
    if (!m_ui.m_interfaceActive)
        return 0;
    int result = 1;
    switch (iMsg)
    {
    case 256:
        switch (g_keyTable->Find(0, wParam))
        {
        case 5:
            SelectAmmo(aCannonballs_1);
            break;
        case 6:
            SelectAmmo(aGrapes_0);
            break;
        case 7:
            SelectAmmo(aKnippels_0);
            break;
        case 8:
            SelectAmmo(aBombs_0);
            break;
        case 16:
            m_ui.m_zoomOutHeld = 1;
            break;
        case 17:
            m_ui.m_zoomInHeld = 1;
            break;
        case 18:
        {
            int v10 = m_map.m_mapMode + 1;
            m_map.m_mapMode = v10;
            if (v10 == 8)
                m_map.m_mapMode = 0;
            NAVIGATOR_SHIP_DATA * ship = m_ui.m_currentShip;
            dword v12 = ship->m_viewMode;
            v12 &= 0xFFFFFF00u;
            ship->m_viewMode = (dword)m_map.m_mapMode + v12;
            break;
        }
        case 21:
            m_ui.m_showLabels = 1;
            break;
        case 88:
            m_ui.m_filterEnemies ^= 1;
            break;
        default:
            return result;
        }
        break;
    case 257:
    {
        int v8 = (int)g_keyTable->Find(0, wParam) - 16;
        if (v8 == 0)
        {
            m_ui.m_zoomOutHeld = 0;
            return result;
        }
        int v9 = v8 - 1;
        if (v9 == 0)
        {
            m_ui.m_zoomInHeld = 0;
            return result;
        }
        if (v9 == 4)
        {
            m_ui.m_showLabels = 0;
            return result;
        }
        break;
    }
    case 522:
    {
        POINT point;
        GetCursorPos(&point);
        float v14 = (float)(short)((wParam >> 16) & 0xFFFF) * 0.0083333338f;
        v14 = v14 * 0.039999999f + m_ui.m_zoom;
        m_ui.m_zoom = v14;
        float v6 = 1.0f;
        if (m_world.m_worldScale != 0.0f)
            v6 = 0.3125f / m_world.m_worldScale;
        if (v14 > v6 * 2.2f)
            m_ui.m_zoom = v6 * 2.2f;
        float v7 = v6 * flt_10015084;
        if (v7 > m_ui.m_zoom)
        {
            m_ui.m_zoom = v7;
            return result;
        }
        break;
    }
    default:
        break;
    }
    return result;
}
