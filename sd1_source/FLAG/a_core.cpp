#include <windows.h>
#include "engine_views.h"
#include "cvector.h"
#include <string.h>
#include <math.h>
#include "FLAG.h"
#include "message_cursor.h"

enum
{
    FLAG_INITIAL_SEGMENTS = 10,
    FLAG_INITIAL_VERTEX_COLUMNS = 3,
    FLAG_INITIAL_FACE_COLUMNS = 4,
    FLAG_INITIAL_VERTEX_COUNT = (FLAG_INITIAL_SEGMENTS + 1) * FLAG_INITIAL_VERTEX_COLUMNS,
    FLAG_INITIAL_FACE_COUNT = FLAG_INITIAL_SEGMENTS * FLAG_INITIAL_FACE_COLUMNS,
    FLAG_FURLED_SEGMENTS = 30,
    FLAG_FURLED_VERTEX_COLUMNS = 2,
    FLAG_FURLED_FACE_COLUMNS = 2,
    FLAG_FURLED_VERTEX_COUNT = (FLAG_FURLED_SEGMENTS + 1) * FLAG_FURLED_VERTEX_COLUMNS,
    FLAG_FURLED_FACE_COUNT = FLAG_FURLED_SEGMENTS * FLAG_FURLED_FACE_COLUMNS
};

float g_waveBase = 13.0f;

GAME_ENTITY::GAME_ENTITY()
{
    memset(&m_matrix, 0, sizeof(m_matrix));
    memset(m_angles.v, 0, sizeof(m_angles.v));
    memset(m_value, 0, sizeof(m_value));
    m_active = 1;
    m_handle = -1;
}

BOOL GAME_ENTITY::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

dword GAME_ENTITY::SetAllValues(float posX, float posY, float posZ, float dirX, float dirY, float dirZ)
{
    m_value[0] = posX;
    m_value[1] = posY;
    m_value[2] = posZ;
    m_value[3] = dirX;
    m_value[4] = dirY;
    m_value[5] = dirZ;
    return 1;
}

dword GAME_ENTITY::SetValue(dword componentIndex, float componentValue)
{
    if (componentIndex >= GAME_ENTITY_VALUE_COUNT)
    {
        return 0;
    }
    m_value[componentIndex] = componentValue;
    return 1;
}

long GAME_ENTITY::Execute(dword delta)
{
    return 0;
}

long GAME_ENTITY::Realize(dword, long)
{
    return 1;
}

long GAME_ENTITY::ProcessMessage(LPBYTE pData)
{
    return 0;
}

__declspec(dllexport) Entity *CreateEntity()
{
    return new FLAG;
}

