#include <windows.h>
#include "engine_views.h"
#include "cvector.h"
#include <string.h>
#include <math.h>
#include "FLAG.h"
#include "message_cursor.h"

// Floating base added to the wave target draw (13.0 in the reference image).
float g_waveBase = 13.0f;

FLAG_BASE::FLAG_BASE()
{
    memset(m_matrix, 0, sizeof(m_matrix));
    memset(m_angles, 0, sizeof(m_angles));
    memset(m_value, 0, sizeof(m_value));
    unk_18 = 1;
    m_handle = -1;
}

dword FLAG_BASE::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

dword FLAG_BASE::SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5)
{
    m_value[0] = value0;
    m_value[1] = value1;
    m_value[2] = value2;
    m_value[3] = value3;
    m_value[4] = value4;
    m_value[5] = value5;
    return 1;
}

dword FLAG_BASE::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

dword FLAG_BASE::Execute(dword delta)
{
    return 0;
}

long FLAG_BASE::Realize(dword, long)
{
    return 1;
}

dword FLAG_BASE::ProcessMessage(LPBYTE pData)
{
    return 0;
}

__declspec(dllexport) Entity *CreateEntity()
{
    return new FLAG;
}

dword FLAG::Init(void *api)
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
        m_coordinator = (COORDINATOR_API *)m_api->GetEntity((dword)coordinatorLink);

    m_length = 0.05f;
    {
        CVECTOR zero(0.0f, 0.0f, 0.0f);
        unk_110 = zero;
    }
    m_size[0] = 0.05f;
    m_size[2] = 0.05f;
    m_width = 0.02f;
    m_size[1] = 0.02f;
    {
        CVECTOR zero(0.0f, 0.0f, 0.0f);
        unk_128 = zero;
    }
    m_flags = 0x51;
    m_lastCoord = -1;
    m_angleOffset = 0.0f;
    m_segments = 10;
    m_ready = 0;
    m_timer = 100;
    unk_134 = 0.15f;
    m_waveActive = 0;
    m_waveValue = g_waveBase;
    m_phase = 0;
    m_waveTimer = 0;
    m_mode = 0;
    m_countdown = 0;
    m_state = -1;
    m_timeAccum = 0;

    FLAG_MESH *mesh = new FLAG_MESH;
    memset(mesh, 0, sizeof(FLAG_MESH));
    mesh->faceCount = 40;
    m_mesh = mesh;
    FLAG_FACE *faces = new FLAG_FACE[40];
    mesh->faces = faces;
    FLAG_VERTEX *vertices = new FLAG_VERTEX[33];
    double segmentStep = (double)m_length / (double)m_segments;
    mesh->vertices = vertices;
    mesh->faceCount = 40;
    mesh->unk_14 = 0;
    mesh->unk_18 = -1;
    mesh->vertexCount = 33;
    unsigned short rowIndex = 0;
    unsigned short column = 0;
    for (int vertexIndex = 0; vertexIndex < 33; ++vertexIndex)
    {
        FLAG_VERTEX *vertex = &vertices[vertexIndex];
        vertex->color = 0x00FFFFFF;
        vertex->specular = 0;
        vertex->z = (float)((double)rowIndex * segmentStep);
        vertex->y = (float)(column * m_width * 0.5f);
        vertex->x = 0.0f;
        vertex->unk_0C = 1.0f;
        vertex->unk_10 = 0.0f;
        vertex->unk_14 = 0.0f;
        ++column;
        if (column == 3)
        {
            column = 0;
            ++rowIndex;
        }
    }

    double invSegments = 1.0 / (double)m_segments;
    rowIndex = 0;
    unsigned short faceColumn = 0;
    for (int faceIndex = 0; faceIndex < 40; ++faceIndex)
    {
        FLAG_FACE *face = &faces[faceIndex];
        face->color = 0;
        int vertexBase = 3 * rowIndex;
        float uCoord = (float)((double)rowIndex * invSegments);
        float nextUCoord = (float)((double)(rowIndex + 1) * invSegments);
        switch (faceColumn)
        {
            case 0:
                face->i0 = vertexBase;
                face->i1 = vertexBase + 1;
                face->i2 = vertexBase + 3;
                vertices[vertexBase].u = (float)uCoord;
                vertices[vertexBase].v = 1.0f;
                vertices[vertexBase + 1].u = (float)uCoord;
                vertices[vertexBase + 1].v = 0.5f;
                vertices[vertexBase + 3].u = (float)nextUCoord;
                vertices[vertexBase + 3].v = 1.0f;
                break;
            case 1:
                face->i0 = vertexBase + 1;
                face->i1 = vertexBase + 4;
                face->i2 = vertexBase + 3;
                vertices[vertexBase + 1].u = (float)uCoord;
                vertices[vertexBase + 1].v = 0.5f;
                vertices[vertexBase + 4].u = (float)nextUCoord;
                vertices[vertexBase + 4].v = 0.5f;
                vertices[vertexBase + 3].u = (float)nextUCoord;
                vertices[vertexBase + 3].v = 1.0f;
                break;
            case 2:
                face->i0 = vertexBase + 1;
                face->i1 = vertexBase + 2;
                face->i2 = vertexBase + 4;
                vertices[vertexBase + 1].u = (float)uCoord;
                vertices[vertexBase + 1].v = 0.5f;
                vertices[vertexBase + 2].u = (float)uCoord;
                vertices[vertexBase + 2].v = 0.0f;
                vertices[vertexBase + 4].u = (float)nextUCoord;
                vertices[vertexBase + 4].v = 0.5f;
                break;
            case 3:
                face->i0 = vertexBase + 2;
                face->i1 = vertexBase + 5;
                face->i2 = vertexBase + 4;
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
        if (faceColumn == 4)
        {
            faceColumn = 0;
            ++rowIndex;
        }
    }

    unk_174 = -1;
    return 1;
}

