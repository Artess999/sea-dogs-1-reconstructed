#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "SHIP.h"

void SHIP::PointMove()
{
    try
    {
        if ((m_wakeLeftScore - m_wakeRightScore) * m_waypointTurnDir < 0.0 && m_wakeRightScore + m_wakeLeftScore > 0.3f
            && (m_wakeLeftScore / m_wakeRightScore > 4.0f || m_wakeRightScore / m_wakeLeftScore > 4.0f))
        {
            m_waypointTurnDir = 0.0f;
        }

        if (m_waypointTurnDir == 0.0f)
        {
            float frontCosine;
            {
                CVECTOR side(m_matrix.m00, m_matrix.m01, m_matrix.m02);
                float dot = (!(((CVECTOR *)m_waypoints)[m_waypointIndex] - m_state.m_pos)) | side;
                m_state.m_steer = dot + dot;
                m_state.m_steer = (dot + dot) * (dot + dot) * (dot + dot);
            }
            {
                CVECTOR forward(m_matrix.m20, m_matrix.m21, m_matrix.m22);
                frontCosine = (!(((CVECTOR *)m_waypoints)[m_waypointIndex] - m_state.m_pos)) | forward;
            }

            if (frontCosine < 0.5f)
            {
                if (m_state.m_steer < 0.0)
                    m_state.m_steer = -9.0f;
                else
                    m_state.m_steer = 9.0f;
            }

            if (m_wakeRightScore + m_wakeLeftScore != 0.0)
            {
                float dist = (float)sqrt(~(((CVECTOR *)m_waypoints)[m_waypointIndex] - m_state.m_pos));

                if (dist > 1.0f && frontCosine < -0.3f
                    && (m_wakeLeftScore / m_wakeRightScore > 4.0f || m_wakeRightScore / m_wakeLeftScore > 4.0f)
                    && (m_wakeLeftScore - m_wakeRightScore) * m_state.m_steer < 0.0)
                {
                    if (m_wakeLeftScore == 0.0)
                        m_waypointTurnDir = -1.0f;
                    else
                        m_waypointTurnDir = 1.0f;
                }
            }

            {
                float dist = (float)sqrt(~(((CVECTOR *)m_waypoints)[m_waypointIndex] - m_state.m_pos));

                if ((int)m_waypointIndex + 1 < (int)m_waypointCount && dist < 1.7f && dist > 0.33f)
                {
                    CVECTOR curDir = !(((CVECTOR *)m_waypoints)[m_waypointIndex] - m_state.m_pos);
                    CVECTOR nextDir =
                        !(((CVECTOR *)m_waypoints)[m_waypointIndex + 1] - ((CVECTOR *)m_waypoints)[m_waypointIndex]);
                    float cosAngle = curDir.x * nextDir.x + curDir.y * nextDir.y + curDir.z * nextDir.z;
                    float angle = (float)acos(cosAngle);

                    float forwardX = m_matrix.m20;
                    float forwardY = m_matrix.m21;
                    float forwardZ = m_matrix.m22;
                    CVECTOR forward(forwardX, forwardY, forwardZ);

                    m_state.m_sailState =
                        (((0.2f / m_state.m_speed.z) * 0.636942625f) / angle)
                            * ((!(((CVECTOR *)m_waypoints)[m_waypointIndex] - m_state.m_pos)) | forward)
                        + 0.1f;
                }
            }
        }
        else
        {
            m_state.m_steer = m_waypointTurnDir;
            m_state.m_sailState = 0.1f;

            CVECTOR forward(m_matrix.m20, m_matrix.m21, m_matrix.m22);
            CVECTOR &waypoint = ((CVECTOR *)m_waypoints)[m_waypointIndex];
            CVECTOR &pos = m_state.m_pos;
            CVECTOR delta = CVECTOR(waypoint.x - pos.x, waypoint.y - pos.y, waypoint.z - pos.z);
            float dist = (float)sqrt(~delta);
            float dot = (delta / dist) | forward;

            if (dot > 0.5f)
                m_waypointTurnDir = 0.0f;
        }

        {
            CVECTOR &pos = m_state.m_pos;
            CVECTOR &cur = ((CVECTOR *)m_waypoints)[m_waypointIndex];
            CVECTOR &waypoint = ((CVECTOR *)m_waypoints)[m_waypointIndex];
            CVECTOR delta = CVECTOR(waypoint.x - pos.x, waypoint.y - pos.y, waypoint.z - pos.z);
            float dist = (float)sqrt(~delta);
            CVECTOR curDir = CVECTOR(delta / dist);

            if ((int)m_waypointIndex + 1 < (int)m_waypointCount)
            {
                CVECTOR &nextPos = m_state.m_pos;
                CVECTOR &next = ((CVECTOR *)m_waypoints)[(int)m_waypointIndex + 1];
                CVECTOR nextDelta = CVECTOR(next.x - nextPos.x, next.y - nextPos.y, next.z - nextPos.z);
                float nextDist = (float)sqrt(~nextDelta);
                CVECTOR nextDir = CVECTOR(nextDelta / nextDist);

                if (nextDir.x * curDir.x + nextDir.y * curDir.y + nextDir.z * curDir.z < 0.5f)
                    m_waypointIndex = (int)m_waypointIndex + 1;
            }
            else
            {
                float dist = (float)sqrt(~(cur - m_state.m_pos));
                if (dist < 1.7f)
                    m_waypointIndex = (int)m_waypointIndex + 1;
            }
        }

        if ((m_state.m_flags & 2) != 0 && m_waypointElapsed > 15.0f)
        {
            if (m_waypoints)
            {
                delete[] (CVECTOR *)m_waypoints;
                m_waypoints = 0;
            }
            m_waypointCount = 0;
        }
        else if ((int)m_waypointIndex >= (int)m_waypointCount
                 || (((m_state.m_flags & 0x2C) != 0) && (m_waypointElapsed > 15.0f || m_avoidingEnemy == 0))
                 || ((m_state.m_flags & 0x2E) == 0))
        {
            if (m_waypoints)
            {
                delete[] (CVECTOR *)m_waypoints;
                m_waypoints = 0;
            }
            m_waypointCount = 0;

            if ((m_state.m_flags & 0x0A) != 0)
            {
                m_state.m_flags = m_state.m_flags & ~2u;
                if ((m_state.m_flags & 8) == 0)
                    m_state.m_sailState = 0.0f;
            }
        }

        float extraTurn = 0.0f;
        float factor = ((m_forwardRayScore - 0.5f) * 1.6666666f) / m_state.m_speed.z;
        if (factor < 0.0)
            factor = 0.0f;
        if (factor > 1.0)
            factor = 1.0f;
        m_state.m_sailState = m_state.m_sailState * factor;

        if (m_state.m_steer < 0.0)
        {
            factor = 1.0f - (m_wakeLeftScore - 0.2f) * m_state.m_speed.z * 1.6666666f;
            if (factor < 0.0)
                factor = 0.0f;
            if (factor > 1.0)
                factor = 1.0f;
        }
        else
        {
            factor = 1.0f - (m_wakeRightScore - 0.2f) * m_state.m_speed.z * 1.6666666f;
            if (factor < 0.0)
                factor = 0.0f;
            if (factor > 1.0)
                factor = 1.0f;
        }
        m_state.m_steer = m_state.m_steer * factor;

        if (m_forwardRayScore < 1.0f)
        {
            extraTurn = (((m_wakeLeftScore - m_wakeRightScore) * 0.5f) / m_forwardRayScore)
                        * (((m_wakeRightScore + m_wakeLeftScore) * (m_wakeRightScore + m_wakeLeftScore))
                           * ((m_wakeRightScore + m_wakeLeftScore) * (m_wakeRightScore + m_wakeLeftScore)));
        }
        m_state.m_steer = m_state.m_steer + extraTurn;
    }
    catch (int errorValue)
    {
        g_log->AppendTrace((void *)errorValue);
        g_log->AppendTrace((void *)"SHIP::PointMove()");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)"SHIP::PointMove()");
        throw;
    }
}

