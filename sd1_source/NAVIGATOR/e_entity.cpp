#include <windows.h>
#include "face.h"
#include "engine_views.h"
#include <stdlib.h>
#include <string.h>
#include "NAVIGATOR.h"
#include "NAVIGATOR_data.h"
#include "ship_entity.h"

__declspec(dllexport) Entity *CreateEntity(char *)
{
    return new NAVIGATOR;
}

BOOL NAVIGATOR::Init(void *api)
{
    int i, j;
    char number[2];
    float left, right, dheight;
    float damageFraction;
    int value;
    float x, y;
    float quarter, heightStep, size, topDelta, leftUI;
    int record;
    RECT_F *zoomIn, *zoomOut;
    RECT_F *pos;
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_renderService = static_cast<SERVICE *>(m_api->GetService(m_api->GetLayerId(), 2));
    if (!m_renderService)
        return 0;
    m_api2d = static_cast<API2D *>(m_api->GetService(m_api->GetLayerId(), 1));
    if (!m_api2d)
        return 0;
    m_soundService = static_cast<SOUND_API *>(m_api->GetService(m_api->GetLayerId(), 3));
    if (!m_soundService)
        return 0;
    m_dispatch = (VAPI *)m_api->GetCoreInterface(-1);
    if (!m_dispatch)
        return 0;
    g_keyTable = (KEY_TABLE *)m_dispatch->Send_Message(MSG_CORE_GET_CONTROLS, 5, 0, 0);
    if (!g_keyTable)
    {
        return 0;
    }
    m_world.LoadAll();

    m_flags = 1;
    memset(m_value, 0, sizeof(m_value));
    memset(m_map.unk_7B5F0, 0, sizeof(m_map.unk_7B5F0));
    m_map.m_previousTargetId = 0;
    m_ui.m_showFriendlyNames = 0;
    m_world.m_targetScanTimer = 700;
    m_map.m_combatStarted = 0;
    m_ui.m_currentShip = 0;
    m_ui.m_selectedClass = -1;
    m_world.m_targetsUpdateTimer = 1500;
    m_ui.m_dragX = 0;
    m_ui.m_cameraDistance = 1000.0f;
    m_ui.m_dragY = 0;
    m_ui.m_hideInterface = 0;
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
    m_ui.m_targetMode = NAV_TARGET_MODE_NONE;
    m_world.m_islandEntityId = -1;
    m_world.m_auxEntityId = -1;
    m_map.m_skyEvent.m_state = -1;
    m_map.m_skyEvent.m_flags = 0;
    m_map.m_skyEvent.m_nationB = -1;
    m_map.m_skyEvent.m_nationA = -1;
    memset(m_map.m_skyEvent.m_shipSlots, 0xFF, sizeof(m_map.m_skyEvent.m_shipSlots));
    m_ui.m_compassAngle = 0.0f;
    m_map.m_viewportId = -1;
    m_ui.m_zoom = (g_minZoomScale + 2.2f) * 0.5f;
    m_map.m_mapActive = 0;
    m_api->SetWatcher(1, m_id, 0);
    m_map.m_mapMode = 7;
    m_map.m_coordinator = 0;
    {
        dword id = m_api->FindEntityByName("coordinator", "coordinator");
        if ((int)id >= 0)
            m_map.m_coordinator = (COORDINATOR *)m_api->GetEntity(id);
    }
    m_api->GetScreenSize(&m_ui.m_width);
    memset(&m_map.m_viewBase, 0, sizeof(m_map.m_viewBase));
    m_map.m_viewBase.right = 64.0f;
    m_map.m_viewBase.bottom = 64.0f;
    m_ui.m_uiScale = (float)m_ui.m_width * 0.0009765625f;
    srand(GetTickCount());
    m_map.m_scale = 256.0f / m_map.m_viewBase.right;
    memset(&m_map.m_viewVelX, 0, sizeof(NAV_QUAD_BASE));
    m_map.m_worldToMapScaleY = 0.0f;
    float viewVelY = m_map.m_viewBase.right * 5.0f;
    m_map.m_viewVelY = viewVelY * 0.01f;
    float viewVelZ = m_map.m_viewBase.bottom * 5.0f;
    m_map.m_viewVelZ = viewVelZ * 0.01f;
    m_api->SetEvent(1, m_id, ENGINE_EVENT_ENTITY_CREATED, 15, 4);
    m_api->SetEvent(1, m_id, ENGINE_EVENT_ENTITY_DELETED, 15, 4);
    m_api->SetEvent(1, m_id, ENGINE_EVENT_ENTITY_CREATED, 15, 8);
    m_api->SetEvent(1, m_id, ENGINE_EVENT_ENTITY_DELETED, 15, 8);

    m_map.m_targetCount = 0;
    for (i = 0; i < (int)(NAVIGATOR_TARGET_CAPACITY); ++i)
    {
        m_map.m_targets[i].m_eventFlags = 0;
        m_map.m_targets[i].id = 0;
        m_map.m_targets[i].m_highlightTimer = 0;
        memset(m_map.m_targets[i].name, 0, sizeof(m_map.m_targets[i].name));
    }
    for (i = 0; i < (int)sizeof(m_map.m_mapScratch); ++i)
        m_map.m_mapScratch[i] = 0;
    m_world.m_worldScale = 0.3125f;
    m_map.m_worldToMapScale = 0.3125f;
    m_ui.m_compassScale = 1.5f;
    m_map.m_gridWidth = NAVIGATOR_MAP_GRID_SIZE;
    m_map.m_gridHeight = NAVIGATOR_MAP_GRID_SIZE;
    {
        int count = (int)m_api->GetEntityCount();
        for (i = 0; i < count; ++i)
        {
            GAME_ENTITY *desc = (GAME_ENTITY *)m_api->GetEntityByIndex((dword)i);
            if (desc && (desc->m_categoryFlags & 0xC))
                AddTarget((int)desc->m_id);
        }
    }
    m_world.m_mapName[0] = 0;
    m_map.InitMap(&m_world.m_mapGrid[0][0], NAVIGATOR_MAP_GRID_SIZE, NAVIGATOR_MAP_GRID_SIZE);
    m_map.m_waypointCount = 0;
    m_map.m_classCount = 0;
    m_idf.Open("resource\\worlds\\nations.idf");
    m_map.m_classCount = m_idf.m_recordCount;
    if (m_map.m_classCount >= NAVIGATOR_CLASS_CAPACITY)
        m_map.m_classCount = NAVIGATOR_CLASS_CAPACITY;
    m_map.m_gunsStatusTexture = m_renderService->LoadTextureResource((dword) "toolbar\\guns_status.tf");
    m_map.m_gunsInfoTexture = m_renderService->LoadTextureResource((dword) "toolbar\\guns_info.tf");
    m_map.m_selectTexture = m_renderService->LoadTextureResource((dword) "toolbar\\selection2.tf");
    m_map.m_enemySelectTexture = m_renderService->LoadTextureResource((dword) "toolbar\\enemy_select.tf");
    m_map.m_objectLandTexture = m_renderService->LoadTextureResource((dword) "toolbar\\object_land.tf");
    for (i = 0; i < m_map.m_classCount; ++i)
    {
        const char *music = m_idf.FindField(i, "music");
        if (music)
            strcpy(m_world.m_musicNames[i], music);
        const char *color = m_idf.FindField(i, "color");
        if (color)
            m_map.m_classTextures[i] = m_renderService->LoadTextureResource((dword)color);
        else
            m_map.m_classTextures[i] = m_renderService->LoadTextureResource((dword) "toolbar\\checker.tf");
    }
    m_idf.Close();

    m_ui.m_boardingUpgradePerPoint = 5;
    m_ui.m_boardingUpgradeMin = 5;
    m_ui.m_boardingUpgradeMax = 30;
    if (m_idf.Open("resource\\worlds\\skills.idf"))
    {
        record = m_idf.FindKey("hooking");
        if (record >= 0)
        {
            const char *fieldValue = m_idf.FindField(record, "upgrade_per_point");
            if (fieldValue)
                sscanf(fieldValue, "%d", &m_ui.m_boardingUpgradePerPoint);
            fieldValue = m_idf.FindField(record, "min_value");
            if (fieldValue)
                sscanf(fieldValue, "%d", &m_ui.m_boardingUpgradeMin);
            fieldValue = m_idf.FindField(record, "max_value");
            if (fieldValue)
                sscanf(fieldValue, "%d", &m_ui.m_boardingUpgradeMax);
        }
        m_idf.Close();
    }
    for (i = 0; i < (int)(NAVIGATOR_PANEL_BAR_COUNT); ++i)
    {
        float x = (float)m_ui.m_width * (float)i * 0.25f;
        m_map.m_panelBars[i].m_rect.left = x;
        m_map.m_panelBars[i].m_rect.right = (float)m_ui.m_width * 0.25f + x;
        m_map.m_panelBars[i].m_rect.bottom = (float)m_ui.m_height;
        float step = (float)m_ui.m_height * 17.0f;
        m_map.m_panelBars[i].m_rect.top = (float)m_ui.m_height - step * 0.01f;
        m_map.m_panelBars[i].m_u0 = 0.0f;
        m_map.m_panelBars[i].m_v0 = 1.0f;
        m_map.m_panelBars[i].m_v1 = 0.0f;
        m_map.m_panelBars[i].m_u1 = 1.0f;
    }
    m_map.m_compassGearTextureA = m_renderService->LoadTextureResource((dword) "toolbar\\compas-new.tf");
    m_map.m_compassGearTextureB = m_renderService->LoadTextureResource((dword) "toolbar\\obrooch4.tf");
    m_map.m_compassRadius = 63.0f;
    for (i = 0; i < NAVIGATOR_COMPASS_TRIANGLE_COUNT; ++i)
    {
        float angle = (float)i * 0.22439948f;
        for (j = 0; j < 3; ++j)
        {
            m_map.m_compassA[i * 3 + j].color = 0x00FFFFFF;
            m_map.m_compassA[i * 3 + j].color2 = 0xFF000000;
            m_map.m_compassA[i * 3 + j].rhw = 0.5f;
            m_map.m_compassA[i * 3 + j].z = 0.99998999f;
        }
        m_map.m_compassA[i * 3 + 0].x = 0.0f;
        m_map.m_compassA[i * 3 + 0].y = 0.0f;
        m_map.m_compassA[i * 3 + 0].u = 0.0f;
        m_map.m_compassA[i * 3 + 0].v = 0.0f;
        float cosAngle = (float)cos(angle);
        m_map.m_compassA[i * 3 + 1].x = cosAngle * 63.0f;
        float sinAngle = (float)sin(angle);
        m_map.m_compassA[i * 3 + 1].y = sinAngle * 63.0f;
        m_map.m_compassA[i * 3 + 1].u = cosAngle * 0.5f;
        m_map.m_compassA[i * 3 + 1].v = sinAngle * 0.5f;
        float nextAngle = angle + 0.22439948f;
        float cosNext = (float)cos(nextAngle);
        m_map.m_compassA[i * 3 + 2].x = cosNext * 63.0f;
        float sinNext = (float)sin(nextAngle);
        m_map.m_compassA[i * 3 + 2].y = sinNext * 63.0f;
        m_map.m_compassA[i * 3 + 2].u = cosNext * 0.5f;
        m_map.m_compassA[i * 3 + 2].v = sinNext * 0.5f;
    }
    g_babaTopTexture = (int)m_renderService->LoadTextureResource((dword) "toolbar\\baba.tf");
    g_babaBottomTexture = (int)m_renderService->LoadTextureResource((dword) "toolbar\\baba_niz.tf");
    m_map.m_windTexture = m_renderService->LoadTextureResource((dword) "toolbar\\wind.tf");
    {
        const float us[NAVIGATOR_COMPASS_CORNER_COUNT] = {0.0f, 1.0f, 1.0f, 0.0f};
        const float vs[NAVIGATOR_COMPASS_CORNER_COUNT] = {0.0f, 0.0f, 1.0f, 1.0f};
        for (i = 0; i < (int)(NAVIGATOR_COMPASS_CORNER_COUNT); ++i)
        {
            m_map.m_compassVerts[i].u = us[i];
            m_map.m_compassVerts[i].v = vs[i];
            m_map.m_compassVerts[i].color = 0x00FFFFFF;
            m_map.m_compassVerts[i].color2 = 0xFF000000;
            m_map.m_compassVerts[i].rhw = 0.5f;
            m_map.m_compassVerts[i].z = 0.99998999f;
        }
    }
    m_map.m_compassCenterX = (int)((float)m_ui.m_width - 64.0f - 5.0f);
    m_map.m_compassCenterY = 69;
    for (i = 0; i < NAVIGATOR_COMPASS_VERTEX_COUNT; ++i)
    {
        D3D_TLVERTEX *vertex = &m_map.m_compassA[i];
        vertex->x += (float)m_map.m_compassCenterX;
        vertex->y += (float)m_map.m_compassCenterY;
        vertex->u += 0.5f;
        vertex->v += 0.5f;
        m_map.m_compassSrc[i] = *vertex;
        m_map.m_compassB[i] = *vertex;
    }
    m_idf.Open("resource\\worlds\\toolbar.idf");
    {
        record = m_idf.FindKey("damage_panel");
        m_idf.FindField(record, "empty");
        m_idf.FindField(record, "full");
        const char *text = m_idf.FindField(record, "left");
        if (text)
            m_idf.NavParseFloat(&left, text);
        text = m_idf.FindField(record, "right");
        if (text)
            m_idf.NavParseFloat(&right, text);
        text = m_idf.FindField(record, "center");
        if (text)
            sscanf(text, "%d,%d", &m_map.m_damagePanelCenterX, &m_map.m_damagePanelCenterY);
        quarter = (float)m_ui.m_width * 0.25f;
        heightStep = (float)m_ui.m_height * 17.0f;
        heightStep = heightStep * 0.01f;
        text = m_idf.FindField(record, "dheight");
        if (text)
            m_idf.NavParseFloat(&dheight, text);
        float leftPix = quarter * left;
        float rightPix = quarter * right;
        for (i = 0; i < (int)(NAVIGATOR_DAMAGE_LEVEL_COUNT); ++i)
        {
            m_map.m_damageLayout.m_levels[i].m_left = leftPix;
            m_map.m_damageLayout.m_levels[i].m_alphaLeft = left;
            m_map.m_damageLayout.m_levels[i].m_right = rightPix;
            m_map.m_damageLayout.m_levels[i].m_alphaRight = right;
        }
        text = m_idf.FindField(record, "d1");
        if (text)
            m_idf.NavParseFloat(&damageFraction, text);
        float damageBottom0 = (float)m_ui.m_height - damageFraction * heightStep;
        m_map.m_damageLayout.m_levels[0].m_bottom = damageBottom0;
        float uvRight = (float)(1.0 - damageFraction);
        m_map.m_damageLayout.m_levels[0].m_uvRight = uvRight;
        m_map.m_damageLayout.m_levels[0].m_top = dheight * heightStep + damageBottom0;
        m_map.m_damageLayout.m_levels[0].m_uvLeft = uvRight + dheight;

        text = m_idf.FindField(record, "d2");
        if (text)
            m_idf.NavParseFloat(&damageFraction, text);
        float damageBottom1 = (float)m_ui.m_height - damageFraction * heightStep;
        m_map.m_damageLayout.m_levels[1].m_bottom = damageBottom1;
        uvRight = (float)(1.0 - damageFraction);
        m_map.m_damageLayout.m_levels[1].m_uvRight = uvRight;
        m_map.m_damageLayout.m_levels[1].m_top = dheight * heightStep + damageBottom1;
        m_map.m_damageLayout.m_levels[1].m_uvLeft = uvRight + dheight;

        text = m_idf.FindField(record, "d3");
        if (text)
            m_idf.NavParseFloat(&damageFraction, text);
        float damageBottom2 = (float)m_ui.m_height - damageFraction * heightStep;
        m_map.m_damageLayout.m_levels[2].m_bottom = damageBottom2;
        uvRight = (float)(1.0 - damageFraction);
        m_map.m_damageLayout.m_levels[2].m_uvRight = uvRight;
        m_map.m_damageLayout.m_levels[2].m_top = dheight * heightStep + damageBottom2;
        m_map.m_damageLayout.m_levels[2].m_uvLeft = uvRight + dheight;
    }
    m_map.m_whiteTexture = m_renderService->LoadTextureResource((dword) "toolbar\\white-zapolnenie.tf");
    {
        record = m_idf.FindKey("cannon_side");
        const char *text = m_idf.FindField(record, "coordinates");
        if (text)
            sscanf(text, "%f,%f,%f,%f,%f,%f", &m_map.m_cannonSideX0, &m_map.m_cannonSideY0, &m_map.m_cannonSideX1,
                   &m_map.m_cannonSideY1, &m_map.m_cannonSideX2, &m_map.m_mapScaleFactor);
    }
    {
        record = m_idf.FindKey("special_for_orzel");
        const char *text = m_idf.FindField(record, "min_distance_to_enemy");
        if (text)
            sscanf(text, "%f", &g_minDistanceToEnemy);
        text = m_idf.FindField(record, "distance_between_ships");
        if (text)
            sscanf(text, "%f", &g_distanceBetweenShips);
    }
    {
        char names[NAVIGATOR_CHARGE_NAME_COUNT][NAVIGATOR_CHARGE_NAME_CAPACITY] = {"left_charge", "back_charge",
                                                                                   "right_charge"};
        record = m_idf.FindKey("charge_indicator");
        float *chargeRight = &m_map.m_chargeIndicator[0].right;
        char (*name)[256] = names;
        for (i = 0; i < NAVIGATOR_CHARGE_NAME_COUNT; ++i)
        {
            RECT_F *rect = CONTAINING_RECORD(chargeRight + i * NAVIGATOR_RECT_COMPONENT_COUNT, RECT_F, right);
            const char *text = m_idf.FindField(record, *name);
            if (text)
                sscanf(text, "%f,%f,%f,%f", &rect->left, &rect->top, &rect->right, &rect->bottom);
            ++name;
        }
    }
    memset(m_map.m_ammoText, 0, sizeof(m_map.m_ammoText) + sizeof(m_map.m_chargeText));
    {
        record = m_idf.FindKey("our_ship");
        const char *text = m_idf.FindField(record, "txt1");
        if (text)
            strcpy(m_map.m_ammoText, text);
        text = m_idf.FindField(record, "txt2");
        if (text)
            strcpy(m_map.m_chargeText, text);
    }
    m_map.m_selectedAmmo = -1;
    {
        record = m_idf.FindKey("charges");
        for (i = 0; i < (int)(NAVIGATOR_CHARGE_BAR_COUNT); ++i)
        {
            m_map.m_chargeBars[i].m_rect = m_map.m_panelBars[1].m_rect;
            m_map.m_chargeBars[i].m_rect.top =
                (float)m_ui.m_height - (m_map.m_panelBars[1].m_rect.bottom - m_map.m_panelBars[1].m_rect.top) * 0.5f;
            m_map.m_chargeBars[i].m_uv = m_map.m_panelBars[1].m_uv;
        }
        for (i = 0; i < NAVIGATOR_CHARGE_BAR_COUNT; ++i)
        {
            wsprintfA(number, "%d", i + 1);
            const char *text = m_idf.FindField(record, number);
            if (text)
            {
                const char *rest = m_idf.NavParseInt(&value, text);
                float chargeU = (float)value * 0.00390625f;
                m_map.m_chargeBars[i].m_rect.left =
                    chargeU * ((float)m_ui.m_width * 0.25f) + m_map.m_panelBars[1].m_rect.left;
                m_map.m_chargeBars[i].m_u0 = chargeU;
                m_idf.NavParseInt(&value, rest);
                float chargeV = (float)value * 0.00390625f;
                m_map.m_chargeBars[i].m_rect.right =
                    chargeV * ((float)m_ui.m_width * 0.25f) + m_map.m_panelBars[1].m_rect.left;
                m_map.m_chargeBars[i].m_v0 = chargeV;
            }
        }
    }
    m_ui.m_scrollTop = -1;
    m_ui.m_scrollBottom = -1;
    {
        record = m_idf.FindKey("command");
        m_idf.FindField(record, "our_pas");
        m_idf.FindField(record, "our_act");
        m_idf.FindField(record, "party_pas");
        m_idf.FindField(record, "party_act");
        const char *lineHeightText = m_idf.FindField(record, "line_height");
        m_idf.NavParseInt(&m_ui.m_commandLineHeight, lineHeightText);
        m_ui.m_commandState = 0;
        m_ui.m_commandUVLeft = 1.0f;
        m_ui.m_commandUVTop = 1.0f;
        m_ui.m_commandUVRight = 0;
        m_ui.m_commandRect = m_map.m_panelBars[0].m_rect;
        const char *text = m_idf.FindField(record, "left");
        if (text)
            m_idf.NavParseFloat(&leftUI, text);
        text = m_idf.FindField(record, "top_delta");
        if (text)
            m_idf.NavParseFloat(&topDelta, text);
        float leftPix = (float)m_ui.m_width * leftUI;
        m_ui.m_scrollTop = 1;
        m_ui.m_commandRect.left = leftPix;
        float rightWidth = (float)m_ui.m_width * 128.0f;
        m_ui.m_commandRect.right = rightWidth * 0.0009765625f + leftPix;
        for (i = 0; i < (int)(NAVIGATOR_UI_ROW_COUNT); ++i)
        {
            m_ui.m_rows[i].m_u0 = 0.0f;
            m_ui.m_rows[i].m_v0 = 1.0f;
            m_ui.m_rows[i].m_v0Next =
                (((float)m_ui.m_commandLineHeight - 0.28999999f) * (float)i + topDelta) * 0.0078125f;
            m_ui.m_rows[i].m_v1 =
                (((float)m_ui.m_commandLineHeight - 0.28999999f) * (float)(i + 1) + topDelta) * 0.0078125f;
            m_ui.m_rows[i].m_rect.left = m_ui.m_commandRect.left;
            m_ui.m_rows[i].m_rect.right = m_ui.m_commandRect.right;
            m_ui.m_rows[i].m_rect.top = ((float)m_ui.m_commandLineHeight * (float)i + topDelta) * m_ui.m_uiScale
                                        + m_map.m_panelBars[0].m_rect.top;
            m_ui.m_rows[i].m_rect.bottom =
                ((float)m_ui.m_commandLineHeight * (float)(i + 1) + topDelta) * m_ui.m_uiScale
                + m_map.m_panelBars[0].m_rect.top;
        }
    }
    {
        record = m_idf.FindKey("main_button");
        const char *text = m_idf.FindField(record, "map");
        if (text)
            m_ui.m_mapButtonTexture = m_renderService->LoadTextureResource((dword)text);
        text = m_idf.FindField(record, "gorod");
        if (text)
            m_ui.m_cityButtonTexture = m_renderService->LoadTextureResource((dword)text);
        text = m_idf.FindField(record, "board");
        if (text)
            m_ui.m_boardButtonTexture = m_renderService->LoadTextureResource((dword)text);
        m_ui.m_assaultButtonTexture = m_renderService->LoadTextureResource((dword) "icons\\assault_a.tf");
        m_ui.m_mainButtonU0 = 0.0f;
        m_ui.m_mainButtonU1 = 1.0f;
        m_ui.m_mainButtonV1 = 0.0f;
        m_ui.m_mainButtonV0 = 1.0f;
        const char *fieldValue = m_idf.FindField(record, "left");
        if (fieldValue)
            m_idf.NavParseFloat(&leftUI, fieldValue);
        m_ui.m_mainButtonRect = m_map.m_panelBars[0].m_rect;
        m_ui.m_mainButtonRect.left = (float)m_ui.m_width * leftUI;
        fieldValue = m_idf.FindField(record, "right");
        if (fieldValue)
            m_idf.NavParseFloat(&leftUI, fieldValue);
        m_ui.m_mainButtonRect.right = (float)m_ui.m_width * leftUI;
    }
    {
        zoomIn = &m_ui.m_zoomIn;
        zoomOut = &m_ui.m_zoomOut;
        memset(zoomIn, 0, sizeof(*zoomIn));
        memset(zoomOut, 0, sizeof(*zoomOut));
        record = m_idf.FindKey("zoom");
        const char *fieldValue = m_idf.FindField(record, "size");
        if (fieldValue)
            m_idf.NavParseFloat(&size, fieldValue);
        float sizePix = (float)m_ui.m_width * size;
        m_ui.m_zoomIn.right = sizePix;
        m_ui.m_zoomIn.bottom = sizePix;
        m_ui.m_zoomOut.right = sizePix;
        m_ui.m_zoomOut.bottom = sizePix;
        fieldValue = m_idf.FindField(record, "zoom_in");
        if (fieldValue)
        {
            const char *rest = m_idf.NavParseFloat(&x, fieldValue);
            if (rest)
                m_idf.NavParseFloat(&y, rest);
        }
        float yin = (float)m_ui.m_height * y;
        float xin = (float)m_ui.m_width * x;
        zoomIn->left += xin;
        zoomIn->right += xin;
        zoomIn->top += yin;
        zoomIn->bottom += yin;
        fieldValue = m_idf.FindField(record, "zoom_out");
        if (fieldValue)
        {
            const char *rest = m_idf.NavParseFloat(&x, fieldValue);
            if (rest)
                m_idf.NavParseFloat(&y, rest);
        }
        float yo = (float)m_ui.m_height * y;
        float xo = (float)m_ui.m_width * x;
        zoomOut->left += xo;
        zoomOut->right += xo;
        zoomOut->top += yo;
        zoomOut->bottom += yo;
    }
    {
        record = m_idf.FindKey("charges_quant");
        pos = &m_ui.m_chargePos;
        memset(pos, 0, sizeof(*pos));
        const char *fieldValue = m_idf.FindField(record, "pos");
        if (fieldValue)
        {
            const char *rest = m_idf.NavParseFloat(&x, fieldValue);
            if (rest)
                m_idf.NavParseFloat(&y, rest);
        }
        float yp = (float)m_ui.m_height * y;
        float xp = (float)m_ui.m_width * x;
        pos->left += xp;
        pos->right += xp;
        pos->top += yp;
        pos->bottom += yp;
    }
    m_idf.Close();

    m_map.m_cameraEntityId = -1;
    m_map.m_cameraViewId = (int)m_api->FindEntityByName("camera", 0);
    m_map.m_cameraMode = 0;
    m_map.m_cameraSubMode = 0;
    m_map.m_currentId = -1;
    m_map.m_currentIndex = -1;
    m_map.m_showCompass = 1;
    m_map.m_trackTargets = 1;
    m_map.m_trackedTargetId = -1;
    wsprintfA(m_map.m_speedText, "unknown");
    m_map.m_font = m_api->LoadFontPage("arial", 8, 0);
    memset(&m_ui.m_camX, 0, sizeof(m_ui.m_camPos));
    return 1;
}

