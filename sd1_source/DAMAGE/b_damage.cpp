#include <windows.h>
#include "face.h"
#include "log.h"
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "camera.h"
#include "layer_data.h"
#include "DAMAGE.h"
#include "message_cursor.h"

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
LOG *g_log = 0;

static __inline dword ScaleColor(dword color, float factor)
{
    dword redColorPart = TruncToDword((double)((color >> 16) & 0xFF) * factor) & 0xFF;
    dword greenChannel = TruncToDword((double)((color >> 8) & 0xFF) * factor) & 0xFF;
    dword blueScaledValue = TruncToDword((double)(color & 0xFF) * factor) & 0xFF;
    return (redColorPart << 16) | (greenChannel << 8) | blueScaledValue;
}

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    srand(GetTickCount());
    DAMAGE *damage = new DAMAGE;
    if (damage)
    {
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
    return 0;
}

BOOL DAMAGE::Init(void *_API)
{
    try
    {
        m_api = (VAPI *)_API;
        if (!_API)
            return 0;

        g_log = (LOG *)m_api->GetLog();
        m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
        if (!m_service)
            return 0;
        m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
        if (!m_soundService)
            return 0;

        m_flags = 0x51;

        dword texture = m_service->LoadTextureResource((dword) "hole.tf");
        for (UINT i = 0; i < (int)(DAMAGE_SET_COUNT); ++i)
        {
            m_sets[i].m_texture = texture;
            m_sets[i].m_vertex0 = 3 * i;
            m_sets[i].m_vertex1 = 3 * i + 1;
            m_sets[i].m_vertex2 = 3 * i + 2;
        }

        m_handle = (long)&m_render;
        LAYER_DATA *layerData = (LAYER_DATA *)m_service->GetLayerData();
        if (!layerData)
        {
            return 0;
        }
        m_colorRamp = layerData->m_alphaRamp;
        return 1;
    }
    catch (int errorValue)
    {
        ((LOG *)g_log)->AppendTrace((void *)errorValue);
        ((LOG *)g_log)->AppendTrace((void *)g_funcInit);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcInit);
        throw;
    }
}

long DAMAGE::ProcessMessage(BYTE *pData)
{
    try
    {
        GAME_ENTITY *ownerEntity = 0;
        int slot;
        MESSAGE_HEAD messageInfo;
        long geoID;
        float x;
        float y;
        float z;
        long subObj;
        long trg;

        if (!pData)
            return 0;

        messageInfo = ((MESSAGE_CURSOR *)pData)->head;
        MESSAGE_PAYLOAD_CURSOR cursorBytes;
        cursorBytes.SetPosition((dword *)pData);
        cursorBytes.SkipWords(4);

        if (messageInfo.type != MSG_ENGINE_SET_DATA)
        {
            if (messageInfo.type == MSG_ENGINE_DAMAGE && rand() <= 2000)
            {
                if (m_refId == messageInfo.command)
                {
                    subObj = (long)cursorBytes.PeekWord();
                    cursorBytes.SkipWords(1);
                    trg = (long)cursorBytes.PeekWord();
                    cursorBytes.SkipWords(1);
                    if (subObj >= 0 && trg >= 0)
                    {
                        x = cursorBytes.PeekFloat();
                        cursorBytes.SkipWords(1);
                        y = cursorBytes.PeekFloat();
                        cursorBytes.SkipWords(1);
                        z = cursorBytes.PeekFloat();
                        cursorBytes.SkipWords(1);
                        ownerEntity = (GAME_ENTITY *)m_api->GetEntity(m_refId);
                        if (ownerEntity)
                        {
                            geoID = ownerEntity->m_handle;
                            if (geoID != -1)
                                SetStain(geoID, subObj, trg, x, y, z);
                        }
                    }
                }
            }
            return 1;
        }

        ownerEntity = (GAME_ENTITY *)m_api->GetEntity(m_refId);
        if (!ownerEntity)
            return 0;
        m_syncState = ownerEntity->m_syncState;
        ownerEntity = (GAME_ENTITY *)m_api->GetEntity(m_refId);
        if (!ownerEntity)
            return 1;
        geoID = ownerEntity->m_handle;
        if (geoID != -1 && m_owner)
        {
            for (slot = 0; slot < (int)(PLAYER_HULL_DAMAGE_COUNT); ++slot)
                RestoreStain(geoID, m_owner->m_ship.m_hullDamage[slot]);
        }
        return 1;
    }
    catch (int errorValue)
    {
        ((LOG *)g_log)->AppendTrace((void *)errorValue);
        ((LOG *)g_log)->AppendTrace((void *)g_funcProcess);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcProcess);
        throw;
    }
}

