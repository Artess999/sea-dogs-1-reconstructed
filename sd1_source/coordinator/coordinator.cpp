#include <windows.h>
#include "engine_views.h"
#include "cvector.h"
#include <math.h>
#include <string.h>
#include "layer_data.h"
#include "coordinator.h"
#include "message_cursor.h"

enum
{
    GAMMA_RAMP_BYTES = 256 * 256,
    CHEAT_KEY_BASE = 0x31,
    CHEAT_KEY_STEP = 0x69
};

static const char g_cheatNeedInThis[] = "\170\350\021\263\310\140\233\033\247\240\103\346\014\217\163";
static const char g_cheatGetMeMagic[] = "\166\215\013\326\300\141\233\037\250\307\136\355\105";
static const char g_cheatFireFromCamera[] = "\167\201\015\263\255\142\351\035\244\240\124\357\010\231\041\113\241";
static const char g_cheatHaveLive[] = "\171\211\011\263\255\150\362\004\254\200";
static const char g_cheatTeleport[] = "\145\215\023\263\335\153\351\006\351";
static const char g_cheatNowIFlying[] = "\177\207\010\326\304\004\375\036\260\311\131\351\105";
static const char g_cheatMakeScreenshots[] = "\174\211\024\263\255\167\370\000\254\305\131\216\026\224\074\136\362\070";
static const char g_cheatExpuMne[] = "\164\220\017\243\255\151\365\027\351";
static const char g_cheatDenegDay[] = "\165\215\021\263\312\004\377\023\260\200";

static char *g_cheatTable[] = {(char *)g_cheatNeedInThis,      (char *)g_cheatGetMeMagic,
                               (char *)g_cheatFireFromCamera,  (char *)g_cheatHaveLive,
                               (char *)g_cheatTeleport,        (char *)g_cheatNowIFlying,
                               (char *)g_cheatMakeScreenshots, (char *)g_cheatExpuMne,
                               (char *)g_cheatDenegDay,        0};

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new COORDINATOR;
}

COORDINATOR::COORDINATOR()
{
    m_api = 0;
    m_service = 0;
    m_texbuf = 0;
    m_cheatTimeout = 0;
    m_cheatCursor = 0;
    m_cheatIndex = -1;

    memset(m_ints, 0, sizeof(m_ints));
    memset(m_floats, 0, sizeof(m_floats));
    memset(m_vecs, 0, sizeof(m_vecs));

    m_floats[0].asFloat = 1.0f;
    m_floats[5].asFloat = 9.8f;

    m_texbuf = new byte[GAMMA_RAMP_BYTES];
    m_nodeHandle = -1;
    m_rainHandle = -1;
    m_flareHandle = -1;
    m_tornadoHandle = -1;
    m_lightningHandle = -1;
}

BOOL COORDINATOR::Init(void *api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;

    if (!m_texbuf)
    {
        return 0;
    }

    m_flags = 1;
    m_dirty = 0;
    m_nodeHandle = m_service->AddLight();
    m_api->SetWatcher(1, m_id, 0);
    return 1;
}

dword COORDINATOR::f2(dword delta)
{
    return 1;
}

