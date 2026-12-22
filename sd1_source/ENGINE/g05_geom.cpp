#ifndef CINTERFACE
#define CINTERFACE
#endif
#include <windows.h>
#include "g_view.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "g05_gdi.h"
#include "g09_layer.h"

// ---------------------------------------------------------------------------
// Geometry model cache methods (0x40ECD0, file format loader).
// ---------------------------------------------------------------------------
struct ENGINE_GEOM_FILEHDR
{
    float m_minX;        // +0x00
    float m_minY;        // +0x04
    float m_minZ;        // +0x08
    float m_extentX;     // +0x0C
    float m_extentY;     // +0x10
    float m_extentZ;     // +0x14
    int m_textureCount;  // +0x18
    int m_meshCount;     // +0x1C
    int m_partCount;     // +0x20
    int m_extraOffset;   // +0x24
    float m_radius;      // +0x28
};  // 0x2C bytes

#pragma pack(push, 1)

struct ENGINE_GEOM_RAW_VERTEX
{
    short m_x;         // +0x00
    short m_y;         // +0x02
    short m_z;         // +0x04
    short m_u;         // +0x06
    short m_v;         // +0x08
    signed char m_nx;  // +0x0A
    signed char m_ny;  // +0x0B
    signed char m_nz;  // +0x0C
};

#pragma pack(pop)

struct ENGINE_GEOM_SUBRECORD
{
    dword m_textureIndex;  // +0x00
    dword m_unk[4];        // +0x04 .. +0x13
};

struct ENGINE_GEOM_SKIN
{
    dword m_unk_00;     // +0x00
    dword m_unk_04;     // +0x04
    dword m_unk_08;     // +0x08
    float m_angles[3];  // +0x0C .. +0x17
    dword m_unk_18;     // +0x18
};

struct ENGINE_GEOM_DATA_CURSOR
{
    ENGINE_GEOM_VERTEX *m_vertices;
    word *m_indices;
    ENGINE_GEOM_SKIN *m_skins;
    dword m_skinCount;

    ENGINE_GEOM_DATA_CURSOR(ENGINE_GEOM_SUBMESH *mesh, dword vertexCount, dword indexCount, dword skinCount)
    {
        m_vertices = reinterpret_cast<ENGINE_GEOM_VERTEX *>(mesh + 1);
        m_indices = reinterpret_cast<word *>(m_vertices + vertexCount);
        m_skins = reinterpret_cast<ENGINE_GEOM_SKIN *>(m_indices + 3 * (int)indexCount);
        m_skinCount = skinCount;
    }

    ENGINE_GEOM_SUBMESH *Next() const
    {
        return reinterpret_cast<ENGINE_GEOM_SUBMESH *>(m_skins + m_skinCount);
    }
};

union ENGINE_GEOM_INDEX_VIEW
{
    word *words;
    byte *bytes;
};

static int ENGINE_GeomSubmeshSize(const ENGINE_GEOM_SUBMESH *mesh)
{
    return 0x94 + 40 * (int)mesh->m_vertexCount + 6 * (int)mesh->m_indexCount + 28 * (int)mesh->m_skinCount;
}

