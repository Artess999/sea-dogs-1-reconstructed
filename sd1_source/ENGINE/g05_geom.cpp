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
    CVECTOR m_min;       // +0x00 .. +0x0B
    CVECTOR m_extent;    // +0x0C .. +0x17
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

struct ENGINE_GEOM_INDEX_TRIANGLE
{
    word m_index[3];
};

static inline byte *GeomAfterVertices(ENGINE_GEOM_SUBMESH *meshRef, int vertexCount)
{
    return reinterpret_cast<byte *>(meshRef) + 0x94 + 40 * vertexCount;
}

static inline byte *GeomAfterIndices(byte *indicesPtr, int indexCount)
{
    return indicesPtr + 6 * indexCount;
}

static inline byte *GeomAfterSkins(byte *skins, int skinCount)
{
    return skins + 28 * skinCount;
}

static inline void NormalizeAngles(ENGINE_GEOM_SKIN *skin)
{
    float scaled0 = skin->m_angles[0] * 0.15915493667125702f;
    skin->m_angles[0] = skin->m_angles[0] - (float)floor(scaled0) * 6.2831854820251465f;
    float scaled1 = skin->m_angles[1] * 0.15915493667125702f;
    skin->m_angles[1] = skin->m_angles[1] - (float)floor(scaled1) * 6.2831854820251465f;
    float scaled2 = skin->m_angles[2] * 0.15915493667125702f;
    skin->m_angles[2] = skin->m_angles[2] - (float)floor(scaled2) * 6.2831854820251465f;
}