BOOL FLAG::Init(void *api)
{
    m_stopped = 0;
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;

    m_coordinator = 0;
    long coordinatorLink = (long)m_api->FindEntityByName("coordinator", "coordinator");
    if (coordinatorLink >= 0)
        m_coordinator = (COORDINATOR *)m_api->GetEntity((dword)coordinatorLink);

    m_length = 0.05f;
    {
        CVECTOR zero(0.0f, 0.0f, 0.0f);
        m_boundsA = zero;
    }
    m_boundsB.v[0] = 0.05f;
    m_boundsB.v[2] = 0.05f;
    m_width = 0.02f;
    m_boundsB.v[1] = 0.02f;
    {
        CVECTOR zero(0.0f, 0.0f, 0.0f);
        unk_128 = zero;
    }
    m_flags = 0x51;
    m_lastCoord = -1;
    m_angleOffset = 0.0f;
    m_segments = FLAG_INITIAL_SEGMENTS;
    m_ready = 0;
    m_timer = 100;
    m_radius = 0.15f;
    m_waveActive = 0;
    m_waveValue = g_waveBase;
    m_phase = 0;
    m_waveTimer = 0;
    m_mode = 0;
    m_countdown = 0;
    m_state = -1;
    m_timeAccum = 0;

    FLAG_MESH *mesh = new FLAG_MESH;
    if (!mesh)
    {
        return 0;
    }
    memset(mesh, 0, sizeof(FLAG_MESH));
    mesh->faceCount = FLAG_INITIAL_FACE_COUNT;
    FLAG_FACE *faces = new FLAG_FACE[FLAG_INITIAL_FACE_COUNT];
    if (!faces)
    {
        delete mesh;
        return 0;
    }
    mesh->faces = faces;
    FLAG_VERTEX *vertices = new FLAG_VERTEX[FLAG_INITIAL_VERTEX_COUNT];
    if (!vertices)
    {
        delete[] faces;
        delete mesh;
        return 0;
    }
    double segmentStep = (double)m_length / (double)m_segments;
    mesh->vertices = vertices;
    m_handle = (long)mesh;
    mesh->faceCount = FLAG_INITIAL_FACE_COUNT;
    mesh->unk_14 = 0;
    mesh->unk_18 = -1;
    mesh->vertexCount = FLAG_INITIAL_VERTEX_COUNT;
    unsigned short rowIndex = 0;
    unsigned short column = 0;
    for (int vertexIndex = 0; vertexIndex < FLAG_INITIAL_VERTEX_COUNT; ++vertexIndex)
    {
        vertices[vertexIndex].color = 0x00FFFFFF;
        vertices[vertexIndex].specular = 0;
        vertices[vertexIndex].z = (float)((double)rowIndex * segmentStep);
        vertices[vertexIndex].y = (float)(column * m_width * 0.5f);
        vertices[vertexIndex].x = 0.0f;
        vertices[vertexIndex].m_normalX = 1.0f;
        vertices[vertexIndex].m_normalY = 0.0f;
        vertices[vertexIndex].m_normalZ = 0.0f;
        ++column;
        if (column == FLAG_INITIAL_VERTEX_COLUMNS)
        {
            column = 0;
            ++rowIndex;
        }
    }

    double invSegments = (double)(1.0 / (double)m_segments);
    rowIndex = 0;
    unsigned short faceColumn = 0;
    for (int faceIndex = 0; faceIndex < FLAG_INITIAL_FACE_COUNT; ++faceIndex)
    {
        FLAG_FACE *face = &faces[faceIndex];
        face->color = 0;
        int vertexBase = FLAG_INITIAL_VERTEX_COLUMNS * rowIndex;
        float uCoord = (float)((double)rowIndex * invSegments);
        float nextUCoord = (float)((double)(rowIndex + 1) * invSegments);
        switch (faceColumn)
        {
            case 0:
                face->vertexIndexA = vertexBase;
                face->vertexIndexB = vertexBase + 1;
                face->vertexIndexC = vertexBase + 3;
                vertices[vertexBase].u = (float)uCoord;
                vertices[vertexBase].v = 1.0f;
                vertices[vertexBase + 1].u = (float)uCoord;
                vertices[vertexBase + 1].v = 0.5f;
                vertices[vertexBase + 3].u = (float)nextUCoord;
                vertices[vertexBase + 3].v = 1.0f;
                break;
            case 1:
                face->vertexIndexA = vertexBase + 1;
                face->vertexIndexB = vertexBase + 4;
                face->vertexIndexC = vertexBase + 3;
                vertices[vertexBase + 1].u = (float)uCoord;
                vertices[vertexBase + 1].v = 0.5f;
                vertices[vertexBase + 4].u = (float)nextUCoord;
                vertices[vertexBase + 4].v = 0.5f;
                vertices[vertexBase + 3].u = (float)nextUCoord;
                vertices[vertexBase + 3].v = 1.0f;
                break;
            case 2:
                face->vertexIndexA = vertexBase + 1;
                face->vertexIndexB = vertexBase + 2;
                face->vertexIndexC = vertexBase + 4;
                vertices[vertexBase + 1].u = (float)uCoord;
                vertices[vertexBase + 1].v = 0.5f;
                vertices[vertexBase + 2].u = (float)uCoord;
                vertices[vertexBase + 2].v = 0.0f;
                vertices[vertexBase + 4].u = (float)nextUCoord;
                vertices[vertexBase + 4].v = 0.5f;
                break;
            case 3:
                face->vertexIndexA = vertexBase + 2;
                face->vertexIndexB = vertexBase + 5;
                face->vertexIndexC = vertexBase + 4;
                vertices[vertexBase + 2].u = (float)uCoord;
                vertices[vertexBase + 2].v = 0.0f;
                vertices[vertexBase + 5].u = (float)nextUCoord;
                vertices[vertexBase + 5].v = 0.0f;
                vertices[vertexBase + 4].u = (float)nextUCoord;
                vertices[vertexBase + 4].v = 0.5f;
                break;
            default:
                break;
        }
        ++faceColumn;
        if (faceColumn == FLAG_INITIAL_FACE_COLUMNS)
        {
            faceColumn = 0;
            ++rowIndex;
        }
    }

    unk_174 = -1;
    return 1;
}