// 0x40ECD0: load a geometry resource into the cache.
int GEOMETRY::LoadFile(const char *fname, long pos)
{
    try
    {
        int index = (int)pos;

        if (pos == -1)
        {
            index = 0;
            while (index < m_records[0].m_unk_04 && m_records[index].m_partCount != 0)
                ++index;

            if (index == m_records[0].m_unk_04)
                ++m_records[0].m_unk_04;
            if (m_records[0].m_unk_04 == 0x1000)
                return -1;
        }

        ENGINE_GEOM_RECORD *record = &m_records[index];
        record->m_unk_0C = 0;
        record->m_unk_08 = 0;
        strcpy(record->m_fileName, fname);

        char path[260];
        strcpy(path, g_strResourceModelsDir);
        strcat(path, fname);
        path[strlen(path) - 2] = 'f';

        HANDLE file = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
        if (file == INVALID_HANDLE_VALUE)
            return -1;

        DWORD read = 0;
        ENGINE_GEOM_FILEHDR header;
        ReadFile(file, &header, 0x2C, &read, 0);

        record->m_partCount = header.m_partCount;
        record->m_extra.m_offset = (LONG)header.m_extraOffset;
        record->m_minX = header.m_minX;
        record->m_minY = header.m_minY;
        record->m_minZ = header.m_minZ;
        record->m_extentX = header.m_extentX;
        record->m_extentY = header.m_extentY;
        record->m_extentZ = header.m_extentZ;
        record->m_radius = header.m_radius;

        int textureHandles[1024];
        int textureCount = header.m_textureCount;
        int t;
        for (t = 0; t < textureCount; ++t)
        {
            byte lenByte = 0;
            ReadFile(file, &lenByte, 1, &read, 0);
            char texName[256];
            ReadFile(file, texName, (int)lenByte, &read, 0);
            texName[lenByte] = 0;

            int cut = (int)strlen(texName) - 2;
            texName[cut] = 'f';
            texName[cut + 1] = 0;

            ENGINE *g03 = ViewAs<ENGINE>(lpContext);
            textureHandles[t] = g03->CreateTexture(texName);
            g03->BindTexture(textureHandles[t], 0);
            g_server.NotifyExclusiveLayer();
        }

        int meshCount = header.m_meshCount;
        if (meshCount <= 0)
        {
            CloseHandle(file);
            return -1;
        }

        ENGINE_GEOM_MATERIAL *materials = new ENGINE_GEOM_MATERIAL[meshCount];
        ENGINE_GEOM_SUBRECORD **meshSubRecords = new ENGINE_GEOM_SUBRECORD *[meshCount];

        int j;
        for (j = 0; j < meshCount; ++j)
        {
            ReadFile(file, &materials[j], 0x28, &read, 0);
            int subCount = materials[j].m_subRecordCount;
            meshSubRecords[j] = new ENGINE_GEOM_SUBRECORD[subCount];
            ReadFile(file, meshSubRecords[j], 20 * subCount, &read, 0);

            for (int k = 0; k < subCount; ++k)
            {
                dword texIndex = meshSubRecords[j][k].m_textureIndex;
                meshSubRecords[j][k].m_textureIndex = (dword)textureHandles[texIndex];
            }
        }

        LONG savedPos = SetFilePointer(file, 0, 0, FILE_CURRENT);
        int totalSize = 0;
        int partCount = header.m_partCount;
        int partExtraCounts[8];
        memset(partExtraCounts, 0, sizeof(partExtraCounts));

        int m;
        for (m = 0; m < partCount; ++m)
        {
            int partHeader[2];
            ReadFile(file, partHeader, 8, &read, 0);
            int subCount = partHeader[0];
            totalSize += 12;

            for (int n = 0; n < subCount; ++n)
            {
                g_server.NotifyExclusiveLayer();

                ENGINE_GEOM_SUBHDR hdr;
                ReadFile(file, &hdr, 0x2C, &read, 0);
                totalSize += 4;
                int skinDataSize = 28 * (int)hdr.m_skinCount;
                int skip = ((6 * (int)hdr.m_indexCount) >> 1) + 13 * (int)hdr.m_vertexCount + 28 * (int)hdr.m_skinCount;
                SetFilePointer(file, skip, 0, FILE_CURRENT);
                if ((int)hdr.m_vertexCount > 256)
                    SetFilePointer(file, (6 * (int)hdr.m_indexCount) >> 1, 0, FILE_CURRENT);

                totalSize += skinDataSize + 40 * (int)hdr.m_vertexCount + 148 + 6 * (int)hdr.m_indexCount;
                if (hdr.m_flags & 1)
                {
                    totalSize += skinDataSize + 40 * (int)hdr.m_vertexCount + 152 + 6 * (int)hdr.m_indexCount;
                    ++partExtraCounts[m];
                }
            }
        }

        byte *outputBase = new byte[totalSize];
        if (!outputBase)
            return -1;

        SetFilePointer(file, savedPos, 0, FILE_BEGIN);
        ENGINE_GEOM_PART *nextPart = reinterpret_cast<ENGINE_GEOM_PART *>(outputBase);

        for (m = 0; m < partCount; ++m)
        {
            int partHeader[2];
            ReadFile(file, partHeader, 8, &read, 0);
            int subCount = partHeader[0];

            ENGINE_GEOM_PART *part = nextPart;
            record->m_parts[m] = part;
            part->m_submeshCount = (dword)(partExtraCounts[m] + subCount);
            part->m_totalSize = (dword)totalSize;

            ENGINE_GEOM_SUBMESH **table = part->m_submeshes;
            ENGINE_GEOM_SUBMESH *subOut = part->DataStart();
            int maxSkin = 0;

            for (int n = 0; n < subCount; ++n)
            {
                ENGINE_GEOM_SUBMESH *mesh = subOut;
                table[n] = mesh;

                ENGINE_GEOM_SUBHDR hdr;
                ReadFile(file, &hdr, 0x2C, &read, 0);

                int rawCount = (int)hdr.m_vertexCount;
                ENGINE_GEOM_RAW_VERTEX *raw = new ENGINE_GEOM_RAW_VERTEX[rawCount];
                ReadFile(file, raw, 13 * rawCount, &read, 0);

                ENGINE_GEOM_DATA_CURSOR data(mesh, hdr.m_vertexCount, hdr.m_indexCount, hdr.m_skinCount);
                ENGINE_GEOM_VERTEX *verts = data.m_vertices;
                for (int ii = 0; ii < rawCount; ++ii)
                {
                    const ENGINE_GEOM_RAW_VERTEX &rp = raw[ii];

                    verts[ii].m_x = record->m_minX + (float)((double)rp.m_x * (double)record->m_extentX / 32767.0);
                    verts[ii].m_y = record->m_minY + (float)((double)rp.m_y * (double)record->m_extentY / 32767.0);
                    verts[ii].m_z = record->m_minZ + (float)((double)rp.m_z * (double)record->m_extentZ / 32767.0);
                    verts[ii].m_u = (float)rp.m_u / hdr.m_scale;
                    verts[ii].m_v = (float)rp.m_v / hdr.m_scale;
                    verts[ii].m_color = 0x00FFFFFF;
                    verts[ii].m_specular = 0;
                    verts[ii].m_nx = (float)rp.m_nx / 127.0f;
                    verts[ii].m_ny = (float)rp.m_ny / 127.0f;
                    verts[ii].m_nz = (float)rp.m_nz / 127.0f;
                }
                delete[] raw;

                word *indices = data.m_indices;
                if (rawCount <= 256)
                {
                    ReadFile(file, indices, (6 * (int)hdr.m_indexCount) >> 1, &read, 0);
                    int wordCount = 3 * (int)hdr.m_indexCount;
                    ENGINE_GEOM_INDEX_VIEW indexView;
                    indexView.words = indices;
                    for (int jj = 0; jj < wordCount; ++jj)
                    {
                        int k = wordCount - jj - 1;
                        byte indexByte = indexView.bytes[k];
                        indices[k] = (word)indexByte;
                    }
                }
                else
                {
                    ReadFile(file, indices, 6 * (int)hdr.m_indexCount, &read, 0);
                }

                ReadFile(file, data.m_skins, 28 * (int)hdr.m_skinCount, &read, 0);
                subOut = data.Next();

                memset(mesh->m_zero54, 0, 0x40);
                mesh->m_skinCount = hdr.m_skinCount;
                mesh->m_textureHandle = (dword)textureHandles[hdr.m_materialIndex];
                mesh->m_vertexCount = hdr.m_vertexCount;
                mesh->m_indexCount = hdr.m_indexCount;
                mesh->m_unk_10 = hdr.m_unk_10;
                mesh->m_unk_14 = hdr.m_unk_00;
                mesh->m_unk_18 = hdr.m_unk_04;
                mesh->m_unk_1C = hdr.m_unk_08;
                mesh->m_flags = hdr.m_flags;
                mesh->m_unk_24 = hdr.m_unk_28;

                memcpy(&mesh->m_material, &materials[hdr.m_materialIndex], 0x28);
                int subRecordCount = materials[hdr.m_materialIndex].m_subRecordCount;
                ENGINE_GEOM_SUBRECORD *copied = new ENGINE_GEOM_SUBRECORD[subRecordCount];
                mesh->m_subRecords = copied;
                memcpy(copied, meshSubRecords[hdr.m_materialIndex], 20 * subRecordCount);

                if ((int)hdr.m_skinCount > maxSkin)
                    maxSkin = (int)hdr.m_skinCount;
            }

            int dupIndex = subCount;
            int subIndex;
            for (subIndex = 0; subIndex < subCount; ++subIndex)
            {
                ENGINE_GEOM_SUBMESH *mesh = table[subIndex];
                if (mesh->m_flags & 1)
                {
                    mesh->m_flags &= ~1u;
                    ENGINE_GEOM_SUBMESH *dup = subOut;
                    table[dupIndex++] = dup;

                    int size = ENGINE_GeomSubmeshSize(mesh);
                    memcpy(dup, mesh, size);

                    dup->m_flags |= 0x40u;

                    ENGINE_GEOM_DATA_CURSOR dupData(dup, dup->m_vertexCount, dup->m_indexCount, dup->m_skinCount);
                    ENGINE_GEOM_VERTEX *dupVerts = dupData.m_vertices;
                    for (int kk = 0; kk < (int)dup->m_vertexCount; ++kk)
                    {
                        dupVerts[kk].m_nx = -dupVerts[kk].m_nx;
                        dupVerts[kk].m_ny = -dupVerts[kk].m_ny;
                        dupVerts[kk].m_nz = -dupVerts[kk].m_nz;
                    }

                    word *dupIndices = dupData.m_indices;
                    for (int mm = 0; mm < (int)dup->m_indexCount; ++mm)
                    {
                        word saved = dupIndices[3 * mm + 1];
                        dupIndices[3 * mm + 1] = dupIndices[3 * mm + 2];
                        dupIndices[3 * mm + 2] = saved;
                    }

                    subOut = dupData.Next();
                }
            }

            part->m_maxSkinCount = (dword)maxSkin;
            if (maxSkin > 0)
                record->m_radius = record->m_radius * 3.0f;
            nextPart = reinterpret_cast<ENGINE_GEOM_PART *>(subOut);
        }

        delete[] materials;
        delete[] meshSubRecords;

        if (record->m_extra.m_offset)
        {
            SetFilePointer(file, record->m_extra.m_offset, 0, FILE_BEGIN);
            record->m_extra.m_pointer = ViewAs<EngineGeometry>(this)->LoadGeometry(index, file);
        }

        CloseHandle(file);

        if (record->m_parts[0] && (int)record->m_parts[0]->m_maxSkinCount > 0)
        {
            ENGINE_GEOM_PART *srcPart = record->m_parts[record->m_unk_08];
            for (int nn = 0; nn < record->m_partCount; ++nn)
            {
                ENGINE_GEOM_PART *countPart = record->m_parts[nn];
                for (int i1 = 0; i1 < (int)countPart->m_submeshCount; ++i1)
                {
                    ENGINE_GEOM_SUBMESH *mesh = srcPart->m_submeshes[i1];
                    ENGINE_GEOM_DATA_CURSOR data(mesh, mesh->m_vertexCount, mesh->m_indexCount, mesh->m_skinCount);
                    ENGINE_GEOM_SKIN *skin = data.m_skins;

                    for (int q = 0; q < 3; ++q)
                    {
                        float value = skin->m_angles[q];
                        double scaled = (double)value * 0.15915493667125702f;
                        double whole = floor(scaled);
                        skin->m_angles[q] = (float)((double)value - whole * 6.2831854820251465f);
                    }
                }
            }
        }

        ViewAs<G04_CACHE>(this)->ComputeAnimation(index, 0.0f);
        g_server.NotifyExclusiveLayer();
        return index;
    }
    catch (char *errorText)
    {
        g_logPointer->AppendTrace(errorText);
        g_logPointer->AppendTrace(g_strTraceGeometryLoadFile);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->AppendTrace(g_strTraceGeometryLoadFile);
        throw;
    }
}