// Rebuild the mesh for the "Q" (mode 2) layout: 62 vertices, 60 faces.
void FLAG::RebuildMesh()
{
    FLAG_MESH *mesh = m_mesh;
    m_length = 0.15f;
    m_size[0] = 0.15f;
    m_size[2] = 0.15f;
    FLAG_FACE *oldFaces = mesh->faces;
    m_width = 0.006f;
    m_size[1] = 0.006f;
    m_segments = 30;
    unk_134 = 0.45000002f;
    dword oldColor = oldFaces[0].color;
    delete oldFaces;
    FLAG_FACE *faces = new FLAG_FACE[60];
    mesh->faces = faces;
    delete mesh->vertices;
    FLAG_VERTEX *vertices = new FLAG_VERTEX[62];
    mesh->vertices = vertices;
    mesh->unk_14 = 0;
    mesh->unk_18 = -1;
    mesh->faceCount = 60;
    mesh->vertexCount = 62;

    double segmentStep = (double)m_length / (double)m_segments;
    unsigned short rowIndex = 0;
    unsigned short column = 0;
    for (int vertexIndex = 0; vertexIndex < 62; ++vertexIndex)
    {
        vertices[vertexIndex].color = 0x00FFFFFF;
        vertices[vertexIndex].specular = 0;
        vertices[vertexIndex].z = (float)((double)rowIndex * segmentStep);
        vertices[vertexIndex].y = (float)(column * m_width);
        vertices[vertexIndex].x = 0.0f;
        vertices[vertexIndex].unk_0C = 1.0f;
        vertices[vertexIndex].unk_10 = 0.0f;
        vertices[vertexIndex].unk_14 = 0.0f;
        ++column;
        if (column == 2)
        {
            column = 0;
            ++rowIndex;
        }
    }

    double invSegments = 1.0 / (double)m_segments;
    rowIndex = 0;
    unsigned short faceColumn = 0;
    for (int faceIndex = 0; faceIndex < 60; ++faceIndex)
    {
        FLAG_FACE *face = &faces[faceIndex];
        int vertexBase = 2 * rowIndex;
        float uCoord = (float)((double)rowIndex * invSegments);
        float nextUCoord = (float)((double)(rowIndex + 1) * invSegments);
        face->color = oldColor;
        switch (faceColumn)
        {
            case 0:
                face->i0 = vertexBase;
                face->i1 = vertexBase + 1;
                face->i2 = vertexBase + 3;
                vertices[vertexBase].u = uCoord;
                vertices[vertexBase].v = 1.0f;
                vertices[vertexBase + 1].u = uCoord;
                vertices[vertexBase + 1].v = 0.0f;
                vertices[vertexBase + 3].u = nextUCoord;
                vertices[vertexBase + 3].v = 0.0f;
                break;
            case 1:
                face->i0 = vertexBase;
                face->i1 = vertexBase + 3;
                face->i2 = vertexBase + 2;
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
        if (faceColumn == 2)
        {
            faceColumn = 0;
            ++rowIndex;
        }
    }
}

// Virtual Realize (0x10001800): accumulates delta, renders once the interval
// threshold is exceeded, and sets the two render states.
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

    if (elapsedTime <= threshold || m_matrix[13] <= 0.0f)
    {
        if (m_matrix[13] < -0.5f)
            m_stopped = 1;
    }
    else
    {
        Render(elapsedTime, viewIndex);
        m_timeAccum = 0;
    }

    FLAG_MESH *mesh = m_mesh;
    if (!mesh->faceCount)
        return 0;

    m_service->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_NONE);
    m_service->SetRenderState(RENDER_STATE_FOGENABLE, 1);
    m_service->RenderCoreItem(m_id);
    m_service->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_CCW);
    return 1;
}

