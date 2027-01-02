#include <windows.h>
#include "cvector.h"
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "BALLISTIC.h"
#include "player_types.h"
#include "coordinator.h"
#include "cvector.h"
#include "message_cursor.h"
#include "game_codes.h"

static long g_textures[BALLISTIC_TEXTURE_COUNT] = {
    INVALID_TEXTURE, INVALID_TEXTURE, INVALID_TEXTURE, INVALID_TEXTURE, -1, INVALID_TEXTURE};

class BALLISTIC_RESOURCE
{
public:
    BALLISTIC_RESOURCE()
    {
        m_api = 0;
    }

    ~BALLISTIC_RESOURCE()
    {
        if (m_api && g_textures[4] >= 0)
            m_api->ReleaseGeometryRecord((dword)g_textures[4]);
        g_textures[4] = -1;
    }

    VAPI *m_api;
};

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new BALLISTIC;
}

static BALLISTIC_RESOURCE g_resource;

BALLISTIC::~BALLISTIC()
{
}

BOOL BALLISTIC::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
    {
        return 0;
    }

    m_flags = 0x13;
    m_active = 0;
    m_effectTexture = INVALID_TEXTURE;
    m_projectileKind = PROJECTILE_KIND_CANNONBALL;

    if (g_textures[0] == INVALID_TEXTURE)
        g_textures[0] = m_service->LoadTextureResource((dword) "cannonball.tf");
    if (g_textures[1] == INVALID_TEXTURE)
        g_textures[1] = m_service->LoadTextureResource((dword) "bl_plsm.tf");
    if (g_textures[2] == INVALID_TEXTURE)
        g_textures[2] = m_service->LoadTextureResource((dword) "shrapnel.tf");
    if (g_textures[3] == INVALID_TEXTURE)
        g_textures[3] = m_service->LoadTextureResource((dword) "bl_shrp.tf");
    if (g_textures[4] == -1)
    {
        g_textures[4] = (long)m_api->LoadResourceByName(VAPI_RESOURCE_TYPE_GEOMETRY, (char *)"gantel.cff");
        g_resource.m_api = m_api;
    }
    if (g_textures[5] == INVALID_TEXTURE)
        g_textures[5] = m_service->LoadTextureResource((dword) "fire.tf");

    return 1;
}

