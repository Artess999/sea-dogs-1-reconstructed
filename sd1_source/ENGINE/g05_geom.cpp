#include <windows.h>
#include "g_view.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "g05_gdi.h"

// ---------------------------------------------------------------------------
// Geometry model cache methods (0x40ECD0, file format loader).
// ---------------------------------------------------------------------------
struct ENGINE_GEOM_FILEHDR
{
    float m_minX;           // +0x00
    float m_minY;           // +0x04
    float m_minZ;           // +0x08
    float m_extentX;        // +0x0C
    float m_extentY;        // +0x10
    float m_extentZ;        // +0x14
    int m_textureCount;     // +0x18
    int m_meshCount;        // +0x1C
    int m_partCount;        // +0x20
    int m_extraOffset;      // +0x24
    float m_radius;         // +0x28
}; // 0x2C bytes

static short ReadS16(const byte * p)
{
    short value;
    memcpy(&value, p, 2);
    return value;
}

static signed char ReadS8(const byte * p)
{
    return (signed char)*p;
}

static dword ReadDword(const byte * p)
{
    dword value;
    memcpy(&value, p, 4);
    return value;
}

static int ENGINE_GeomSubmeshSize(const ENGINE_GEOM_SUBMESH * mesh)
{
    return 0x94 + 40 * (int)mesh->m_vertexCount +
           6 * (int)mesh->m_indexCount + 28 * (int)mesh->m_skinCount;
}