// Full reconstruction of SHIP::OnWave(float value) (reference 0x1000D990).
//
// Assumed existing context: SHIP.h and the module includes are already present.
//
// Required SHIP.h additions/signature fixes for this translation:
//   VAPI::v05(char * name, dword a) -> dword                 (vtable +0x14)
//   VAPI::v41(dword a) -> dword                              (vtable +0xA4)
//   VAPI::v43() already returns dword                         (vtable +0xAC)
//   SERVICE::QueryCollision(CVECTOR * pos, CVECTOR * ang, float * box,
//                       int * count, dword flags, dword * types) -> void *
//                                                                 (vtable +0x7C)
//   SHIP_MESH_RESULT needs: dword m_vertexCount;                 (+0x08)
//     (the existing dword m_triangleCount stays at +0x0C)
//
// The reference returns a pointer from SERVICE2 slot 0x7C to an array of
// 8-byte collision records:
//   +0x00 dword entity id
//   +0x04 low 16 bits: triangle index, high 16 bits: mesh group index
//
// Note on the local array allocations in the island/fort block:
// reference allocates ten arrays and frees all ten.  The sixth allocation
// (a CVECTOR[n] kept in stack slot [ebp-22Ch]) is allocated and deleted
// without any read or write in the reference; unusedScratch preserves that
// allocation/free sequence.  scratchVec/scratchScalar are zeroed per record
// in the reference and are not read afterwards; they are preserved as well.

struct SHIP_COLLISION_RECORD
{
    dword m_entityId;           // +0x00
    unsigned short m_triangle;  // +0x04 low 16 bits
    unsigned short m_group;     // +0x06 high 16 bits
};

struct SHIP_ROT_AXES
{
    float worldXX;  //  sinZ*sinX*sinY + cosZ*cosY
    float worldXY;  //  cosZ*sinX*sinY - sinZ*cosY
    float worldXZ;  //  cosX*sinY
    float worldYX;  //  sinZ*cosX
    float worldYY;  //  cosZ*cosX
    float worldYZ;  // -sinX
    float worldZX;  //  sinZ*sinX*cosY - cosZ*sinY
    float worldZY;  //  cosZ*sinX*cosY + sinZ*sinY
    float worldZZ;  //  cosX*cosY
};

static SHIP_ROT_AXES SHIP_MakeRotAxes(const CVECTOR &ang)
{
    double cosY = cos((double)ang.y);
    double sinY = sin((double)ang.y);
    float cosX = (float)cos((double)ang.x);
    double sinX = sin((double)ang.x);
    float cosZ = (float)cos((double)ang.z);
    double sinZ = sin((double)ang.z);

    SHIP_ROT_AXES axes;
    axes.worldXX = (float)(sinZ * sinX * sinY + cosZ * cosY);
    axes.worldXY = (float)(cosZ * sinX * sinY - sinZ * cosY);
    axes.worldXZ = (float)(cosX * sinY);
    axes.worldYX = (float)(sinZ * cosX);
    axes.worldYY = (float)(cosZ * cosX);
    axes.worldYZ = (float)(-sinX);
    axes.worldZX = (float)(sinZ * sinX * cosY - cosZ * sinY);
    axes.worldZY = (float)(cosZ * sinX * cosY + sinZ * sinY);
    axes.worldZZ = (float)(cosX * cosY);
    return axes;
}