long DAMAGE::Execute(dword DeltaTime)
{
    try
    {
        for (UINT i = 0; i < (int)(DAMAGE_STAIN_COUNT); ++i)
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
    catch (int errorValue)
    {
        ((LOG *)g_log)->AppendTrace((void *)errorValue);
        ((LOG *)g_log)->AppendTrace((void *)g_funcExecute);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcExecute);
        throw;
    }
}

long DAMAGE::Realize(dword DeltaTime, long vp_ind)
{
    try
    {
        if (m_render.m_stainCount == 0)
            return 1;

        m_service->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_NONE);
        m_service->SetRenderState(RENDER_STATE_FOGENABLE, 0);
        m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);
        m_service->SetRenderState(RENDER_STATE_TEXTUREADDRESS, RENDER_TADDRESS_CLAMP);
        m_service->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
        m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
        m_service->SetRenderState(RENDER_STATE_TEXTUREMAPBLEND, RENDER_TBLEND_MODULATE);
        m_service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ZERO);
        m_service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_INVSRCCOLOR);
        m_service->ApplyTransform((dword)&m_matrix);

        ENGINE_CAMERA_RECORD *viewInfo =
            (ENGINE_CAMERA_RECORD *)m_api->GetCamera((dword)m_api->GetCameraSlotByIndex(vp_ind));
        if (!viewInfo)
        {
            return 0;
        }
        int i;
        if (!m_entity)
            m_entity = (GAME_ENTITY *)m_api->GetEntity(m_api->FindRoot(m_id));

        if (m_entity)
        {
            float dist = sqrtf((viewInfo->m_vecA.z - m_entity->m_pos.z) * (viewInfo->m_vecA.z - m_entity->m_pos.z)
                               + (viewInfo->m_vecA.x - m_entity->m_pos.x) * (viewInfo->m_vecA.x - m_entity->m_pos.x));
            dword vertexColor = TruncToDword(dist * 255.0f);
            if (vertexColor > 0xFFFF)
                vertexColor = 0xFFFF;
            vertexColor = m_colorRamp[vertexColor];
            vertexColor = (vertexColor * vertexColor) >> 8;
            vertexColor = vertexColor | ((vertexColor | (vertexColor << 8)) << 8);
            for (i = 0; i < (int)(DAMAGE_VERTEX_COUNT); ++i)
                m_vertices[i].color = vertexColor;
        }
        else
        {
            for (i = 0; i < (int)(DAMAGE_VERTEX_COUNT); ++i)
                m_vertices[i].color = 0xFFFFFF;
        }

        for (i = 0; i < (int)(DAMAGE_STAIN_COUNT); ++i)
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
        m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
        m_service->SetRenderState(RENDER_STATE_TEXTUREADDRESS, RENDER_TADDRESS_WRAP);
        m_service->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_CCW);
        m_service->SetRenderState(RENDER_STATE_FOGENABLE, 1);
        m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
        return 1;
    }
    catch (int errorValue)
    {
        ((LOG *)g_log)->AppendTrace((void *)errorValue);
        ((LOG *)g_log)->AppendTrace((void *)g_funcRealize);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcRealize);
        throw;
    }
}

dword DAMAGE::CodeDamageState(int trg, float tx, float ty)
{
    try
    {
        if (trg >= 0x8000)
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
        return xByte | ((yByte | ((trg | 0xFFFF8000) << 8)) << 8);
    }
    catch (int errorValue)
    {
        ((LOG *)g_log)->AppendTrace((void *)errorValue);
        ((LOG *)g_log)->AppendTrace((void *)g_funcCode);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcCode);
        throw;
    }
}