// 0x40ECD0: load a geometry resource into the cache.
int GEOMETRY::LoadFile(const char *fname, long pos)
{
    try
    {
        int index = (int)pos;

        if (pos == -1)
        {
            for (index = 0; index < m_cacheLimit; ++index)
            {
                if (m_records[index].m_partCount == 0)
                    break;
            }

            if (index == m_cacheLimit)
                ++m_cacheLimit;
            if (m_cacheLimit == 0x1000)
                return -1;
        }

        m_records[index].m_unk_04 = 0;
        m_records[index].m_unk_00 = 0;
        if (1)
        {
            strcpy(m_records[index].m_fileName, fname);

            char pathBuffer[256];
            strcpy(pathBuffer, g_strResourceModelsDir);
            strcat(pathBuffer, fname);
            pathBuffer[strlen(pathBuffer) - 2] = 'f';

            HANDLE resourceFile =
                CreateFileA(pathBuffer, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
            if (resourceFile == INVALID_HANDLE_VALUE)
                return -1;

            DWORD numberRead;
            ENGINE_GEOM_FILEHDR geomFileHeader;
            ReadFile(resourceFile, &geomFileHeader, 0x2C, &numberRead, 0);

            m_records[index].m_partCount = geomFileHeader.m_partCount;
            m_records[index].m_extra.m_offset = (LONG)geomFileHeader.m_extraOffset;
            m_records[index].m_min = geomFileHeader.m_min;
            m_records[index].m_extent = geomFileHeader.m_extent;
            m_records[index].m_radius = geomFileHeader.m_radius;

            int texTable[1024];
            int textureTotal = geomFileHeader.m_textureCount;
            int loopNum;
            for (loopNum = 0; loopNum < textureTotal; ++loopNum)
            {
                int nameLength;
                ReadFile(resourceFile, &nameLength, 1, &numberRead, 0);
                char texName[256];
                ReadFile(resourceFile, texName, nameLength & 0xFF, &numberRead, 0);
                texName[nameLength & 0xFF] = 0;

                int cutPos = (int)strlen(texName) - 2;
                texName[cutPos] = 'f';
                texName[cutPos + 1] = 0;

                texTable[loopNum] = ViewAs<ENGINE>(lpContext)->CreateTexture(texName);
                ViewAs<ENGINE>(lpContext)->BindTexture(texTable[loopNum], 0);
                g_server.NotifyExclusiveLayer();
            }

            if (geomFileHeader.m_meshCount <= 0)
            {
                __asm { int 3 }
            }

            ENGINE_GEOM_MATERIAL *materialArray = new ENGINE_GEOM_MATERIAL[geomFileHeader.m_meshCount];
            ENGINE_GEOM_SUBRECORD **subRecordTable = new ENGINE_GEOM_SUBRECORD *[geomFileHeader.m_meshCount];

            for (loopNum = 0; loopNum < geomFileHeader.m_meshCount; ++loopNum)
            {
                ReadFile(resourceFile, &materialArray[loopNum], 0x28, &numberRead, 0);
                subRecordTable[loopNum] = new ENGINE_GEOM_SUBRECORD[materialArray[loopNum].m_subRecordCount];
                ReadFile(resourceFile, subRecordTable[loopNum], 20 * materialArray[loopNum].m_subRecordCount,
                         &numberRead, 0);

                int k;
                for (k = 0; k < materialArray[loopNum].m_subRecordCount; ++k)
                {
                    subRecordTable[loopNum][k].m_textureIndex =
                        (dword)texTable[subRecordTable[loopNum][k].m_textureIndex];
                }
            }

            int totalPartSize = 0;
            int partTotal = geomFileHeader.m_partCount;
            LONG dataPos = SetFilePointer(resourceFile, 0, 0, FILE_CURRENT);
            int partDupCounts[8] = {0, 0, 0, 0, 0, 0, 0, 0};
            int partIndex;
            int subNodeIndex;

            for (partIndex = 0; partIndex < partTotal; ++partIndex)
            {
                int partHeader[2];
                ReadFile(resourceFile, partHeader, 8, &numberRead, 0);
                totalPartSize += 12;

                for (subNodeIndex = 0; subNodeIndex < partHeader[0]; ++subNodeIndex)
                {
                    g_server.NotifyExclusiveLayer();

                    ENGINE_GEOM_SUBHDR submeshHeader;
                    ReadFile(resourceFile, &submeshHeader, 0x2C, &numberRead, 0);
                    totalPartSize += 4;
                    int skinSize = 28 * (int)submeshHeader.m_skinCount;
                    SetFilePointer(resourceFile,
                                   skinSize + 13 * submeshHeader.m_vertexCount
                                       + ((6 * submeshHeader.m_indexCount) >> 1),
                                   0, FILE_CURRENT);
                    if ((int)submeshHeader.m_vertexCount > 256)
                        SetFilePointer(resourceFile, (6 * submeshHeader.m_indexCount) >> 1, 0, FILE_CURRENT);

                    totalPartSize +=
                        skinSize + (40 * submeshHeader.m_vertexCount + 148) + 6 * submeshHeader.m_indexCount;
                    if (submeshHeader.m_flags & 1)
                    {
                        totalPartSize +=
                            skinSize + (40 * submeshHeader.m_vertexCount + 152) + 6 * submeshHeader.m_indexCount;
                        ++partDupCounts[partIndex];
                    }
                }
            }

            ENGINE_GEOM_PART *outputPtr = (ENGINE_GEOM_PART *)new byte[totalPartSize];
            if (!outputPtr)
                return -1;

            SetFilePointer(resourceFile, dataPos, 0, FILE_BEGIN);

            for (partIndex = 0; partIndex < partTotal; ++partIndex)
            {
                int partHeader[2];
                ReadFile(resourceFile, partHeader, 8, &numberRead, 0);

                m_records[index].m_parts[partIndex] = outputPtr;
                m_records[index].m_parts[partIndex]->m_submeshCount = partHeader[0] + partDupCounts[partIndex];
                m_records[index].m_parts[partIndex]->m_totalSize = totalPartSize;

                ENGINE_GEOM_SUBMESH **submeshTable = m_records[index].m_parts[partIndex]->m_submeshes;
                ENGINE_GEOM_SUBMESH *submeshOut = reinterpret_cast<ENGINE_GEOM_SUBMESH *>(
                    &m_records[index].m_parts[partIndex]->m_submeshes[partHeader[0] + partDupCounts[partIndex]]);
                int maxSkinCount = 0;

                for (subNodeIndex = 0; subNodeIndex < partHeader[0]; ++subNodeIndex)
                {
                    submeshTable[subNodeIndex] = submeshOut;
                    ENGINE_GEOM_SUBMESH *meshRef = submeshOut;

                    ENGINE_GEOM_SUBHDR meshHeader;
                    ReadFile(resourceFile, &meshHeader, 0x2C, &numberRead, 0);

                    ENGINE_GEOM_RAW_VERTEX *raw = new ENGINE_GEOM_RAW_VERTEX[meshHeader.m_vertexCount];
                    ReadFile(resourceFile, raw, 13 * (int)meshHeader.m_vertexCount, &numberRead, 0);

                    ENGINE_GEOM_VERTEX *vertexData = reinterpret_cast<ENGINE_GEOM_VERTEX *>(submeshOut + 1);
                    int vertexLoop;
                    for (vertexLoop = 0; vertexLoop < (int)meshHeader.m_vertexCount; ++vertexLoop)
                    {
                        vertexData[vertexLoop].m_x =
                            raw[vertexLoop].m_x * geomFileHeader.m_extent.x / 32767.0 + geomFileHeader.m_min.x;
                        vertexData[vertexLoop].m_y =
                            raw[vertexLoop].m_y * geomFileHeader.m_extent.y / 32767.0 + geomFileHeader.m_min.y;
                        vertexData[vertexLoop].m_z =
                            raw[vertexLoop].m_z * geomFileHeader.m_extent.z / 32767.0 + geomFileHeader.m_min.z;
                        vertexData[vertexLoop].m_u = (float)raw[vertexLoop].m_u / meshHeader.m_scale;
                        vertexData[vertexLoop].m_v = (float)raw[vertexLoop].m_v / meshHeader.m_scale;
                        vertexData[vertexLoop].m_specular = 0;
                        vertexData[vertexLoop].m_color = 0x00FFFFFF;
                        vertexData[vertexLoop].m_nx = (float)raw[vertexLoop].m_nx / 127.0f;
                        vertexData[vertexLoop].m_ny = (float)raw[vertexLoop].m_ny / 127.0f;
                        vertexData[vertexLoop].m_nz = (float)raw[vertexLoop].m_nz / 127.0f;
                    }
                    delete[] raw;

                    submeshOut = reinterpret_cast<ENGINE_GEOM_SUBMESH *>(
                        GeomAfterVertices(submeshOut, (int)meshHeader.m_vertexCount));
                    word *indicesPtr = reinterpret_cast<word *>(submeshOut);
                    if ((int)meshHeader.m_vertexCount > 256)
                    {
                        ReadFile(resourceFile, submeshOut, 6 * meshHeader.m_indexCount, &numberRead, 0);
                    }
                    else
                    {
                        ReadFile(resourceFile, submeshOut, (6 * meshHeader.m_indexCount) >> 1, &numberRead, 0);
                        int jj;
                        for (jj = 0; jj < 3 * (int)meshHeader.m_indexCount; ++jj)
                        {
                            *(indicesPtr + 3 * (int)meshHeader.m_indexCount - jj - 1) =
                                (word) * ((byte *)indicesPtr + 3 * (int)meshHeader.m_indexCount - jj - 1);
                        }
                    }

                    submeshOut = reinterpret_cast<ENGINE_GEOM_SUBMESH *>(
                        GeomAfterIndices(reinterpret_cast<byte *>(submeshOut), (int)meshHeader.m_indexCount));
                    ReadFile(resourceFile, submeshOut, 28 * (int)meshHeader.m_skinCount, &numberRead, 0);
                    submeshOut = reinterpret_cast<ENGINE_GEOM_SUBMESH *>(
                        GeomAfterSkins(reinterpret_cast<byte *>(submeshOut), (int)meshHeader.m_skinCount));

                    memset(meshRef->m_zero54, 0, 0x40);
                    meshRef->m_unk_14 = meshHeader.m_unk_00;
                    meshRef->m_unk_10 = meshHeader.m_unk_10;
                    meshRef->m_textureHandle = (dword)texTable[meshHeader.m_materialIndex];
                    meshRef->m_vertexCount = meshHeader.m_vertexCount;
                    meshRef->m_indexCount = meshHeader.m_indexCount;
                    meshRef->m_skinCount = meshHeader.m_skinCount;
                    meshRef->m_flags = meshHeader.m_flags;
                    meshRef->m_unk_24 = meshHeader.m_unk_28;

                    memcpy(&meshRef->m_material, &materialArray[meshHeader.m_materialIndex], 0x28);
                    meshRef->m_subRecords =
                        new ENGINE_GEOM_SUBRECORD[materialArray[meshHeader.m_materialIndex].m_subRecordCount];
                    memcpy(meshRef->m_subRecords, subRecordTable[meshHeader.m_materialIndex],
                           20 * materialArray[meshHeader.m_materialIndex].m_subRecordCount);

                    if ((int)meshHeader.m_skinCount > maxSkinCount)
                        maxSkinCount = (int)meshHeader.m_skinCount;
                }

                int duplicateIdx = subNodeIndex;
                for (subNodeIndex = 0; subNodeIndex < partHeader[0]; ++subNodeIndex)
                {
                    if (submeshTable[subNodeIndex]->m_flags & 1)
                    {
                        submeshTable[subNodeIndex]->m_flags &= ~1u;
                        submeshTable[duplicateIdx++] = submeshOut;

                        int copySize =
                            (int)((byte *)submeshTable[subNodeIndex + 1] - (byte *)submeshTable[subNodeIndex]);
                        memcpy(submeshOut, submeshTable[subNodeIndex], copySize);
                        submeshOut->m_flags |= 0x40u;

                        ENGINE_GEOM_VERTEX *dupVertices = reinterpret_cast<ENGINE_GEOM_VERTEX *>(submeshOut + 1);
                        int vIndex;
                        for (vIndex = 0; vIndex < (int)submeshOut->m_vertexCount; ++vIndex)
                        {
                            dupVertices[vIndex].m_nx = -dupVertices[vIndex].m_nx;
                            dupVertices[vIndex].m_ny = -dupVertices[vIndex].m_ny;
                            dupVertices[vIndex].m_nz = -dupVertices[vIndex].m_nz;
                        }

                        ENGINE_GEOM_INDEX_TRIANGLE *dupIndexData = reinterpret_cast<ENGINE_GEOM_INDEX_TRIANGLE *>(
                            GeomAfterVertices(submeshOut, (int)submeshOut->m_vertexCount));
                        int swapIndex;
                        for (swapIndex = 0; swapIndex < (int)submeshOut->m_indexCount; ++swapIndex)
                        {
                            word saved = dupIndexData[swapIndex].m_index[1];
                            dupIndexData[swapIndex].m_index[1] = dupIndexData[swapIndex].m_index[2];
                            dupIndexData[swapIndex].m_index[2] = saved;
                        }

                        submeshOut =
                            reinterpret_cast<ENGINE_GEOM_SUBMESH *>(reinterpret_cast<byte *>(submeshOut) + copySize);
                    }
                }

                m_records[index].m_parts[partIndex]->m_maxSkinCount = (dword)maxSkinCount;
                if (maxSkinCount > 0)
                    m_records[index].m_radius = m_records[index].m_radius * 3.0f;
                outputPtr = reinterpret_cast<ENGINE_GEOM_PART *>(submeshOut);
            }

            delete[] materialArray;
            delete[] subRecordTable;

            if (m_records[index].m_extra.m_offset)
            {
                SetFilePointer(resourceFile, m_records[index].m_extra.m_offset, 0, FILE_BEGIN);
                m_records[index].m_extra.m_pointer = ViewAs<EngineGeometry>(this)->LoadGeometry(index, resourceFile);
            }

            CloseHandle(resourceFile);
        }

        if ((int)m_records[index].m_parts[0]->m_maxSkinCount > 0)
        {
            int nn;
            for (nn = 0; nn < m_records[index].m_partCount; ++nn)
            {
                int innerIndex;
                ENGINE_GEOM_PART *partData = m_records[index].m_parts[nn];
                for (innerIndex = 0; innerIndex < (int)m_records[index].m_parts[nn]->m_submeshCount; ++innerIndex)
                {
                    ENGINE_GEOM_SUBMESH **submeshRefs =
                        m_records[index].m_parts[m_records[index].m_unk_00]->m_submeshes;
                    ENGINE_GEOM_SUBMESH *meshRef = submeshRefs[innerIndex];
                    word *indicesPtr =
                        reinterpret_cast<word *>(GeomAfterVertices(meshRef, (int)meshRef->m_vertexCount));
                    ENGINE_GEOM_SKIN *skin = reinterpret_cast<ENGINE_GEOM_SKIN *>(
                        GeomAfterIndices(reinterpret_cast<byte *>(indicesPtr), (int)meshRef->m_indexCount));
                    NormalizeAngles(skin);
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