// 0x40ECD0: load a geometry resource into the cache.
int ENGINE_CACHE::LoadFile(const char * fileName, long pos)
{
    int index = (int)pos;

    if (pos == -1)
    {
        index = 0;
        while (index < m_records[0].m_field04 &&
               m_records[index].m_partCount != 0)
            ++index;

        if (index == m_records[0].m_field04)
            ++m_records[0].m_field04;
        if (m_records[0].m_field04 == 0x1000)
            return -1;
    }

    ENGINE_GEOM_RECORD * record = &m_records[index];
    record->m_field0C = 0;
    record->m_field08 = 0;
    strcpy(record->m_fileName, fileName);

    char path[260];
    strcpy(path, aResourceModels);
    strcat(path, fileName);
    path[strlen(path) - 2] = 'f';

    HANDLE file = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, 0,
                              OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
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

        ENGINE_CONTEXT * g03 = ViewAs<ENGINE_CONTEXT>(lpContext);
        textureHandles[t] = g03->LoadTextureResource(texName);
        g03->BindTexture(textureHandles[t], 0);
        g_server.NotifyExclusiveLayer();
    }

    int meshCount = header.m_meshCount;
    if (meshCount <= 0)
    {
        CloseHandle(file);
        return -1;
    }

    ENGINE_GEOM_MATERIAL * materials = new ENGINE_GEOM_MATERIAL[meshCount];
    byte ** meshSubRecords = new byte *[meshCount];

    int j;
    for (j = 0; j < meshCount; ++j)
    {
        ReadFile(file, &materials[j], 0x28, &read, 0);
        int subCount = materials[j].m_subRecordCount;
        meshSubRecords[j] = new byte[20 * subCount];
        ReadFile(file, meshSubRecords[j], 20 * subCount, &read, 0);

        for (int k = 0; k < subCount; ++k)
        {
            byte * entry = meshSubRecords[j] + 20 * k;
            dword texIndex = ReadDword(entry);
            dword handle = (dword)textureHandles[texIndex];
            memcpy(entry, &handle, 4);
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
            int v81 = 28 * (int)hdr.m_skinCount;
            int skip = ((6 * (int)hdr.m_indexCount) >> 1) +
                       13 * (int)hdr.m_vertexCount + 28 * (int)hdr.m_skinCount;
            SetFilePointer(file, skip, 0, FILE_CURRENT);
            if ((int)hdr.m_vertexCount > 256)
                SetFilePointer(file, (6 * (int)hdr.m_indexCount) >> 1,
                               0, FILE_CURRENT);

            totalSize += v81 + 40 * (int)hdr.m_vertexCount + 148 +
                         6 * (int)hdr.m_indexCount;
            if (hdr.m_flags & 1)
            {
                totalSize += v81 + 40 * (int)hdr.m_vertexCount + 152 +
                             6 * (int)hdr.m_indexCount;
                ++partExtraCounts[m];
            }
        }
    }

    byte * outputBase = new byte[totalSize];
    if (!outputBase)
        return -1;

    SetFilePointer(file, savedPos, 0, FILE_BEGIN);
    byte * outPtr = outputBase;

    for (m = 0; m < partCount; ++m)
    {
        int partHeader[2];
        ReadFile(file, partHeader, 8, &read, 0);
        int subCount = partHeader[0];

        ENGINE_GEOM_PART * part = (ENGINE_GEOM_PART *)outPtr;
        record->m_parts[m] = part;
        part->m_submeshCount = (dword)(partExtraCounts[m] + subCount);
        part->m_totalSize = (dword)totalSize;

        ENGINE_GEOM_SUBMESH ** table = part->m_submeshes;
        byte * subOut = part->DataStart();
        int maxSkin = 0;

        for (int n = 0; n < subCount; ++n)
        {
            ENGINE_GEOM_SUBMESH * mesh = (ENGINE_GEOM_SUBMESH *)subOut;
            table[n] = mesh;

            ENGINE_GEOM_SUBHDR hdr;
            ReadFile(file, &hdr, 0x2C, &read, 0);

            int rawCount = (int)hdr.m_vertexCount;
            byte * raw = new byte[13 * rawCount];
            ReadFile(file, raw, 13 * rawCount, &read, 0);

            ENGINE_GEOM_VERTEX * verts = (ENGINE_GEOM_VERTEX *)(mesh + 1);
            for (int ii = 0; ii < rawCount; ++ii)
            {
                const byte * rp = raw + 13 * ii;
                short sx = ReadS16(rp + 0);
                short sy = ReadS16(rp + 2);
                short sz = ReadS16(rp + 4);
                short tu = ReadS16(rp + 6);
                short tv = ReadS16(rp + 8);
                signed char nx = ReadS8(rp + 10);
                signed char ny = ReadS8(rp + 11);
                signed char nz = ReadS8(rp + 12);

                verts[ii].m_x = record->m_minX +
                    (float)((double)sx * (double)record->m_extentX / 32767.0);
                verts[ii].m_y = record->m_minY +
                    (float)((double)sy * (double)record->m_extentY / 32767.0);
                verts[ii].m_z = record->m_minZ +
                    (float)((double)sz * (double)record->m_extentZ / 32767.0);
                verts[ii].m_u = (float)tu / hdr.m_scale;
                verts[ii].m_v = (float)tv / hdr.m_scale;
                verts[ii].m_color = 0x00FFFFFF;
                verts[ii].m_unk18 = 0;
                verts[ii].m_nx = (float)nx / 127.0f;
                verts[ii].m_ny = (float)ny / 127.0f;
                verts[ii].m_nz = (float)nz / 127.0f;
            }
            delete[] raw;

            subOut = (byte *)(verts + rawCount);
            word * indices = (word *)subOut;
            if (rawCount <= 256)
            {
                ReadFile(file, indices,
                         (6 * (int)hdr.m_indexCount) >> 1, &read, 0);
                int wordCount = 3 * (int)hdr.m_indexCount;
                for (int jj = 0; jj < wordCount; ++jj)
                {
                    int k = wordCount - jj - 1;
                    byte b = ((byte *)indices)[k];
                    indices[k] = (word)b;
                }
            }
            else
            {
                ReadFile(file, indices, 6 * (int)hdr.m_indexCount, &read, 0);
            }

            subOut = (byte *)(indices + 3 * (int)hdr.m_indexCount);
            ReadFile(file, subOut, 28 * (int)hdr.m_skinCount, &read, 0);
            subOut += 28 * (int)hdr.m_skinCount;

            memset(mesh->m_zero54, 0, 0x40);
            mesh->m_skinCount = hdr.m_skinCount;
            mesh->m_textureHandle = (dword)textureHandles[hdr.m_materialIndex];
            mesh->m_vertexCount = hdr.m_vertexCount;
            mesh->m_indexCount = hdr.m_indexCount;
            mesh->m_field10 = hdr.m_field10;
            mesh->m_field14 = hdr.m_field00;
            mesh->m_field18 = hdr.m_field04;
            mesh->m_field1C = hdr.m_field08;
            mesh->m_flags = hdr.m_flags;
            mesh->m_field24 = hdr.m_field28;

            memcpy(&mesh->m_material, &materials[hdr.m_materialIndex], 0x28);
            int subRecordCount =
                materials[hdr.m_materialIndex].m_subRecordCount;
            byte * copied = new byte[20 * subRecordCount];
            mesh->m_subRecords = copied;
            memcpy(copied, meshSubRecords[hdr.m_materialIndex],
                   20 * subRecordCount);

            if ((int)hdr.m_skinCount > maxSkin)
                maxSkin = (int)hdr.m_skinCount;
        }

        int dupIndex = subCount;
        int d;
        for (d = 0; d < subCount; ++d)
        {
            ENGINE_GEOM_SUBMESH * mesh = table[d];
            if (mesh->m_flags & 1)
            {
                mesh->m_flags &= ~1u;
                table[dupIndex++] = (ENGINE_GEOM_SUBMESH *)subOut;

                int size = ENGINE_GeomSubmeshSize(mesh);
                memcpy(subOut, mesh, size);

                ENGINE_GEOM_SUBMESH * dup = (ENGINE_GEOM_SUBMESH *)subOut;
                dup->m_flags |= 0x40u;

                ENGINE_GEOM_VERTEX * dupVerts =
                    (ENGINE_GEOM_VERTEX *)(dup + 1);
                for (int kk = 0; kk < (int)dup->m_vertexCount; ++kk)
                {
                    dupVerts[kk].m_nx = -dupVerts[kk].m_nx;
                    dupVerts[kk].m_ny = -dupVerts[kk].m_ny;
                    dupVerts[kk].m_nz = -dupVerts[kk].m_nz;
                }

                word * dupIndices =
                    (word *)(dupVerts + dup->m_vertexCount);
                for (int mm = 0; mm < (int)dup->m_indexCount; ++mm)
                {
                    word saved = dupIndices[3 * mm + 1];
                    dupIndices[3 * mm + 1] = dupIndices[3 * mm + 2];
                    dupIndices[3 * mm + 2] = saved;
                }

                subOut += size;
            }
        }

        part->m_maxSkinCount = (dword)maxSkin;
        if (maxSkin > 0)
            record->m_radius = record->m_radius * 3.0f;
        outPtr = subOut;
    }

    delete[] materials;
    delete[] meshSubRecords;

    if (record->m_extra.m_offset)
    {
        SetFilePointer(file, record->m_extra.m_offset, 0, FILE_BEGIN);
        record->m_extra.m_pointer = ViewAs<EngineGeometry>(this)->LoadGeometry(index, file);
    }

    CloseHandle(file);

    if (record->m_parts[0] &&
        (int)record->m_parts[0]->m_maxSkinCount > 0)
    {
        ENGINE_GEOM_PART * srcPart = record->m_parts[record->m_field08];
        for (int nn = 0; nn < record->m_partCount; ++nn)
        {
            ENGINE_GEOM_PART * countPart = record->m_parts[nn];
            for (int i1 = 0; i1 < (int)countPart->m_submeshCount; ++i1)
            {
                ENGINE_GEOM_SUBMESH * mesh = srcPart->m_submeshes[i1];
                ENGINE_GEOM_VERTEX * verts =
                    (ENGINE_GEOM_VERTEX *)(mesh + 1);
                word * indices =
                    (word *)(verts + mesh->m_vertexCount);
                byte * skin = (byte *)(indices + 3 * mesh->m_indexCount);
                float * angles = (float *)(skin + 12);

                for (int q = 0; q < 3; ++q)
                {
                    float value = angles[q];
                    double scaled = (double)value * 0.15915493667125702f;
                    double whole = floor(scaled);
                    angles[q] = (float)((double)value -
                                        whole * 6.2831854820251465f);
                }
            }
        }
    }

    ViewAs<G04_CACHE>(this)->ComputeAnimation(index, 0.0f);
    g_server.NotifyExclusiveLayer();
    return index;
}