bool DAMAGE::DecodeDamageState(dword packedState, int &trg, float &tx, float &ty)
{
    try
    {
        if ((packedState & 0x80000000) == 0)
            return false;

        tx = SignedCharToFloat(packedState & 0xFF) * 0.0078740157f;
        ty = SignedCharToFloat((packedState >> 8) & 0xFF) * 0.0078740157f;
        trg = (int)((packedState >> 16) & 0x7FFF);
        return true;
    }
    catch (int errorValue)
    {
        ((LOG *)g_log)->AppendTrace((void *)errorValue);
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
        DAMAGE_MODEL_OBJECT *damageModelPointer;
        float edgeZDiff;
        float tx;
        float ayDelta;
        float axDelta;
        float invA;
        float perpDistance;
        GeometryGroup *seg;
        float aProjection;
        int stainSlotIndex;
        word *indexValues;
        dword firstVertex;
        float hgt;
        float aSize;
        float lenBsq;
        float lenRel2;
        float bProj;
        int totalCount;
        DAMAGE_QUERY queryBuf;
        float bzDiff;
        int segIdx;
        float byDelta;
        float zPos;
        Vertex3DF *pVerts;
        float bxDelta;
        float yLoc;
        float xLoc;
        float ty;

        stainSlotIndex = FindFreeStain();
        if (stainSlotIndex < 0)
            return;

        pVerts = 0;
        indexValues = 0;
        seg = 0;
        segIdx = 0;
        totalCount = 0;

        for (; segIdx < sobj; ++segIdx)
        {
            seg =
                (GeometryGroup *)m_service->GetTrack((dword)&pVerts, (dword)&indexValues, (dword)geoID, (dword)segIdx);
            if (!seg || !pVerts || !indexValues)
                return;
            totalCount += seg->m_triangleCount;
        }

        seg = (GeometryGroup *)m_service->GetTrack((dword)&pVerts, (dword)&indexValues, (dword)geoID, (dword)sobj);
        if (!seg || !pVerts || !indexValues)
            return;
        if (trg >= seg->m_triangleCount)
            return;

        damageModelPointer = (DAMAGE_MODEL_OBJECT *)m_service->GetContextSlot(seg->m_unk_04);
        if (!damageModelPointer)
            return;

        memset(&queryBuf, 0, sizeof(queryBuf));
        queryBuf.m_size = 0x7C;
        damageModelPointer->m_geometry->m_vtable->m_query(damageModelPointer->m_geometry, &queryBuf);
        if (queryBuf.m_result)
            return;

        totalCount += trg;
        if (!(CodeDamageState(totalCount, 0.0f, 0.0f) & 0x80000000))
            return;

        firstVertex = m_sets[m_stains[stainSlotIndex].m_group].m_vertex0;

        CopyVertex(m_vertices[firstVertex + 0], pVerts[indexValues[3 * trg + 0]]);
        CopyVertex(m_vertices[firstVertex + 1], pVerts[indexValues[3 * trg + 1]]);
        CopyVertex(m_vertices[firstVertex + 2], pVerts[indexValues[3 * trg + 2]]);

        m_stains[stainSlotIndex].m_elapsed = 0.0f;
        m_stains[stainSlotIndex].m_duration = (float)rand() * 0.0054933317f + 300.0f;
        m_stains[stainSlotIndex].m_invDuration = 1.0f / m_stains[stainSlotIndex].m_duration;

        axDelta = m_vertices[firstVertex + 1].x - m_vertices[firstVertex + 0].x;
        ayDelta = m_vertices[firstVertex + 1].y - m_vertices[firstVertex + 0].y;
        edgeZDiff = m_vertices[firstVertex + 1].z - m_vertices[firstVertex + 0].z;
        aSize = edgeZDiff * edgeZDiff + ayDelta * ayDelta + axDelta * axDelta;
        if (aSize == 0.0f)
        {
            FreeStain(stainSlotIndex);
            return;
        }

        bxDelta = m_vertices[firstVertex + 2].x - m_vertices[firstVertex + 0].x;
        byDelta = m_vertices[firstVertex + 2].y - m_vertices[firstVertex + 0].y;
        bzDiff = m_vertices[firstVertex + 2].z - m_vertices[firstVertex + 0].z;
        lenBsq = bzDiff * bzDiff + byDelta * byDelta + bxDelta * bxDelta;
        if (lenBsq == 0.0f)
        {
            FreeStain(stainSlotIndex);
            return;
        }

        x -= m_matrix.m[12];
        y -= m_matrix.m[13];
        z -= m_matrix.m[14];
        xLoc = x * m_matrix.m[0] + y * m_matrix.m[1] + z * m_matrix.m[2];
        yLoc = x * m_matrix.m[4] + y * m_matrix.m[5] + z * m_matrix.m[6];
        zPos = x * m_matrix.m[8] + y * m_matrix.m[9] + z * m_matrix.m[10];
        xLoc -= m_vertices[firstVertex + 0].x;
        yLoc -= m_vertices[firstVertex + 0].y;
        zPos -= m_vertices[firstVertex + 0].z;
        lenRel2 = zPos * zPos + yLoc * yLoc + xLoc * xLoc;
        if (lenRel2 == 0.0f)
        {
            FreeStain(stainSlotIndex);
            return;
        }

        aSize = (float)sqrt(aSize);
        invA = 1.0f / aSize;
        bProj = (bzDiff * edgeZDiff + byDelta * ayDelta + bxDelta * axDelta) * invA;
        float normalSq = lenBsq - bProj * bProj;
        if (normalSq < 0.0f)
        {
            normalSq = 0.0f;
        }
        hgt = (float)sqrt(normalSq);
        tx = (zPos * edgeZDiff + yLoc * ayDelta + xLoc * axDelta) * invA * invA;
        ty = (zPos * bzDiff + yLoc * byDelta + xLoc * bxDelta) / lenBsq;
        aProjection = tx * aSize;
        float perpSq = lenRel2 - aProjection * aProjection;
        if (perpSq < 0.0f)
        {
            perpSq = 0.0f;
        }
        perpDistance = (float)sqrt(perpSq);

        m_vertices[firstVertex + 0].u = 0.5f - aProjection * 30.0f;
        m_vertices[firstVertex + 1].u = (aSize - aProjection) * 30.0f + 0.5f;
        m_vertices[firstVertex + 2].u = (bProj - aProjection) * 30.0f + 0.5f;
        m_vertices[firstVertex + 0].v = 0.5f - perpDistance * 30.0f;
        m_vertices[firstVertex + 1].v = 0.5f - perpDistance * 30.0f;
        m_vertices[firstVertex + 2].v = (hgt - perpDistance) * 30.0f + 0.5f;

        MoveByNormal(m_stains[stainSlotIndex].m_group);
        m_stains[stainSlotIndex].m_state = CodeDamageState(totalCount, tx, ty);
        if (m_render.m_stainCount < DAMAGE_STAIN_COUNT)
        {
            m_render.m_vertexCount += 3;
            m_render.m_stainCount++;
        }
        if (m_owner)
            m_owner->m_ship.m_hullDamage[stainSlotIndex] = m_stains[stainSlotIndex].m_state;
    }
    catch (int errorValue)
    {
        ((LOG *)g_log)->AppendTrace((void *)errorValue);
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
        if (!(m_stains[i].m_state & 0x80000000))
            return;

        UINT k = 0;
        UINT best = i;
        for (; k < (int)(DAMAGE_STAIN_COUNT); ++k)
        {
            if ((m_stains[k].m_state & 0x80000000) && m_stains[best].m_group < m_stains[k].m_group)
                best = k;
        }

        if (best != i)
        {
            m_vertices[3 * m_stains[i].m_group] = m_vertices[3 * m_stains[best].m_group];
            m_vertices[3 * m_stains[i].m_group + 1] = m_vertices[3 * m_stains[best].m_group + 1];
            m_vertices[3 * m_stains[i].m_group + 2] = m_vertices[3 * m_stains[best].m_group + 2];
            m_stains[best].m_group = m_stains[i].m_group;
        }

        m_stains[i].m_state = 0;
        if (m_owner)
            m_owner->m_ship.m_hullDamage[i] = 0;
        m_render.m_stainCount--;
        m_render.m_vertexCount -= 3;
    }
    catch (int errorValue)
    {
        ((LOG *)g_log)->AppendTrace((void *)errorValue);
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
        UINT freeSlot;
        if (m_render.m_stainCount < DAMAGE_STAIN_COUNT)
        {
            freeSlot = 0;
            for (; freeSlot < (int)(DAMAGE_STAIN_COUNT); ++freeSlot)
            {
                if (!(m_stains[freeSlot].m_state & 0x80000000))
                    break;
            }
            m_stains[freeSlot].m_group = m_render.m_stainCount;
            m_stains[freeSlot].m_state = 0;
            return freeSlot;
        }

        UINT longest = 0;
        float maxElapsed = m_stains[0].m_elapsed;
        for (UINT j = 1; j < (int)(DAMAGE_STAIN_COUNT); ++j)
        {
            if (m_stains[j].m_elapsed > maxElapsed)
            {
                maxElapsed = m_stains[j].m_elapsed;
                longest = j;
            }
        }
        if (0.6f * m_stains[longest].m_duration > m_stains[longest].m_elapsed)
            return -1;
        return longest;
    }
    catch (int errorValue)
    {
        ((LOG *)g_log)->AppendTrace((void *)errorValue);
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
        int localIndex;
        float tx;
        float azDelta;
        float ayDelta;
        float axDelta;
        float invA;
        float tParam;
        GeometryGroup *seg;
        float projAResult;
        int i;
        int accum;
        word *indexValues;
        dword firstVertex;
        float hgt;
        float aSize;
        float lenBsq;
        float bProj;
        int targetPos;
        float bzDelta;
        float byDelta;
        Vertex3DF *pVerts;
        float bxDelta;
        float ty;

        if (!DecodeDamageState(state, targetPos, tx, ty))
            return;

        pVerts = 0;
        indexValues = 0;
        seg = 0;
        accum = 0;
        for (i = 0; accum <= targetPos; ++i)
        {
            seg = (GeometryGroup *)m_service->GetTrack((dword)&pVerts, (dword)&indexValues, (dword)geoID, (dword)i);
            if (!seg || !pVerts || !indexValues)
                return;
            accum += seg->m_triangleCount;
        }

        localIndex = seg->m_triangleCount - accum + targetPos;
        accum = FindFreeStain();
        if (accum < 0)
            return;

        firstVertex = m_sets[m_stains[accum].m_group].m_vertex0;

        CopyVertex(m_vertices[firstVertex + 0], pVerts[indexValues[3 * localIndex + 0]]);
        CopyVertex(m_vertices[firstVertex + 1], pVerts[indexValues[3 * localIndex + 1]]);
        CopyVertex(m_vertices[firstVertex + 2], pVerts[indexValues[3 * localIndex + 2]]);

        m_stains[accum].m_duration = (float)rand() * 0.0054933317f + 300.0f;
        m_stains[accum].m_elapsed = ((float)rand() * 0.000021362956f + 0.3f) * m_stains[accum].m_duration;
        m_stains[accum].m_invDuration = 1.0f / m_stains[accum].m_duration;

        axDelta = m_vertices[firstVertex + 1].x - m_vertices[firstVertex + 0].x;
        ayDelta = m_vertices[firstVertex + 1].y - m_vertices[firstVertex + 0].y;
        azDelta = m_vertices[firstVertex + 1].z - m_vertices[firstVertex + 0].z;
        aSize = azDelta * azDelta + ayDelta * ayDelta + axDelta * axDelta;
        if (aSize == 0.0f)
        {
            FreeStain(accum);
            return;
        }

        bxDelta = m_vertices[firstVertex + 2].x - m_vertices[firstVertex + 0].x;
        byDelta = m_vertices[firstVertex + 2].y - m_vertices[firstVertex + 0].y;
        bzDelta = m_vertices[firstVertex + 2].z - m_vertices[firstVertex + 0].z;
        lenBsq = bzDelta * bzDelta + byDelta * byDelta + bxDelta * bxDelta;
        if (lenBsq == 0.0f)
        {
            FreeStain(accum);
            return;
        }

        aSize = (float)sqrt(aSize);
        invA = 1.0f / aSize;
        bProj = (bzDelta * azDelta + byDelta * ayDelta + bxDelta * axDelta) * invA;
        float normalSq = lenBsq - bProj * bProj;
        if (normalSq < 0.0f)
        {
            normalSq = 0.0f;
        }
        hgt = (float)sqrt(normalSq);
        projAResult = aSize * tx;
        tParam = 0.0f;
        if (ty != 0.0f)
        {
            if (bProj != 0.0f)
            {
                float denominator = lenBsq * ty / bProj - bProj * ty;
                if (denominator != 0.0f)
                {
                    tParam = (1.0f - (aSize * tx - bProj * ty) / denominator) * hgt * ty;
                }
                else
                {
                    tParam = hgt * ty;
                }
            }
            else
            {
                tParam = hgt * ty;
            }
        }

        m_vertices[firstVertex + 0].u = 0.5f - projAResult * 30.0f;
        m_vertices[firstVertex + 1].u = (aSize - projAResult) * 30.0f + 0.5f;
        m_vertices[firstVertex + 2].u = (bProj - projAResult) * 30.0f + 0.5f;
        m_vertices[firstVertex + 0].v = 0.5f - tParam * 30.0f;
        m_vertices[firstVertex + 1].v = 0.5f - tParam * 30.0f;
        m_vertices[firstVertex + 2].v = (hgt - tParam) * 30.0f + 0.5f;

        MoveByNormal(m_stains[accum].m_group);
        m_stains[accum].m_state = state;
        if (m_render.m_stainCount < DAMAGE_STAIN_COUNT)
        {
            m_render.m_vertexCount += 3;
            m_render.m_stainCount++;
        }
    }
    catch (int errorValue)
    {
        ((LOG *)g_log)->AppendTrace((void *)errorValue);
        ((LOG *)g_log)->AppendTrace((void *)g_funcRestore);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcRestore);
        throw;
    }
}

