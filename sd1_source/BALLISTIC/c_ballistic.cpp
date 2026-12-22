#include <windows.h>
#include "vec3.h"
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "BALLISTIC.h"
#include "message_cursor.h"

static long g_textures[6] = {-1, -1, -1, -1, -1, -1};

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

// SERVICE vtable prefix through DrawGridSprite (+0x2C). This module's cloud
// draw forwards float coordinates, so the y slot is float here; the shared
// SERVICE declaration spells the same ABI slot as dword.
class BALLISTIC_SERVICE_VIEW
{
public:
    virtual ~BALLISTIC_SERVICE_VIEW();                                                         // +0x00
    virtual long LoadTexture(dword fileName, dword outIndex);                                  // +0x04
    virtual void FreeTexture(dword index);                                                     // +0x08
    virtual long GetTextureInfo(dword index, dword outA, dword outB, dword outC);              // +0x0C
    virtual void TextureSlotUnused(dword slot);                                                // +0x10
    virtual long BindTextureSlot(dword slot, dword textureIndex);                              // +0x14
    virtual long LoadTextureResource(dword fileName);                                          // +0x18
    virtual ENGINE_CONTEXT_SLOT *GetContextSlot(dword index);                                  // +0x1C
    virtual long GetTextureDesc(dword index);                                                  // +0x20
    virtual void SetRenderStateBlock(dword, dword, dword, dword, dword, dword, dword, dword);  // +0x24
    virtual void DrawClippedPolygon(dword textureId, dword verts, dword mode);                 // +0x28
    virtual void DrawGridSprite(float x, float y, float z, float size, dword layer, float alpha, dword columns,
                                dword rows, dword frame);  // +0x2C
};

BALLISTIC::~BALLISTIC()
{
}

dword BALLISTIC::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);

    m_flags = 0x13;
    m_active = 0;
    m_effectTexture = -1;
    m_projectileKind = 0;

    if (g_textures[0] == -1)
        g_textures[0] = m_service->LoadTextureResource((dword) "cannonball.tf");
    if (g_textures[1] == -1)
        g_textures[1] = m_service->LoadTextureResource((dword) "bl_plsm.tf");
    if (g_textures[2] == -1)
        g_textures[2] = m_service->LoadTextureResource((dword) "shrapnel.tf");
    if (g_textures[3] == -1)
        g_textures[3] = m_service->LoadTextureResource((dword) "bl_shrp.tf");
    if (g_textures[4] == -1)
    {
        g_textures[4] = (long)m_api->LoadResourceByName(1, (char *)"gantel.cff");
        g_resource.m_api = m_api;
    }
    if (g_textures[5] == -1)
        g_textures[5] = m_service->LoadTextureResource((dword) "fire.tf");

    return 1;
}

