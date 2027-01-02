#include <windows.h>
#include "face.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "ABORDAGE_LOADER.h"

static void __fastcall InitFace(TEXTURED_SPRITE_FACE *face, float x, float y, float texU, float texV, float tw,
                                float th, dword color, dword back)
{
    face->x = x;
    face->y = y;
    face->u = texU;
    face->tw = tw;
    face->th = th;
    face->v = texV;
    face->color = color;
    face->back = back;
}

BOOL ABORDAGE_LOADER::Init(void *api)
{
    m_world.api = (VAPI *)api;

    if (!api)
        return 0;

    m_world.extra = (VAPI *)m_world.api->GetCoreInterface(-1);

    if (!m_world.extra)
        return 0;

    m_world.service = (SERVICE *)m_world.api->GetService(m_world.api->GetLayerId(), 2);
    m_world.nodeApi = (API2D *)m_world.api->GetService(m_world.api->GetLayerId(), 1);
    if (!m_world.service || !m_world.nodeApi)
    {
        return 0;
    }
    InitNodes(m_world.nodeApi);

    m_world.api->SetWatcher(1, m_id, 0);

    m_world.m_soundService = (SOUND_API *)m_world.api->GetService(m_world.api->GetLayerId(), 3);

    if (!m_world.m_soundService)
        return 0;

    m_flags = 1;
    m_world.unk_33924 = 0;

    ENGINE_CONFIG *gameInfo = (ENGINE_CONFIG *)m_world.api->GetGameConfig();

    if (!gameInfo)
        return 0;

    m_world.path = new LOCALIZED_PATH(&g_defaultPath[4], &g_defaultPath[0], gameInfo->language);
    m_world.active = 0;
    m_handle1 = -1;

    m_world.api->GetScreenSize(&m_world.screenW);

    int nodeSize[2];
    m_world.api->GetScreenSize(nodeSize);

    m_world.texture = m_world.service->LoadTextureResource((dword) "toolbar\\white-zapolnenie.tf");

    InitFace(&m_world.faces[0], 0.0f, 0.0f, 0.0f, 0.5f, 0.0f, 0.0f, 0x00FFFFFF, 0xFF000000);
    InitFace(&m_world.faces[1], (float)m_world.screenW, 0.0f, 0.0f, 0.5f, 0.0f, 0.0f, 0x00FFFFFF, 0xFF000000);
    InitFace(&m_world.faces[2], (float)m_world.screenW, (float)m_world.screenH, 0.0f, 0.5f, 0.0f, 0.0f, 0x00FFFFFF,
             0xFF000000);
    InitFace(&m_world.faces[3], 0.0f, (float)m_world.screenH, 0.0f, 0.5f, 0.0f, 0.0f, 0x00FFFFFF, 0xFF000000);
    memcpy(&m_world.faces[4], &m_world.faces[0], sizeof(m_world.faces[0]));

    memset(&m_world.spriteRect, 0, sizeof(m_world.spriteRect));
    m_world.spriteRect.right = nodeSize[0];
    m_world.spriteRect.bottom = nodeSize[1];

    m_handle1 = AllocateNode(&m_world.spriteRect);
    m_handle2 = AllocateNode(&m_world.spriteRect);

    if (m_handle1 < 0)
        return 0;

    m_world.scaleX = (float)nodeSize[0] * 0.00125f;
    m_world.scaleY = (float)nodeSize[1] * 0.0016666667f;

    SetCurrentNode(m_handle1);
    SetScale(m_world.scaleX, m_world.scaleY);
    SetCurrentNode(m_handle1);

    m_world.width3 = (int)(m_world.scaleX * 3.0f);
    m_world.height3 = (int)(m_world.scaleY * 3.0f);
    m_world.unk_34B3C = 0.5f;

    m_world.LoadAll();

    m_world.api->SetupCursor(2, 0);

    m_world.fadeTimer = 0.0f;
    m_world.unk_34DB8 = 0;
    m_world.screenWf = 1.0f;
    m_world.viewportTop = 0.0f;
    m_world.viewportBottom = 1.0f;
    m_world.fadeState = 1;
    m_world.alpha = 1.0f;
    m_world.baseFov = 1.2f;

    srand((unsigned)GetTickCount());
    m_world.lastTick = GetTickCount();
    m_world.navigatorId = (dword)m_world.api->FindEntityByName("navigator", 0);
    m_world.navigatorEvent =
        (dword)m_world.api->Send_Message(MSG_NAVIGATOR_SET_SURFACE, m_world.navigatorId, 0, "ll", 1, 900);

    m_gameInfo = (ENGINE_CONFIG *)m_world.api->GetGameConfig();

    if (!m_gameInfo)
        return 0;

    memcpy(&m_gameInfo1, m_gameInfo, sizeof(ENGINE_CONFIG));
    memcpy(&m_gameInfo2, m_gameInfo, sizeof(ENGINE_CONFIG));

    m_gameInfo1.changeFlags = 0x10;
    m_gameInfo1.clearScreen = 1;
    m_world.api->ChangeMode(&m_gameInfo1, 0);

    m_world.unk_33914 = 0;
    m_world.unk_33918 = 0;
    m_world.shadeLevel = 255;

    return 1;
}
