#include <windows.h>
#include "engine_views.h"
#include "vec3.h"
#include <string.h>
#include <math.h>
#include "FLAG.h"

// Floating base added to the wave target draw (13.0 in the reference image).
float g_waveBase = 13.0f;

FLAG_BASE::FLAG_BASE()
{
    memset(m_matrix, 0, sizeof(m_matrix));
    memset(m_104, 0, sizeof(m_104));
    memset(m_value, 0, sizeof(m_value));
    m_18 = 1;
    m_handle = -1;
}

dword FLAG_BASE::Init(void *api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

dword FLAG_BASE::Set6(float v0, float v1, float v2, float v3, float v4, float v5)
{
    m_value[0] = v0;
    m_value[1] = v1;
    m_value[2] = v2;
    m_value[3] = v3;
    m_value[4] = v4;
    m_value[5] = v5;
    return 1;
}

dword FLAG_BASE::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

dword FLAG_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword FLAG_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

dword FLAG_BASE::ProcessMessage(MESSAGE *message)
{
    (void)message;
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

    m_service = (SERVICE *)m_api->v59(m_api->v50(), 2);
    if (!m_service)
        return 0;

    m_coordinator = 0;
    long link = (long)m_api->v42("coordinator", "coordinator");
    if (link >= 0)
        m_coordinator = (COORDINATOR_API *)m_api->v40((dword)link);

    m_180 = 0.05f;
    m_11C[0] = 0.05f;
    m_11C[2] = 0.05f;
    m_17C = 0.02f;
    m_11C[1] = 0.02f;
    memset(m_110, 0, sizeof(m_110));
    memset(m_128, 0, sizeof(m_128));
    m_flags = 0x51;
    m_lastCoord = -1;
    m_angleOffset = 0.0f;
    m_segments = 10;
    m_ready = 0;
    m_timer = 100;
    m_134 = 0.15f;
    m_190 = 0;
    m_19C = g_waveBase;
    m_184 = 0;
    m_188 = 0;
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
    mesh->vertices = vertices;
    mesh->faceCount = 40;
    mesh->vertexCount = 33;
    mesh->m_14 = 0;
    mesh->m_18 = -1;

    double step = (double)m_180 / (double)m_segments;
    unsigned short row = 0;
    unsigned short col = 0;
    for (int vi = 0; vi < 33; ++vi)
    {
        FLAG_VERTEX *v = &vertices[vi];
        v->color = 0x00FFFFFF;
        v->m_24 = 0;
        v->z = (float)((double)row * step);
        v->y = (float)((double)col * m_17C * 0.5f);
        v->x = 0.0f;
        v->m_0C = 1.0f;
        v->m_10 = 0.0f;
        v->m_14 = 0.0f;
        ++col;
        if (col == 3)
        {
            col = 0;
            ++row;
        }
    }

    double invSeg = 1.0 / (double)m_segments;
    row = 0;
    short faceCol = 0;
    for (int fi = 0; fi < 40; ++fi)
    {
        FLAG_FACE *f = &faces[fi];
        f->color = 0;
        int base = 3 * row;
        float u = (float)((double)row * invSeg);
        float uNext = (float)((double)(row + 1) * invSeg);
        switch (faceCol)
        {
            case 0:
                f->i0 = base;
                f->i1 = base + 1;
                f->i2 = base + 3;
                vertices[base].u = (float)u;
                vertices[base].v = 1.0f;
                vertices[base + 1].u = (float)u;
                vertices[base + 1].v = 0.5f;
                vertices[base + 2].u = (float)uNext;
                vertices[base + 2].v = 1.0f;
                break;
            case 1:
                f->i0 = base + 1;
                f->i1 = base + 4;
                f->i2 = base + 3;
                vertices[base + 1].u = (float)u;
                vertices[base + 1].v = 0.5f;
                vertices[base + 4].u = (float)uNext;
                vertices[base + 4].v = 0.5f;
                vertices[base + 2].u = (float)uNext;
                vertices[base + 2].v = 1.0f;
                break;
            case 2:
                f->i0 = base + 1;
                f->i1 = base + 2;
                f->i2 = base + 4;
                vertices[base + 1].u = (float)u;
                vertices[base + 1].v = 0.5f;
                vertices[base + 2].u = (float)u;
                vertices[base + 2].v = 0.0f;
                vertices[base + 4].u = (float)uNext;
                vertices[base + 4].v = 0.5f;
                break;
            case 3:
                f->i0 = base + 2;
                f->i1 = base + 5;
                f->i2 = base + 4;
                vertices[base + 2].u = (float)u;
                vertices[base + 2].v = 0.0f;
                vertices[base + 5].u = (float)uNext;
                vertices[base + 5].v = 0.0f;
                vertices[base + 4].u = (float)uNext;
                vertices[base + 4].v = 0.5f;
                break;
            default:
                break;
        }
        ++faceCol;
        if (faceCol == 4)
        {
            faceCol = 0;
            ++row;
        }
    }

    m_174 = -1;
    return 1;
}

// Rebuild the mesh for the "Q" (mode 2) layout: 62 vertices, 60 faces.
void FLAG::RebuildMesh()
{
    FLAG_MESH *mesh = m_mesh;
    m_180 = 0.15f;
    m_11C[0] = 0.15f;
    m_11C[2] = 0.15f;
    m_17C = 0.006f;
    m_11C[1] = 0.006f;
    m_segments = 30;
    m_134 = 0.45000002f;

    dword oldColor = mesh->faces[0].color;
    delete mesh->faces;
    FLAG_FACE *faces = new FLAG_FACE[60];
    mesh->faces = faces;
    delete mesh->vertices;
    FLAG_VERTEX *vertices = new FLAG_VERTEX[62];
    mesh->vertices = vertices;
    mesh->m_14 = 0;
    mesh->m_18 = -1;
    mesh->faceCount = 60;
    mesh->vertexCount = 62;

    double step = (double)m_180 / (double)m_segments;
    unsigned short row = 0;
    unsigned short col = 0;
    for (int vi = 0; vi < 62; ++vi)
    {
        FLAG_VERTEX *v = &vertices[vi];
        v->color = 0x00FFFFFF;
        v->m_24 = 0;
        v->z = (float)((double)row * step);
        v->y = (float)((double)col * m_17C);
        v->x = 0.0f;
        v->m_0C = 1.0f;
        v->m_10 = 0.0f;
        v->m_14 = 0.0f;
        ++col;
        if (col == 2)
        {
            col = 0;
            ++row;
        }
    }

    double invSeg = 1.0 / (double)m_segments;
    row = 0;
    unsigned short faceCol = 0;
    for (int fi = 0; fi < 60; ++fi)
    {
        FLAG_FACE *f = &faces[fi];
        int base = 2 * row;
        float u = (float)((double)row * invSeg);
        f->color = oldColor;
        float uNext = (float)((double)(row + 1) * invSeg);
        if (faceCol)
        {
            if (faceCol == 1)
            {
                f->i0 = base;
                f->i1 = base + 3;
                f->i2 = base + 2;
                vertices[base].u = u;
                vertices[base].v = 1.0f;
                vertices[base + 3].u = uNext;
                vertices[base + 2].u = uNext;
                vertices[base + 3].v = 1.0f;
            }
        }
        else
        {
            f->i0 = base;
            f->i1 = base + 1;
            f->i2 = base + 3;
            vertices[base].u = u;
            vertices[base].v = 1.0f;
            vertices[base + 1].u = u;
            vertices[base + 1].v = 0.0f;
            vertices[base + 3].u = uNext;
            vertices[base + 3].v = 0.0f;
        }
        ++faceCol;
        if (faceCol == 2)
        {
            faceCol = 0;
            ++row;
        }
    }
}

// Virtual f4 (0x10001800): accumulates delta, renders once the interval
// threshold is exceeded, and sets the two render states.
dword FLAG::f4(dword a2, dword a3)
{
    if (m_stopped)
        return 0;

    dword threshold = 0;
    dword time = m_timeAccum + a2;
    m_timeAccum = time;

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

    if (time <= threshold || m_matrix[13] <= 0.0f)
    {
        if (m_matrix[13] < -0.5f)
            m_stopped = 1;
    }
    else
    {
        Render(time, a3);
        m_timeAccum = 0;
    }

    FLAG_MESH *mesh = m_mesh;
    if (!mesh->faceCount)
        return 0;

    m_service->v27(22, 1);
    m_service->v27(28, 1);
    m_service->v26(m_id);
    m_service->v27(22, 3);
    return 1;
}

// Cloth animation and render (0x100018F0).
int FLAG::Render(dword timeAccum, dword viewIndex)
{
    m_174 = 0;
    int faceCount = (m_mode == 2) ? 2 * m_segments : 4 * m_segments;
    FLAG_MESH *mesh = m_mesh;
    FLAG_VERTEX *vertices = mesh->vertices;

    FLAG_VIEW *view = (FLAG_VIEW *)m_api->v75(m_api->v73(viewIndex));
    if (!view)
        return 0;

    VEC3 pos = view->pos;
    float dz = pos.z - m_matrix[14];
    float dy = pos.y - m_matrix[13];
    float dx = pos.x - m_matrix[12];
    float dist2 = dx * dx + dy * dy + dz * dz;
    if (dist2 > 0.0f)
    {
        float t = (float)view->m_54 * view->m_44 * 0.5f / dist2;
        if (t < 0.5f && m_ready)
        {
            if (m_state == 1)
            {
                mesh->faceCount = 0;
                return 1;
            }
            m_state = 1;
        }
        else if (t < 6.0f && m_ready)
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
                m_countdown = (int)t;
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
        int coordInt = m_coordinator->GetInt(1);
        if (coordInt != m_lastCoord || !m_ready)
        {
            m_lastCoord = coordInt;
            VEC3 color;
            m_coordinator->GetVec3(2, &color);
            float scale = m_coordinator->GetFloat(2);
            float avg = (color.z * 0.2f + color.y * 0.5f + color.x * 0.3f) * 0.3f;
            color.x = color.x * scale + avg;
            color.y = color.y * scale + avg;
            color.z = color.z * scale + avg;
            if (color.x > 1.0f)
                color.x = 1.0f;
            if (color.y > 1.0f)
                color.y = 1.0f;
            if (color.z > 1.0f)
                color.z = 1.0f;
            VEC3 secondColor;
            m_coordinator->GetVec3(1, &secondColor);
            dword packed = ((dword)(int)(color.x * 255.0f) << 16) | ((dword)(int)(color.y * 255.0f) << 8)
                           | (dword)(int)(color.z * 255.0f);
            for (int i = 0; i < mesh->vertexCount; ++i)
                mesh->vertices[i].color = packed;
        }
    }

    if (m_timer == 0)
        m_ready = 1;
    else
        m_timer--;

    mesh->faceCount = faceCount;
    m_184 += timeAccum;
    UpdateWave(timeAccum);

    if (m_mode == 2)
    {
        float stepScale = m_180 / (float)m_segments;
        FLAG_VEC4 basePoint(0.0, 0.0, 0.0, 1.0);
        FLAG_VEC4 p0(0.0, 0.0, 0.0, 1.0);
        FLAG_VEC4 p1(0.0, 0.0, 0.0, 1.0);
        FLAG_VEC4 scratch(0.0, 0.0, 0.0, 1.0);
        FLAG_VEC4 step(0.0, 0.0, 0.0, 0.0);
        FLAG_VEC4 tmpA(0.0, 0.0, 0.0, 0.0);
        FLAG_VEC4 tmpB(0.0, 0.0, 0.0, 0.0);
        FLAG_VEC4 widthDir(0.0, (double)m_17C, 0.0, 0.0);

        double ang = (double)m_104[1] - m_angleOffset;
        FLAG_VEC4 dir(cos(ang), (m_19C - 20.0f) * 0.045, sin(ang), 0.0);
        double len = sqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        dir.x /= len;
        dir.y /= len;
        dir.z /= len;
        dir = FLAG_ScaleVec(dir, stepScale, 0.0);

        FLAG_VEC4 side;
        side = FLAG_CrossVec(dir, widthDir);
        double slen = sqrt(side.x * side.x + side.y * side.y + side.z * side.z);
        side.x /= slen;
        side.y /= slen;
        side.z /= slen;

        FLAG_VEC4 upRaw = FLAG_CrossVec(dir, side);
        FLAG_VEC4 up;
        up = FLAG_NegVec(upRaw);
        double ulen = sqrt(up.x * up.x + up.y * up.y + up.z * up.z);
        up.x /= ulen;
        up.y /= ulen;
        up.z /= ulen;

        float amp = m_19C;
        float v106, v105;
        if (amp > 8.0f)
        {
            float excess = amp - 8.0f;
            v106 = 0.025 - excess * 0.00166;
            v105 = (20.0f - amp) * 0.00088;
        }
        else
        {
            v106 = (amp - 1.0f) * 0.0025 + 0.005;
            v105 = amp * 0.00132;
        }
        int count = (int)((20.0f - amp) * 205.0f + 300.0f);
        if (m_184 >= (dword)(count * 3))
            m_184 = 0;
        float invSeg = 1.0f / (float)m_segments;
        float angleStep = invSeg * 18.8493;
        float baseAngle = (float)((double)m_184 * 6.2831 / (double)count);

        FLAG_VERTEX *out = vertices;
        for (dword i = 0; i <= (dword)m_segments; ++i)
        {
            if (i == 0)
            {
                p0 = basePoint;
                p1 = FLAG_AddVec(p0, widthDir, 1.0);
            }
            else
            {
                double di = (double)i;
                step = FLAG_ScaleVec(dir, di, 0.0);
                p0 = FLAG_AddVec(step, basePoint, 1.0);
                float phase = (float)i * angleStep - baseAngle;
                float wave1 = (sin(phase * 0.33333334f) * (v106 + v106) + sin(phase) * v106) * invSeg * (float)i;
                tmpA = FLAG_ScaleVec(side, wave1, 0.0);
                p0 = FLAG_AddVec(p0, tmpA, 1.0);
                float wave2 = sin(phase) * invSeg * (float)i * 0.008f;
                tmpB = FLAG_ScaleVec(up, wave2, 0.0);
                p0 = FLAG_AddVec(p0, tmpB, 1.0);
                double stepLen = sqrt(step.x * step.x + step.y * step.y + step.z * step.z);
                step.x /= stepLen;
                step.y /= stepLen;
                step.z /= stepLen;
                if (i > 2)
                {
                    float wave3 = sin(phase + phase) * invSeg * v105 * (float)i;
                    tmpA = FLAG_ScaleVec(step, wave3, 0.0);
                    p0 = FLAG_SubVec(p0, tmpA, 1.0);
                }
                tmpB = FLAG_ScaleVec(up, m_17C, 0.0);
                p1 = FLAG_AddVec(p0, tmpB, 1.0);
            }
            scratch = p0;
            out[0].x = (float)p0.x;
            out[0].y = (float)p0.y;
            out[0].z = (float)p0.z;
            out[1].x = (float)p1.x;
            out[1].y = (float)p1.y;
            out[1].z = (float)p1.z;
            out += 2;
        }
        return 1;
    }

    float amp = m_19C;
    float v106, v100;
    if (amp > 8.0f)
    {
        float excess = amp - 8.0f;
        if (m_mode == 0)
        {
            v106 = 0.001f;
            v100 = 0.025 - excess * 0.00166;
        }
        else
        {
            v100 = 0.075 - excess * 0.005;
            v106 = 0.003f;
        }
    }
    else
    {
        float diff = amp - 1.0f;
        if (m_mode == 0)
        {
            v106 = 0.001f;
            v100 = diff * 0.0032 + 0.005;
        }
        else
        {
            v100 = diff * 0.00857 + 0.015;
            v106 = 0.003f;
        }
    }
    int count = (int)((20.0f - amp) * 205.0f + 300.0f);
    if (m_184 >= (dword)count)
        m_184 = 0;
    float baseAngle = (float)((double)m_184 * 6.2831 / (double)count);
    FLAG_VEC4 widthHalf(0.0, (double)m_17C * 0.5, 0.0, 0.0);
    float stepScale = m_180 / (float)m_segments;
    float angleStep = (float)(6.2831 / (double)m_segments);
    FLAG_VEC4 origin(0.0, 0.0, 0.0, 1.0);

    double ang = (double)m_104[1] - m_angleOffset;
    FLAG_VEC4 dir(cos(ang), (m_19C - 20.0f) * 0.045, sin(ang), 0.0);
    double len = sqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    dir.x /= len;
    dir.y /= len;
    dir.z /= len;
    dir = FLAG_ScaleVec(dir, stepScale, 0.0);

    FLAG_VEC4 side;
    side = FLAG_DirCross(dir, widthHalf);
    double slen = sqrt(side.x * side.x + side.y * side.y + side.z * side.z);
    side.x /= slen;
    side.y /= slen;
    side.z /= slen;

    FLAG_VEC4 upCross = FLAG_DirCross(dir, side);
    FLAG_VEC4 up;
    up = FLAG_DirNeg(upCross);
    double ulen = sqrt(up.x * up.x + up.y * up.y + up.z * up.z);
    up.x /= ulen;
    up.y /= ulen;
    up.z /= ulen;

    FLAG_VEC4 step(0.0, 0.0, 0.0, 0.0);
    FLAG_VEC4 tmpA(0.0, 0.0, 0.0, 0.0);
    FLAG_VEC4 tmpB(0.0, 0.0, 0.0, 0.0);
    FLAG_VEC4 p0(0.0, 0.0, 0.0, 1.0);
    FLAG_VEC4 p1(0.0, 0.0, 0.0, 1.0);
    FLAG_VEC4 p2(0.0, 0.0, 0.0, 1.0);
    FLAG_VEC4 scratch(0.0, 0.0, 0.0, 1.0);

    FLAG_VERTEX *out = vertices;
    for (dword i = 0; i <= (dword)m_segments; ++i)
    {
        if (i == 0)
        {
            p0 = origin;
            p1 = FLAG_PointSum(p0, widthHalf);
            p2 = FLAG_PointSum(p1, widthHalf);
        }
        else
        {
            double di = (double)i;
            step = FLAG_DirScale(dir, di);
            p0 = FLAG_PointSum(step, origin);
            float phase = (float)i * angleStep - baseAngle;
            float waveSide = sin(phase) * v100 * (float)i * 0.1f;
            double waveUp = (double)((float)i * 0.1f) * sin(phase + phase) * v106;
            tmpA = FLAG_DirScale(up, waveUp);
            p0 = FLAG_PointSum(p0, tmpA);
            p1 = FLAG_PointSum(p0, widthHalf);
            p2 = FLAG_PointSum(p1, widthHalf);
            tmpA = FLAG_DirScale(side, waveSide);
            p1 = FLAG_PointSum(p1, tmpA);
            waveSide = (float)(waveSide * 0.8);
            tmpA = FLAG_DirScale(side, waveSide);
            p0 = FLAG_PointSum(p0, tmpA);
            tmpB = FLAG_DirScale(side, waveSide);
            p2 = FLAG_AddVectors(tmpA, p2, tmpB);
        }
        scratch = p0;
        out[0].x = (float)p0.x;
        out[0].y = (float)p0.y;
        out[0].z = (float)p0.z;
        out[1].x = (float)p1.x;
        out[1].y = (float)p1.y;
        out[1].z = (float)p1.z;
        out[2].x = (float)p2.x;
        out[2].y = (float)p2.y;
        out[2].z = (float)p2.z;
        out += 3;
    }
    return 1;
}
