#include <windows.h>
#include "face.h"
#include "log.h"
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "DAMAGE.h"
#include "message_cursor.h"

// Module initialized data in reference address order.

const char g_funcInit[] = "BOOL DAMAGE::Init(void * _API)";
const char g_funcProcess[] = "long DAMAGE::ProcessMessage(BYTE* pData)";
const char g_funcExecute[] = "long DAMAGE::Execute(DWORD DeltaTime)";
const char g_funcRealize[] = "long DAMAGE::Realize(DWORD DeltaTime, long vp_ind)";
const char g_funcCode[] = "DWORD DAMAGE::CodeDamageState(int trg, float tx, float ty)";
const char g_funcDecode[] = "bool DAMAGE::DecodeDamageState(DWORD data, int &trg, float &tx, float &ty)";
const char g_funcSetStain[] = "void DAMAGE::SetStain(long geoID, long sobj, long trg, float x, float y, "
                              "float z)";
const char g_funcFreeStain[] = "void DAMAGE::FreeStain(UINT i)";
const char g_funcFindFree[] = "int DAMAGE::FindFreeStain()";
const char g_funcRestore[] = "void DAMAGE::RestoreStain(long geoID, DWORD state)";
const char g_funcMoveByNormal[] = "void DAMAGE::MoveByNormal(UINT iTrg)";
const char g_funcCopyVertex[] = "void DAMAGE::CopyVertex(TSET_VERTEX & vd, Vertex3DF & vs)";

char g_holeTf[] = "hole.tf";

void *g_log = 0;

static __inline dword ScaleColor(dword color, float factor)
{
    dword r = TruncToDword((double)((color >> 16) & 0xFF) * factor) & 0xFF;
    dword g = TruncToDword((double)((color >> 8) & 0xFF) * factor) & 0xFF;
    dword b = TruncToDword((double)(color & 0xFF) * factor) & 0xFF;
    return (r << 16) | (g << 8) | b;
}

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    srand(GetTickCount());
    DAMAGE *damage = new DAMAGE;
    if (!damage)
        return 0;
    damage->m_entity = 0;
    memset(damage->m_stains, 0, sizeof(damage->m_stains));
    memset(damage->m_value, 0, sizeof(damage->m_value));
    damage->m_render.m_stainCount = 0;
    damage->m_render.m_vertexCount = 0;
    damage->m_render.m_sets = damage->m_sets;
    damage->m_render.m_type = 2;
    damage->m_render.m_vertices = damage->m_vertices;
    return damage;
}

dword DAMAGE::Init(void *api)
{
    try
    {
        m_api = (VAPI *)api;
        if (!api)
            return 0;

        g_log = m_api->GetLog();
        m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
        if (!m_service)
            return 0;
        m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
        if (!m_soundService)
            return 0;

        m_flags = 0x51;

        dword texture = m_service->LoadTextureResource((dword)g_holeTf);
        for (UINT i = 0; i < 16; ++i)
        {
            m_sets[i].m_texture = texture;
            m_sets[i].m_vertex0 = 3 * i;
            m_sets[i].m_vertex1 = 3 * i + 1;
            m_sets[i].m_vertex2 = 3 * i + 2;
        }

        m_handle = (long)&m_render;
        m_colorRamp = ((DAMAGE_RAMP *)m_service->GetLayerData())->m_table;
        return 1;
    }
    catch (int e)
    {
        ((LOG *)g_log)->AppendTrace((void *)e);
        ((LOG *)g_log)->AppendTrace((void *)g_funcInit);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcInit);
        throw;
    }
}