static __inline CVECTOR MakeEdge(TSET_VERTEX *to, TSET_VERTEX *from)
{
    return CVECTOR(to->x - from->x, to->y - from->y, to->z - from->z);
}

static __inline CVECTOR MakeCross(CVECTOR &left, CVECTOR &right)
{
    CVECTOR crossProduct;
    crossProduct.x = left.y * right.z - left.z * right.y;
    crossProduct.y = left.z * right.x - left.x * right.z;
    crossProduct.z = left.x * right.y - left.y * right.x;
    return crossProduct;
}

static __inline void Normalize(CVECTOR &vec)
{
    float magnitude = (float)sqrt(vec.x * vec.x + vec.y * vec.y + vec.z * vec.z);
    if (magnitude > 0.0f)
    {
        float inv = 1.0f / magnitude;
        vec.x *= inv;
        vec.y *= inv;
        vec.z *= inv;
    }
    else
    {
        vec.x = 0.0f;
        vec.y = 0.0f;
        vec.z = 0.0f;
    }
}

static __inline void AddNormal(TSET_VERTEX *vertex, CVECTOR &normal)
{
    vertex->x += normal.x;
    vertex->y += normal.y;
    vertex->z += normal.z;
}

void DAMAGE::MoveByNormal(UINT iTrg)
{
    try
    {
        CVECTOR faceNormal = MakeEdge(&m_vertices[3 * iTrg + 1], &m_vertices[3 * iTrg + 0]);
        CVECTOR secondEdge = MakeEdge(&m_vertices[3 * iTrg + 2], &m_vertices[3 * iTrg + 0]);
        faceNormal = MakeCross(faceNormal, secondEdge);
        Normalize(faceNormal);
        faceNormal *= 0.0001f;
        AddNormal(&m_vertices[3 * iTrg + 0], faceNormal);
        AddNormal(&m_vertices[3 * iTrg + 1], faceNormal);
        AddNormal(&m_vertices[3 * iTrg + 2], faceNormal);
    }
    catch (int errorValue)
    {
        ((LOG *)g_log)->AppendTrace((void *)errorValue);
        ((LOG *)g_log)->AppendTrace((void *)g_funcMoveByNormal);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcMoveByNormal);
        throw;
    }
}

void DAMAGE::CopyVertex(TSET_VERTEX &vd, Vertex3DF &vs)
{
    try
    {
        vd.color = 0xFFFFFF;
        vd.color2 = 0x8F000000;
        vd.u = vs.u;
        vd.v = vs.v;
        vd.x = vs.x;
        vd.y = vs.y;
        vd.z = vs.z;
        vd.nx = vs.nx;
        vd.ny = vs.ny;
        vd.nz = vs.nz;
    }
    catch (int errorValue)
    {
        ((LOG *)g_log)->AppendTrace((void *)errorValue);
        ((LOG *)g_log)->AppendTrace((void *)g_funcCopyVertex);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcCopyVertex);
        throw;
    }
}
