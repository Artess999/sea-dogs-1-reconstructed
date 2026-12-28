#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "TARGET.h"
#include "message_cursor.h"

void TARGET_MATRIX::Build(float posX, float posY, float posZ, float rotX, float rotY, float rotZ, float scale)
{

    float cosRotY = (float)cos(rotY);
    float sinRotY = (float)sin(rotY);
    float cosRotX = (float)cos(rotX);
    float sinRotX = (float)sin(rotX);
    float cosRotZ = (float)cos(rotZ);

    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    m[12] = posX;
    m[13] = posY;
    m[14] = posZ;
    m[15] = 1.0f;

    m[0] = (float)sin(rotZ) * sinRotX * sinRotY + cosRotZ * cosRotY;
    m[1] = (float)sin(rotZ) * cosRotX;
    m[2] = (float)sin(rotZ) * sinRotX * cosRotY - cosRotZ * sinRotY;

    m[4] = cosRotZ * sinRotX * sinRotY - (float)sin(rotZ) * cosRotY;
    m[5] = cosRotZ * cosRotX;
    m[6] = cosRotZ * sinRotX * cosRotY + (float)sin(rotZ) * sinRotY;

    m[8] = cosRotX * sinRotY;
    m[9] = -sinRotX;
    m[10] = cosRotX * cosRotY;
}

long TARGET::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD messageHead = ((MESSAGE_CURSOR *)pData)->head;
    switch (messageHead.type)
    {
        case 13:
            m_stateA = ((MESSAGE_CURSOR *)pData)->payload.word.word0;
            m_stateB = ((MESSAGE_CURSOR *)pData)->payload.word.word1;
            break;
        case 14:
            m_showFlag = ((MESSAGE_CURSOR *)pData)->payload.word.word0;
            break;
        default:
            break;
    }
    return 1;
}

long TARGET::ProcessMessage(dword msg, dword wParam, dword lParam)
{
    return 1;
}