dword BALLISTIC::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;

    if (head.type == 0x0E)
    {
        BALLISTIC_MESSAGE_CURSOR cursor;
        cursor.words = &((MESSAGE_CURSOR *)pData)->payload.word.word0;
        m_traceFilter = *cursor.words++;
        memcpy(m_value, cursor.words, 5 * sizeof(float));
        cursor.words += 5;

        float power = *cursor.floats++;
        m_damage = *cursor.floats;
        m_flightTime = 0.0f;

        long coordHandle = m_api->FindEntityByName((char *)"coordinator", (char *)"coordinator");
        COORDINATOR_API *coord = 0;
        if (coordHandle >= 0)
            coord = (COORDINATOR_API *)m_api->GetEntity(coordHandle);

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

        BALLISTIC_ENTITY *entity = (BALLISTIC_ENTITY *)m_api->GetEntity(head.command);
        m_ship = 0;
        if (entity)
        {
            BALLISTIC_SHIP *ship = entity->m_ship;
            m_ship = ship;
            if (ship)
            {
                switch (ship->m_cannonType)
                {
                    case 0x6E6E6143:
                        m_projectileKind = 0;
                        break;
                    case 0x70617247:
                        m_projectileKind = 1;
                        break;
                    case 0x70696E4B:
                        m_projectileKind = 2;
                        break;
                    case 0x626D6F42:
                        m_projectileKind = 3;
                        break;
                }

                if (ship->m_shipCategory == 1)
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
        float heightTerm = halfGravity * m_startY;
        heightTerm = heightTerm * m_horizontalSpeed;
        heightTerm = heightTerm * m_horizontalSpeed;
        heightTerm = heightTerm * 4.0f;
        heightTerm = heightTerm / speedSquared;
        m_maxRange = (float)((sqrt(heightTerm + pitchSinCos * pitchSinCos) + pitchSinCos)
                             / ((halfGravity + halfGravity) / speedSquared));

        m_horizontalSpeed = power * m_horizontalSpeed;
        m_verticalSpeed = power * m_verticalSpeed;

        switch (m_projectileKind)
        {
            case 0:
                m_drawSprite = 1;
                if (m_specialShot)
                {
                    m_spriteTexture = g_textures[1];
                    m_specialShot = 1;
                    m_damage *= 100.0f;
                }
                else
                {
                    m_spriteTexture = g_textures[0];
                }
                m_handle = -1;
                break;
            case 1:
                m_drawCloud = 1;
                if (m_specialShot)
                {
                    m_effectTexture = g_textures[3];
                    m_specialShot = 1;
                    m_damage *= 100.0f;
                }
                else
                {
                    m_effectTexture = g_textures[2];
                }
                m_handle = -1;
                break;
            case 2:
                m_drawKnippel = 1;
                m_handle = g_textures[4];
                break;
            case 3:
                m_drawSprite = 1;
                m_drawTrail = 1;
                if (m_specialShot)
                {
                    m_damage *= 100.0f;
                    m_spriteTexture = m_service->LoadTextureResource((dword) "bl_plsm.tf");
                    m_specialShot = 1;
                }
                else
                {
                    m_spriteTexture = g_textures[0];
                }
                m_effectTexture = g_textures[5];
                m_handle = -1;
                break;
            default:
                return 0;
        }

        if (m_handle != -1)
            m_radius = m_service->GetBounds((dword)m_handle, m_boundsB, m_boundsA);
        else
            m_radius = 0.4f;

        if (m_drawTrail)
        {
            m_trail.Add(1000, m_value[0], m_value[1], m_value[2]);
            m_trail.Add(1000, m_value[0], m_value[1], m_value[2]);
        }

        m_active = 1;
        return 1;
    }

    if (head.type == 0xBABA)
    {
        m_projectileKind = ((MESSAGE_CURSOR *)pData)->payload.word.word0;
        return 1;
    }

    return 1;
}

dword BALLISTIC::Execute(dword delta)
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
        m_flightTime = horizontalDistance / m_horizontalSpeed;
    }

    VEC3_UNION oldPos;
    oldPos.x = m_value[0];
    oldPos.y = m_value[1];
    oldPos.z = m_value[2];

    VEC3_UNION pos;
    pos.x = horizontalDistance * m_yawSin + m_startX;
    float gravityTime = m_halfGravity * m_flightTime;
    float verticalVelocity = gravityTime + m_verticalSpeed;
    pos.y = verticalVelocity * m_flightTime + m_startY;
    pos.z = horizontalDistance * m_yawCos + m_startZ;

    dword hitId;
    dword hitFlag;
    dword hitParam;
    float out[3];
    dword info[2];
    info[0] = m_traceFilter;
    info[1] = 0xFFFFFFFF;

    float traceFraction = m_service->TraceModel((dword)oldPos.f, (dword)pos.f, (dword)&hitId, (dword)&hitFlag,
                                                (dword)&hitParam, (dword)out, 0x1B, (dword)info);
    if (traceFraction <= 1.0f)
    {
        BALLISTIC_ENTITY *hit = (BALLISTIC_ENTITY *)m_api->GetEntity(hitId);
        if (hit && (hit->m_flags & 0x40))
            hitFlag = 0xFFFFFFFF;

        float dy = pos.y - oldPos.y;
        float dz = pos.z - oldPos.z;
        float sy = dy * traceFraction;
        float sz = dz * traceFraction;
        float colX = (pos.x - oldPos.x) * traceFraction + oldPos.x;
        float colY = sy + oldPos.y;
        float colZ = sz + oldPos.z;

        float nx = oldPos.x - pos.x;
        float ny = oldPos.y - pos.y;
        float nz = oldPos.z - pos.z;
        float normalLength = (float)sqrt(nz * nz + ny * ny + nx * nx);
        float normalX = nx / normalLength;
        float normalY = ny / normalLength;
        float normalZ = nz / normalLength;
        out[0] = normalX;
        out[1] = normalY;
        out[2] = normalZ;

        dword result =
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 25, hitId, m_id, (char *)"l_fff_l_ff_fff_l_lf", hitFlag, (double)colX,
                                          (double)colY, (double)colZ, hitParam, 0.0, 0.0, (double)normalX,
                                          (double)normalY, (double)normalZ, m_projectileKind, m_id, (double)m_damage);
        if (!result)
        {
            m_handle = -1;
            (VAPI_SEND_COMMAND_OF(m_api))(m_api, 0x0C, 0, (word)m_id, 0);
            return 1;
        }
    }

    if (pos.y <= 0.001f)
    {
        m_active = 0;
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x0E, m_api->FindEntityByName((char *)"fountain", 0), 0, (char *)"ff",
                                      (double)pos.x, (double)pos.z);
        m_handle = -1;
        (VAPI_SEND_COMMAND_OF(m_api))(m_api, 0x0C, 0, (word)m_id, 0);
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
            m_service->SetRenderState(0x0F, 1);
            m_service->SetRenderState(0x1B, 0);
        }
        else
        {
            m_service->SetRenderState(0x0F, 0);
            m_service->SetRenderState(0x1B, 1);
            m_service->SetRenderState(0x13, 2);
            m_service->SetRenderState(0x14, 4);
        }
        m_service->SetRenderState(0x0E, 0);
        m_service->SetRenderState(0x07, 1);
        m_service->DrawGridSprite(m_value[0], reinterpret_cast<dword &>(m_value[1]), m_value[2], 0.015f,
                                  m_spriteTexture, 1.0f, 1, 1, 0);
        m_service->SetRenderState(0x0F, 0);
        m_service->SetRenderState(0x1B, 0);
        m_service->SetRenderState(0x0E, 1);
        m_service->SetRenderState(0x07, 1);
    }

    if (m_drawKnippel)
        m_service->RenderCoreItem(m_id);

    if (m_drawTrail)
    {
        m_service->SetRenderState(0x0F, 0);
        m_service->SetRenderState(0x1B, 1);
        m_service->SetRenderState(0x13, 5);
        m_service->SetRenderState(0x14, 2);
        m_service->SetRenderState(0x0E, 0);
        m_service->SetRenderState(0x07, 1);

        float alpha = 0.028f;
        for (int i = 0; i < 4; ++i)
        {
            VEC3_UNION *point = &m_trail.m_points[i];
            m_service->DrawGridSprite(point->x, reinterpret_cast<dword &>(point->y), point->z, alpha, m_effectTexture,
                                      1.0f, 4, 4, m_trail.m_frameParity + i + 5);
            alpha -= 0.0056000003f;
        }

        m_service->SetRenderState(0x1B, 0);
        m_service->SetRenderState(0x0E, 1);
        m_service->SetRenderState(0x07, 1);
    }

    if (m_drawCloud)
    {
        if (!m_specialShot)
        {
            m_service->SetRenderState(0x0F, 1);
            m_service->SetRenderState(0x1B, 0);
        }
        else
        {
            m_service->SetRenderState(0x0F, 0);
            m_service->SetRenderState(0x1B, 1);
            m_service->SetRenderState(0x13, 2);
            m_service->SetRenderState(0x14, 4);
        }
        m_service->SetRenderState(0x0E, 0);
        m_service->SetRenderState(0x07, 1);

        for (int i = 0; i < 4; ++i)
        {
            BALLISTIC_CLOUD_RECORD *record = &m_cloud.m_records[i];
            reinterpret_cast<BALLISTIC_SERVICE_VIEW *>(m_service)->DrawGridSprite(
                m_value[0] + record->pos[0], m_value[1] + record->pos[1], m_value[2] + record->pos[2], 0.03f,
                m_effectTexture, 1.0f, 1, 1, 0);
        }

        m_service->SetRenderState(0x0F, 0);
        m_service->SetRenderState(0x1B, 0);
        m_service->SetRenderState(0x0E, 1);
        m_service->SetRenderState(0x07, 1);
    }

    return 0;
}