long COORDINATOR::Execute(dword delta)
{

    if (m_cheatCursor)
    {
        if (m_cheatTimeout <= 0)
        {
            m_cheatTimeout = 0;
            m_cheatCursor = 0;
            m_cheatIndex = -1;
        }
        else
        {
            m_cheatTimeout--;
        }
    }

    if (m_dirty)
    {
        LAYER_DATA *paletteState = (LAYER_DATA *)m_service->GetLayerData();
        if (!paletteState || !m_texbuf)
        {
            m_dirty = 0;
            return 1;
        }
        byte *paletteBytes = m_texbuf;
        double level = 255.0;
        double decay;

        paletteState->m_unk_00 = 0;
        paletteState->m_alphaRamp = paletteBytes;
        paletteState->m_fogColor = m_ints[2];
        paletteState->m_depthAlphaScale = 256.0f;

        decay = pow(2.71828, -m_floats[3].asFloat * 0.00390625);

        for (long index = 0; index < GAMMA_RAMP_BYTES; index++)
        {
            level *= decay;
            long shade = 255 - (long)level;

            if (shade > (long)m_ints[0])
                shade = (long)m_ints[0];

            paletteBytes[index] = (byte)(255 - shade);
        }

        paletteState->m_lightScale = m_floats[2].asFloat;
        paletteState->m_lightColor = m_vecs[2];
        m_service->ResetLayerLights();

        if (m_nodeHandle >= 0)
        {
            RENDER_NODE *node = (RENDER_NODE *)m_service->GetLight(m_nodeHandle);
            if (node)
            {
                CVECTOR nodePos;

                node->kind = 1;
                node->m_exponent = 0;
                nodePos.x = m_vecs[1].x * 300.0f;
                nodePos.y = m_vecs[1].y * 300.0f;
                nodePos.z = m_vecs[1].z * 300.0f;
                node->pos = nodePos;
                node->m_scale = m_floats[4].asFloat;
                node->color = m_vecs[0];
            }
        }

        m_dirty = 0;
    }

    return 1;
}

long COORDINATOR::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;

    if (head.type == MSG_ENGINE_REFRESH_ENTITY)
    {
        UpdateWeather();

        if (m_tornadoHandle != -1)
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_DATA, m_tornadoHandle, 0, 0);
    }

    return 0;
}

long COORDINATOR::ProcessMessage(dword msg, dword wparam, dword lparam)
{

    if (msg == WM_KEYDOWN)
    {
        if (wparam == 'Z')
        {
            if (GetAsyncKeyState(VK_CONTROL) < 0)
            {
                m_cheatCursor = 0;
                m_cheatIndex = -1;
                m_cheatTimeout = 1000;
            }
            return 0;
        }

        if (m_cheatTimeout > 0)
        {
            char *cheatCursor;

            if (GetAsyncKeyState(VK_CONTROL) < 0)
            {
                m_cheatCursor = 0;
                goto fail;
            }

            cheatCursor = m_cheatCursor;

            if (!cheatCursor)
            {
                m_cheatIndex = 0;
                m_cheatLength = 1;

                while (1)
                {
                    char *cheatEntry = g_cheatTable[m_cheatIndex];

                    m_cheatCursor = cheatEntry;
                    if (!cheatEntry || *cheatEntry == (char)(wparam ^ CHEAT_KEY_BASE))
                        break;

                    m_cheatIndex++;
                }

                if (m_cheatCursor == 0)
                {
fail:
                    m_cheatIndex = -1;
                    m_cheatTimeout = 0;
                    return 0;
                }

                m_cheatCursor++;
                return 0;
            }

            char key = (char)(CHEAT_KEY_BASE - CHEAT_KEY_STEP * m_cheatLength);

            if (*cheatCursor == (char)(wparam ^ key))
            {
                m_cheatCursor = cheatCursor + 1;
                m_cheatLength++;
                m_cheatTimeout = 1000;
            }

            key = (char)(CHEAT_KEY_BASE - CHEAT_KEY_STEP * m_cheatLength);
            if ((*m_cheatCursor ^ key) == 0)
            {
                SetInt(0x0D, GetInt(0x0D) ^ (1 << m_cheatIndex));
                m_cheatCursor = 0;
                m_cheatIndex = -1;
                m_cheatTimeout = 0;
                return 0;
            }
        }
        else
        {
            m_cheatCursor = 0;
        }
    }

    return 0;
}

long COORDINATOR::Realize(dword, long)
{
    return 0;
}

