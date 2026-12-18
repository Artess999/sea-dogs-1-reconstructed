#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "TARGET.h"

void TARGET_MATRIX::Build(float a2, float a3, float a4, float a5, float a6,
                          float a7, float a8)
{
    (void)a8;

    float c6 = (float)cos(a6);
    float s6 = (float)sin(a6);
    float c5 = (float)cos(a5);
    float s5 = (float)sin(a5);
    float c7 = (float)cos(a7);

    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    m[12] = a2;
    m[13] = a3;
    m[14] = a4;
    m[15] = 1.0f;

    m[0] = (float)sin(a7) * s5 * s6 + c7 * c6;
    m[1] = (float)sin(a7) * c5;
    m[2] = (float)sin(a7) * s5 * c6 - c7 * s6;

    m[4] = c7 * s5 * s6 - (float)sin(a7) * c6;
    m[5] = c7 * c5;
    m[6] = c7 * s5 * c6 + (float)sin(a7) * s6;

    m[8] = c5 * s6;
    m[9] = -s5;
    m[10] = c5 * c6;
}

dword TARGET::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;
    switch (head.type)
    {
    case 13:
        m_stateA = message->reserved;
        m_stateB = message->argument;
        break;
    case 14:
        m_showFlag = message->reserved;
        break;
    default:
        break;
    }
    return 1;
}

dword TARGET::f5(dword a, dword b, dword c)
{
    (void)a;
    (void)b;
    (void)c;
    return 1;
}