long NAVIGATOR::Execute(dword delta)
{
    int i, k;

    if (!m_ui.m_currentShip && m_dispatch)
    {
        m_ui.m_currentShip = (PLAYER *)m_dispatch->Send_Message(MSG_CORE_GET_PLAYER, 5, 0, 0);
    }
    if (m_ui.m_currentShip)
    {
        dword viewMode = m_ui.m_currentShip->m_shipSkills.m_viewState;
        dword entityId = m_ui.m_currentShip->m_profile.m_nodeHandle;
        int currentId = m_map.m_currentId;
        m_map.m_mapMode = ByteToInt(viewMode);
        if (entityId != (dword)currentId)
            m_map.m_currentId = (int)entityId;

        for (i = 0; i < m_map.m_targetCount; ++i)
        {
            if (m_map.m_targets[i].id != m_map.m_currentId)
            {
                m_map.m_targets[i].m_alpha -= (float)delta * 0.00035714285f;
                if (m_map.m_targets[i].m_alpha < 0.0f)
                    m_map.m_targets[i].m_alpha = 0.0f;
            }
        }

        for (i = 0; i < m_map.m_targetCount; ++i)
        {
            SHIP *ship = (SHIP *)m_api->GetEntity((dword)m_map.m_targets[i].id);
            if (ship)
            {
                dword flags = ship->m_categoryFlags;
                if ((flags & 4) && (flags & 9) == 0)
                {
                    PLAYER *ts = ((PLAYER *)ship->m_owner);
                    if (ts)
                    {
                        if (((byte)ts->m_state & 2) == 0)
                        {
                            if (ts->m_profile.m_isPlayer != PLAYER_KIND_HUMAN
                                || (m_map.m_targets[i].m_eventFlags & 1) != 0)
                            {
                                if (m_ui.m_nearestTargetDist > 220.0f)
                                {
                                    if ((m_map.m_targets[i].m_eventFlags & 1) == 0)
                                    {
                                        m_map.m_targets[i].m_eventFlags |= 1;
                                        UpdateModeText(NAV_MODE_TEXT_WIN, 0);
                                    }
                                }
                            }
                            else
                            {
                                m_soundService->ControlMusic(500);
                            }
                        }
                        if (m_dispatch)
                        {
                            if (((byte)ts->m_state & 2) == 0)
                            {
                                if ((m_map.m_targets[i].m_eventFlags & 2) == 0)
                                {
                                    m_map.m_targets[i].m_eventFlags |= 2;
                                    if (m_ui.m_currentShip->m_pointers.m_pMarqueStates
                                        && ts->m_profile.m_nation != NATION_PIRATE)
                                    {
                                        int found = 0;
                                        for (k = 0; k < (int)(PLAYER_CHILD_CAPACITY); ++k)
                                        {
                                            if (ts->m_pointers.m_flagship == m_ui.m_currentShip->m_children[k])
                                            {
                                                found = 1;
                                                break;
                                            }
                                        }
                                        if (ts->m_pointers.m_flagship == m_ui.m_currentShip || found)
                                            m_ui.m_currentShip->m_pointers.m_pMarqueStates[ts->m_profile.m_nation] = 2;
                                    }
                                    if (ts->m_profile.m_isPlayer != PLAYER_KIND_AI)
                                        m_dispatch->Send_Message(MSG_ENGINE_EVENT, 5, 0, "ll",
                                                                 ENGINE_EVENT_PLAYER_SHIP_DESTROYED, ts);
                                }
                            }
                        }
                        if (((byte)ts->m_state & 1) == 0)
                        {
                            m_api->ExecuteChain(ts->m_profile.m_nodeHandle);
                            m_api->DeleteEntity(ts->m_profile.m_nodeHandle);
                        }
                    }
                }
            }
        }

        m_world.m_targetScanTimer -= (int)delta;
        int currentIndex = 0;
        while (currentIndex < m_map.m_targetCount && m_map.m_targets[currentIndex].id != m_map.m_currentId)
            ++currentIndex;
        if (currentIndex == m_map.m_targetCount)
            currentIndex = -1;
        m_map.m_currentIndex = currentIndex;
        if (m_map.m_fortId < 0)
            m_map.m_fortId = (int)m_api->FindEntityByName("fort", 0);
        if (m_map.m_fortCannonId < 0)
        {
            int id = (int)m_api->FindEntityByName("fort_cannon", 0);
            m_map.m_fortCannonId = id;
            if (CanTarget(id))
                m_ui.m_currentShip->m_pointers.m_stateFlags |= 0x20;
        }
        int fortTimer = m_map.m_fortEventTimer - (int)delta;
        m_map.m_fortEventTimer = fortTimer;
        if (fortTimer < 0 && m_map.m_fortCannonId > 0)
        {
            dword fortEventResult = (dword)m_api->Send_Message(MSG_FORT_CANNON_CHECK_ALLY, (dword)m_map.m_fortCannonId,
                                                               (dword)m_map.m_currentId, 0);
            m_map.m_fortEventState = (int)fortEventResult;
            SHIP *fortEnt = (SHIP *)m_api->GetEntity((dword)m_map.m_fortCannonId);
            if (!fortEnt)
            {
                m_map.m_fortEventState = 1;
            }
            else if ((PLAYER *)fortEnt->m_owner)
            {
                int nationIndex = ((PLAYER *)fortEnt->m_owner)->m_profile.m_nation;
                if (nationIndex < 0)
                {
                    m_map.m_fortEventState = 1;
                }
                else if (m_ui.m_currentShip->m_pointers.m_pMarqueStates
                         && m_ui.m_currentShip->m_pointers.m_pMarqueStates[nationIndex] != MARQUE_HOSTILE)
                {
                    m_map.m_fortEventState = 1;
                }
            }
            m_map.m_fortEventTimer = 1500;
        }
        if (m_map.m_fortCannonId < 0)
            m_map.m_fortEventState = 1;

        if (m_ui.m_zoomInHeld)
        {
            float newZoom = m_ui.m_zoom + (float)delta * 0.00040000002f;
            m_ui.m_zoom = newZoom;
            float base = 1.0f;
            if (m_world.m_worldScale != 0.0f)
                base = 0.3125f / m_world.m_worldScale;
            if (m_ui.m_zoom > base * 2.2f)
                m_ui.m_zoom = base * 2.2f;
            float low = base * g_minZoomScale;
            if (low > m_ui.m_zoom)
                m_ui.m_zoom = low;
        }
        if (m_ui.m_zoomOutHeld)
        {
            float newZoom = m_ui.m_zoom - (float)delta * 0.00040000002f;
            m_ui.m_zoom = newZoom;
            float base = 1.0f;
            if (m_world.m_worldScale != 0.0f)
                base = 0.3125f / m_world.m_worldScale;
            if (m_ui.m_zoom > base * 2.2f)
                m_ui.m_zoom = base * 2.2f;
            float low = base * g_minZoomScale;
            if (low > m_ui.m_zoom)
                m_ui.m_zoom = low;
        }
        for (i = 0; i < m_map.m_targetCount; ++i)
        {
            if (m_map.m_targets[i].m_cooldownTimer > 0)
            {
                m_map.m_targets[i].m_cooldownTimer -= (int)delta;
                if (m_map.m_targets[i].m_cooldownTimer < 0)
                    m_map.m_targets[i].m_cooldownTimer = 0;
            }
        }

        if (m_world.m_targetScanTimer <= 0 && m_map.m_currentId > 0)
        {
            m_ui.m_nearestTargetDist = 10000.0f;
            m_ui.m_nearestOtherDist = 10000.0f;
            m_ui.m_targetMode = NAV_TARGET_MODE_SCAN;
            m_ui.m_selectedTargetShip = 0;
            SHIP *cur = (SHIP *)m_api->GetEntity((dword)m_map.m_currentId);
            if (cur)
            {
                CVECTOR forward;
                forward.x = (float)(cos(cur->m_value[4]) * cur->m_state.m_speed.z);
                forward.z = (float)(sin(cur->m_value[4]) * cur->m_state.m_speed.z);
                float vec[3];
                for (i = 0; i < m_map.m_targetCount; ++i)
                {
                    if (!CanTarget(m_map.m_targets[i].id) || m_map.m_targets[i].id == m_map.m_currentId)
                    {
                        if (m_map.m_targets[i].id != m_map.m_currentId)
                        {
                            SHIP *ship = (SHIP *)m_api->GetEntity((dword)m_map.m_targets[i].id);
                            if (ship && (ship->m_categoryFlags & 0xC))
                            {
                                for (k = 0; k < (int)(PLAYER_CHILD_CAPACITY); ++k)
                                {
                                    if (m_ui.m_currentShip->m_children[k] == ((PLAYER *)ship->m_owner))
                                        break;
                                }
                                if (k == PLAYER_CHILD_CAPACITY)
                                {
                                    float dx = ship->m_value[0] - cur->m_value[0];
                                    float dz = ship->m_value[2] - cur->m_value[2];
                                    float dist = dz * dz + dx * dx;
                                    if (dist < m_ui.m_nearestOtherDist)
                                        m_ui.m_nearestOtherDist = dist;
                                }
                            }
                        }
                    }
                    else
                    {
                        SHIP *ship = (SHIP *)m_api->GetEntity((dword)m_map.m_targets[i].id);
                        if (ship && (ship->m_categoryFlags & 0xC))
                        {
                            PLAYER *ts = ((PLAYER *)ship->m_owner);
                            if (ts && ts->m_ship.m_shipClass != SHIP_CLASS_BOAT)
                            {
                                float dx = ship->m_value[0] - cur->m_value[0];
                                float dz = ship->m_value[2] - cur->m_value[2];
                                float dist = dz * dz + dx * dx;
                                if (((ship->m_categoryFlags & 4)
                                     || (m_ui.m_currentShip->m_pointers.m_stateFlags & 0x10) == 0)
                                    && m_ui.m_nearestTargetDist > dist)
                                {
                                    m_ui.m_nearestTargetDist = dist;
                                }
                                if (m_ui.m_nearestTargetDist < 220.0f && m_world.m_targetScanTimer <= 0)
                                {
                                    UpdateModeText(NAV_MODE_TEXT_MUSIC, (int)ts->m_profile.m_nation);
                                    m_world.m_targetScanTimer = 700;
                                }
                                m_ui.m_boardingSkill = 0;
                                if (m_ui.m_currentShip)
                                    m_ui.m_boardingSkill = m_ui.m_currentShip->GetSkill(8);
                                float boardingValue = (float)(m_ui.m_boardingSkill * m_ui.m_boardingUpgradePerPoint);
                                float low = (float)m_ui.m_boardingUpgradeMin;
                                if (boardingValue < low)
                                    boardingValue = low;
                                float high = (float)m_ui.m_boardingUpgradeMax;
                                if (boardingValue > high)
                                    boardingValue = high;
                                if (!m_map.m_abordageTriggered
                                    && boardingValue * 0.0125f + cur->m_boundsB.x + ship->m_boundsB.x + 0.14f > dist
                                    && (ship->m_categoryFlags & 4))
                                {
                                    CVECTOR targetForward;
                                    targetForward.x = (float)(cos(ship->m_value[4]) * ship->m_state.m_speed.z);
                                    targetForward.z = (float)(sin(ship->m_value[4]) * ship->m_state.m_speed.z);
                                    float diffX = forward.x - targetForward.x;
                                    float diffZ = forward.z - targetForward.z;
                                    float targetLen = (float)sqrt(targetForward.x * targetForward.x
                                                                  + targetForward.z * targetForward.z);
                                    CVECTOR targetDir;
                                    targetDir.x = targetForward.x / targetLen;
                                    targetDir.y = 0.0f / targetLen;
                                    targetDir.z = targetForward.z / targetLen;
                                    float length = (float)sqrt(forward.x * forward.x + forward.z * forward.z);
                                    vec[0] = forward.x / length;
                                    vec[1] = 0.0f / length;
                                    vec[2] = forward.z / length;
                                    if (diffX * diffX + diffZ * diffZ < 0.039999999f
                                        && fabs(vec[0] * targetDir.x + vec[1] * targetDir.y + vec[2] * targetDir.z)
                                               > 0.82f)
                                    {
                                        m_ui.m_targetMode = NAV_TARGET_MODE_BOARDING;
                                        m_ui.m_selectedTargetShip = ((PLAYER *)ship->m_owner);
                                        if (m_ui.m_selectedTargetShip
                                            && CanTarget(m_ui.m_selectedTargetShip->m_profile.m_nodeHandle))
                                        {
                                            float ourCrewPower = (float)(m_ui.m_currentShip->m_ship.m_crewCur
                                                                         * (m_ui.m_currentShip->GetSkill(6) + 1));
                                            float enemyCrewPower =
                                                (float)(m_ui.m_selectedTargetShip->m_ship.m_crewCur
                                                        * (m_ui.m_selectedTargetShip->GetSkill(6) + 1))
                                                * 1.2f;
                                            if (m_ui.m_selectedTargetShip->m_profile.m_nation == NATION_PIRATE)
                                                enemyCrewPower = enemyCrewPower + enemyCrewPower;
                                            if (enemyCrewPower >= ourCrewPower)
                                            {
                                                m_api->Send_Message(MSG_ENGINE_SET_EXCLUSIVE_ENTITY, 0, 2, "s",
                                                                    strlen("abordage_loader") + 1, "abordage_loader");
                                                m_api->Send_Message(MSG_ENGINE_SET_DATA, 3, 0, "ll",
                                                                    m_ui.m_currentShip->m_profile.m_nodeHandle,
                                                                    m_ui.m_selectedTargetShip->m_profile.m_nodeHandle);
                                                m_map.m_abordageTriggered = 1;
                                            }
                                        }
                                    }
                                    if (m_dispatch)
                                    {
                                        m_dispatch->Send_Message(MSG_ENGINE_SET_PLAYER_CONTEXT, 2, m_id, "l",
                                                                 ((PLAYER *)ship->m_owner));
                                    }
                                }
                            }
                        }
                    }
                }

                if (m_map.m_coordinator)
                {
                    if (m_map.m_coordinator->GetInt(11) & 4)
                    {
                        m_map.m_coordinator->GetVec3(3, (CVECTOR *)vec);
                        float dx = vec[0] - cur->m_value[0];
                        float dz = vec[2] - cur->m_value[2];
                        float dist = dz * dz + dx * dx;
                        if (dist * 0.033333335f < m_ui.m_nearestTargetDist)
                            m_ui.m_nearestTargetDist = dist * 0.033333335f;
                    }
                }
            }
            if (m_ui.m_nearestOtherDist < 220.0f || m_ui.m_nearestTargetDist < 220.0f)
                m_api->Send_Message(MSG_ENGINE_DELETE_ENTITY, 3, 0, 0);

            m_ui.m_currentShip->m_pointers.m_stateFlags &= ~0x40u;
            SHIP *camEnt = (SHIP *)m_api->GetEntity((dword)m_map.m_currentId);
            if (camEnt)
            {
                float dx = m_ui.m_camX - camEnt->m_matrix.m[12];
                float dz = m_ui.m_camZ - camEnt->m_matrix.m[14];
                if (!m_ui.m_cameraActive && dz * dz + dx * dx < 48.0)
                {
                    m_ui.m_targetMode = NAV_TARGET_MODE_NEARBY;
                    m_ui.m_currentShip->m_pointers.m_stateFlags |= 0x40u;
                }
                else if (m_ui.m_targetMode < NAV_TARGET_MODE_NONE && m_ui.m_nearestTargetDist > 220.0f)
                {
                    m_ui.m_targetMode = NAV_TARGET_MODE_NONE;
                }
            }
            else if (m_ui.m_targetMode < NAV_TARGET_MODE_NONE && m_ui.m_nearestTargetDist > 220.0f)
            {
                m_ui.m_targetMode = NAV_TARGET_MODE_NONE;
            }
        }
        else
        {
            if (m_ui.m_targetMode < NAV_TARGET_MODE_NONE && m_ui.m_nearestTargetDist > 220.0f)
                m_ui.m_targetMode = NAV_TARGET_MODE_NONE;
        }

        int state = m_ui.m_targetMode;
        dword statusFlags = m_ui.m_currentShip->m_pointers.m_stateFlags & 0xFFFFFFFAu;
        m_ui.m_currentShip->m_pointers.m_stateFlags = statusFlags;
        switch (state)
        {
            case NAV_TARGET_MODE_NONE:
                m_ui.m_currentShip->m_pointers.m_stateFlags = statusFlags | 1;
                break;
            case NAV_TARGET_MODE_NEARBY:
                if (m_ui.m_nearestTargetDist > 220.0f && g_townNationData[0] != NATION_PIRATE)
                    m_ui.m_currentShip->m_pointers.m_stateFlags = statusFlags | 1;
                break;
            case NAV_TARGET_MODE_BOARDING:
                m_ui.m_currentShip->m_pointers.m_stateFlags = statusFlags | 4;
                m_ui.m_currentShip->m_pointers.m_targetShip = m_ui.m_selectedTargetShip;
                break;
        }

        int targetsUpdateTimer = (int)delta + m_world.m_targetsUpdateTimer;
        m_world.m_targetsUpdateTimer = targetsUpdateTimer;
        if (targetsUpdateTimer >= 1500)
        {
            UpdateTargets(targetsUpdateTimer);
            m_world.m_targetsUpdateTimer = 0;
        }
        if (m_map.m_waypointCount)
        {
            NAV_POINT waypointStart;
            NAV_POINT waypointEnd;
            NAV_POINT out;
            waypointStart.x = (int)(m_map.m_waypoints[0].m_from.x / m_map.m_worldToMapScale);
            waypointStart.y = (int)(m_map.m_waypoints[0].m_from.z / m_map.m_worldToMapScale);
            waypointEnd.x = (int)(m_map.m_waypoints[0].m_to.x / m_map.m_worldToMapScale);
            waypointEnd.y = (int)(m_map.m_waypoints[0].m_to.z / m_map.m_worldToMapScale);
            int clear = m_map.FindPath2(waypointStart.x, waypointStart.y, waypointEnd.x, waypointEnd.y);
            if (!clear)
            {
                waypointStart = *m_map.StepToClear(&out, &waypointStart);
                clear = m_map.FindPath2(waypointStart.x, waypointStart.y, waypointEnd.x, waypointEnd.y);
                if (!clear)
                {
                    waypointEnd = *m_map.StepToClear(&out, &waypointEnd);
                    clear = m_map.FindPath2(waypointStart.x, waypointStart.y, waypointEnd.x, waypointEnd.y);
                }
            }
            if (clear)
            {
                if (m_map.m_pathCount >= NAVIGATOR_ROUTE_POINT_COUNT)
                    m_map.m_pathCount = NAVIGATOR_ROUTE_POINT_COUNT;
                for (i = 0; i < m_map.m_pathCount; ++i)
                {
                    m_map.m_routes[i].x = (float)m_map.m_path[i].x * m_map.m_worldToMapScale;
                    m_map.m_routes[i].y = (float)m_map.m_path[i].y * m_map.m_worldToMapScale;
                }
                m_api->Send_Message(MSG_NAVIGATOR_SET_PATH, (dword)m_map.m_waypoints[0].id, m_id, "s",
                                    sizeof(NAV_ROUTE_POINT) * m_map.m_pathCount, m_map.m_routes);
            }
            else
            {
                m_api->Send_Message(MSG_NAVIGATOR_NO_PATH, (dword)m_map.m_waypoints[0].id, m_id, 0);
            }
            m_map.m_waypointCount--;
            for (i = 0; i < m_map.m_waypointCount; ++i)
                m_map.m_waypoints[i] = m_map.m_waypoints[i + 1];
        }
    }
    return 0;
}