void FLAG::RebuildMesh()
{
    FLAG_MESH *mesh = (FLAG_MESH *)m_handle;
    m_length = 0.15f;
    m_boundsB.v[0] = 0.15f;
    m_boundsB.v[2] = 0.15f;
    FLAG_FACE *oldFaces = mesh->faces;
    m_width = 0.006f;
    m_boundsB.v[1] = 0.006f;
    m_segments = FLAG_FURLED_SEGMENTS;
    m_radius = 0.45000002f;
    dword oldColor = oldFaces ? oldFaces[0].color : 0;
    FLAG_FACE *faces = new FLAG_FACE[FLAG_FURLED_FACE_COUNT];
    if (!faces)
    {
        return;
    }
    FLAG_VERTEX *vertices = new FLAG_VERTEX[FLAG_FURLED_VERTEX_COUNT];
    if (!vertices)
    {
        delete[] faces;
        return;
    }
    delete[] oldFaces;
    delete[] mesh->vertices;
    mesh->faces = faces;
    mesh->vertices = vertices;
    mesh->unk_14 = 0;
    mesh->unk_18 = -1;
    mesh->faceCount = FLAG_FURLED_FACE_COUNT;
    mesh->vertexCount = FLAG_FURLED_VERTEX_COUNT;

    double segmentStep = (double)(m_length / (double)m_segments);
    unsigned short rowIndex = 0;
    unsigned short column = 0;
    for (int vertexIndex = 0; vertexIndex < FLAG_FURLED_VERTEX_COUNT; ++vertexIndex)
    {
        vertices[vertexIndex].color = 0x00FFFFFF;
        vertices[vertexIndex].specular = 0;
        vertices[vertexIndex].z = rowIndex * segmentStep;
        vertices[vertexIndex].y = column * m_width;
        vertices[vertexIndex].x = 0.0f;
        vertices[vertexIndex].m_normalX = 1.0f;
        vertices[vertexIndex].m_normalY = 0.0f;
        vertices[vertexIndex].m_normalZ = 0.0f;
        ++column;
        if (column == FLAG_FURLED_VERTEX_COLUMNS)
        {
            column = 0;
            ++rowIndex;
        }
    }

    double invSegments = (double)(1.0 / m_segments);
    rowIndex = 0;
    unsigned short faceColumn = 0;
    for (int faceIndex = 0; faceIndex < FLAG_FURLED_FACE_COUNT; ++faceIndex)
    {
        FLAG_FACE *face = &faces[faceIndex];
        int vertexBase = FLAG_FURLED_VERTEX_COLUMNS * rowIndex;
        float uCoord = rowIndex * invSegments;
        float nextUCoord = (rowIndex + 1) * invSegments;
        face->color = oldColor;
        switch (faceColumn)
        {
            case 0:
                face->vertexIndexA = vertexBase;
                face->vertexIndexB = vertexBase + 1;
                face->vertexIndexC = vertexBase + 3;
                vertices[vertexBase].u = uCoord;
                vertices[vertexBase].v = 1.0f;
                vertices[vertexBase + 1].u = uCoord;
                vertices[vertexBase + 1].v = 0.0f;
                vertices[vertexBase + 3].u = nextUCoord;
                vertices[vertexBase + 3].v = 0.0f;
                break;
            case 1:
                face->vertexIndexA = vertexBase;
                face->vertexIndexB = vertexBase + 3;
                face->vertexIndexC = vertexBase + 2;
                vertices[vertexBase].u = uCoord;
                vertices[vertexBase].v = 1.0f;
                vertices[vertexBase + 3].u = nextUCoord;
                vertices[vertexBase + 2].u = nextUCoord;
                vertices[vertexBase + 3].v = 1.0f;
                break;
            default:
                break;
        }
        ++faceColumn;
        if (faceColumn == FLAG_FURLED_FACE_COLUMNS)
        {
            faceColumn = 0;
            ++rowIndex;
        }
    }
}