dword DAMAGE::ProcessMessage(BYTE *pData)
{
    try
    {
        DAMAGE_ENTITY *entity = 0;
        if (!pData)
            return 0;

        MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
        DAMAGE_MESSAGE_CURSOR cursor = {&((MESSAGE_CURSOR *)pData)->payload.word.word0};

        if (head.type != 14)
        {
            if (head.type == 25 && rand() <= 2000)
            {
                if (m_ownerId == head.command)
                {
                    long subObjectIndex = (long)*cursor.words++;
                    long targetIndex = (long)*cursor.words++;
                    if (subObjectIndex >= 0 && targetIndex >= 0)
                    {
                        float x = *cursor.floats++;
                        float y = *cursor.floats++;
                        float z = *cursor.floats++;
                        entity = (DAMAGE_ENTITY *)m_api->GetEntity(m_ownerId);
                        if (entity)
                        {
                            long geoID = entity->m_geometryId;
                            if (geoID != -1)
                                SetStain(geoID, subObjectIndex, targetIndex, x, y, z);
                        }
                    }
                }
            }
            return 1;
        }

        entity = (DAMAGE_ENTITY *)m_api->GetEntity(m_ownerId);
        if (entity)
        {
            m_syncState = entity->m_syncState;
            entity = (DAMAGE_ENTITY *)m_api->GetEntity(m_ownerId);
            if (entity)
            {
                long geoID = entity->m_geometryId;
                if (geoID != -1 && m_owner)
                {
                    for (int i = 0; i < 16; ++i)
                        RestoreStain(geoID, m_owner->m_states[i]);
                }
            }
            return 1;
        }
        return 0;
    }
    catch (int e)
    {
        ((LOG *)g_log)->AppendTrace((void *)e);
        ((LOG *)g_log)->AppendTrace((void *)g_funcProcess);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcProcess);
        throw;
    }
}

dword DAMAGE::Execute(dword DeltaTime)
{
    try
    {
        for (UINT i = 0; i < 16; ++i)
        {
            if (m_stains[i].m_state & 0x80000000)
            {
                m_stains[i].m_elapsed += DeltaTime * 0.001f;
                if (m_stains[i].m_elapsed >= m_stains[i].m_duration)
                    FreeStain(i);
            }
        }
        return 1;
    }
    catch (int e)
    {
        ((LOG *)g_log)->AppendTrace((void *)e);
        ((LOG *)g_log)->AppendTrace((void *)g_funcExecute);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcExecute);
        throw;
    }
}

dword DAMAGE::Realize(dword DeltaTime, dword vp_ind)
{
    try
    {
        if (m_render.m_stainCount == 0)
            return 1;

        m_service->SetRenderState(22, 1);
        m_service->SetRenderState(28, 0);
        m_service->SetRenderState(14, 0);
        m_service->SetRenderState(3, 3);
        m_service->SetRenderState(15, 0);
        m_service->SetRenderState(27, 1);
        m_service->SetRenderState(21, 2);
        m_service->SetRenderState(19, 1);
        m_service->SetRenderState(20, 4);
        m_service->ApplyTransform((dword)m_matrix);

        DAMAGE_VIEW *viewInfo = (DAMAGE_VIEW *)m_api->GetCamera((dword)m_api->GetCameraSlotByIndex(vp_ind));
        int i;
        if (!m_entity)
            m_entity = (DAMAGE_ENTITY *)m_api->GetEntity(m_api->FindRoot(m_id));

        if (m_entity)
        {
            float dist =
                sqrtf((viewInfo->m_screenY - m_entity->m_screenY) * (viewInfo->m_screenY - m_entity->m_screenY)
                      + (viewInfo->m_screenX - m_entity->m_screenX) * (viewInfo->m_screenX - m_entity->m_screenX));
            dword vertexColor = TruncToDword(dist * 255.0f);
            if (vertexColor > 0xFFFF)
                vertexColor = 0xFFFF;
            vertexColor = m_colorRamp[vertexColor];
            vertexColor = (vertexColor * vertexColor) >> 8;
            vertexColor = vertexColor | ((vertexColor | (vertexColor << 8)) << 8);
            for (i = 0; i < 48; ++i)
                m_vertices[i].color = vertexColor;
        }
        else
        {
            for (i = 0; i < 48; ++i)
                m_vertices[i].color = 0xFFFFFF;
        }

        for (i = 0; i < 16; ++i)
        {
            if (m_stains[i].m_state & 0x80000000)
            {
                float factor = 1.0f - m_stains[i].m_invDuration * m_stains[i].m_elapsed;
                if (factor > 1.0f)
                    factor = 1.0f;
                else if (factor < 0.0f)
                    factor = 0.0f;

                dword vertexBase = 3 * m_stains[i].m_group;
                m_vertices[vertexBase + 0].color = ScaleColor(m_vertices[vertexBase + 0].color, factor);
                m_vertices[vertexBase + 1].color = ScaleColor(m_vertices[vertexBase + 1].color, factor);
                m_vertices[vertexBase + 2].color = ScaleColor(m_vertices[vertexBase + 2].color, factor);
            }
        }

        m_service->DrawMesh((dword)&m_render);
        m_service->SetRenderState(27, 0);
        m_service->SetRenderState(3, 1);
        m_service->SetRenderState(22, 3);
        m_service->SetRenderState(28, 1);
        m_service->SetRenderState(14, 1);
        return 1;
    }
    catch (int e)
    {
        ((LOG *)g_log)->AppendTrace((void *)e);
        ((LOG *)g_log)->AppendTrace((void *)g_funcRealize);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcRealize);
        throw;
    }
}

