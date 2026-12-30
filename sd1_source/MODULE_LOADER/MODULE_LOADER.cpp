#include <windows.h>
#include "camera.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "MODULE_LOADER.h"

#pragma optimize("w", on)

static dword g_pending = 0;

float MODULE_LOADER_TextValue(char *inputText)
{
    char normalizedText[64];
    double value = atof(inputText);

    strncpy(normalizedText, _ecvt(value, 6, 0, 0), 6);

    for (int charIndex = 0; normalizedText[charIndex]; ++charIndex)
        normalizedText[charIndex] = (char)tolower(normalizedText[charIndex]);

    if (isalpha(normalizedText[0]))
        normalizedText[0] = 'a';

    return (float)value;
}

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new MODULE_LOADER;
}

BOOL MODULE_LOADER::Init(void *api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_world = (VAPI *)m_api->GetCoreInterface((m_contextIndex = (dword)m_api->CreateCore(0)));

    if (!m_world)
        return 0;

    long screenSize[2];
    m_world->GetScreenSize(screenSize);

    ENGINE_CAMERA_RECORD viewState;
    viewState.m_flags = 1;
    memset(&viewState.m_rect, 0, sizeof(viewState.m_rect));
    viewState.m_rect.right = screenSize[0];
    viewState.m_rect.bottom = screenSize[1];
    m_world->AddCamera(&viewState);

    m_api->SetFrameFlags(4);

    g_pending = 1;
    return 1;
}

long MODULE_LOADER::Execute(dword delta)
{

    if (g_pending)
    {
        m_world->CreateEntityDefault("coordinator", 0, 0);
        m_world->CreateEntityDefault("sky", 0, 0);
        m_world->CreateEntityDefault("shelf", 0, 0);
        m_world->CreateEntityDefault("sea", 0x40, 0);

        dword sunId = m_world->CreateEntityDefault("sun", 0, 0);
        Entity *entity = (Entity *)m_world->GetEntity(sunId);

        if (entity)
            entity->Realize(1, 0);

        entity = (Entity *)m_world->GetEntity(m_world->FindEntityByName("coordinator", 0));

        if (entity)
            entity->Execute(1);

        (VAPI_SEND_MESSAGE_OF(m_world))(m_world, MSG_ENGINE_SET_DATA, sunId, 0, "ffl", 0, 0x40160000, 0, 0, -1);

        ENGINE_CAMERA_RECORD *camera = (ENGINE_CAMERA_RECORD *)m_world->GetCamera(0);

        if (camera)
            camera->m_entityA = m_world->CreateEntityDefault("camera_follow", 0x200, 0);

        entity = (Entity *)m_world->GetEntity(m_world->FindEntityByName("camera_follow", 0));

        long viewportRect[2];
        m_api->GetCursorState(viewportRect);

        if (entity)
        {
            dword viewportId = (((viewportRect[1] + 1) & 0xFFFF) << 16) ^ ((viewportRect[0] + 1) & 0xFFFF);
            entity->ProcessMessage(WM_MOUSEMOVE, 0, viewportId);
        }

        g_pending = 0;
    }

    return 0;
}

long MODULE_LOADER::ProcessMessage(dword, dword, dword)
{
    return 0;
}

long MODULE_LOADER::ProcessMessage(LPBYTE pData)
{
    return 0;
}

long MODULE_LOADER::Realize(dword, long)
{
    return 0;
}