static inline CVECTOR SHIP_SubVec(const CVECTOR &lhs, const CVECTOR &rhs)
{
    return CVECTOR(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z);
}

static inline CVECTOR SHIP_CrossVec(const CVECTOR &lhs, const CVECTOR &rhs)
{
    return CVECTOR(lhs.y * rhs.z - lhs.z * rhs.y, lhs.z * rhs.x - lhs.x * rhs.z, lhs.x * rhs.y - lhs.y * rhs.x);
}

static float SHIP_LenSqVec(const CVECTOR &vec)
{
    return vec.x * vec.x + vec.y * vec.y + vec.z * vec.z;
}

static CVECTOR SHIP_NormalizeVec(const CVECTOR &vec)
{
    float length = (float)sqrt(SHIP_LenSqVec(vec));
    return CVECTOR(vec.x / length, vec.y / length, vec.z / length);
}

static inline CVECTOR SHIP_TransformMeshVertex(const SHIP_MESH_VERTEX &vertex, const SHIP_MATRIX &matrix)
{
    CVECTOR point;
    point.x = vertex.x * matrix.m00 + vertex.y * matrix.m10 + vertex.z * matrix.m20 + matrix.m30;
    point.y = vertex.z * matrix.m21 + vertex.x * matrix.m01 + vertex.y * matrix.m11 + matrix.m31;
    point.z = vertex.z * matrix.m22 + vertex.x * matrix.m02 + vertex.y * matrix.m12 + matrix.m32;
    return point;
}

static void SHIP_BuildBoundsXZ(const CVECTOR &pos, const GAME_MATRIX &matrix, float boxX, float boxZ,
                               CVECTOR corners[4])
{
    float sideOffsetX = boxX * matrix.m00;
    float forwardOffsetX = boxZ * matrix.m20;
    float sideOffsetZ = boxX * matrix.m02;
    float forwardOffsetZ = boxZ * matrix.m22;

    corners[0] = CVECTOR(sideOffsetX + forwardOffsetX + pos.x, pos.y, sideOffsetZ + forwardOffsetZ + pos.z);
    corners[1] = CVECTOR(sideOffsetX - forwardOffsetX + pos.x, pos.y, sideOffsetZ - forwardOffsetZ + pos.z);
    corners[2] = CVECTOR(-sideOffsetX - forwardOffsetX + pos.x, pos.y, -sideOffsetZ - forwardOffsetZ + pos.z);
    corners[3] = CVECTOR(forwardOffsetX - sideOffsetX + pos.x, pos.y, forwardOffsetZ - sideOffsetZ + pos.z);
}