// Cloth animation and render (0x100018F0).
int FLAG::Render(dword timeAccum, dword viewIndex)
{
    unk_174 = 0;
    int faceCount = (m_mode == 2) ? 2 * m_segments : 4 * m_segments;
    FLAG_MESH *mesh = m_mesh;
    FLAG_VERTEX *vertices = mesh->vertices;

    FLAG_VIEW *view = (FLAG_VIEW *)m_api->GetCamera(m_api->GetCameraSlotByIndex(viewIndex));
    if (!view)
        return 0;

    CVECTOR pos = view->pos;
    float deltaZ = pos.z - m_matrix[14];
    float deltaY = pos.y - m_matrix[13];
    float deltaX = pos.x - m_matrix[12];
    float distanceSquared = deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ;
    if (distanceSquared > 0.0f)
    {
        float viewFactor = (float)view->unk_54 * view->unk_44 * 0.5f / distanceSquared;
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
            float averageColor = (color.z * 0.2f + color.y * 0.5f + color.x * 0.3f) * 0.3f;
            color.x = color.x * colorScale + averageColor;
            color.y = color.y * colorScale + averageColor;
            color.z = color.z * colorScale + averageColor;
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

        double angle = (double)m_angles[1] - m_angleOffset;
        FLAG_VEC4 ribbonDir(cos(angle), (m_waveValue - 20.0f) * 0.045, sin(angle), 0.0);
        double dirLength = sqrt(ribbonDir.x * ribbonDir.x + ribbonDir.y * ribbonDir.y + ribbonDir.z * ribbonDir.z);
        ribbonDir.x /= dirLength;
        ribbonDir.y /= dirLength;
        ribbonDir.z /= dirLength;
        ribbonDir = FLAG_ScaleVec(ribbonDir, stepScale, 0.0);

        FLAG_VEC4 sideDir;
        sideDir = FLAG_CrossVec(ribbonDir, widthDir);
        double sideLength = sqrt(sideDir.x * sideDir.x + sideDir.y * sideDir.y + sideDir.z * sideDir.z);
        sideDir.x /= sideLength;
        sideDir.y /= sideLength;
        sideDir.z /= sideLength;

        FLAG_VEC4 upRaw = FLAG_CrossVec(ribbonDir, sideDir);
        FLAG_VEC4 upDir;
        upDir = FLAG_NegVec(upRaw);
        double upLength = sqrt(upDir.x * upDir.x + upDir.y * upDir.y + upDir.z * upDir.z);
        upDir.x /= upLength;
        upDir.y /= upLength;
        upDir.z /= upLength;

        float amplitude = m_waveValue;
        float waveAmplitude, twistAmplitude;
        if (amplitude > 8.0f)
        {
            float excess = amplitude - 8.0f;
            waveAmplitude = 0.025 - excess * 0.00166;
            twistAmplitude = (20.0f - amplitude) * 0.00088;
        }
        else
        {
            waveAmplitude = (amplitude - 1.0f) * 0.0025 + 0.005;
            twistAmplitude = amplitude * 0.00132;
        }
        int wavePeriod = (int)((20.0f - amplitude) * 205.0f + 300.0f);
        if (m_phase >= (dword)(wavePeriod * 3))
            m_phase = 0;
        float invSegments = 1.0f / (float)m_segments;
        float angleStep = invSegments * 18.8493;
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
                float wave1 = (sin(phase * 0.33333334f) * (waveAmplitude + waveAmplitude) + sin(phase) * waveAmplitude)
                              * invSegments * (float)vertexIndex;
                offsetA = FLAG_ScaleVec(sideDir, wave1, 0.0);
                spinePoint = FLAG_AddVec(spinePoint, offsetA, 1.0);
                float wave2 = sin(phase) * invSegments * (float)vertexIndex * 0.008f;
                offsetB = FLAG_ScaleVec(upDir, wave2, 0.0);
                spinePoint = FLAG_AddVec(spinePoint, offsetB, 1.0);
                double stepLength =
                    sqrt(stepVector.x * stepVector.x + stepVector.y * stepVector.y + stepVector.z * stepVector.z);
                stepVector.x /= stepLength;
                stepVector.y /= stepLength;
                stepVector.z /= stepLength;
                if (vertexIndex > 2)
                {
                    float wave3 = sin(phase + phase) * invSegments * twistAmplitude * (float)vertexIndex;
                    offsetA = FLAG_ScaleVec(stepVector, wave3, 0.0);
                    spinePoint = FLAG_SubVec(spinePoint, offsetA, 1.0);
                }
                offsetB = FLAG_ScaleVec(upDir, m_width, 0.0);
                edgePoint1 = FLAG_AddVec(spinePoint, offsetB, 1.0);
            }
            scratch = spinePoint;
            outVertex[0].x = (float)spinePoint.x;
            outVertex[0].y = (float)spinePoint.y;
            outVertex[0].z = (float)spinePoint.z;
            outVertex[1].x = (float)edgePoint1.x;
            outVertex[1].y = (float)edgePoint1.y;
            outVertex[1].z = (float)edgePoint1.z;
            outVertex += 2;
        }
        return 1;
    }

    float amplitude = m_waveValue;
    float waveAmplitude, lateralAmplitude;
    if (amplitude > 8.0f)
    {
        float excess = amplitude - 8.0f;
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
        float diff = amplitude - 1.0f;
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
    int wavePeriod = (int)((20.0f - amplitude) * 205.0f + 300.0f);
    if (m_phase >= (dword)wavePeriod)
        m_phase = 0;
    float baseAngle = (float)((double)m_phase * 6.2831 / (double)wavePeriod);
    FLAG_VEC4 widthHalf(0.0, (double)m_width * 0.5, 0.0, 0.0);
    float stepScale = m_length / (float)m_segments;
    float angleStep = (float)(6.2831 / (double)m_segments);
    FLAG_VEC4 originPoint(0.0, 0.0, 0.0, 1.0);

    double angle = (double)m_angles[1] - m_angleOffset;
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

    FLAG_VEC4 upCross = FLAG_DirCross(ribbonDir, sideDir);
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
            double waveUp = (double)((float)vertexIndex * 0.1f) * sin(phase + phase) * waveAmplitude;
            offsetA = FLAG_DirScale(upDir, waveUp);
            spinePoint = FLAG_PointSum(spinePoint, offsetA);
            edgePoint1 = FLAG_PointSum(spinePoint, widthHalf);
            edgePoint2 = FLAG_PointSum(edgePoint1, widthHalf);
            offsetA = FLAG_DirScale(sideDir, waveSide);
            edgePoint1 = FLAG_PointSum(edgePoint1, offsetA);
            waveSide = (float)(waveSide * 0.8);
            offsetA = FLAG_DirScale(sideDir, waveSide);
            spinePoint = FLAG_PointSum(spinePoint, offsetA);
            offsetB = FLAG_DirScale(sideDir, waveSide);
            edgePoint2 = FLAG_AddVectors(offsetA, edgePoint2, offsetB);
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
        outVertex += 3;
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

// Wave state update (0x10003410).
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

// Message processing (0x10003530): types 13 and single-character commands.
dword FLAG::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD messageHead = ((MESSAGE_CURSOR *)pData)->head;
    if (messageHead.type != 13)
        return 0;

    byte command = ((FLAG_PACKED_MESSAGE *)pData)->command;
    dword result = 0;
    switch (command)
    {
        case 'Z':
        {
            FLAG_SHIP *ship = (FLAG_SHIP *)m_api->GetEntity(unk_20);
            if (ship)
            {
                float factor = (float)pow(ship->unk_120 * 4.0f, 1.0);
                m_width = factor * m_width;
                m_length = factor * m_length * 0.8f;
                unk_134 = factor * unk_134 * 0.8f;
            }
            result = 1;
        }
        break;
        case 'K':
        {
            FLAG_PACKED_WORD *payload = (FLAG_PACKED_WORD *)pData;
            FLAG_MESH *mesh = m_mesh;
            word colorValue = payload->value;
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
            result = 1;
        }
        break;
        case 'L':
        {
            FLAG_PACKED_DWORD *payload = (FLAG_PACKED_DWORD *)pData;
            m_angleOffset = payload->value;
            result = 1;
        }
        break;
        case 'O':
            m_length = 0.1f;
            m_size[0] = 0.1f;
            m_size[2] = 0.1f;
            m_width = 0.06f;
            m_size[1] = 0.06f;
            unk_134 = 0.3f;
            m_mode = 1;
            result = 1;
            break;
        case 'Q':
            m_mode = 2;
            RebuildMesh();
            result = 1;
            break;
        default:
            break;
    }
    return result;
}