long FLAG::Realize(dword deltaTime, long viewIndex)
{
    if (m_stopped)
        return 0;

    m_timeAccum += deltaTime;
    dword elapsedTime = m_timeAccum;

    dword threshold = 0;
    switch (m_state)
    {
        case 1:
            threshold = 500;
            break;
        case 2:
            threshold = 150;
            break;
        case 3:
            threshold = 80;
            break;
        default:
            break;
    }

    if (elapsedTime <= threshold || m_matrix.m[13] <= 0.0f)
    {
        if (m_matrix.m[13] < -0.5f)
            m_stopped = 1;
    }
    else
    {
        Render(elapsedTime, viewIndex);
        m_timeAccum = 0;
    }

    FLAG_MESH *mesh = (FLAG_MESH *)m_handle;
    if (!mesh->faceCount)
        return 0;

    m_service->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_NONE);
    m_service->SetRenderState(RENDER_STATE_FOGENABLE, 1);
    m_service->RenderCoreItem(m_id);
    m_service->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_CCW);
    return 1;
}

int FLAG::Render(dword timeAccum, dword viewIndex)
{
    unk_174 = 0;
    int faceCount = (m_mode == 2) ? FLAG_FURLED_FACE_COLUMNS * m_segments : FLAG_INITIAL_FACE_COLUMNS * m_segments;
    FLAG_MESH *mesh = (FLAG_MESH *)m_handle;
    FLAG_VERTEX *vertices = mesh->vertices;

    ENGINE_CAMERA_RECORD *view = (ENGINE_CAMERA_RECORD *)m_api->GetCamera(m_api->GetCameraSlotByIndex(viewIndex));
    if (!view)
        return 0;

    GAME_VECTOR pos = view->m_vecA;
    float deltaZ = pos.z - m_matrix.m[14];
    float deltaY = pos.y - m_matrix.m[13];
    float deltaX = pos.x - m_matrix.m[12];
    float distanceSquared = deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ;
    if (distanceSquared > 0.0f)
    {
        float viewFactor = (float)view->m_width * view->m_tan * 0.5f / distanceSquared;
        if (viewFactor < 0.5f && m_ready)
        {
            if (m_state == 1)
            {
                mesh->faceCount = 0;
                return 1;
            }
            m_state = 1;
        }
        else if (viewFactor < 6.0f && m_ready)
        {
            if (m_state != 2)
            {
                m_state = 2;
            }
            else
            {
                if (m_countdown)
                {
                    m_countdown--;
                    return 1;
                }
                m_countdown = (int)viewFactor;
            }
        }
        else
        {
            m_countdown = 0;
            m_state = 3;
        }
    }
    else
    {
        m_countdown = 0;
        m_state = 3;
    }

    if (m_coordinator)
    {
        m_angleOffset = (float)(m_coordinator->GetFloat(1) - 1.5708);
        g_waveBase = m_coordinator->GetFloat(0) * 13.0f;
        int coordinatorValue = m_coordinator->GetInt(1);
        if (coordinatorValue != m_lastCoord || !m_ready)
        {
            m_lastCoord = coordinatorValue;
            CVECTOR color;
            m_coordinator->GetVec3(2, &color);
            float colorScale = m_coordinator->GetFloat(2);
            float averageColor = (color.x * 0.3f + color.y * 0.5f + color.z * 0.2f) * 0.3f;
            color.x = color.x * colorScale;
            color.y = color.y * colorScale;
            color.z = color.z * colorScale;
            color.x = color.x + averageColor;
            color.y = color.y + averageColor;
            color.z = color.z + averageColor;
            if (color.x > 1.0f)
                color.x = 1.0f;
            if (color.y > 1.0f)
                color.y = 1.0f;
            if (color.z > 1.0f)
                color.z = 1.0f;
            CVECTOR secondColor;
            m_coordinator->GetVec3(1, &secondColor);
            dword packedColor = (TruncToDword(color.x * 255.0f) << 16) | (TruncToDword(color.y * 255.0f) << 8)
                                | TruncToDword(color.z * 255.0f);
            for (int vertexIndex = 0; vertexIndex < mesh->vertexCount; ++vertexIndex)
                mesh->vertices[vertexIndex].color = packedColor;
        }
    }

    if (m_timer == 0)
        m_ready = 1;
    else
        m_timer--;

    mesh->faceCount = faceCount;
    m_phase += timeAccum;
    UpdateWave(timeAccum);

    if (m_mode == 2)
    {
        float stepScale = m_length / (float)m_segments;
        FLAG_VEC4 startPoint(0.0, 0.0, 0.0, 1.0);
        FLAG_VEC4 spinePoint(0.0, 0.0, 0.0, 1.0);
        FLAG_VEC4 edgePoint1(0.0, 0.0, 0.0, 1.0);
        FLAG_VEC4 scratch(0.0, 0.0, 0.0, 1.0);
        FLAG_VEC4 stepVector(0.0, 0.0, 0.0, 0.0);
        FLAG_VEC4 offsetA(0.0, 0.0, 0.0, 0.0);
        FLAG_VEC4 offsetB(0.0, 0.0, 0.0, 0.0);
        FLAG_VEC4 widthDir(0.0, (double)m_width, 0.0, 0.0);

        double angle = (double)m_angles.y - m_angleOffset;
        FLAG_VEC4 ribbonDir(cos(angle), (m_waveValue - 20.0f) * 0.045, sin(angle), 0.0);
        double dirLength = sqrt(ribbonDir.y * ribbonDir.y + ribbonDir.z * ribbonDir.z + ribbonDir.x * ribbonDir.x);
        ribbonDir.x /= dirLength;
        ribbonDir.y /= dirLength;
        ribbonDir.z /= dirLength;
        ribbonDir = FLAG_ScaleVec(ribbonDir, stepScale, 0.0);

        FLAG_VEC4 sideDir;
        sideDir = FLAG_CrossVec(ribbonDir, widthDir);
        double sideLength = sqrt(sideDir.y * sideDir.y + sideDir.z * sideDir.z + sideDir.x * sideDir.x);
        sideDir.x /= sideLength;
        sideDir.y /= sideLength;
        sideDir.z /= sideLength;

        FLAG_VEC4 upRaw = FLAG_VEC4(ribbonDir.y * sideDir.z - ribbonDir.z * sideDir.y,
                                    ribbonDir.z * sideDir.x - ribbonDir.x * sideDir.z,
                                    ribbonDir.x * sideDir.y - ribbonDir.y * sideDir.x, 0.0);
        FLAG_VEC4 upDir;
        upDir = FLAG_NegVec(upRaw);
        double upLength = sqrt(upDir.y * upDir.y + upDir.z * upDir.z + upDir.x * upDir.x);
        upDir.x /= upLength;
        upDir.y /= upLength;
        upDir.z /= upLength;

        float waveAmplitude, twistAmplitude;
        if (m_waveValue > 8.0f)
        {
            float excess = m_waveValue - 8.0f;
            waveAmplitude = 0.025 - excess * 0.00166;
            twistAmplitude = (20.0f - m_waveValue) * 0.00088;
        }
        else
        {
            waveAmplitude = (m_waveValue - 1.0f) * 0.0025 + 0.005;
            twistAmplitude = m_waveValue * 0.00132;
        }
        int wavePeriod = (int)((20.0f - m_waveValue) * 205.0f + 300.0f);
        float invSegments = 1.0f / (float)m_segments;
        float angleStep = invSegments * 18.8493;
        if ((int)m_phase >= wavePeriod * 3)
            m_phase = 0;
        float baseAngle = (float)((double)m_phase * 6.2831 / (double)wavePeriod);

        FLAG_VERTEX *outVertex = vertices;
        for (dword vertexIndex = 0; vertexIndex <= (dword)m_segments; ++vertexIndex)
        {
            if (vertexIndex == 0)
            {
                spinePoint = startPoint;
                edgePoint1 = FLAG_AddVec(spinePoint, widthDir, 1.0);
            }
            else
            {
                double segmentDistance = (double)vertexIndex;
                stepVector = FLAG_ScaleVec(ribbonDir, segmentDistance, 0.0);
                spinePoint = FLAG_AddVec(stepVector, startPoint, 1.0);
                float phase = (float)vertexIndex * angleStep - baseAngle;
                float sway = (sin(phase) * waveAmplitude + (waveAmplitude + waveAmplitude) * sin(phase * 0.33333334f))
                             * invSegments * segmentDistance;
                spinePoint = FLAG_AddVec(spinePoint, FLAG_ScaleVec(sideDir, sway, 0.0), 1.0);
                float verticalMotion = sin(phase) * invSegments * segmentDistance * 0.008f;
                spinePoint = FLAG_AddVec(spinePoint, FLAG_ScaleVec(upDir, verticalMotion, 0.0), 1.0);
                double stepLength =
                    sqrt(stepVector.y * stepVector.y + stepVector.z * stepVector.z + stepVector.x * stepVector.x);
                stepVector.x /= stepLength;
                stepVector.y /= stepLength;
                stepVector.z /= stepLength;
                if (vertexIndex > 2)
                {
                    float twistDeltaValue = sin(phase + phase) * invSegments * twistAmplitude * segmentDistance;
                    spinePoint = FLAG_SubVec(spinePoint, FLAG_ScaleVec(stepVector, twistDeltaValue, 0.0), 1.0);
                }
                edgePoint1 = FLAG_AddVec(spinePoint, FLAG_ScaleVec(upDir, m_width, 0.0), 1.0);
            }
            scratch = spinePoint;
            outVertex[0].x = (float)spinePoint.x;
            outVertex[0].y = (float)spinePoint.y;
            outVertex[0].z = (float)spinePoint.z;
            outVertex[1].x = (float)edgePoint1.x;
            outVertex[1].y = (float)edgePoint1.y;
            outVertex[1].z = (float)edgePoint1.z;
            outVertex += FLAG_FURLED_VERTEX_COLUMNS;
        }
        return 1;
    }

    float waveAmplitude, lateralAmplitude;
    if (m_waveValue > 8.0f)
    {
        float excess = m_waveValue - 8.0f;
        if (m_mode == 0)
        {
            waveAmplitude = 0.001f;
            lateralAmplitude = 0.025 - excess * 0.00166;
        }
        else
        {
            lateralAmplitude = 0.075 - excess * 0.005;
            waveAmplitude = 0.003f;
        }
    }
    else
    {
        float diff = m_waveValue - 1.0f;
        if (m_mode == 0)
        {
            waveAmplitude = 0.001f;
            lateralAmplitude = diff * 0.0032 + 0.005;
        }
        else
        {
            lateralAmplitude = diff * 0.00857 + 0.015;
            waveAmplitude = 0.003f;
        }
    }
    int wavePeriod = (int)((20.0f - m_waveValue) * 205.0f + 300.0f);
    if (m_phase >= (dword)wavePeriod)
        m_phase = 0;
    float baseAngle = (float)((double)m_phase * 6.2831 / (double)wavePeriod);
    FLAG_VEC4 widthHalf(0.0, (double)m_width * 0.5, 0.0, 0.0);
    float stepScale = m_length / (float)m_segments;
    float angleStep = (float)(6.2831 / (double)m_segments);
    FLAG_VEC4 originPoint(0.0, 0.0, 0.0, 1.0);

    double angle = (double)m_angles.y - m_angleOffset;
    FLAG_VEC4 ribbonDir(cos(angle), (m_waveValue - 20.0f) * 0.045, sin(angle), 0.0);
    double dirLength = sqrt(ribbonDir.x * ribbonDir.x + ribbonDir.y * ribbonDir.y + ribbonDir.z * ribbonDir.z);
    ribbonDir.x /= dirLength;
    ribbonDir.y /= dirLength;
    ribbonDir.z /= dirLength;
    ribbonDir = FLAG_ScaleVec(ribbonDir, stepScale, 0.0);

    FLAG_VEC4 sideDir;
    sideDir = FLAG_DirCross(ribbonDir, widthHalf);
    double sideLength = sqrt(sideDir.x * sideDir.x + sideDir.y * sideDir.y + sideDir.z * sideDir.z);
    sideDir.x /= sideLength;
    sideDir.y /= sideLength;
    sideDir.z /= sideLength;

    FLAG_VEC4 upCross = FLAG_DIRECTION(ribbonDir.y * sideDir.z - ribbonDir.z * sideDir.y,
                                       ribbonDir.z * sideDir.x - ribbonDir.x * sideDir.z,
                                       ribbonDir.x * sideDir.y - ribbonDir.y * sideDir.x);
    FLAG_VEC4 upDir;
    upDir = FLAG_DirNeg(upCross);
    double upLength = sqrt(upDir.x * upDir.x + upDir.y * upDir.y + upDir.z * upDir.z);
    upDir.x /= upLength;
    upDir.y /= upLength;
    upDir.z /= upLength;

    FLAG_VEC4 stepVector(0.0, 0.0, 0.0, 0.0);
    FLAG_VEC4 offsetA(0.0, 0.0, 0.0, 0.0);
    FLAG_VEC4 offsetB(0.0, 0.0, 0.0, 0.0);
    FLAG_VEC4 spinePoint(0.0, 0.0, 0.0, 1.0);
    FLAG_VEC4 edgePoint1(0.0, 0.0, 0.0, 1.0);
    FLAG_VEC4 edgePoint2(0.0, 0.0, 0.0, 1.0);
    FLAG_VEC4 scratch(0.0, 0.0, 0.0, 1.0);

    FLAG_VERTEX *outVertex = vertices;
    for (dword vertexIndex = 0; vertexIndex <= (dword)m_segments; ++vertexIndex)
    {
        if (vertexIndex == 0)
        {
            spinePoint = originPoint;
            edgePoint1 = FLAG_PointSum(spinePoint, widthHalf);
            edgePoint2 = FLAG_PointSum(edgePoint1, widthHalf);
        }
        else
        {
            double segmentDistance = (double)vertexIndex;
            stepVector = FLAG_DirScale(ribbonDir, segmentDistance);
            spinePoint = FLAG_PointSum(stepVector, originPoint);
            float phase = (float)vertexIndex * angleStep - baseAngle;
            float waveSide = sin(phase) * lateralAmplitude * (float)vertexIndex * 0.1f;
            double waveUp = (double)vertexIndex * 0.1f * sin(phase + phase) * waveAmplitude;
            spinePoint = FLAG_PointSum(spinePoint, FLAG_DirScale(upDir, waveUp));
            edgePoint1 = FLAG_PointSum(spinePoint, widthHalf);
            edgePoint2 = FLAG_PointSum(edgePoint1, widthHalf);
            edgePoint1 = FLAG_PointSum(edgePoint1, FLAG_DirScale(sideDir, waveSide));
            waveSide = (float)(waveSide * 0.8);
            spinePoint = FLAG_PointSum(spinePoint, FLAG_DirScale(sideDir, waveSide));
            FLAG_VEC4 addOut;
            edgePoint2 = FLAG_AddVectors(addOut, edgePoint2, FLAG_DirScale(sideDir, waveSide));
        }
        scratch = spinePoint;
        outVertex[0].x = (float)spinePoint.x;
        outVertex[0].y = (float)spinePoint.y;
        outVertex[0].z = (float)spinePoint.z;
        outVertex[1].x = (float)edgePoint1.x;
        outVertex[1].y = (float)edgePoint1.y;
        outVertex[1].z = (float)edgePoint1.z;
        outVertex[2].x = (float)edgePoint2.x;
        outVertex[2].y = (float)edgePoint2.y;
        outVertex[2].z = (float)edgePoint2.z;
        outVertex += FLAG_INITIAL_VERTEX_COLUMNS;
    }
    return 1;
}

