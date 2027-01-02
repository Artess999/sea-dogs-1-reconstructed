#include <windows.h>
#include "engine_config.h"
#include "face.h"
#include <string.h>
#include "SHADER.h"
#include "message_cursor.h"

#define SHADER_FACE_COUNT 5
#define SHADER_GAP_DWORD_COUNT 2

static TEXTURED_FACE g_face[SHADER_FACE_COUNT] = {{0}};
static dword g_gap[SHADER_GAP_DWORD_COUNT] = {0, 0};
static char g_interface[sizeof(ENGINE_CONFIG)] = {0};
static dword g_texture = 0;

SHADER::SHADER()
{
    m_api = 0;
    m_render = 0;
    m_material = 0;
    m_target = 0;
    m_applyAlpha = 0;
    m_endFrame = 0;
    m_currentFrame = 0;
    m_levelRatio = 1.0f;
    m_levelBase = 1.0f;
    m_levelScale = 0.0f;
    m_alpha = 1.0f;
    m_alphaBase = 1.0f;
    m_alphaScale = 0.0f;
}

BOOL SHADER::Init(void *api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_render = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    m_material = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);

    if (!m_render || !m_material)
    {
        return 0;
    }

    long screenSize[2];
    m_flags = 1;
    m_api->GetScreenSize(screenSize);

    g_face[0].color = 0xFFFFFF;
    g_face[0].x = 0.0f;
    g_face[0].y = 0.0f;
    g_face[0].u = 0.0f;
    g_face[0].a = 0.0f;
    g_face[0].b = 0.0f;
    g_face[0].v = 0.5f;
    g_face[0].back = 0xFF000000;

    g_face[1].color = 0xFFFFFF;
    g_face[1].x = (float)screenSize[0];
    g_face[1].y = 0.0f;
    g_face[1].u = 0.0f;
    g_face[1].a = 0.0f;
    g_face[1].b = 0.0f;
    g_face[1].v = 0.5f;
    g_face[1].back = 0xFF000000;

    g_face[2].color = 0xFFFFFF;
    g_face[2].x = (float)screenSize[0];
    g_face[2].y = (float)screenSize[1];
    g_face[2].u = 0.0f;
    g_face[2].a = 0.0f;
    g_face[2].b = 0.0f;
    g_face[2].v = 0.5f;
    g_face[2].back = 0xFF000000;

    g_face[3].color = 0xFFFFFF;
    g_face[3].x = 0.0f;
    g_face[3].y = (float)screenSize[1];
    g_face[3].u = 0.0f;
    g_face[3].a = 0.0f;
    g_face[3].b = 0.0f;
    g_face[3].v = 0.5f;
    g_face[3].back = 0xFF000000;

    g_face[4] = g_face[0];

    m_levelRatio = 1.0f;
    m_levelBase = 1.0f;
    m_levelScale = 0.0f;
    m_alpha = 1.0f;
    m_alphaBase = 1.0f;
    m_alphaScale = 0.0f;
    m_target = 0;
    m_applyAlpha = 0;
    m_currentFrame = 0;
    m_endFrame = 0;

    g_texture = m_render->LoadTextureResource((dword) "toolbar\\white-zapolnenie.tf");

    const ENGINE_CONFIG *gameConfig = (const ENGINE_CONFIG *)m_api->GetGameConfig();
    if (gameConfig)
    {
        memcpy(g_interface, gameConfig, sizeof(g_interface));
    }

    for (long shaderEntity = (long)m_api->FindEntityByName("shader", 0); shaderEntity > 0;
         shaderEntity = (long)m_api->SelectNextEntity())
    {
        if ((dword)shaderEntity != m_id)
            (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, shaderEntity, 0);
    }

    return 1;
}

long SHADER::Execute(dword delta)
{
    return 1;
}

long SHADER::Realize(dword frameDelta, long)
{

    if (m_currentFrame < m_endFrame)
    {
        m_render->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
        m_render->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
        m_render->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ZERO);
        m_render->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_SRCCOLOR);

        long currentFrame = (long)m_currentFrame;
        float endFrame = (float)m_endFrame;

        float levelRatio = (float)currentFrame * m_levelScale / endFrame + m_levelBase;

        long levelInt = (long)(levelRatio * 255.0f);
        dword level = (dword)levelInt;

        m_levelRatio = levelRatio;

        dword color = (level << 8) | level;
        color = (color << 8) | level;

        for (int i = 0; i < (int)(SHADER_FACE_COUNT); ++i)
            g_face[i].color = color;

        long nextFrame = currentFrame + (long)frameDelta;

        m_currentFrame = nextFrame;

        if (m_applyAlpha)
        {
            m_alpha = (float)nextFrame * m_alphaScale / endFrame + m_alphaBase;

            if (m_alpha < 0.0f)
                m_alpha = 0.0f;
            if (m_alpha > 1.0)
                m_alpha = 1.0f;

            if (m_material)
            {
                m_material->SetMasterVolume(m_alpha);
            }
        }

        m_render->DrawProjectedTriangles((dword)g_face, g_texture);
        m_render->DrawProjectedTriangles((dword)&g_face[2], g_texture);
        m_render->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
        return 0;
    }

    if (m_applyAlpha && m_material)
    {
        m_material->SetMasterVolume(1.0f);
    }

    (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_id, 0);
    return 0;
}

long SHADER::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return -1;

    MESSAGE_HEAD messageHead = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_PAYLOAD_CURSOR cursor;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);

    switch ((long)messageHead.type)
    {
        case MSG_ENGINE_SET_PARAMETER:
        {
            m_levelBase = m_levelRatio;
            m_alphaBase = m_alpha;
            m_target = cursor.PeekWord();
            cursor.SkipWords(1);
            m_currentFrame = 0;
            m_applyAlpha = cursor.PeekWord(0);
            m_endFrame = (long)cursor.PeekWord(1);
            m_levelScale = 0.0f;
            m_alphaScale = 0.0f;

            if ((long)m_target > 0)
            {
                m_levelBase = 0.0f;
                m_alphaBase = 0.0f;

                if (m_applyAlpha && m_material)
                {
                    m_material->SetMasterVolume(0.0f);
                }

                m_levelScale = 1.0f - m_levelBase;
                m_alphaScale = 1.0f - m_alphaBase;
            }

            if ((long)m_target < 0)
            {
                m_levelBase = 1.0f;
                m_alphaBase = 1.0f;

                if (m_applyAlpha && m_material)
                {
                    m_material->SetMasterVolume(1.0f);
                }

                m_levelScale = -m_levelBase;
                m_alphaScale = -m_alphaBase;
            }

            break;
        }

        case MSG_SHADER_SET_FRAME:
            m_currentFrame = (long)cursor.PeekWord();
            return 1;
    }

    return 1;
}
