#include <windows.h>
#include "engine_views.h"
#include "vec3.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "FALL.h"
#include "message_cursor.h"

static char g_sea[] = "sea";
static char g_island[] = "island";
static char g_fort[] = "fort";
static char g_model[] = "model";
static char g_alphablender[] = "alphablender";
static char g_strAlphaParam[] = "l";

static inline VEC3_UNION MakeVec3(float x, float y, float z)
{
    VEC3_UNION v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

static inline VEC3_UNION operator+(const VEC3_UNION &left, const VEC3_UNION &right)
{
    return MakeVec3(left.x + right.x, left.y + right.y, left.z + right.z);
}

static inline VEC3_UNION operator-(const VEC3_UNION &left, const VEC3_UNION &right)
{
    return MakeVec3(left.x - right.x, left.y - right.y, left.z - right.z);
}

static inline VEC3_UNION operator-(const VEC3_UNION &value)
{
    return MakeVec3(-value.x, -value.y, -value.z);
}

static inline VEC3_UNION operator*(const VEC3_UNION &value, float scale)
{
    return MakeVec3(value.x * scale, value.y * scale, value.z * scale);
}

static inline VEC3_UNION operator*(float scale, const VEC3_UNION &value)
{
    return MakeVec3(scale * value.x, scale * value.y, scale * value.z);
}

static inline VEC3_UNION operator/(const VEC3_UNION &value, float scale)
{
    return MakeVec3(value.x / scale, value.y / scale, value.z / scale);
}

static inline float Dot(const VEC3_UNION &left, const VEC3_UNION &right)
{
    return left.x * right.x + left.y * right.y + left.z * right.z;
}

static inline VEC3_UNION Cross(const VEC3_UNION &left, const VEC3_UNION &right)
{
    return MakeVec3(left.y * right.z - left.z * right.y, left.z * right.x - left.x * right.z,
                    left.x * right.y - left.y * right.x);
}

struct FALL_MESSAGE_0E
{
    MESSAGE_HEAD head;       // +0x00 .. +0x0F
    dword flags;             // +0x10
    float velocityX;         // +0x14
    float velocityY;         // +0x18
    float velocityZ;         // +0x1C
    float angularVelocityX;  // +0x20
    float angularVelocityY;  // +0x24
    float angularVelocityZ;  // +0x28
    float mass;              // +0x2C
};

// Call-compatible view for SERVICE slot +0x7C: the shared SERVICE header leaves
// v31 without its parameter list.
class SERVICE_QUERY_COLLISION
{
public:
    virtual ~SERVICE_QUERY_COLLISION();
    virtual void unkSlot04();
    virtual void unkSlot08();
    virtual void unkSlot0C();
    virtual void unkSlot10();
    virtual void unkSlot14();
    virtual void unkSlot18();
    virtual void unkSlot1C();
    virtual void unkSlot20();
    virtual void unkSlot24();
    virtual void unkSlot28();
    virtual void unkSlot2C();
    virtual void unkSlot30();
    virtual void unkSlot34();
    virtual void unkSlot38();
    virtual void unkSlot3C();
    virtual void unkSlot40();
    virtual void unkSlot44();
    virtual void unkSlot48();
    virtual void unkSlot4C();
    virtual void unkSlot50();
    virtual void unkSlot54();
    virtual void unkSlot58();
    virtual void unkSlot5C();
    virtual void unkSlot60();
    virtual void unkSlot64();
    virtual void unkSlot68();
    virtual void unkSlot6C();
    virtual void unkSlot70();
    virtual void unkSlot74();
    virtual void unkSlot78();
    virtual dword QueryCollision(VEC3_UNION *pos, VEC3_UNION *velocity, VEC3_UNION *extent, void *out, dword count,
                                 dword *targets);
};

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new FALL;
}

dword FALL::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->v59(m_api->v50(), 2);
    if (!m_service)
        return 0;

    m_flags = 0x11;
    VEC3_UNION zeroVec;
    zeroVec.x = 0.0f;
    zeroVec.y = 0.0f;
    zeroVec.z = 0.0f;
    unk_vec3 = zeroVec;
    return 1;
}