FLAG_VEC4::FLAG_VEC4(double xValue, double yValue, double zValue, double wValue)
    : x(xValue), y(yValue), z(zValue), w(wValue)
{
}

FLAG_VEC4::FLAG_VEC4(const FLAG_VEC4 &other)
{
    x = other.x;
    y = other.y;
    z = other.z;
    w = other.w;
}

FLAG_VEC4 &FLAG_VEC4::operator=(const FLAG_VEC4 &other)
{
    x = other.x;
    y = other.y;
    z = other.z;
    w = other.w;
    return *this;
}

FLAG_POINT::FLAG_POINT(double xValue, double yValue, double zValue)
{
    x = xValue;
    y = yValue;
    z = zValue;
    w = 1.0;
}

FLAG_DIRECTION::FLAG_DIRECTION(double xValue, double yValue, double zValue)
{
    x = xValue;
    y = yValue;
    z = zValue;
    w = 0.0;
}

void FLAG::UpdateWave(dword delta)
{
    m_waveTimer += delta;
    dword waveTime = m_waveTimer;
    if (!m_waveActive)
    {
        if (rand() < 0x2FF)
        {
            m_waveActive = 1;
            m_waveTimer = 0;
            int randomValue = rand();
            m_waveStart = m_waveValue;
            float target = (float)((double)randomValue * 0.00042735042735042735 - 7.0 + g_waveBase);
            m_waveTarget = target;
            if (target > 20.0f)
                m_waveTarget = 20.0f;
            if (m_waveTarget < 1.0f)
                m_waveTarget = 1.0f;
        }
    }
    else
    {
        if (waveTime >= 0xBB8)
        {
            m_waveActive = 0;
        }
        else
        {
            float wave = (float)sin((double)waveTime * 0.0010471975511965976 - 1.5708);
            float weight = (wave + 1.0f) * 0.5f;
            m_waveValue = weight * (m_waveTarget - m_waveStart) + m_waveStart;
        }
    }
}