dword DAMAGE::CodeDamageState(int targetIndex, float tx, float ty)
{
    try
    {
        if (targetIndex >= 0x8000)
            return 0;
        if (tx < -1.0f)
            tx = -1.0f;
        else if (tx > 1.0f)
            tx = 1.0f;
        if (ty < -1.0f)
            ty = -1.0f;
        else if (ty > 1.0f)
            ty = 1.0f;

        int xByte = (int)(tx * 127.0f) & 0xFF;
        int yByte = (int)(ty * 127.0f) & 0xFF;
        return xByte | ((yByte | ((targetIndex | 0xFFFF8000) << 8)) << 8);
    }
    catch (int e)
    {
        ((LOG *)g_log)->AppendTrace((void *)e);
        ((LOG *)g_log)->AppendTrace((void *)g_funcCode);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcCode);
        throw;
    }
}

bool DAMAGE::DecodeDamageState(dword data, int &targetIndex, float &tx, float &ty)
{
    try
    {
        if ((data & 0x80000000) == 0)
            return false;

        tx = SignedCharToFloat(data & 0xFF) * 0.0078740157f;
        ty = SignedCharToFloat((data >> 8) & 0xFF) * 0.0078740157f;
        targetIndex = (int)((data >> 16) & 0x7FFF);
        return true;
    }
    catch (int e)
    {
        ((LOG *)g_log)->AppendTrace((void *)e);
        ((LOG *)g_log)->AppendTrace((void *)g_funcDecode);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcDecode);
        throw;
    }
}