long NAVIGATOR::Realize(dword, long viewIndex)
{
    int i;
    int j;
    int k;
    NAV_QUAD_RECT quadRect;
    NAV_QUAD_UV quadUV;
    float x;
    int textWidth;
    int ids[NAVIGATOR_RENDER_STATE_COUNT];
    int modes[NAVIGATOR_RENDER_STATE_COUNT];
    float yOffsets[3];
    float xOffsets[3];
    int savedStates[NAVIGATOR_RENDER_STATE_COUNT];
    int oldStates[NAVIGATOR_RENDER_STATE_COUNT];
    char buffer[256];

    if (m_ui.m_currentShip && !m_api->GetCameraSlotByIndex(viewIndex))
    {
        RECT_F rect = {0.0f, (float)m_ui.m_width, (float)m_ui.m_height, 0.0f};
        m_api->SetFontClipRect(rect, 0);
        ids[0] = 23;
        ids[1] = 27;
        ids[2] = 18;
        ids[3] = 17;
        modes[0] = 8;
        modes[1] = 0;
        modes[2] = 1;
        modes[3] = 1;
        m_api->SetFontCacheClipRect(0);
        for (i = 0; i < (int)(NAVIGATOR_RENDER_STATE_COUNT); ++i)
        {
            savedStates[i] = (int)m_renderService->GetRenderState((dword)ids[i], (dword)&oldStates[i]);
            m_renderService->SetRenderState((dword)ids[i], (dword)modes[i]);
        }
        m_renderService->SetRenderState(RENDER_STATE_TEXTUREADDRESS, RENDER_TADDRESS_CLAMP);
        m_renderService->SetRenderState(RENDER_STATE_ZFUNC, RENDER_COMPARE_ALWAYS);
        m_renderService->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
        m_renderService->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
        m_renderService->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ZERO);
        m_renderService->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_SRCCOLOR);

        if (!m_ui.m_hideInterface)
        {
            if (m_ui.m_currentShip)
            {
                dword mapMode = (dword)m_map.m_mapMode;
                if (mapMode & 4)
                {
                    float panelLeft = (float)m_ui.m_width - 128.0f - 5.5f;
                    float barX = 138.0f;
                    if (!(mapMode & 1))
                        barX = 5.0f;
                    quadRect.left = panelLeft;
                    quadRect.right = panelLeft + 128.0f;
                    quadRect.bottom = barX;
                    float barTop = barX + 14.0f;
                    quadRect.top = barTop;
                    quadUV.uLeft = 0.0f;
                    quadUV.uRight = 1.0f;
                    quadUV.vTop = 0.4140625f;
                    quadUV.vBottom = 0.2109375f;
                    BuildQuadColor(quadRect, quadUV, m_map.m_verts);
                    m_renderService->DrawProjectedTriangles((dword)&m_map.m_verts[0], (dword)m_map.m_gunsStatusTexture);
                    m_renderService->DrawProjectedTriangles((dword)&m_map.m_verts[3], (dword)m_map.m_gunsStatusTexture);
                    for (j = 1; j < 4; ++j)
                    {
                        switch (j)
                        {
                            case 1:
                                quadRect.left = panelLeft + 4.0f;
                                quadRect.top = barTop;
                                quadRect.bottom = barX;
                                quadRect.right = m_ui.m_currentShip->m_borts[1].m_progress * 39.0f + quadRect.left;
                                quadUV.uLeft = 0.03125f;
                                quadUV.uRight = m_ui.m_currentShip->m_borts[1].m_progress * 0.3046875f + 0.03125f;
                                break;
                            case 2:
                                quadRect.left = panelLeft + 44.0f;
                                quadRect.top = barTop;
                                quadRect.bottom = barX;
                                quadRect.right = m_ui.m_currentShip->m_borts[2].m_progress * 40.0f + quadRect.left;
                                quadUV.uLeft = 0.34375f;
                                quadUV.uRight = m_ui.m_currentShip->m_borts[2].m_progress * 0.3125f + 0.34375f;
                                break;
                            case 3:
                                quadRect.left = panelLeft + 85.0f;
                                quadRect.top = barTop;
                                quadRect.bottom = barX;
                                quadRect.right = m_ui.m_currentShip->m_borts[3].m_progress * 40.0f + quadRect.left;
                                quadUV.uLeft = 0.6640625f;
                                quadUV.uRight = m_ui.m_currentShip->m_borts[3].m_progress * 0.3125f + 0.6640625f;
                                break;
                        }
                        if (m_ui.m_currentShip->m_borts[j].m_progress > 0.99000001f)
                        {
                            quadUV.vBottom = 0.4140625f;
                            quadUV.vTop = 0.6171875f;
                        }
                        else
                        {
                            quadUV.vBottom = 0.0078125f;
                            quadUV.vTop = 0.2109375f;
                        }
                        BuildQuadColor(quadRect, quadUV, m_map.m_verts);
                        m_renderService->DrawProjectedTriangles((dword)&m_map.m_verts[0],
                                                                (dword)m_map.m_gunsStatusTexture);
                        m_renderService->DrawProjectedTriangles((dword)&m_map.m_verts[3],
                                                                (dword)m_map.m_gunsStatusTexture);
                    }
                }
            }
        }

        if (!m_ui.m_hideInterface)
        {
            if (m_ui.m_currentShip)
            {
                dword flags = (dword)m_map.m_mapMode;
                if (flags & 2)
                {
                    float yoff = 0.0f;
                    if (flags & 4)
                        yoff = 13.0f;
                    float panelLeft = (float)m_ui.m_width - 128.0f - 5.5f;
                    float barX = 138.0f;
                    if (!(flags & 1))
                        barX = 5.0f;
                    quadRect.left = panelLeft;
                    quadRect.right = panelLeft + 128.0f;
                    quadUV.uLeft = 0.0f;
                    quadUV.uRight = 1.0f;
                    float panelBottom = barX + yoff + 2.0f;
                    float panelTop = panelBottom + 58.0f;
                    quadUV.vTop = 0.921875f;
                    quadUV.vBottom = 0.0f;
                    quadRect.bottom = panelBottom;
                    quadRect.top = panelTop;
                    BuildQuadColor(quadRect, quadUV, m_map.m_verts);
                    m_renderService->DrawProjectedTriangles((dword)&m_map.m_verts[0], (dword)m_map.m_gunsInfoTexture);
                    m_renderService->DrawProjectedTriangles((dword)&m_map.m_verts[3], (dword)m_map.m_gunsInfoTexture);
                    xOffsets[0] = 13.0f;
                    xOffsets[1] = 64.0f;
                    xOffsets[2] = 114.0f;
                    yOffsets[0] = 24.0f;
                    yOffsets[1] = 5.0f;
                    yOffsets[2] = 24.0f;
                    for (i = 1; i < 4; ++i)
                    {
                        m_api->SetCurrentFontPage(m_map.m_font);
                        sprintf(buffer, "%d", m_ui.m_currentShip->m_borts[i].m_count);
                        x = panelLeft + xOffsets[i - 1] + 2.0f;
                        float measuredWidth = (float)m_api->MeasureCurrentText(buffer);
                        textWidth = (int)measuredWidth;
                        float drawX = x - (float)textWidth * 0.5f;
                        float drawY = barX + yOffsets[i - 1] + yoff;
                        m_api->DrawCurrentPageText(TruncToDword(drawX), TruncToDword(drawY), buffer);
                    }
                }
            }
        }

        m_renderService->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
        m_renderService->SetRenderState(RENDER_STATE_TEXTUREADDRESS, RENDER_TADDRESS_WRAP);
        m_renderService->SetRenderState(RENDER_STATE_ZFUNC, RENDER_COMPARE_GREATEREQUAL);
        SHIP *current = (SHIP *)m_api->GetEntity((dword)m_map.m_currentId);
        m_renderService->SetRenderState(RENDER_STATE_TEXTUREADDRESS, RENDER_TADDRESS_CLAMP);
        m_renderService->SetRenderState(RENDER_STATE_ZFUNC, RENDER_COMPARE_ALWAYS);
        m_renderService->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
        m_renderService->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
        m_renderService->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ZERO);
        m_renderService->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_SRCCOLOR);
        if (m_map.m_currentId > 0 && m_ui.m_currentShip)
        {
            m_ui.m_ammoCounts[NAV_AMMO_CANNONBALLS] = m_ui.m_currentShip->GetItemCount(g_ammoItemNameCannonballs);
            m_ui.m_ammoCounts[NAV_AMMO_GRAPES] = m_ui.m_currentShip->GetItemCount(g_ammoItemNameGrapes);
            m_ui.m_ammoCounts[NAV_AMMO_KNIPPELS] = m_ui.m_currentShip->GetItemCount(g_ammoItemNameKnippels);
            m_ui.m_ammoCounts[NAV_AMMO_BOMBS] = m_ui.m_currentShip->GetItemCount(g_ammoItemNameBombs);
        }
        float buttonX = 5.0f;
        quadUV.vTop = 0.7875000238f;
        quadUV.uLeft = 0.0062500001f;
        quadUV.vBottom = 0.0062500001f;
        quadUV.uRight = 1.0f;
        if (!m_ui.m_hideInterface)
        {
            if (m_ui.m_currentShip)
            {
                dword flags = m_ui.m_currentShip->m_pointers.m_stateFlags;
                if ((flags & 2) && (flags & 0x40))
                {
                    quadRect.left = 5.0f;
                    quadRect.right = 69.0f;
                    quadRect.top = 55.0f;
                    quadRect.bottom = 5.0f;
                    BuildQuadColor(quadRect, quadUV, m_map.m_verts);
                    dword tex = (dword)m_ui.m_cityButtonTexture;
                    m_renderService->DrawProjectedTriangles((dword)&m_map.m_verts[0], (dword)tex);
                    m_renderService->DrawProjectedTriangles((dword)&m_map.m_verts[3], (dword)tex);
                    buttonX = 74.0f;
                }
            }
        }
        if (!m_ui.m_hideInterface)
        {
            if (m_ui.m_currentShip && (m_ui.m_currentShip->m_pointers.m_stateFlags & 4))
            {
                quadRect.left = buttonX;
                quadRect.right = buttonX + 64.0f;
                quadRect.top = 55.0f;
                quadRect.bottom = 5.0f;
                BuildQuadColor(quadRect, quadUV, m_map.m_verts);
                dword tex = (dword)m_ui.m_boardButtonTexture;
                m_renderService->DrawProjectedTriangles((dword)&m_map.m_verts[0], (dword)tex);
                m_renderService->DrawProjectedTriangles((dword)&m_map.m_verts[3], (dword)tex);
                buttonX += 69.0f;
            }
            if (!m_ui.m_hideInterface)
            {
                if (m_ui.m_currentShip)
                {
                    dword flags = m_ui.m_currentShip->m_pointers.m_stateFlags;
                    if ((flags & 0x10) && (flags & 0x40))
                    {
                        quadRect.left = buttonX;
                        quadRect.right = buttonX + 64.0f;
                        quadRect.top = 55.0f;
                        quadRect.bottom = 5.0f;
                        BuildQuadColor(quadRect, quadUV, m_map.m_verts);
                        dword tex = (dword)m_ui.m_assaultButtonTexture;
                        m_renderService->DrawProjectedTriangles((dword)&m_map.m_verts[0], (dword)tex);
                        m_renderService->DrawProjectedTriangles((dword)&m_map.m_verts[3], (dword)tex);
                    }
                }
            }
        }
        m_renderService->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
        m_renderService->SetRenderState(RENDER_STATE_ZFUNC, RENDER_COMPARE_ALWAYS);
        if (!m_ui.m_hideInterface && (m_map.m_mapMode & 1))
        {
            if (m_map.m_showCompass)
            {
                int targetIndex = m_map.m_currentIndex;
                if (targetIndex >= 0)
                    UpdateCompassUV(m_map.m_targets[targetIndex].id, m_map.m_verts, m_ui.m_zoom);
            }
            for (i = 0; i < NAVIGATOR_COMPASS_TRIANGLE_COUNT; ++i)
                m_renderService->DrawProjectedTriangles((dword)&m_map.m_compassA[i * NAVIGATOR_TRIANGLE_VERTEX_COUNT],
                                                        (dword)m_map.m_compassFanTexture);
            DrawMap();
            UpdateCompass();
            if (m_map.m_currentIndex >= 0 && m_map.m_currentIndex < m_map.m_targetCount)
            {
                RotateCompassUV(m_map.m_targets[m_map.m_currentIndex].id, m_map.m_verts);
            }
            m_renderService->SetRenderState(RENDER_STATE_TEXTUREMIN, RENDER_FILTER_LINEARMIPLINEAR);
            m_renderService->SetRenderState(RENDER_STATE_TEXTUREMAG, RENDER_FILTER_LINEARMIPLINEAR);
            m_renderService->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
            m_renderService->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
            m_renderService->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_INVSRCALPHA);
            m_renderService->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_SRCALPHA);
            for (i = 0; i < NAVIGATOR_COMPASS_TRIANGLE_COUNT; ++i)
                m_renderService->DrawProjectedTriangles((dword)&m_map.m_compassB[i * NAVIGATOR_TRIANGLE_VERTEX_COUNT],
                                                        (dword)m_map.m_compassGearTextureA);
            for (i = 0; i < (int)(NAVIGATOR_RENDER_STATE_COUNT); ++i)
                m_renderService->SetRenderState((dword)ids[i], (dword)modes[i]);
            m_renderService->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 1);
            m_renderService->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
            NAV_QUAD_RECT compassRect;
            compassRect.left = (float)(m_map.m_compassCenterX - 64);
            compassRect.right = (float)(m_map.m_compassCenterX + 64);
            compassRect.bottom = (float)(m_map.m_compassCenterY - 64);
            compassRect.top = (float)(m_map.m_compassCenterY + 64);
            BuildQuad(compassRect, m_map.m_verts);
            m_renderService->DrawProjectedTriangles((dword)&m_map.m_verts[0], (dword)m_map.m_compassGearTextureB);
            m_renderService->DrawProjectedTriangles((dword)&m_map.m_verts[3], (dword)m_map.m_compassGearTextureB);
            if (m_map.m_coordinator)
            {
                m_api->SetCurrentFontPage(m_map.m_font);
                float windSpeed = m_map.m_coordinator->GetFloat(0);
                sprintf(m_map.m_speedText, "%.1f", current ? current->m_state.m_speed.z * 33.0f : -1.0f);
                sprintf(m_map.m_windSpeedText, "%.1f", windSpeed * 12.0f);
                float speedWidthValue = (float)m_api->MeasureCurrentText(m_map.m_speedText);
                int speedWidth = (int)speedWidthValue;
                int speedX = (int)((float)(m_map.m_compassCenterX - 46) - (float)speedWidth * 0.5f);
                float speedYValue = (float)(m_map.m_compassCenterY + 49);
                int speedY = (int)speedYValue;
                m_api->DrawCurrentPageText((dword)speedX, (dword)speedY, m_map.m_speedText);
                float windWidthValue = (float)m_api->MeasureCurrentText(m_map.m_windSpeedText);
                int windWidth = (int)windWidthValue;
                int windX = (int)((float)(m_map.m_compassCenterX + 47) - (float)windWidth * 0.5f);
                float windYValue = (float)(m_map.m_compassCenterY + 49);
                int windY = (int)windYValue;
                m_api->DrawCurrentPageText((dword)windX, (dword)windY, m_map.m_windSpeedText);
            }
        }
        m_renderService->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
        m_renderService->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
        for (k = 0; k < (int)(NAVIGATOR_RENDER_STATE_COUNT); ++k)
        {
            if (!savedStates[k])
                m_renderService->SetRenderState((dword)ids[k], (dword)oldStates[k]);
        }
        m_renderService->SetRenderState(RENDER_STATE_TEXTUREADDRESS, RENDER_TADDRESS_WRAP);
        m_renderService->SetRenderState(RENDER_STATE_ZFUNC, RENDER_COMPARE_GREATEREQUAL);
        if (m_ui.m_hideInterface)
        {
            quadRect.left = 5.0f;
            quadRect.right = 5.0f;
            quadRect.top = 5.0f;
            quadRect.bottom = 5.0f;
            quadUV.uLeft = 0.0f;
            quadUV.uRight = 1.0f;
            quadUV.vTop = 0.0f;
            quadUV.vBottom = 1.0f;
            BuildQuadColor(quadRect, quadUV, m_map.m_verts);
            m_renderService->DrawProjectedTriangles((dword)&m_map.m_verts[0], (dword)m_map.m_compassGearTextureA);
            m_renderService->DrawProjectedTriangles((dword)&m_map.m_verts[3], (dword)m_map.m_compassGearTextureA);
        }
    }
    return 0;
}