long FLAG::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD messageHead = ((MESSAGE_CURSOR *)pData)->head;
    LPBYTE payload = (LPBYTE) & ((MESSAGE_CURSOR *)pData)->payload;
    if (messageHead.type != MSG_ENGINE_SET_PARAMETER)
        return 0;
    BOOL hasDeclaredSize = messageHead.id != 0;
    dword payloadSize = 0;
    if (hasDeclaredSize)
    {
        if (messageHead.id < sizeof(MESSAGE_HEAD))
        {
            return 0;
        }
        payloadSize = messageHead.id - sizeof(MESSAGE_HEAD);
        if (payloadSize < sizeof(byte))
        {
            return 0;
        }
    }

    byte command = *payload++;

    switch (command)
    {
        case 'Z':
        {
            GAME_ENTITY *ship = (GAME_ENTITY *)m_api->GetEntity(m_refId);
            if (ship)
            {
                float factor = (float)pow(ship->m_boundsB.y * 4.0f, 1.0);
                m_width = factor * m_width;
                m_length = factor * m_length * 0.8f;
                m_radius = factor * m_radius * 0.8f;
            }
            return 1;
        }
        case 'K':
        {
            if (hasDeclaredSize && payloadSize < sizeof(byte) + sizeof(word))
            {
                return 0;
            }
            FLAG_MESH *mesh = (FLAG_MESH *)m_handle;
            word colorValue = *reinterpret_cast<word *>(payload);
            FLAG_FACE *face = mesh->faces;
            int remainingFaces = mesh->faceCount;
            if (remainingFaces > 0)
            {
                do
                {
                    face->color = colorValue;
                    face++;
                } while (--remainingFaces);
            }
            return 1;
        }
        case 'L':
            if (hasDeclaredSize && payloadSize < sizeof(byte) + sizeof(float))
            {
                return 0;
            }
            m_angleOffset = *reinterpret_cast<float *>(payload);
            return 1;
        case 'O':
            m_length = 0.1f;
            m_boundsB.v[0] = 0.1f;
            m_width = 0.06f;
            m_boundsB.v[2] = 0.1f;
            m_boundsB.v[1] = 0.06f;
            m_radius = 0.3f;
            m_mode = 1;
            return 1;
        case 'Q':
            m_mode = 2;
            RebuildMesh();
            return 1;
        default:
            return 0;
    }
}