void DAMAGE::SetStain(long geoID, long sobj, long trg, float x, float y, float z)
{
    try
    {
        int stain = FindFreeStain();
        if (stain < 0)
            return;

        MESH_VERTEX *verts = 0;
        word *indices = 0;
        DAMAGE_SEGMENT *seg = 0;
        int i = 0;
        int total = 0;

        for (i = 0; i < sobj; ++i)
        {
            seg = (DAMAGE_SEGMENT *)m_service->GetTrack((dword)&verts, (dword)&indices, (dword)geoID, (dword)i);
            if (!seg || !verts || !indices)
                return;
            total += seg->m_vertexCount;
        }

        seg = (DAMAGE_SEGMENT *)m_service->GetTrack((dword)&verts, (dword)&indices, (dword)geoID, (dword)sobj);
        if (!seg || !verts || !indices)
            return;
        if (trg >= seg->m_vertexCount)
            return;

        DAMAGE_MODEL_OBJECT *model = (DAMAGE_MODEL_OBJECT *)m_service->GetContextSlot(seg->m_modelId);
        if (!model)
            return;

        DAMAGE_QUERY query;
        memset(&query, 0, sizeof(query));
        query.m_size = 0x7C;
        model->m_geometry->m_vtable->m_query(model->m_geometry, &query);
        if (query.m_result)
            return;

        total += trg;
        if (!(CodeDamageState(total, 0.0f, 0.0f) & 0x80000000))
            return;

        dword base = m_sets[m_stains[stain].m_group].m_vertex0;

        CopyVertex(m_vertices[base + 0], verts[indices[3 * trg + 0]]);
        CopyVertex(m_vertices[base + 1], verts[indices[3 * trg + 1]]);
        CopyVertex(m_vertices[base + 2], verts[indices[3 * trg + 2]]);

        m_stains[stain].m_elapsed = 0.0f;
        m_stains[stain].m_duration = (float)rand() * 0.0054933317f + 300.0f;
        m_stains[stain].m_invDuration = 1.0f / m_stains[stain].m_duration;

        float ax = m_vertices[base + 1].x - m_vertices[base + 0].x;
        float ay = m_vertices[base + 1].y - m_vertices[base + 0].y;
        float az = m_vertices[base + 1].z - m_vertices[base + 0].z;
        float lenA2 = az * az + ay * ay + ax * ax;
        if (lenA2 == 0.0f)
        {
            FreeStain(stain);
            return;
        }

        float bx = m_vertices[base + 2].x - m_vertices[base + 0].x;
        float by = m_vertices[base + 2].y - m_vertices[base + 0].y;
        float bz = m_vertices[base + 2].z - m_vertices[base + 0].z;
        float lenB2 = bz * bz + by * by + bx * bx;
        if (lenB2 == 0.0f)
        {
            FreeStain(stain);
            return;
        }

        x -= m_matrix[12];
        y -= m_matrix[13];
        z -= m_matrix[14];
        float lx = x * m_matrix[0] + y * m_matrix[1] + z * m_matrix[2];
        float ly = x * m_matrix[4] + y * m_matrix[5] + z * m_matrix[6];
        float lz = x * m_matrix[8] + y * m_matrix[9] + z * m_matrix[10];
        lx -= m_vertices[base + 0].x;
        ly -= m_vertices[base + 0].y;
        lz -= m_vertices[base + 0].z;
        float lenP2 = lz * lz + ly * ly + lx * lx;
        if (lenP2 == 0.0f)
        {
            FreeStain(stain);
            return;
        }

        float lenA = (float)sqrt(lenA2);
        float invLenA = 1.0f / lenA;
        float projB = (bz * az + by * ay + bx * ax) * invLenA;
        float height = (float)sqrt(lenB2 - projB * projB);
        float tx = (lz * az + ly * ay + lx * ax) * invLenA * invLenA;
        float ty = (lz * bz + ly * by + lx * bx) / lenB2;
        float projA = tx * lenA;
        float distP = (float)sqrt(lenP2 - projA * projA);

        m_vertices[base + 0].u = 0.5f - projA * 30.0f;
        m_vertices[base + 1].u = (lenA - projA) * 30.0f + 0.5f;
        m_vertices[base + 2].u = (projB - projA) * 30.0f + 0.5f;
        float vv = 0.5f - distP * 30.0f;
        m_vertices[base + 0].v = vv;
        m_vertices[base + 1].v = vv;
        m_vertices[base + 2].v = (height - distP) * 30.0f + 0.5f;

        MoveByNormal(m_stains[stain].m_group);
        m_stains[stain].m_state = CodeDamageState(total, tx, ty);
        if (m_render.m_stainCount < 16)
        {
            m_render.m_vertexCount += 3;
            m_render.m_stainCount++;
        }
        if (m_owner)
            m_owner->m_states[stain] = m_stains[stain].m_state;
    }
    catch (int e)
    {
        ((LOG *)g_log)->AppendTrace((void *)e);
        ((LOG *)g_log)->AppendTrace((void *)g_funcSetStain);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcSetStain);
        throw;
    }
}