dword TARGET::f4(dword delta, dword arg)
{
    int glassLevel = 0;

    m_api->v22(0);
    m_api->v90(0xFF, 0xFF, 0xC8);

    if (m_cameraEntityId < 0)
        m_cameraEntityId = m_api->v42(aCameraFollow_0, 0);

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

    m_service->v27(7, 0);

    m_panelTimer -= (int)delta;
    if (m_panelTimer <= 0)
    {
        m_panelTimer = 0;
    }
    else if (m_showFlag)
    {
        dword oldState;
        int old = (int)m_service->v28(0x11, &oldState);
        m_service->v27(0x11, 1);
        m_panel1.Draw();
        m_panel2.Draw();
        m_panel3.Draw();
        if (!old)
            m_service->v27(0x11, oldState);

        int size[2];
        m_api->v29(size);
        RECT_F clip;
        clip.left = 20.0f;
        clip.right = (float)(size[0] - 10);
        clip.bottom = 60.0f;
        clip.top = 17.0f;
        m_api->v23(clip, 0);

        float lineY = 17.0f;
        if (!strlen(m_bufs[2]))
            lineY = 24.0f;

        for (int i = 0; i < 2; ++i)
        {
            char * text = m_bufs[i * 2];
            m_api->v88((dword)m_font);
            int textW = (int)m_api->v93(text);
            int x = (int)((float)(size[0] - textW) * 0.5f);
            m_api->v94((dword)x, (dword)(int)lineY, text);
            lineY = (float)(lineY + (float)m_api->v92());
        }
    }

    TARGET_ENTITY * cam = (TARGET_ENTITY *)m_api->v40((dword)m_cameraEntityId);
    if (cam)
    {
        m_matrix.Build(cam->m_B4, cam->m_B8, cam->m_BC,
                       cam->m_104, cam->m_108, cam->m_10C, 1.0f);
        m_matrix.m[12] += m_matrix.m[8] * 1.8f;
        m_matrix.m[13] += m_matrix.m[9] * 1.8f;
        m_matrix.m[14] += m_matrix.m[10] * 1.8f;
        if (m_stateA)
        {
            m_service->v35(&m_matrix);
            m_service->v14((dword)m_handle);
        }
    }

    if (m_showFlag)
    {
        UpdateGeometry();

        m_service->v27(0x0F, 0);
        m_service->v27(0x1B, 1);
        m_service->v27(0x13, 1);
        m_service->v27(0x14, 3);
        m_service->v27(3, 3);

        for (int i = 0; i < 4; ++i)
            m_service->v12(&Default.m_faces[i * 4], g_textureFill);

        m_service->v27(0x1B, 0);
        m_service->v27(3, 1);

        int size[2];
        m_api->v29(size);
        float cx = (float)size[0] * 0.5f;
        float cy = (float)size[1] * 0.5f;
        float half = g_scaleX * 9.0f;

        TARGET_QUAD quad;
        quad.Setup(cx - half, cx + half, cy + 1.0f, cy - 1.0f);
        m_service->v12(&quad.face[0], g_textureTube);
        m_service->v12(&quad.face[3], g_textureTube);

        quad.Setup(cx - 1.0f, cx + 1.0f, cy + half, cy - half);
        m_service->v12(&quad.face[0], g_textureTube);
        m_service->v12(&quad.face[3], g_textureTube);

        if (cam && m_items)
        {
            dword vp = m_api->v73(arg);
            m_api->v75(vp);

            float pointA[3];
            float pointB[3];
            pointA[0] = cam->m_B4;
            pointA[1] = cam->m_B8;
            pointA[2] = cam->m_BC;
            pointB[0] = cam->m_B4 + m_matrix.m[8] * 99.900002f;
            pointB[1] = cam->m_B8 + m_matrix.m[9] * 99.900002f;
            pointB[2] = cam->m_BC + m_matrix.m[10] * 99.900002f;

            dword ids[8];
            int n = 0;
            dword id = m_api->v05(aModel, 0);
            if (id != (dword)-1)
                ids[n++] = id;
            id = m_api->v05(aFort, 0);
            if (id != (dword)-1)
                ids[n++] = id;
            ids[n++] = (dword)-1;
            ids[n++] = m_items->m_entityId;
            ids[n] = (dword)-1;

            dword hitId = (dword)-1;
            dword hitFlag = 0;
            dword hitParam = 0;
            float hitOut[3];
            float frac = m_service->v32(pointA, pointB, &hitId, &hitFlag,
                                        &hitParam, hitOut, 0x18, ids);

            if (frac <= 1.0f)
            {
                TARGET_ENTITY * hit =
                    (TARGET_ENTITY *)m_api->v40(hitId);
                TARGET_SYSTEMDATA * sys = hit->m_50;
                if (sys)
                {
                    m_panelTimer = 1500;

                    const char * suffix =
                        (sys->m_type7C0 == 7) ? aBoat : g_emptyC;
                    char Buffer[256];
                    sprintf(Buffer, aTargetSS,
                            g_targetData.m_nations[sys->m_nation].m_text,
                            suffix);
                    m_path->ResolveIni(Buffer);

                    memset(m_bufs[0], 0, 0x800);

                    if (_strcmpi(sys->m_name4F8, String2) == 0)
                    {
                        switch (glassLevel)
                        {
                        case 3:
                        case 4:
                            sprintf(m_bufs[2], m_fmtFortGarrison,
                                    (int)sys->m_52C);
                        case 2:
                            sprintf(m_bufs[1], m_fmtFortCannons,
                                    sys->m_7C4);
                        case 1:
                            sprintf(m_bufs[4], m_fmtFortDestruct,
                                    (dword)(int)((1.0f - sys->m_520) *
                                                 100.0f));
                        case 0:
                            {
                                int idx =
                                    g_targetData.FindIsland(
                                        sys->m_islandName);
                                const char * isl;
                                if (idx < 0)
                                    isl = g_unknown;
                                else
                                    isl = g_targetData.m_islands[idx].m_00;
                                sprintf(m_bufs[0], m_fmtFortLocation, isl);
                                break;
                            }
                        }
                    }
                    else
                    {
                        TARGET_ENTITY * owner =
                            (TARGET_ENTITY *)m_api->v40(sys->m_entityId);

                        int typeIdx =
                            m_items->FindTypeA(sys->m_weaponType);
                        if (typeIdx <= 0 || typeIdx >= 0x20)
                            typeIdx = m_items->FindTypeA(aCannonballs);

                        float ownerVal = 0.0f;
                        if (owner)
                            ownerVal = owner->m_19C;

                        int shipIdx =
                            g_targetData.FindShipClass(sys->m_name4F8);

                        switch (glassLevel)
                        {
                        case 3:
                        case 4:
                            sprintf(m_bufs[3], m_fmtShipSkills,
                                    sys->m_83C, sys->m_848, sys->m_84C);
                        case 2:
                            {
                                int valA =
                                    (int)((1.0f - sys->m_7F8) * 100.0f);
                                int valB =
                                    (int)((1.0f - sys->m_520) * 100.0f);
                                sprintf(m_bufs[2], m_fmtShipDamage,
                                        m_goodsNames[typeIdx], valB, valA);
                            }
                        case 1:
                            sprintf(m_bufs[1], m_fmtShipCrew,
                                    (int)sys->m_52C,
                                    (double)(ownerVal * 33.0f));
                        case 0:
                            if (sys->m_type7C0 == 7)
                                sprintf(m_bufs[0], m_fmtShipBoat, Buffer,
                                        g_targetData.m_ships[shipIdx].m_name);
                            else
                                sprintf(m_bufs[0], m_fmtShipRealShip, Buffer,
                                        g_targetData.m_ships[shipIdx].m_name,
                                        sys->m_name4D8, sys->m_type7C0,
                                        g_targetData.m_ships[shipIdx]
                                            .m_cannonstotal);
                            break;
                        }
                    }

                    if (strlen(m_bufs[1]))
                        strcat(m_bufs[0], g_space1);
                    strcat(m_bufs[0], m_bufs[1]);

                    if (strlen(m_bufs[3]))
                        strcat(m_bufs[2], g_space2);
                    strcat(m_bufs[2], m_bufs[3]);
                }
            }
        }
    }

    m_service->v27(7, 1);
    return 0;
}