dword COORDINATOR::GetValue(dword type, int index, dword *out)
{
    if (index < 0 || index >= COORDINATOR_VALUE_COUNT || out == 0)
        return 0;

    switch (type)
    {
        case 0:
            *out = m_ints[index];
            return 1;
        case 1:
            *out = m_floats[index].asDword;
            return 1;
        case 2:
            memcpy(out, &m_vecs[index], sizeof(CVECTOR));
            return 1;
    }

    return 0;
}

dword COORDINATOR::SetValue(dword type, int index, dword *in)
{
    if (index < 0 || index >= COORDINATOR_VALUE_COUNT || in == 0)
        return 0;

    switch (type)
    {
        case 0:
            m_ints[index] = *in;
            return 1;
        case 1:
            m_floats[index].asDword = *in;
            return 1;
        case 2:
            memcpy(&m_vecs[index], in, sizeof(CVECTOR));
            return 1;
    }

    return 0;
}

float COORDINATOR::GetFloat(int index)
{
    if (index < 0 || index >= COORDINATOR_VALUE_COUNT)
        return 0.0f;
    return m_floats[index].asFloat;
}

dword COORDINATOR::SetFloat(int index, float value)
{
    if (index < 0 || index >= COORDINATOR_VALUE_COUNT)
        return 0;

    m_floats[index].asFloat = value;

    if (index == 2 || index == 3 || index == 4)
        m_dirty = 1;

    return 1;
}

dword COORDINATOR::GetInt(int index)
{
    if (index < 0 || index >= COORDINATOR_VALUE_COUNT)
        return 0;
    return m_ints[index];
}

dword COORDINATOR::SetInt(int index, dword value)
{
    if (index < 0 || index >= COORDINATOR_VALUE_COUNT)
        return 0;

    m_ints[index] = value;

    if (index == 2 || index == 0)
        m_dirty = 1;

    if (index == 11)
        UpdateWeather();

    return 1;
}

dword COORDINATOR::GetVec3(int index, CVECTOR *out)
{
    if (index < 0 || index >= COORDINATOR_VALUE_COUNT || !out)
    {
        return 0;
    }

    *out = m_vecs[index];
    return 1;
}

dword COORDINATOR::SetVec3(int index, const CVECTOR *in)
{
    if (index < 0 || index >= COORDINATOR_VALUE_COUNT || !in)
    {
        return 0;
    }

    m_vecs[index] = *in;

    if (index == 0 || index == 1 || index == 2)
        m_dirty = 1;

    return 1;
}

dword *COORDINATOR::GetData()
{
    return m_ints;
}

void COORDINATOR::UpdateWeather()
{
    if (m_ints[11] & 1)
    {
        if (m_rainHandle == -1)
            m_rainHandle = m_api->CreateEntityDefault("rain", 0x40, 0);
    }
    else
    {
        if (m_rainHandle != -1)
            m_api->DeleteEntity(m_rainHandle);
        m_rainHandle = -1;
    }

    if (m_ints[11] & 2)
    {
        if (m_flareHandle == -1)
            m_flareHandle = m_api->CreateEntityDefault("l_flare", 0x200, 0);
    }
    else
    {
        if (m_flareHandle != -1)
            m_api->DeleteEntity(m_flareHandle);
        m_flareHandle = -1;
    }

    if (m_ints[11] & 4)
    {
        if (m_tornadoHandle == -1)
            m_tornadoHandle = m_api->CreateEntityDefault("tornado", 0x2D, 0);
    }
    else
    {
        if (m_tornadoHandle != -1)
            m_api->DeleteEntity(m_tornadoHandle);
        m_tornadoHandle = -1;
    }

    if (m_ints[11] & 8)
    {
        if (m_lightningHandle == -1)
            m_lightningHandle = m_api->CreateEntityDefault("lightning", 0x3F, 0);
    }
    else
    {
        if (m_lightningHandle != -1)
            m_api->DeleteEntity(m_lightningHandle);
        m_lightningHandle = -1;
    }
}
