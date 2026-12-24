#include <windows.h>
#include "face.h"
#include <string.h>
#include "SHADER.h"
#include "message_cursor.h"

// vapi slot 0xB4 takes the interface pointer as its first stack argument and a
// printf-style format; it is reached through the interface's own table.

// The five faces of the full-screen veil, an unreferenced 8-byte slot, the
// copied interface descriptor and the fill texture. g_face[4] is a copy of the
// first face, made in Init. Explicit zero initialization keeps these in .data
// in declaration order; plain zero-filled statics would move to .bss, where
// VC6 orders them by size and drops g_gap, shifting g_face by 8 bytes.
static TEXTURED_FACE g_face[5] = {{0}};  // 0x100077d0
static dword g_gap[2] = {0, 0};          // 0x10007870, unreferenced
static char g_interface[0xE4] = {0};     // 0x10007878
static dword g_texture = 0;              // 0x1000795c

dword SHADER::Init(void *api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_render = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    m_material = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);

    if (!m_render)
        return 0;

    long screenSize[2];
    m_flags = 1;
    m_api->GetScreenSize(screenSize);

    g_face[0].color = 0xFFFFFF;
    g_face[0].back = 0xFF000000;
    g_face[1].color = 0xFFFFFF;
    g_face[1].back = 0xFF000000;
    g_face[2].color = 0xFFFFFF;
    g_face[2].back = 0xFF000000;
    g_face[3].color = 0xFFFFFF;
    g_face[3].back = 0xFF000000;

    g_face[1].x = (float)screenSize[0];
    g_face[2].x = (float)screenSize[0];
    g_face[2].y = (float)screenSize[1];
    g_face[3].y = (float)screenSize[1];

    g_face[0].x = 0.0f;
    g_face[0].y = 0.0f;
    g_face[0].u = 0.0f;
    g_face[0].a = 0.0f;
    g_face[0].b = 0.0f;
    g_face[0].v = 0.5f;

    g_face[1].y = 0.0f;
    g_face[1].u = 0.0f;
    g_face[1].a = 0.0f;
    g_face[1].b = 0.0f;
    g_face[1].v = 0.5f;

    g_face[2].u = 0.0f;
    g_face[2].a = 0.0f;
    g_face[2].b = 0.0f;
    g_face[2].v = 0.5f;

    g_face[3].x = 0.0f;
    g_face[3].u = 0.0f;
    g_face[3].a = 0.0f;
    g_face[3].b = 0.0f;
    g_face[3].v = 0.5f;

    g_face[4] = g_face[0];

    m_levelRatio = 1.0f;
    m_levelBase = 1.0f;
    m_alpha = 1.0f;
    m_alphaBase = 1.0f;

    g_texture = m_render->LoadTextureResource((dword) "toolbar\\white-zapolnenie.tf");

    memcpy(g_interface, m_api->GetGameConfig(), sizeof(g_interface));

    for (long shaderEntity = (long)m_api->FindEntityByName("shader", 0); shaderEntity > 0;
         shaderEntity = (long)m_api->SelectNextEntity())
    {
        if ((dword)shaderEntity != m_id)
            (VAPI_SEND_COMMAND_OF(m_api))(m_api, 12, 0, shaderEntity, 0);
    }

    return 1;
}

dword SHADER::Execute(dword delta)
{
    return 1;
}

// One step of the veil above the scene: the current value is turned into a grey
// level, written into every face's colour, the alpha is pushed to the material
// and the same texture is drawn over the two halves of the screen. When the
// fade has run its course the engine gets event 12 and the veil stops drawing.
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

        for (int i = 0; i < 5; ++i)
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

            m_material->SetMasterVolume(m_alpha);
        }

        m_render->DrawProjectedTriangles((dword)g_face, g_texture);
        m_render->DrawProjectedTriangles((dword)&g_face[2], g_texture);
        m_render->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
        return 0;
    }

    if (m_applyAlpha)
        m_material->SetMasterVolume(1.0f);

    (VAPI_SEND_COMMAND_OF(m_api))(m_api, 12, 0, m_id, 0);
    return 0;
}

// Type 0x4046 seeks the fade to the value in the first word; type 0x0D starts a
// fade: target sign picks the direction, the second word is the "apply alpha"
// flag and the third the frame count.
dword SHADER::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0xFFFFFFFF;

    MESSAGE_HEAD messageHead = ((MESSAGE_CURSOR *)pData)->head;
    SHADER_MESSAGE_CURSOR cursor = {&((MESSAGE_CURSOR *)pData)->payload.word.word0};

    switch ((long)messageHead.type)
    {
        case 0x0D:
        {
            m_levelBase = m_levelRatio;
            m_alphaBase = m_alpha;
            m_target = *cursor.words++;
            m_currentFrame = 0;
            m_applyAlpha = cursor.words[0];
            m_endFrame = (long)cursor.words[1];

            if ((long)m_target > 0)
            {
                m_levelBase = 0.0f;
                m_alphaBase = 0.0f;

                if (m_applyAlpha)
                    m_material->SetMasterVolume(0.0f);

                m_levelScale = 1.0f - m_levelBase;
                m_alphaScale = 1.0f - m_alphaBase;
            }

            if ((long)m_target < 0)
            {
                m_levelBase = 1.0f;
                m_alphaBase = 1.0f;

                if (m_applyAlpha)
                    m_material->SetMasterVolume(1.0f);

                m_levelScale = -m_levelBase;
                m_alphaScale = -m_alphaBase;
            }

            break;
        }

        case 0x4046:
            m_currentFrame = (long)*cursor.words;
            return 1;
    }

    return 1;
}