void DAMAGE::FreeStain(UINT i)
{
    try
    {
        if (m_stains[i].m_state & 0x80000000)
        {
            UINT best = i;
            for (UINT k = 0; k < 16; ++k)
            {
                if ((m_stains[k].m_state & 0x80000000) && m_stains[k].m_group < m_stains[best].m_group)
                    best = k;
            }

            if (best != i)
            {
                m_vertices[3 * m_stains[best].m_group] = m_vertices[3 * m_stains[i].m_group];
                m_vertices[3 * m_stains[best].m_group + 1] = m_vertices[3 * m_stains[i].m_group + 1];
                m_vertices[3 * m_stains[best].m_group + 2] = m_vertices[3 * m_stains[i].m_group + 2];
                m_stains[best].m_group = m_stains[i].m_group;
            }

            m_stains[i].m_state = 0;
            if (m_owner)
                m_owner->m_states[i] = 0;
            m_render.m_stainCount--;
            m_render.m_vertexCount -= 3;
        }
    }
    catch (int e)
    {
        ((LOG *)g_log)->AppendTrace((void *)e);
        ((LOG *)g_log)->AppendTrace((void *)g_funcFreeStain);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcFreeStain);
        throw;
    }
}

int DAMAGE::FindFreeStain()
{
    try
    {
        UINT i;
        if (m_render.m_stainCount < 16)
        {
            i = 0;
            for (; i < 16; ++i)
            {
                if (!(m_stains[i].m_state & 0x80000000))
                    break;
            }
            m_stains[i].m_group = m_render.m_stainCount;
            m_stains[i].m_state = 0;
            return i;
        }

        UINT best = 0;
        float maxElapsed = m_stains[0].m_elapsed;
        for (UINT j = 1; j < 16; ++j)
        {
            if (m_stains[j].m_elapsed > maxElapsed)
            {
                maxElapsed = m_stains[j].m_elapsed;
                best = j;
            }
        }
        if (0.6f * m_stains[best].m_duration > m_stains[best].m_elapsed)
            return -1;
        return best;
    }
    catch (int e)
    {
        ((LOG *)g_log)->AppendTrace((void *)e);
        ((LOG *)g_log)->AppendTrace((void *)g_funcFindFree);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcFindFree);
        throw;
    }
}

void DAMAGE::RestoreStain(long geoID, dword state)
{
    try
    {
        int trg;
        float tx;
        float ty;
        if (!DecodeDamageState(state, trg, tx, ty))
            return;

        MESH_VERTEX *verts = 0;
        word *indices = 0;
        DAMAGE_SEGMENT *seg = 0;
        int total = 0;
        int i = 0;
        for (i = 0; total <= trg; ++i)
        {
            seg = (DAMAGE_SEGMENT *)m_service->GetTrack((dword)&verts, (dword)&indices, (dword)geoID, (dword)i);
            if (!seg || !verts || !indices)
                return;
            total += seg->m_vertexCount;
        }

        int indexInSegment = seg->m_vertexCount - total + trg;
        int stain = FindFreeStain();
        if (stain < 0)
            return;

        dword base = m_sets[m_stains[stain].m_group].m_vertex0;

        CopyVertex(m_vertices[base + 0], verts[indices[3 * indexInSegment + 0]]);
        CopyVertex(m_vertices[base + 1], verts[indices[3 * indexInSegment + 1]]);
        CopyVertex(m_vertices[base + 2], verts[indices[3 * indexInSegment + 2]]);

        m_stains[stain].m_duration = (float)rand() * 0.0054933317f + 300.0f;
        m_stains[stain].m_elapsed = ((float)rand() * 0.000021362956f + 0.3f) * m_stains[stain].m_duration;
        m_stains[stain].m_invDuration = 1.0f / m_stains[stain].m_duration;

        float ax = m_vertices[base + 1].x - m_vertices[base + 0].x;
        float ay = m_vertices[base + 1].y - m_vertices[base + 0].y;
        float az = m_vertices[base + 1].z - m_vertices[base + 0].z;
        float lenA2 = az * az + ay * ay + ax * ax;
        if (lenA2 == 0.0f)
        {
            FreeStain(stain);
            return;
        }

        float bx = m_vertices[base + 2].x - m_vertices[base + 0].x;
        float by = m_vertices[base + 2].y - m_vertices[base + 0].y;
        float bz = m_vertices[base + 2].z - m_vertices[base + 0].z;
        float lenB2 = bz * bz + by * by + bx * bx;
        if (lenB2 == 0.0f)
        {
            FreeStain(stain);
            return;
        }

        float lenA = (float)sqrt(lenA2);
        float invLenA = 1.0f / lenA;
        float projB = (bz * az + by * ay + bx * ax) * invLenA;
        float height = (float)sqrt(lenB2 - projB * projB);
        float projA = lenA * tx;
        float t = (1.0f - (projA - projB * ty) / (lenB2 * ty / projB - projB * ty)) * height * ty;

        m_vertices[base + 0].u = 0.5f - projA * 30.0f;
        m_vertices[base + 1].u = (lenA - projA) * 30.0f + 0.5f;
        m_vertices[base + 2].u = (projB - projA) * 30.0f + 0.5f;
        float vv = 0.5f - t * 30.0f;
        m_vertices[base + 0].v = vv;
        m_vertices[base + 1].v = vv;
        m_vertices[base + 2].v = (height - t) * 30.0f + 0.5f;

        MoveByNormal(m_stains[stain].m_group);
        m_stains[stain].m_state = state;
        if (m_render.m_stainCount < 16)
        {
            m_render.m_vertexCount += 3;
            m_render.m_stainCount++;
        }
    }
    catch (int e)
    {
        ((LOG *)g_log)->AppendTrace((void *)e);
        ((LOG *)g_log)->AppendTrace((void *)g_funcRestore);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcRestore);
        throw;
    }
}