long TARGET::Realize(dword delta, long viewIndex)
{
    int glassLevel = 0;

    m_api->SetFontCacheClipRect(0);
    m_api->SetFontColor(0xFF, 0xFF, 0xC8);

    if (m_cameraEntityId < 0)
        m_cameraEntityId = m_api->FindEntityByName(g_strCameraFollowEntity_0, 0);

    if (m_items)
    {
        if (m_items->GetItemCount(m_ordinaryIdx))
            glassLevel = 1;
        if (m_items->GetItemCount(m_goodIdx))
            glassLevel = 2;
        if (m_items->GetItemCount(m_fineIdx))
            glassLevel = 3;
        if (m_items->GetItemCount(m_superiorIdx))
            glassLevel = 4;
    }

    m_service->SetRenderState(RENDER_STATE_ZENABLE, 0);

    m_panelTimer -= (int)delta;
    if (m_panelTimer <= 0)
        m_panelTimer = 0;
    if (m_panelTimer > 0 && m_showFlag)
    {
        dword previousState;
        int stateWasSet = (int)m_service->GetRenderState(RENDER_STATE_TEXTUREMAG, (dword)&previousState);
        m_service->SetRenderState(RENDER_STATE_TEXTUREMAG, RENDER_FILTER_NEAREST);
        m_leftPanel.Draw();
        m_rightPanel.Draw();
        m_centerPanel.Draw();
        if (!stateWasSet)
            m_service->SetRenderState(RENDER_STATE_TEXTUREMAG, previousState);

        int size[2];
        m_api->GetScreenSize(size);
        float lineY = 17.0f;
        RECT_F clip;
        clip.left = 20.0f;
        clip.right = (float)(size[0] - 10);
        clip.bottom = 60.0f;
        clip.top = lineY;
        m_api->SetFontClipRect(clip, 0);

        if (!strlen(m_textBuffers[2]))
            lineY = 24.0f;

        for (int lineIndex = 0; lineIndex < 2; ++lineIndex)
        {
            char *lineText = m_textBuffers[lineIndex * 2];
            m_api->SetCurrentFontPage((dword)m_font);
            int textWidth = (int)m_api->MeasureCurrentText(lineText);
            int textX = (int)((float)(size[0] - textWidth) * 0.5f);
            m_api->DrawCurrentPageText((dword)textX, TruncToDword(lineY), lineText);
            lineY = (float)(lineY + (float)m_api->GetFontHeight());
        }
    }

    GAME_ENTITY *cameraEntity = (GAME_ENTITY *)m_api->GetEntity((dword)m_cameraEntityId);
    if (cameraEntity)
    {
        ((TARGET_MATRIX *)&m_matrix)
            ->Build(cameraEntity->m_matrix.m[12], cameraEntity->m_matrix.m[13], cameraEntity->m_matrix.m[14],
                    cameraEntity->m_angles[0], cameraEntity->m_angles[1], cameraEntity->m_angles[2], 1.0f);
        m_matrix.m[12] += m_matrix.m[8] * 1.8f;
        m_matrix.m[13] += m_matrix.m[9] * 1.8f;
        m_matrix.m[14] += m_matrix.m[10] * 1.8f;
        if (m_stateA)
        {
            m_service->ApplyTransform((dword)&m_matrix);
            m_service->AnimateInstance((dword)m_handle);
        }
    }

    if (m_showFlag)
    {
        UpdateGeometry();

        m_service->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
        m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
        m_service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ZERO);
        m_service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_SRCCOLOR);
        m_service->SetRenderState(RENDER_STATE_TEXTUREADDRESS, RENDER_TADDRESS_CLAMP);

        for (int faceIndex = 0; faceIndex < 4; ++faceIndex)
            m_service->DrawProjectedTriangles((dword)&Default.m_faces[faceIndex * 4], g_textureFill);

        m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
        m_service->SetRenderState(RENDER_STATE_TEXTUREADDRESS, RENDER_TADDRESS_WRAP);

        int size[2];
        m_api->GetScreenSize(size);
        float cx = (float)size[0] * 0.5f;
        float cy = (float)size[1] * 0.5f;
        float half = g_scaleX * 9.0f;

        TARGET_QUAD quad;
        RECT_F rect;
        rect.left = cx - half;
        rect.right = cx + half;
        rect.top = cy - 1.0f;
        rect.bottom = cy + 1.0f;
        quad.Setup(rect);
        m_service->DrawProjectedTriangles((dword)&quad.face[0], g_textureTube);
        m_service->DrawProjectedTriangles((dword)&quad.face[3], g_textureTube);

        rect.left = cx - 1.0f;
        rect.right = cx + 1.0f;
        rect.top = cy - half;
        rect.bottom = cy + half;
        quad.Setup(rect);
        m_service->DrawProjectedTriangles((dword)&quad.face[0], g_textureTube);
        m_service->DrawProjectedTriangles((dword)&quad.face[3], g_textureTube);

        if (cameraEntity && m_items)
        {
            m_api->GetCamera((dword)m_api->GetCameraSlotByIndex(viewIndex));

            float posX = cameraEntity->m_matrix.m[12];
            float posY = cameraEntity->m_matrix.m[13];
            float posZ = cameraEntity->m_matrix.m[14];
            float rayStart[3];
            float rayEnd[3];
            rayEnd[0] = posX + m_matrix.m[8] * 99.900002f;
            rayEnd[1] = posY + m_matrix.m[9] * 99.900002f;
            rayEnd[2] = posZ + m_matrix.m[10] * 99.900002f;
            rayStart[0] = posX;
            rayStart[1] = posY;
            rayStart[2] = posZ;

            dword filterIds[8];
            int filterCount = 0;
            dword entityId = m_api->FindResourceHandle(g_strEntityTypeModel, 0);
            if (entityId != 0xFFFFFFFF)
                filterIds[filterCount++] = entityId;
            entityId = m_api->FindResourceHandle(g_strEntityTypeFort, 0);
            if (entityId != 0xFFFFFFFF)
                filterIds[filterCount++] = entityId;
            filterIds[filterCount++] = 0xFFFFFFFF;
            filterIds[filterCount++] = m_items->m_profile.m_nodeHandle;
            filterIds[filterCount] = 0xFFFFFFFF;

            dword hitId;
            dword hitFlag;
            dword hitParam;
            float hitPoint[3];
            float hitFraction = m_service->TraceModel((dword)rayStart, (dword)rayEnd, (dword)&hitId, (dword)&hitFlag,
                                                      (dword)&hitParam, (dword)hitPoint, 0x18, (dword)filterIds);

            if (hitFraction <= 1.0f)
            {
                GAME_ENTITY *hitEntity = (GAME_ENTITY *)m_api->GetEntity(hitId);
                TARGET_SYSTEMDATA *systemData = (TARGET_SYSTEMDATA *)hitEntity->m_owner;
                if (systemData)
                {
                    m_panelTimer = 1500;

                    const char *suffix = (systemData->m_ship.m_shipClass == 7) ? g_strShipTypeBoat : g_emptySuffix;
                    char targetLabel[256];
                    sprintf(targetLabel, g_strTargetLabelFormat,
                            g_targetData.m_nations[systemData->m_profile.m_nation].m_text, suffix);
                    m_path->ResolveIni(targetLabel);

                    memset(m_textBuffers[0], 0, 0x800);

                    if (_strcmpi(systemData->m_ship.m_model, g_strModelNameFort) == 0)
                    {
                        switch (glassLevel)
                        {
                            case 3:
                            case 4:
                                sprintf(m_textBuffers[2], m_fmtFortGarrison, (int)systemData->m_ship.m_crewCur);
                            case 2:
                                sprintf(m_textBuffers[1], m_fmtFortCannons, systemData->m_fortCannonCount);
                            case 1:
                                sprintf(m_textBuffers[4], m_fmtFortDestruct,
                                        TruncToDword((1.0f - systemData->m_ship.m_hullRatio) * 100.0f));
                            case 0:
                            {
                                int islandIndex = g_targetData.FindIsland(systemData->m_profile.m_location.m_name);
                                const char *islandName;
                                if (islandIndex >= 0)
                                    islandName = g_targetData.m_islands[islandIndex].m_class;
                                else
                                    islandName = g_strUnknownName;
                                sprintf(m_textBuffers[0], m_fmtFortLocation, islandName);
                                break;
                            }
                        }
                    }
                    else
                    {
                        TARGET_ENTITY *ownerEntity =
                            (TARGET_ENTITY *)m_api->GetEntity(systemData->m_profile.m_nodeHandle);

                        int goodsIndex = m_items->FindGoodsType(systemData->m_ship.m_ammoName);
                        if (goodsIndex <= 0 || goodsIndex >= 0x20)
                            goodsIndex = m_items->FindGoodsType(g_strGoodsCannonballs);

                        float ownerCrewValue;
                        if (ownerEntity)
                            ownerCrewValue = ownerEntity->unk_19C;
                        else
                            ownerCrewValue = 0.0f;

                        int shipIndex = g_targetData.FindShip(systemData->m_ship.m_model);

                        switch (glassLevel)
                        {
                            case 3:
                            case 4:
                                sprintf(m_textBuffers[3], m_fmtShipSkills, systemData->m_block.m_stats[0],
                                        systemData->m_block.m_stats[3], systemData->m_block.m_stats[4]);
                            case 2:
                            {
                                int rigDamagePercent = (int)((1.0f - systemData->m_rig.m_rigRatio) * 100.0f);
                                int hullDamagePercent = (int)((1.0f - systemData->m_ship.m_hullRatio) * 100.0f);
                                sprintf(m_textBuffers[2], m_fmtShipDamage, m_goodsNames[goodsIndex], hullDamagePercent,
                                        rigDamagePercent);
                            }
                            case 1:
                                sprintf(m_textBuffers[1], m_fmtShipCrew, (int)systemData->m_ship.m_crewCur,
                                        (double)(ownerCrewValue * 33.0f));
                            case 0:
                                if (systemData->m_ship.m_shipClass != 7)
                                    sprintf(m_textBuffers[0], m_fmtShipRealShip, targetLabel,
                                            g_targetData.m_ships[shipIndex].m_type, systemData->m_ship.m_shipName,
                                            systemData->m_ship.m_shipClass,
                                            g_targetData.m_ships[shipIndex].m_cannonstotal);
                                else
                                    sprintf(m_textBuffers[0], m_fmtShipBoat, targetLabel,
                                            g_targetData.m_ships[shipIndex].m_type);
                                break;
                        }
                    }

                    if (strlen(m_textBuffers[1]))
                        strcat(m_textBuffers[0], " ");
                    strcat(m_textBuffers[0], m_textBuffers[1]);

                    if (strlen(m_textBuffers[3]))
                        strcat(m_textBuffers[2], " ");
                    strcat(m_textBuffers[2], m_textBuffers[3]);
                }
            }
        }
    }

    m_service->SetRenderState(RENDER_STATE_ZENABLE, 1);
    return 0;
}