void SHIP::OnWave(float value)
{
    // -----------------------------------------------------------------------
    // Current-state rotation axes (same entries as SHIP::Update).
    // -----------------------------------------------------------------------
    SHIP_ROT_AXES curAxes = SHIP_MakeRotAxes(m_state.m_ang);

    // -----------------------------------------------------------------------
    // Ship-vs-ship OBB collision loop.
    // -----------------------------------------------------------------------
    CVECTOR shipCorners[4];
    SHIP_BuildBoundsXZ(m_state.m_pos, m_matrix, m_boundsB.x, m_boundsB.z, shipCorners);
    float savedPosY = m_state.m_pos.y;

    for (int shipId = (int)m_api->FindEntityByServiceId(m_serviceId); shipId != -1;
         shipId = (int)m_api->SelectNextEntity())
    {
        if ((dword)shipId == m_id)
            continue;

        SHIP *other = (SHIP *)(dword)m_api->GetEntity((dword)shipId);

        if (other->m_owner->m_ship.m_hullCur <= 0)
            continue;
        if (!(other->m_boundsB.x * -0.5f < other->m_state.m_pos.y))
            continue;

        float dx = other->m_state.m_pos.x - m_state.m_pos.x;
        float dy = other->m_state.m_pos.y - m_state.m_pos.y;
        float dz = other->m_state.m_pos.z - m_state.m_pos.z;
        float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);

        if (!(other->m_radius + m_radius > dist && m_owner->m_ship.m_hullCur > 0))
            continue;

        // Collision response mass ratio: other's box norm over both boxes.
        float ratio = (other->m_boundsB.x * other->m_boundsB.x + other->m_boundsB.y * other->m_boundsB.y
                       + other->m_boundsB.z * other->m_boundsB.z)
                      / (m_boundsB.x * m_boundsB.x + other->m_boundsB.x * other->m_boundsB.x + m_boundsB.y * m_boundsB.y
                         + m_boundsB.z * m_boundsB.z + other->m_boundsB.y * other->m_boundsB.y
                         + other->m_boundsB.z * other->m_boundsB.z);

        CVECTOR otherCorners[4];
        SHIP_BuildBoundsXZ(other->m_state.m_pos, other->m_matrix, other->m_boundsB.x, other->m_boundsB.z, otherCorners);

        // ---- First SAT: a ship corner inside the other ship polygon. ------
        int ownCornerIdx;
        for (ownCornerIdx = 0; ownCornerIdx < 4; ++ownCornerIdx)
        {
            const CVECTOR &shipCorner = shipCorners[ownCornerIdx];
            int edgeIndex = 0;
            for (; edgeIndex < 4; ++edgeIndex)
            {
                int nextEdgeIndex = (edgeIndex == 3) ? 0 : (edgeIndex + 1);
                float cross = (shipCorner.x - otherCorners[edgeIndex].x)
                                  * (otherCorners[nextEdgeIndex].z - otherCorners[edgeIndex].z)
                              - (shipCorner.z - otherCorners[edgeIndex].z)
                                    * (otherCorners[nextEdgeIndex].x - otherCorners[edgeIndex].x);
                if (cross < 0.0)
                    break;
            }
            if (edgeIndex == 4)
                break;
        }

        bool applied = false;
        CVECTOR ownPenetration(0.0f, 0.0f, 0.0f);
        float ownTorque = 0.0f;

        if (ownCornerIdx < 4)
        {
            const CVECTOR &ownCorner = shipCorners[ownCornerIdx];
            float bestDistSq = 1.0e20f;

            for (int edgeIndex = 0; edgeIndex < 4; ++edgeIndex)
            {
                int nextEdgeIndex = (edgeIndex + 1) & 3;
                const CVECTOR &start = otherCorners[edgeIndex];
                const CVECTOR &end = otherCorners[nextEdgeIndex];
                float cross = (ownCorner.x - start.x) * (end.z - start.z) - (ownCorner.z - start.z) * (end.x - start.x);
                if (cross >= 0.0)
                {
                    CVECTOR diff = SHIP_SubVec(ownCorner, start);
                    CVECTOR edge = SHIP_SubVec(end, start);
                    float edgeLen = (float)sqrt(edge.LengthSq());
                    CVECTOR unit = CVECTOR().Set(edge.x / edgeLen, edge.y / edgeLen, edge.z / edgeLen);
                    float interpolation = (unit.z * diff.z + unit.y * diff.y + unit.x * diff.x)
                                          / (float)sqrt(edge.x * edge.x + edge.z * edge.z + edge.y * edge.y);
                    CVECTOR closest;
                    closest.x = edge.x * interpolation + start.x;
                    closest.y = edge.y * interpolation + start.y;
                    closest.z = edge.z * interpolation + start.z;

                    CVECTOR pen = SHIP_SubVec(closest, ownCorner);
                    float distSq = pen.x * pen.x + pen.y * pen.y + pen.z * pen.z;
                    if (distSq < bestDistSq)
                    {
                        bestDistSq = distSq;
                        ownPenetration = pen;

                        float relativeX = closest.x - m_state.m_pos.x;
                        float relativeY = closest.y - m_state.m_pos.y;
                        float relativeZ = closest.z - m_state.m_pos.z;
                        ownTorque = relativeX * m_matrix.m20 + relativeY * m_matrix.m21 + relativeZ * m_matrix.m22;
                        float localXdot =
                            relativeX * m_matrix.m00 + relativeY * m_matrix.m01 + relativeZ * m_matrix.m02;
                        if (localXdot > 0.0)
                            ownTorque = -ownTorque;
                    }
                }
            }

            // Apply first response.
            m_state.m_pos.x += ownPenetration.x * 0.5f * ratio;
            m_state.m_pos.y += ownPenetration.y * 0.5f * ratio;
            m_state.m_pos.z += ownPenetration.z * 0.5f * ratio;

            m_state.m_speed.x +=
                (ownPenetration.x * m_matrix.m00 + ownPenetration.z * m_matrix.m20) * ratio * value * 0.0099999998f;
            m_state.m_speed.z +=
                (ownPenetration.z * m_matrix.m22 + ownPenetration.x * m_matrix.m02) * ratio * value * 0.0099999998f;

            float angStep = ratio * value * 0.1f;
            if (ownTorque < 0.0)
                m_state.m_angSpeed.y -= angStep;
            else
                m_state.m_angSpeed.y += angStep;

            applied = true;
        }

        // ---- Second SAT: another ship corner inside our ship polygon. -----
        int otherCornerIdx = -1;
        for (int otherCornerCandidate = 0; otherCornerCandidate < 4; ++otherCornerCandidate)
        {
            const CVECTOR &otherCornerPoint = otherCorners[otherCornerCandidate];
            bool inside = true;
            for (int edgeIndex = 0; edgeIndex < 4; ++edgeIndex)
            {
                int nextEdgeIndex = (edgeIndex == 3) ? 0 : (edgeIndex + 1);
                float cross = (otherCornerPoint.x - shipCorners[edgeIndex].x)
                                  * (shipCorners[nextEdgeIndex].z - shipCorners[edgeIndex].z)
                              - (otherCornerPoint.z - shipCorners[edgeIndex].z)
                                    * (shipCorners[nextEdgeIndex].x - shipCorners[edgeIndex].x);
                if (cross < 0.0)
                {
                    inside = false;
                    break;
                }
            }
            if (inside)
            {
                otherCornerIdx = otherCornerCandidate;
                break;
            }
        }

        if (otherCornerIdx >= 0)
        {
            const CVECTOR &otherCorner = otherCorners[otherCornerIdx];
            float bestDistSq = 1.0e20f;
            CVECTOR secondPenetration(0.0f, 0.0f, 0.0f);
            float secondTorque = 0.0f;

            for (int edgeIndex = 0; edgeIndex < 4; ++edgeIndex)
            {
                int nextEdgeIndex = (edgeIndex + 1) & 3;
                const CVECTOR &start = shipCorners[edgeIndex];
                const CVECTOR &end = shipCorners[nextEdgeIndex];
                float cross =
                    (otherCorner.x - start.x) * (end.z - start.z) - (otherCorner.z - start.z) * (end.x - start.x);
                if (cross >= 0.0)
                {
                    CVECTOR diff = SHIP_SubVec(otherCorner, start);
                    CVECTOR edge = SHIP_SubVec(end, start);
                    float edgeLen = (float)sqrt(edge.LengthSq());
                    CVECTOR unit = CVECTOR().Set(edge.x / edgeLen, edge.y / edgeLen, edge.z / edgeLen);
                    float interpolation = (unit.z * diff.z + unit.y * diff.y + unit.x * diff.x)
                                          / (float)sqrt(edge.x * edge.x + edge.z * edge.z + edge.y * edge.y);
                    CVECTOR closest;
                    closest.x = edge.x * interpolation + start.x;
                    closest.y = edge.y * interpolation + start.y;
                    closest.z = edge.z * interpolation + start.z;

                    CVECTOR pen = SHIP_SubVec(closest, otherCorner);
                    float distSq = pen.x * pen.x + pen.y * pen.y + pen.z * pen.z;
                    if (distSq < bestDistSq)
                    {
                        bestDistSq = distSq;
                        secondPenetration = pen;

                        float relativeX = closest.x - m_state.m_pos.x;
                        float relativeY = closest.y - m_state.m_pos.y;
                        float relativeZ = closest.z - m_state.m_pos.z;
                        secondTorque = relativeX * m_matrix.m20 + relativeY * m_matrix.m21 + relativeZ * m_matrix.m22;
                        float localXdot =
                            relativeX * m_matrix.m00 + relativeY * m_matrix.m01 + relativeZ * m_matrix.m02;
                        if (localXdot > 0.0)
                            secondTorque = -secondTorque;
                    }
                }
            }

            if (applied)
            {
                // Undo the first response (position and speed only; angular
                // speed is not undone by the reference).
                m_state.m_pos.x -= ownPenetration.x * 0.5f * ratio;
                m_state.m_pos.y -= ownPenetration.y * 0.5f * ratio;
                m_state.m_pos.z -= ownPenetration.z * 0.5f * ratio;

                m_state.m_speed.x -=
                    (ownPenetration.x * m_matrix.m00 + ownPenetration.z * m_matrix.m20) * ratio * value * 0.0099999998f;
                m_state.m_speed.z -=
                    (ownPenetration.z * m_matrix.m22 + ownPenetration.x * m_matrix.m02) * ratio * value * 0.0099999998f;

                int previousCornerIndex = otherCornerIdx - 1;
                if (previousCornerIndex < 0)
                    previousCornerIndex = 3;
                int nextCornerIndex = otherCornerIdx + 1;
                if (nextCornerIndex == 4)
                    nextCornerIndex = 0;

                CVECTOR edgeA = SHIP_SubVec(otherCorners[previousCornerIndex], otherCorner);
                CVECTOR edgeB = SHIP_SubVec(otherCorners[nextCornerIndex], otherCorner);
                CVECTOR cornerDelta = SHIP_SubVec(shipCorners[ownCornerIdx], otherCorner);

                float invEdgeALength = 1.0f / (float)sqrt(edgeA.z * edgeA.z + edgeA.y * edgeA.y + edgeA.x * edgeA.x);
                float invEdgeBLength = 1.0f / (float)sqrt(edgeB.z * edgeB.z + edgeB.y * edgeB.y + edgeB.x * edgeB.x);

                float paramB = (invEdgeBLength * edgeB.z * cornerDelta.z + invEdgeBLength * edgeB.y * cornerDelta.y
                                + edgeB.x * invEdgeBLength * cornerDelta.x)
                               * invEdgeBLength;
                CVECTOR closestB;
                closestB.x = edgeB.x * paramB + otherCorner.x;
                closestB.y = paramB * edgeB.y + otherCorner.y;
                closestB.z = paramB * edgeB.z + otherCorner.z;
                CVECTOR penetrationB = SHIP_SubVec(shipCorners[ownCornerIdx], closestB);

                float paramA = (invEdgeALength * edgeA.z * cornerDelta.z + invEdgeALength * edgeA.y * cornerDelta.y
                                + edgeA.x * invEdgeALength * cornerDelta.x)
                               * invEdgeALength;
                CVECTOR closestA;
                closestA.x = edgeA.x * paramA + otherCorner.x;
                closestA.y = paramA * edgeA.y + otherCorner.y;
                closestA.z = paramA * edgeA.z + otherCorner.z;
                CVECTOR penetrationA = SHIP_SubVec(shipCorners[ownCornerIdx], closestA);

                float lengthB = (float)sqrt(penetrationB.LengthSq());
                CVECTOR normalB =
                    CVECTOR().Set(penetrationB.x / lengthB, penetrationB.y / lengthB, penetrationB.z / lengthB);
                float lengthA = (float)sqrt(penetrationA.LengthSq());
                CVECTOR normalA =
                    CVECTOR().Set(penetrationA.x / lengthA, penetrationA.y / lengthA, penetrationA.z / lengthA);
                float forwardDotB = normalB.z * m_matrix.m22 + normalB.y * m_matrix.m21 + normalB.x * m_matrix.m20;
                float forwardDotA = normalA.z * m_matrix.m22 + normalA.y * m_matrix.m21 + normalA.x * m_matrix.m20;
                if (fabs((double)forwardDotA) > fabs((double)forwardDotB))
                    secondPenetration = penetrationB;
                else
                    secondPenetration = penetrationA;

                // Reference recomputes the torque from closestA here.
                float torqueOffsetX = closestA.x - m_state.m_pos.x;
                float torqueOffsetY = closestA.y - m_state.m_pos.y;
                float torqueOffsetZ = closestA.z - m_state.m_pos.z;
                secondTorque =
                    torqueOffsetX * m_matrix.m20 + torqueOffsetY * m_matrix.m21 + torqueOffsetZ * m_matrix.m22;
                float localTorqueDot =
                    torqueOffsetX * m_matrix.m00 + torqueOffsetY * m_matrix.m01 + torqueOffsetZ * m_matrix.m02;
                if (localTorqueDot > 0.0)
                    secondTorque = -secondTorque;
            }

            // Apply second response.
            m_state.m_pos.x -= secondPenetration.x * 0.5f * ratio;
            m_state.m_pos.y -= secondPenetration.y * 0.5f * ratio;
            m_state.m_pos.z -= secondPenetration.z * 0.5f * ratio;

            m_state.m_speed.x += (secondPenetration.z * m_matrix.m20 + secondPenetration.x * m_matrix.m00) * ratio
                                 * value * 0.0099999998f;
            m_state.m_speed.z += (secondPenetration.z * m_matrix.m22 + secondPenetration.x * m_matrix.m02) * ratio
                                 * value * 0.0099999998f;

            float angStep2 = ratio * value * 0.1f;
            if (secondTorque < 0.0)
                m_state.m_angSpeed.y -= angStep2;
            else
                m_state.m_angSpeed.y += angStep2;

            if (m_state.m_speed.x > 0.039999999f)
                m_state.m_speed.x = 0.039999999f;
            if (m_state.m_speed.x < -0.039999999f)
                m_state.m_speed.x = -0.039999999f;

            PLAYER *player = m_owner;
            if (player && m_state.m_speed.z > 0.029999999f)
            {
                m_soundService->PlaySoundByName(g_strSoundShip2Ship, (dword)&m_state.m_pos, 0);

                int hullMax = player->m_ship.m_hullMax;
                int hullCur = player->m_ship.m_hullCur;
                int damageBase = hullCur + hullMax / 4;
                int damage = (int)((double)damageBase * m_state.m_speed.z * ratio * 1.25f);
                hullCur -= damage;
                player->m_ship.m_hullCur = hullCur;
                if (hullCur < 0)
                    player->m_ship.m_hullCur = 0;

                if (hullMax != 0)
                    player->m_ship.m_hullRatio = (float)player->m_ship.m_hullCur / (float)hullMax;

                if (!player->m_ship.m_hullCur)
                {
                    if (player->m_state & 2)
                        player->m_unk_08C = 0xFFFFFFFF;
                    Sink(player);
                }
            }

            float oldAngSpeedY = m_state.m_angSpeed.y;
            m_state.m_speed.z = 0.02f;
            unk_47BC = -1.0f;
            if (oldAngSpeedY > 0.1f)
                m_state.m_angSpeed.y = 0.1f;
            if (m_state.m_angSpeed.y < -0.1f)
                m_state.m_angSpeed.y = -0.1f;
        }
    }

    m_state.m_pos.y = savedPosY;

    // -----------------------------------------------------------------------
    // Island / fort triangle collision block.
    // -----------------------------------------------------------------------
    dword typeIds[3];
    typeIds[0] = m_api->FindResourceHandle(g_strEntityTypeIsland, 0);
    typeIds[1] = m_api->FindResourceHandle(g_strEntityTypeFort, 0);
    typeIds[2] = 0xFFFFFFFF;

    if (m_owner && m_owner->m_ship.m_hullCur)
    {
        int hitCount = 0;
        SHIP_COLLISION_RECORD *hits = (SHIP_COLLISION_RECORD *)m_renderService->QueryCollision(
            (dword)&m_state.m_pos, (dword)&m_state.m_ang, (dword)&m_boundsB.x, (dword)&hitCount, 0, (dword)typeIds);

        if (hits)
        {
            int hitRecordCount = hitCount;

            CVECTOR *triP0 = new CVECTOR[hitRecordCount];
            CVECTOR *triP1 = new CVECTOR[hitRecordCount];
            CVECTOR *triEdge01 = new CVECTOR[hitRecordCount];          // V1 - V0
            CVECTOR *triEdge02 = new CVECTOR[hitRecordCount];          // V2 - V0
            CVECTOR *triEdge12 = new CVECTOR[hitRecordCount];          // V2 - V1
            CVECTOR *scratchAllocation = new CVECTOR[hitRecordCount];  // allocation 6 (unused)
            CVECTOR *triNormals = new CVECTOR[hitRecordCount];
            float *triPlaneD = new float[hitRecordCount];
            CVECTOR *scratchVec = new CVECTOR[hitRecordCount];
            float *scratchScalar = new float[hitRecordCount];

            if (hitRecordCount > 0)
            {
                for (int hitIndex = 0; hitIndex < hitRecordCount; ++hitIndex)
                {
                    SHIP_ENTITY *hitEntity = (SHIP_ENTITY *)(dword)m_api->GetEntity(hits[hitIndex].m_entityId);

                    void *verts;
                    void *tris;
                    m_renderService->GetTrack((dword)&verts, (dword)&tris, hitEntity->m_meshHandle,
                                              hits[hitIndex].m_group);

                    unsigned short *indices = (unsigned short *)tris;
                    int triangleIndex = (int)hits[hitIndex].m_triangle;
                    int vertexIndex0 = (int)indices[3 * triangleIndex];
                    int vertexIndex1 = (int)indices[3 * triangleIndex + 1];
                    int vertexIndex2 = (int)indices[3 * triangleIndex + 2];

                    SHIP_MESH_VERTEX *meshVertices = (SHIP_MESH_VERTEX *)verts;
                    CVECTOR trianglePoint0 = SHIP_TransformMeshVertex(meshVertices[vertexIndex0], hitEntity->m_matrix);
                    CVECTOR trianglePoint1 = SHIP_TransformMeshVertex(meshVertices[vertexIndex1], hitEntity->m_matrix);
                    CVECTOR trianglePoint2 = SHIP_TransformMeshVertex(meshVertices[vertexIndex2], hitEntity->m_matrix);

                    triP0[hitIndex] = trianglePoint0;
                    triP1[hitIndex] = trianglePoint1;
                    triEdge01[hitIndex] = SHIP_SubVec(trianglePoint1, trianglePoint0);
                    triEdge02[hitIndex] = SHIP_SubVec(trianglePoint2, trianglePoint0);
                    triEdge12[hitIndex] = SHIP_SubVec(trianglePoint2, trianglePoint1);

                    CVECTOR crossN = SHIP_CrossVec(triEdge01[hitIndex], triEdge02[hitIndex]);
                    float normalLength = (float)sqrt(crossN.x * crossN.x + crossN.z * crossN.z + crossN.y * crossN.y);
                    CVECTOR faceNormal;
                    VecDivide(&faceNormal, &crossN, normalLength);
                    triNormals[hitIndex] = faceNormal;
                    triPlaneD[hitIndex] = faceNormal.y * trianglePoint0.y + faceNormal.z * trianglePoint0.z
                                          + faceNormal.x * trianglePoint0.x;

                    scratchScalar[hitIndex] = 0.0f;
                    scratchVec[hitIndex] = CVECTOR(0.0f, 0.0f, 0.0f);
                }
            }

            int groupCount = m_renderService->GetFrameCount(m_shipMeshHandle);
            float bestDepth = 0.0f;
            CVECTOR newPos = m_state.m_pos;
            CVECTOR savedAngSpeed = m_state.m_angSpeed;
            SHIP_ROT_AXES savedAxes = SHIP_MakeRotAxes(m_savedState.m_ang);

            for (int group = 0; group < groupCount; ++group)
            {
                void *verts;
                void *tris;
                SHIP_MESH_RESULT *mesh =
                    (SHIP_MESH_RESULT *)m_renderService->GetTrack((dword)&verts, (dword)&tris, m_shipMeshHandle, group);
                int vertexCount = mesh->m_vertexCount;
                if (vertexCount <= 0)
                    continue;

                SHIP_MESH_VERTEX *meshVertices = (SHIP_MESH_VERTEX *)verts;

                for (int vertexIndex = 0; vertexIndex < vertexCount; ++vertexIndex)
                {
                    float lx = meshVertices[vertexIndex].x + m_boundsA.x;
                    float ly = meshVertices[vertexIndex].y + m_boundsA.y;
                    float lz = meshVertices[vertexIndex].z + m_boundsA.z;

                    if (hitRecordCount <= 0)
                        continue;

                    CVECTOR savedWorld;
                    savedWorld.x =
                        lz * savedAxes.worldXZ + ly * savedAxes.worldXY + lx * savedAxes.worldXX + m_savedState.m_pos.x;
                    savedWorld.y =
                        lz * savedAxes.worldYZ + ly * savedAxes.worldYY + lx * savedAxes.worldYX + m_savedState.m_pos.y;
                    savedWorld.z =
                        lz * savedAxes.worldZZ + ly * savedAxes.worldZY + lx * savedAxes.worldZX + m_savedState.m_pos.z;

                    CVECTOR curWorld;
                    curWorld.x = lz * curAxes.worldXZ + ly * curAxes.worldXY + lx * curAxes.worldXX + m_state.m_pos.x;
                    curWorld.y = lz * curAxes.worldYZ + ly * curAxes.worldYY + lx * curAxes.worldYX + m_state.m_pos.y;
                    curWorld.z = lz * curAxes.worldZZ + ly * curAxes.worldZY + lx * curAxes.worldZX + m_state.m_pos.z;

                    for (int triangleIndex = 0; triangleIndex < hitRecordCount; ++triangleIndex)
                    {
                        const CVECTOR &normal = triNormals[triangleIndex];
                        float savedPlaneDistance = normal.x * savedWorld.x + normal.y * savedWorld.y
                                                   + normal.z * savedWorld.z - triPlaneD[triangleIndex];
                        float currentPlaneDistance = normal.x * curWorld.x + normal.y * curWorld.y
                                                     + normal.z * curWorld.z - triPlaneD[triangleIndex];

                        if (currentPlaneDistance * savedPlaneDistance < 0.0f)
                        {
                            float planeT = savedPlaneDistance / (savedPlaneDistance - currentPlaneDistance);

                            CVECTOR segmentDelta;
                            segmentDelta.x = curWorld.x - savedWorld.x;
                            segmentDelta.y = curWorld.y - savedWorld.y;
                            segmentDelta.z = curWorld.z - savedWorld.z;

                            CVECTOR hitPoint;
                            hitPoint.x = segmentDelta.x * planeT + savedWorld.x;
                            hitPoint.y = segmentDelta.y * planeT + savedWorld.y;
                            hitPoint.z = segmentDelta.z * planeT + savedWorld.z;

                            CVECTOR hitRelative = SHIP_SubVec(hitPoint, triP0[triangleIndex]);
                            const CVECTOR &edge01 = triEdge01[triangleIndex];
                            const CVECTOR &edge02 = triEdge02[triangleIndex];
                            const CVECTOR &edge12 = triEdge12[triangleIndex];

                            float cross01X = hitRelative.z * edge01.y - hitRelative.y * edge01.z;
                            float cross01Y = hitRelative.x * edge01.z - hitRelative.z * edge01.x;
                            float cross01Z = hitRelative.y * edge01.x - hitRelative.x * edge01.y;
                            float cross02X = hitRelative.y * edge02.z - hitRelative.z * edge02.y;
                            float cross02Y = hitRelative.z * edge02.x - hitRelative.x * edge02.z;
                            float cross02Z = hitRelative.x * edge02.y - hitRelative.y * edge02.x;

                            if (cross02Z * cross01Z + cross02Y * cross01Y + cross02X * cross01X >= 0.0)
                            {
                                CVECTOR hitRelativeToP1 = SHIP_SubVec(hitPoint, triP1[triangleIndex]);
                                float cross12X = hitRelativeToP1.y * edge12.z - hitRelativeToP1.z * edge12.y;
                                float cross12Y = hitRelativeToP1.z * edge12.x - hitRelativeToP1.x * edge12.z;
                                float cross12Z = hitRelativeToP1.x * edge12.y - hitRelativeToP1.y * edge12.x;

                                if (cross12Z * cross01Z + cross12Y * cross01Y + cross12X * cross01X < 0.0)
                                {
                                    float reverseX = savedWorld.x - curWorld.x;
                                    float reverseY = savedWorld.y - curWorld.y;
                                    float reverseZ = savedWorld.z - curWorld.z;
                                    float segmentLength =
                                        (float)sqrt(reverseX * reverseX + reverseZ * reverseZ + reverseY * reverseY);
                                    float depth = segmentLength * (1.0f - planeT);

                                    if (depth > bestDepth)
                                    {
                                        float dotDelta = segmentDelta.z * normal.z + segmentDelta.y * normal.y
                                                         + segmentDelta.x * normal.x;
                                        if (dotDelta < 0.0)
                                        {
                                            bestDepth = depth;

                                            CVECTOR toHitPoint = SHIP_SubVec(hitPoint, curWorld);
                                            float toHitLength =
                                                (float)sqrt(toHitPoint.x * toHitPoint.x + toHitPoint.z * toHitPoint.z
                                                            + toHitPoint.y * toHitPoint.y);
                                            CVECTOR hitNormal =
                                                CVECTOR().Set(toHitPoint.x / toHitLength, toHitPoint.y / toHitLength,
                                                              toHitPoint.z / toHitLength);

                                            CVECTOR corrected =
                                                (hitPoint + m_state.m_pos) - curWorld + hitNormal * 0.001f;
                                            float dotHit = toHitPoint.z * normal.z + toHitPoint.y * normal.y
                                                           + toHitPoint.x * normal.x;
                                            CVECTOR reflected =
                                                ((curWorld - hitPoint) + (normal + normal) * dotHit) * 0.5f;
                                            newPos = reflected + corrected;

                                            if (m_owner && m_state.m_speed.z > 0.029999999f)
                                            {
                                                m_soundService->PlaySoundByName(g_strSoundShip2Island,
                                                                                (dword)&m_state.m_pos, 0);

                                                PLAYER *player = m_owner;
                                                int hullMax = player->m_ship.m_hullMax;
                                                int hullCur = player->m_ship.m_hullCur;
                                                int damageBase = hullCur + hullMax / 4;
                                                int damage = (int)((double)damageBase * m_state.m_speed.z * 1.25f);
                                                hullCur -= damage;
                                                player->m_ship.m_hullCur = hullCur;
                                                if (hullCur < 0)
                                                    player->m_ship.m_hullCur = 0;

                                                if (hullMax != 0)
                                                    player->m_ship.m_hullRatio =
                                                        (float)player->m_ship.m_hullCur / (float)hullMax;

                                                if (!player->m_ship.m_hullCur)
                                                {
                                                    if (player->m_state & 2)
                                                        player->m_unk_08C = 0xFFFFFFFF;
                                                    Sink(player);
                                                }
                                            }

                                            m_state.m_speed.z = 0.02f;
                                            unk_47BC = 0.0f;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }

            m_state.m_angSpeed = savedAngSpeed;
            m_state.m_pos = newPos;

            delete[] triP0;
            delete[] triP1;
            delete[] triEdge01;
            delete[] triEdge02;
            delete[] triEdge12;
            delete[] scratchAllocation;
            delete[] triNormals;
            delete[] triPlaneD;
            delete[] scratchVec;
            delete[] scratchScalar;
        }
    }

    if (m_state.m_steer > 1.0f)
        m_state.m_steer = 1.0f;
    if (m_state.m_steer < -1.0f)
        m_state.m_steer = -1.0f;
}