long NAVIGATOR::ProcessMessage(dword iMsg, dword wParam, dword lParam)
{
    if (!m_ui.m_interfaceActive)
        return 0;
    int result = 1;
    switch (iMsg)
    {
        case WM_KEYDOWN:
            if (!g_keyTable)
            {
                break;
            }
            switch (g_keyTable->Find(0, wParam))
            {
                case 21:
                    m_ui.m_hideInterface = 1;
                    break;
                case 18:
                {
                    m_map.m_mapMode++;
                    if (m_map.m_mapMode == 8)
                        m_map.m_mapMode = 0;
                    PLAYER *ship = m_ui.m_currentShip;
                    if (ship)
                    {
                        dword viewMode = ship->m_shipSkills.m_viewState;
                        viewMode &= 0xFFFFFF00u;
                        ship->m_shipSkills.m_viewState = (dword)m_map.m_mapMode + viewMode;
                    }
                    break;
                }
                case 17:
                    m_ui.m_zoomInHeld = 1;
                    break;
                case 16:
                    m_ui.m_zoomOutHeld = 1;
                    break;
                case 88:
                    m_ui.m_filterEnemies ^= 1;
                    break;
                case 5:
                    SelectAmmo("Cannonballs");
                    break;
                case 6:
                    SelectAmmo("Grapes");
                    break;
                case 7:
                    SelectAmmo("Knippels");
                    break;
                case 8:
                    SelectAmmo("Bombs");
                    break;
                default:
                    break;
            }
            break;
        case WM_KEYUP:
            if (!g_keyTable)
            {
                break;
            }
            switch (g_keyTable->Find(0, wParam))
            {
                case 16:
                    m_ui.m_zoomOutHeld = 0;
                    break;
                case 17:
                    m_ui.m_zoomInHeld = 0;
                    break;
                case 21:
                    m_ui.m_hideInterface = 0;
                    break;
                default:
                    break;
            }
            break;
        case WM_MOUSEWHEEL:
        {
            POINT point;
            GetCursorPos(&point);
            float zoomValue = ShortToFloat((wParam >> 16) & 0xFFFF) * 0.0083333338f;
            zoomValue = zoomValue * 0.039999999f + m_ui.m_zoom;
            m_ui.m_zoom = zoomValue;
            float baseScale = 1.0f;
            if (m_world.m_worldScale != 0.0f)
                baseScale = 0.3125f / m_world.m_worldScale;
            if (zoomValue > baseScale * 2.2f)
                m_ui.m_zoom = baseScale * 2.2f;
            float minZoom = baseScale * g_minZoomScale;
            if (minZoom > m_ui.m_zoom)
            {
                m_ui.m_zoom = minZoom;
                break;
            }
            break;
        }
        default:
            break;
    }
    return result;
}