long BALLISTIC::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_PAYLOAD_CURSOR cursor;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);

    if (head.type != MSG_ENGINE_SET_DATA)
    {
        if (head.type == MSG_BALLISTIC_SET_KIND)
        {
            m_projectileKind = cursor.PeekWord();
            return 1;
        }
    }
    else
    {
        m_linkId = cursor.PeekWord();
        cursor.SkipWords(1);
        m_flightTime = 0;
        for (int i = 0; i < 5; ++i)
        {
            m_value[i] = cursor.PeekFloat();
            cursor.SkipWords(1);
        }
        float power = cursor.PeekFloat();
        cursor.SkipWords(1);
        m_damage = cursor.PeekFloat();

        COORDINATOR *coord = 0;
        long coordHandle = m_api->FindEntityByName("coordinator", "coordinator");
        if (coordHandle >= 0)
            coord = (COORDINATOR *)m_api->GetEntity(coordHandle);

        if (coord)
            m_halfGravity = coord->GetFloat(5) * -0.5f;
        else
            m_halfGravity = -4.9f;

        m_startX = m_value[0];
        m_startY = m_value[1];
        m_startZ = m_value[2];
        m_yawCos = (float)cos(m_value[4]);
        m_yawSin = (float)sin(m_value[4]);
        m_horizontalSpeed = (float)cos(m_value[3]);
        m_verticalSpeed = (float)sin(m_value[3]);

        GAME_ENTITY *entity = (GAME_ENTITY *)m_api->GetEntity(head.command);
        m_owner = 0;
        if (entity)
        {
            PLAYER *ship = entity->m_owner;
            m_owner = ship;
            if (ship)
            {
                switch (ship->m_ship.m_cannonType)
                {
                    case BALLISTIC_CANNON_TYPE_CANNONBALL:
                        m_projectileKind = PROJECTILE_KIND_CANNONBALL;
                        break;
                    case BALLISTIC_CANNON_TYPE_GRAPESHOT:
                        m_projectileKind = PROJECTILE_KIND_GRAPESHOT;
                        break;
                    case BALLISTIC_CANNON_TYPE_KNIPPELS:
                        m_projectileKind = PROJECTILE_KIND_KNIPPELS;
                        break;
                    case BALLISTIC_CANNON_TYPE_BOMB:
                        m_projectileKind = PROJECTILE_KIND_BOMB;
                        break;
                }

                if (ship->m_profile.m_isPlayer == PLAYER_KIND_HUMAN)
                {
                    if (coord)
                        m_specialShot = (byte)((coord->GetInt(13) >> 1) & 1);
                }

                if (coord)
                {
                    if (coord->GetInt(13) & 0x40)
                        m_damage = 0.0f;
                }
            }
        }

        float pitchSinCos = m_verticalSpeed * m_horizontalSpeed;
        float halfGravity = -m_halfGravity;
        float speedSquared = power * power;
        if (speedSquared == 0.0f)
        {
            m_maxRange = 0.0f;
            m_horizontalSpeed = 0.0f;
            m_verticalSpeed = 0.0f;
        }
        else
        {
            float pitchSinCos2 = m_verticalSpeed * m_horizontalSpeed;
            float root = (float)sqrt(
                (halfGravity * m_startY) * m_horizontalSpeed * m_horizontalSpeed * 4.0f / speedSquared
                + pitchSinCos * pitchSinCos);
            m_maxRange = (root + pitchSinCos2) / ((halfGravity + halfGravity) / speedSquared);
            m_horizontalSpeed = power * m_horizontalSpeed;
            m_verticalSpeed = power * m_verticalSpeed;
        }

        switch (m_projectileKind)
        {
            case PROJECTILE_KIND_CANNONBALL:
                m_drawSprite = 1;
                if (!m_specialShot)
                {
                    m_spriteTexture = g_textures[0];
                }
                else
                {
                    m_damage *= 100.0f;
                    m_spriteTexture = g_textures[1];
                    m_specialShot = 1;
                }
                m_handle = -1;
                break;
            case PROJECTILE_KIND_GRAPESHOT:
                m_drawCloud = 1;
                if (!m_specialShot)
                {
                    m_effectTexture = g_textures[2];
                }
                else
                {
                    m_damage *= 100.0f;
                    m_effectTexture = g_textures[3];
                    m_specialShot = 1;
                }
                m_handle = -1;
                break;
            case PROJECTILE_KIND_KNIPPELS:
                m_drawKnippel = 1;
                m_handle = g_textures[4];
                break;
            case PROJECTILE_KIND_BOMB:
                m_drawSprite = 1;
                m_drawTrail = 1;
                if (!m_specialShot)
                {
                    m_spriteTexture = g_textures[0];
                }
                else
                {
                    m_damage *= 100.0f;
                    m_spriteTexture = m_service->LoadTextureResource((dword) "bl_plsm.tf");
                    m_specialShot = 1;
                }
                m_effectTexture = g_textures[5];
                m_handle = -1;
                break;
            default:
                return 0;
        }

        if (m_handle != -1)
            m_radius = m_service->GetBounds((dword)m_handle, m_boundsB.v, m_boundsA.v);
        else
            m_radius = 0.4f;

        if (m_drawTrail)
        {
            m_trail.Add(1000, m_value[0], m_value[1], m_value[2]);
            m_trail.Add(1000, m_value[0], m_value[1], m_value[2]);
        }

        m_active = 1;
    }
    return 1;
}