dword FALL::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    FALL_MESSAGE_CURSOR cursor;
    cursor.words = &((MESSAGE_CURSOR *)pData)->payload.word.word0;
    if (((MESSAGE_CURSOR *)pData)->head.type == 0x0E)
    {
        m_state = *cursor.words++;
        m_velocity.x = *cursor.floats++;
        m_velocity.y = *cursor.floats++;
        m_velocity.z = *cursor.floats++;
        m_angularVelocity.x = *cursor.floats++;
        m_angularVelocity.y = *cursor.floats++;
        m_angularVelocity.z = *cursor.floats;
        m_mass = cursor.floats[1];
    }
    return 1;
}

dword FALL::Execute(dword delta)
{
    float dt = (float)delta * 0.001f;

    FALL_SCAN_OUT scanOut;
    dword *idList = m_api->v85(m_id, &scanOut);
    dword ids[256];
    memcpy(ids, idList, scanOut.count * sizeof(dword));
    dword targetId = ids[1];

    VEC3_UNION angularStep = dt * m_angularVelocity;

    VEC3_UNION linearStep = dt * m_velocity;
    float deltaX = linearStep.x;
    float deltaY = linearStep.y;
    float deltaZ = linearStep.z;

    if (m_state & 0x100)
    {
        float factor = (float)fabs(m_angularVelocity.z) * 0.1f - 0.03f;
        if (factor < 0.0f)
            factor = 0.0f;
        deltaY = linearStep.y * factor;
        if (factor == 0.0f)
            deltaY = dt * 0.05f;

        if (m_angularVelocity.z < 0.0f)
            m_angularVelocity.z = m_angularVelocity.z - ((float)pow(1.2f, dt) - 1.0f);
        else
            m_angularVelocity.z = ((float)pow(1.2f, dt) - 1.0f) + m_angularVelocity.z;
    }

    VEC3_UNION pos;
    pos.x = m_values.pos.x + deltaX;
    pos.y = m_values.pos.y + deltaY;
    pos.z = m_values.pos.z + deltaZ;

    m_values.pos.x = deltaX + m_values.pos.x;
    m_values.pos.y = deltaY + m_values.pos.y;
    m_values.pos.z = deltaZ + m_values.pos.z;

    m_values.vel = m_values.vel + angularStep;

    m_service->v37(targetId);
    m_service->v37(m_id);

    FALL_OBJECT *obj = (FALL_OBJECT *)m_api->v40(targetId);
    if (!obj)
        return (dword)-1;

    SEA_HEIGHT_API *sea = (SEA_HEIGHT_API *)m_api->v40(m_api->v42(g_sea, 0));

    if (!sea || (m_state & 4))
    {
        m_velocity.y = m_velocity.y - dt;
    }
    else
    {
        VEC3_UNION accel = MakeVec3(0.0f, 0.0f, 0.0f);
        VEC3_UNION torque = MakeVec3(0.0f, 0.0f, 0.0f);
        VEC3_UNION pt;

        for (int i = 0; i < 4; ++i)
        {
            pt.x = (float)i * m_halfExtentX * 0.6666667f - m_halfExtentX;

            for (int j = 0; j < 4; ++j)
            {
                pt.z = (float)j * m_halfExtentZ * 0.6666667f - m_halfExtentZ;

                for (int k = 0; k < 4; ++k)
                {
                    pt.y = (float)k * m_halfExtentY * 0.6666667f - m_halfExtentY;

                    VEC3_UNION own;
                    own.x = pt.x * m_matrix[0] + pt.y * m_matrix[4] + pt.z * m_matrix[8] + m_matrix[12];
                    own.y = pt.y * m_matrix[5] + pt.z * m_matrix[9] + pt.x * m_matrix[1] + m_matrix[13];
                    own.z = pt.x * m_matrix[2] + pt.y * m_matrix[6] + pt.z * m_matrix[10] + m_matrix[14];

                    VEC3_UNION other;
                    other.x = pt.y * obj->matrix[4] + pt.z * obj->matrix[8] + pt.x * obj->matrix[0] + obj->matrix[12];
                    other.y = pt.x * obj->matrix[1] + pt.y * obj->matrix[5] + pt.z * obj->matrix[9] + obj->matrix[13];
                    other.z = pt.y * obj->matrix[6] + pt.z * obj->matrix[10] + pt.x * obj->matrix[2] + obj->matrix[14];

                    float nextAccelY;
                    if (own.y - sea->GetHeight(own.x, own.z) >= 0.0f)
                    {
                        nextAccelY = accel.y;
                    }
                    else
                    {
                        float buoyantAccelY = 1.0f / m_mass + accel.y;
                        VEC3_UNION dragAccel = m_velocity * 3.0f;
                        accel.x = accel.x - dragAccel.x;
                        nextAccelY = buoyantAccelY - dragAccel.y;
                        accel.z = accel.z - dragAccel.z;

                        float extentLength = (float)sqrt(m_halfExtentX * m_halfExtentX + m_halfExtentY * m_halfExtentY
                                                         + m_halfExtentZ * m_halfExtentZ);
                        VEC3_UNION buoyancyAxis;
                        buoyancyAxis.x = m_matrix[1] / m_mass;
                        buoyancyAxis.y = m_matrix[5] / m_mass;
                        buoyancyAxis.z = m_matrix[9] / m_mass;
                        torque = torque + Cross(pt, buoyancyAxis) * 10.0f / extentLength;

                        VEC3_UNION diff = other - own;
                        VEC3_UNION local;
                        local.x = diff.y * m_matrix[1] + diff.z * m_matrix[2] + diff.x * m_matrix[0];
                        local.y = diff.x * m_matrix[4] + diff.y * m_matrix[5] + diff.z * m_matrix[6];
                        local.z = diff.x * m_matrix[8] + diff.y * m_matrix[9] + diff.z * m_matrix[10];
                        torque = torque
                                 + Cross(pt, local) * 30.0f
                                       / (m_halfExtentX * m_halfExtentX + m_halfExtentY * m_halfExtentY
                                          + m_halfExtentZ * m_halfExtentZ);
                        torque = torque - m_angularVelocity * 5.0f;
                    }

                    accel.y = nextAccelY - 1.0f;

                    VEC3_UNION upAxis = MakeVec3(m_matrix[1], m_matrix[5], m_matrix[9]);
                    torque = torque
                             + Cross(pt, -upAxis) * 10.0f
                                   / (float)sqrt(m_halfExtentX * m_halfExtentX + m_halfExtentY * m_halfExtentY
                                                 + m_halfExtentZ * m_halfExtentZ);
                }
            }
        }

        accel = accel * 0.015625f;
        torque = torque * 0.015625f;
        m_velocity = m_velocity + accel * dt;
        m_angularVelocity = m_angularVelocity + torque * dt;
        m_angularVelocity.y = 0.0f;
    }

    if ((m_state & 2) == 0)
    {
        long targets[4];
        int targetCount = 0;

        targets[targetCount] = m_api->v05(g_island, 0);
        if (targets[targetCount] != -1)
            targetCount++;
        targets[targetCount] = m_api->v05(g_fort, 0);
        if (targets[targetCount] != -1)
            targetCount++;
        if (m_state & 1)
            targets[targetCount] = m_api->v05(g_model, 0);
        if (targets[targetCount] != -1)
            targetCount++;
        targets[targetCount] = -1;

        VEC3_UNION scanVelocity = m_values.vel;
        VEC3_UNION scanExtent = MakeVec3(m_halfExtentX * 8.0f, m_halfExtentY * 8.0f, m_halfExtentZ * 8.0f);

        dword scanResult = 0;
        obj->flags = obj->flags & ~8;
        if (((SERVICE_QUERY_COLLISION *)m_service)
                ->QueryCollision(&pos, &scanVelocity, &scanExtent, &scanResult, 4, (dword *)targets))
        {
            VEC3_UNION hitPos = pos;
            float bestFrac = 1.0f;
            VEC3_UNION nextVelocity = m_velocity;
            VEC3_UNION nextAngularVelocity = m_angularVelocity;

            dword handle = obj->m_handle;
            int groups = (int)m_service->v20(handle);

            for (int gi = 0; gi < groups; ++gi)
            {
                FALL_POINT *points = 0;
                void *otherInfo = 0;
                FALL_GROUP *group = (FALL_GROUP *)m_service->v21(&points, &otherInfo, handle, gi);
                int count = group->count;

                for (int pi = 0; pi < count; ++pi)
                {
                    FALL_POINT *point = points + pi;

                    VEC3_UNION other;
                    other.x = point->z * obj->matrix[8] + point->y * obj->matrix[4] + point->x * obj->matrix[0]
                              + obj->matrix[12];
                    other.y = point->z * obj->matrix[9] + point->y * obj->matrix[5] + point->x * obj->matrix[1]
                              + obj->matrix[13];
                    other.z = point->z * obj->matrix[10] + point->y * obj->matrix[6] + point->x * obj->matrix[2]
                              + obj->matrix[14];

                    VEC3_UNION own;
                    own.x = point->z * m_matrix[8] + point->y * m_matrix[4] + point->x * m_matrix[0] + m_matrix[12];
                    own.y = point->z * m_matrix[9] + point->y * m_matrix[5] + point->x * m_matrix[1] + m_matrix[13];
                    own.z = point->z * m_matrix[10] + point->y * m_matrix[6] + point->x * m_matrix[2] + m_matrix[14];

                    VEC3_UNION hitPoint;
                    VEC3_UNION normal;
                    dword hitFlag;
                    dword hitParam;

                    float frac = m_service->v32(other.f, own.f, &hitPoint, &hitFlag, &hitParam, normal.f, 0, targets);

                    if (frac <= bestFrac)
                    {
                        bestFrac = frac;
                        float hitScale = 1.0f - frac + 0.03f;
                        hitPos = pos + (other - own) * hitScale;

                        VEC3_UNION incomingVelocity = m_velocity;
                        float normalDot = normal.x * incomingVelocity.x + incomingVelocity.y * normal.y
                                          + incomingVelocity.z * normal.z;
                        VEC3_UNION reflected = incomingVelocity - normal * (normalDot + normalDot);
                        float velocityLength = (float)sqrt(incomingVelocity.x * incomingVelocity.x
                                                           + incomingVelocity.z * incomingVelocity.z
                                                           + incomingVelocity.y * incomingVelocity.y);
                        float reflectedLength = (float)sqrt(reflected.x * reflected.x + reflected.z * reflected.z
                                                            + reflected.y * reflected.y);
                        float velocityDirX = incomingVelocity.x / velocityLength;
                        float velocityDirY = incomingVelocity.y / velocityLength;
                        float reflectedDirX = reflected.x / reflectedLength;
                        float reflectedDirY = reflected.y / reflectedLength;
                        float scale = (reflectedDirX * velocityDirX
                                       + reflected.z / reflectedLength * (incomingVelocity.z / velocityLength)
                                       + reflectedDirY * velocityDirY + 1.0f)
                                      * 0.5f;
                        nextVelocity = reflected * scale;

                        VEC3_UNION pointVec = MakeVec3(point->x, point->y, point->z);
                        VEC3_UNION impulse = hitPos - pos;
                        VEC3_UNION local;
                        local.x = impulse.y * m_matrix[1] + impulse.z * m_matrix[2] + impulse.x * m_matrix[0];
                        local.y = impulse.x * m_matrix[4] + impulse.y * m_matrix[5] + impulse.z * m_matrix[6];
                        local.z = impulse.x * m_matrix[8] + impulse.y * m_matrix[9] + impulse.z * m_matrix[10];
                        float extentLength = (float)sqrt(m_halfExtentX * m_halfExtentX + m_halfExtentY * m_halfExtentY
                                                         + m_halfExtentZ * m_halfExtentZ);
                        nextAngularVelocity = Cross(pointVec, local) * 30.0f / extentLength;
                    }
                }
            }

            m_angularVelocity = nextAngularVelocity;
            m_velocity = nextVelocity;
            pos = hitPos;
        }
    }

    obj->flags = obj->flags | 8;
    m_values.pos = pos;

    if (pos.y < -3.0f)
    {
        dword alphaId = m_api->v42(g_alphablender, 0);
        for (int i = 1; i < (int)scanOut.count; ++i)
        {
            dword id = ids[i];
            FALL_OBJECT *otherObj = (FALL_OBJECT *)m_api->v40(id);
            (VAPI_EVENT_OF(m_api))(m_api, 0x10005, alphaId, 0, g_strAlphaParam, otherObj->m_handle);
            m_api->v37(id);
        }
        (VAPI_CMD_OF(m_api))(m_api, 0x0C, 0, (word)m_id, 0);
    }
    return 1;
}