static __inline DAMAGE_VEC3 MakeEdge(TSET_VERTEX *to, TSET_VERTEX *from)
{
    return DAMAGE_VEC3(to->x - from->x, to->y - from->y, to->z - from->z);
}

static __inline DAMAGE_VEC3 MakeCross(DAMAGE_VEC3 &x, DAMAGE_VEC3 &y)
{
    DAMAGE_VEC3 r;
    r.x = x.y * y.z - x.z * y.y;
    r.y = x.z * y.x - x.x * y.z;
    r.z = x.x * y.y - x.y * y.x;
    return r;
}

static __inline void Normalize(DAMAGE_VEC3 &v)
{
    float len = (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    float inv = 1.0f / len;
    v.x *= inv;
    v.y *= inv;
    v.z *= inv;
}

static __inline void AddNormal(TSET_VERTEX *v, DAMAGE_VEC3 &n)
{
    v->x += n.x;
    v->y += n.y;
    v->z += n.z;
}

void DAMAGE::MoveByNormal(UINT groupIndex)
{
    try
    {
        DAMAGE_VEC3 a = MakeEdge(&m_vertices[3 * groupIndex + 1], &m_vertices[3 * groupIndex + 0]);
        DAMAGE_VEC3 b = MakeEdge(&m_vertices[3 * groupIndex + 2], &m_vertices[3 * groupIndex + 0]);
        a = MakeCross(a, b);
        Normalize(a);
        a *= 0.0001f;
        AddNormal(&m_vertices[3 * groupIndex + 0], a);
        AddNormal(&m_vertices[3 * groupIndex + 1], a);
        AddNormal(&m_vertices[3 * groupIndex + 2], a);
    }
    catch (int e)
    {
        ((LOG *)g_log)->AppendTrace((void *)e);
        ((LOG *)g_log)->AppendTrace((void *)g_funcMoveByNormal);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcMoveByNormal);
        throw;
    }
}

void DAMAGE::CopyVertex(TSET_VERTEX &destination, MESH_VERTEX &source)
{
    try
    {
        destination.color = 0xFFFFFF;
        destination.color2 = 0x8F000000;
        destination.u = source.u;
        destination.v = source.v;
        destination.x = source.x;
        destination.y = source.y;
        destination.z = source.z;
        destination.nx = source.nx;
        destination.ny = source.ny;
        destination.nz = source.nz;
    }
    catch (int e)
    {
        ((LOG *)g_log)->AppendTrace((void *)e);
        ((LOG *)g_log)->AppendTrace((void *)g_funcCopyVertex);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcCopyVertex);
        throw;
    }
}