long BALLISTIC::Execute(dword delta)
{
    float dt = (float)delta * 0.0005f;
    m_flightTime += dt;
    m_value[3] += dt * 10.0f;
    m_value[4] += dt * 13.0f;
    m_value[5] += dt * 19.0f;

    float time = m_flightTime;
    float horizontalDistance = time * m_horizontalSpeed;
    if (horizontalDistance > m_maxRange)
    {
        horizontalDistance = m_maxRange;
        m_flightTime = m_maxRange / m_horizontalSpeed;
    }

    CVECTOR oldPos;
    oldPos.x = m_value[0];
    oldPos.y = m_value[1];
    oldPos.z = m_value[2];

    CVECTOR pos;
    pos.x = horizontalDistance * m_yawSin + m_startX;
    float gravityTime = m_halfGravity * m_flightTime;
    float verticalVelocity = gravityTime + m_verticalSpeed;
    pos.y = verticalVelocity * m_flightTime + m_startY;
    pos.z = horizontalDistance * m_yawCos + m_startZ;

    dword hitId;
    dword hitFlag;
    dword hitParam;
    CVECTOR out;
    dword info[2];
    info[0] = m_linkId;
    info[1] = -1;

    float traceFraction = m_service->TraceModel((dword)oldPos.v, (dword)pos.v, (dword)&hitId, (dword)&hitFlag,
                                                (dword)&hitParam, (dword)&out, 0x1B, (dword)info);
    if (traceFraction <= 1.0f)
    {
        GAME_ENTITY *hit = (GAME_ENTITY *)m_api->GetEntity(hitId);
        if (hit && (hit->m_flags & 0x40))
            hitFlag = -1;

        CVECTOR col = (pos - oldPos) * traceFraction + oldPos;
        CVECTOR normal = oldPos - pos;
        float normalLength = (float)sqrt(normal.z * normal.z + normal.y * normal.y + normal.x * normal.x);
        normal = normal / normalLength;
        out = normal;

        dword result = (VAPI_SEND_MESSAGE_OF(m_api))(
            m_api, MSG_ENGINE_DAMAGE, hitId, m_id, (char *)"l_fff_l_ff_fff_l_lf", hitFlag, (double)col.x, (double)col.y,
            (double)col.z, hitParam, 0.0, 0.0, (double)normal.x, (double)normal.y, (double)normal.z, m_projectileKind,
            m_id, (double)m_damage);
        if (!result)
        {
            m_handle = -1;
            (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, (word)m_id, 0);
            return 1;
        }
    }

    if (pos.y <= 0.001f)
    {
        m_active = 0;
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_DATA, m_api->FindEntityByName((char *)"fountain", 0), 0,
                                      (char *)"ff", (double)pos.x, (double)pos.z);
        m_handle = -1;
        (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, (word)m_id, 0);
        return 1;
    }

    m_value[0] = pos.x;
    m_value[1] = pos.y;
    m_value[2] = pos.z;
    if (m_drawTrail)
        m_trail.Add((int)delta, pos.x, pos.y, pos.z);
    return 1;
}

long BALLISTIC::Realize(dword, long)
{

    if (m_drawSprite)
    {
        if (!m_specialShot)
        {
            m_service->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 1);
            m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
        }
        else
        {
            m_service->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
            m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
            m_service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ONE);
            m_service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_INVSRCCOLOR);
        }
        m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);
        m_service->SetRenderState(RENDER_STATE_ZENABLE, 1);
        m_service->DrawGridSprite(m_value[0], m_value[1], m_value[2], 0.015f, m_spriteTexture, 1.0f, 1, 1, 0);
        m_service->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
        m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
        m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
        m_service->SetRenderState(RENDER_STATE_ZENABLE, 1);
    }

    if (m_drawKnippel)
        m_service->RenderCoreItem(m_id);

    if (m_drawTrail)
    {
        m_service->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
        m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
        m_service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_SRCALPHA);
        m_service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);
        m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);
        m_service->SetRenderState(RENDER_STATE_ZENABLE, 1);

        float alpha = 0.028f;
        for (int i = 0; i < BALLISTIC_TRAIL_POINT_COUNT; ++i)
        {
            CVECTOR *point = &m_trail.m_points[i];
            m_service->DrawGridSprite(point->x, point->y, point->z, alpha, m_effectTexture, 1.0f, 4, 4,
                                      m_trail.m_frameParity + i + 5);
            alpha -= 0.0056000003f;
        }

        m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
        m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
        m_service->SetRenderState(RENDER_STATE_ZENABLE, 1);
    }

    if (m_drawCloud)
    {
        if (!m_specialShot)
        {
            m_service->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 1);
            m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
        }
        else
        {
            m_service->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
            m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
            m_service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ONE);
            m_service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_INVSRCCOLOR);
        }
        m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);
        m_service->SetRenderState(RENDER_STATE_ZENABLE, 1);

        for (int i = 0; i < BALLISTIC_CLOUD_RECORD_COUNT; ++i)
        {
            BALLISTIC_CLOUD_RECORD *record = &m_cloud.m_records[i];
            m_service->DrawGridSprite(m_value[0] + record->pos[0], m_value[1] + record->pos[1],
                                      m_value[2] + record->pos[2], 0.03f, m_effectTexture, 1.0f, 1, 1, 0);
        }

        m_service->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
        m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
        m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
        m_service->SetRenderState(RENDER_STATE_ZENABLE, 1);
    }

    return 0;
}
