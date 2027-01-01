#ifndef CINTERFACE
#define CINTERFACE
#endif
#include <windows.h>
#include "g_view.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stddef.h>
#include "g05_gdi.h"
#include "g09_layer.h"
static const char g_strTraceGeometryLoadFile[] = "long GEOMETRY::LoadFile(char *fname, long pos)";

struct ENGINE_GEOM_FILEHDR
{
    CVECTOR m_min;
    CVECTOR m_extent;
    int m_textureCount;
    int m_materialCount;
    int m_lodCount;
    int m_bspOffset;
    float m_radius;
};

#pragma pack(push, 1)

struct ENGINE_GEOM_RAW_VERTEX
{
    short m_x;
    short m_y;
    short m_z;
    short m_u;
    short m_v;
    signed char m_nx;
    signed char m_ny;
    signed char m_nz;
};

#pragma pack(pop)

struct ENGINE_GEOM_SUBRECORD
{
    int m_textureIndex;
    dword m_unk[4];
};

struct ENGINE_GEOM_ANIMATION_KEY
{
    dword m_posX;
    dword m_posY;
    dword m_posZ;
    GAME_VECTOR m_rot;
    dword m_frame;
};

struct ENGINE_GEOM_INDEX_TRIANGLE
{
    word m_index[3];
};

static inline GeometryVertex *GeomVertices(ENGINE_GEOM_SUBMESH *meshRef)
{
    return reinterpret_cast<GeometryVertex *>((reinterpret_cast<byte *>(meshRef) + sizeof(ENGINE_GEOM_SUBMESH)));
}

static inline byte *GeomAfterVertices(ENGINE_GEOM_SUBMESH *meshRef, int vertexCount)
{
    return reinterpret_cast<byte *>(GeomVertices(meshRef)) + sizeof(GeometryVertex) * vertexCount;
}

static inline byte *GeomAfterIndices(byte *indicesPtr, int indexCount)
{
    return indicesPtr + sizeof(ENGINE_GEOM_INDEX_TRIANGLE) * indexCount;
}

static inline byte *GeomAfterAnimationKeys(byte *animationKeys, int animationKeyCount)
{
    return animationKeys + sizeof(ENGINE_GEOM_ANIMATION_KEY) * animationKeyCount;
}

static inline ENGINE_GEOM_SUBMESH *GeomSubmeshFromSlot(ENGINE_GEOM_SUBMESH **slot)
{
    return reinterpret_cast<ENGINE_GEOM_SUBMESH *>(slot);
}

static inline ENGINE_GEOM_SUBMESH *GeomSubmeshAfterVertices(ENGINE_GEOM_SUBMESH *meshRef, int vertexCount)
{
    return reinterpret_cast<ENGINE_GEOM_SUBMESH *>(GeomAfterVertices(meshRef, vertexCount));
}

static inline ENGINE_GEOM_SUBMESH *GeomSubmeshAfterIndices(ENGINE_GEOM_SUBMESH *submesh, int indexCount)
{
    return reinterpret_cast<ENGINE_GEOM_SUBMESH *>(GeomAfterIndices(reinterpret_cast<byte *>(submesh), indexCount));
}

static inline ENGINE_GEOM_SUBMESH *GeomSubmeshAfterAnimationKeys(ENGINE_GEOM_SUBMESH *submesh, int animationKeyCount)
{
    return reinterpret_cast<ENGINE_GEOM_SUBMESH *>(
        GeomAfterAnimationKeys(reinterpret_cast<byte *>(submesh), animationKeyCount));
}

static inline ENGINE_GEOM_SUBMESH *GeomSubmeshAfterBytes(ENGINE_GEOM_SUBMESH *submesh, int byteCount)
{
    return reinterpret_cast<ENGINE_GEOM_SUBMESH *>((reinterpret_cast<byte *>(submesh) + byteCount));
}

static inline int GeomSubmeshByteSpan(ENGINE_GEOM_SUBMESH *first, ENGINE_GEOM_SUBMESH *next)
{
    return (int)(reinterpret_cast<byte *>(next) - reinterpret_cast<byte *>(first));
}

static inline ENGINE_GEOM_LOD *GeomLodFromSubmesh(ENGINE_GEOM_SUBMESH *submesh)
{
    return reinterpret_cast<ENGINE_GEOM_LOD *>(submesh);
}

static inline word *GeomIndexWords(ENGINE_GEOM_SUBMESH *submesh)
{
    return reinterpret_cast<word *>(submesh);
}

static inline word *GeomIndexWordsAfterVertices(ENGINE_GEOM_SUBMESH *meshRef, int vertexCount)
{
    return reinterpret_cast<word *>(GeomAfterVertices(meshRef, vertexCount));
}

static inline ENGINE_GEOM_INDEX_TRIANGLE *GeomIndexTrianglesAfterVertices(ENGINE_GEOM_SUBMESH *meshRef, int vertexCount)
{
    return reinterpret_cast<ENGINE_GEOM_INDEX_TRIANGLE *>(GeomAfterVertices(meshRef, vertexCount));
}

static inline ENGINE_GEOM_ANIMATION_KEY *GeomAnimationKeysAfterIndices(word *indicesPtr, int indexCount)
{
    return reinterpret_cast<ENGINE_GEOM_ANIMATION_KEY *>(
        GeomAfterIndices(reinterpret_cast<byte *>(indicesPtr), indexCount));
}

static inline void NormalizeAngles(ENGINE_GEOM_ANIMATION_KEY *animationKey)
{
    float scaled0 = animationKey->m_rot.x * 0.15915493667125702f;
    animationKey->m_rot.x = animationKey->m_rot.x - (float)floor(scaled0) * 6.2831854820251465f;
    float scaled1 = animationKey->m_rot.y * 0.15915493667125702f;
    animationKey->m_rot.y = animationKey->m_rot.y - (float)floor(scaled1) * 6.2831854820251465f;
    float scaled2 = animationKey->m_rot.z * 0.15915493667125702f;
    animationKey->m_rot.z = animationKey->m_rot.z - (float)floor(scaled2) * 6.2831854820251465f;
}

int GEOMETRY::LoadFile(char *fname, long pos)
{
    try
    {
        int index = (int)pos;

        if (pos == -1)
        {
            for (index = 0; index < m_cacheLimit; ++index)
            {
                if (m_records[index].m_lodCount == 0)
                    break;
            }

            if (index == m_cacheLimit)
                ++m_cacheLimit;
            if (m_cacheLimit == ENGINE_GEOM_RECORD_CAPACITY)
                return -1;
        }

        m_records[index].m_animTime = 0.0f;
        m_records[index].m_animIndex = 0;
        if (1)
        {
            strcpy(m_records[index].m_fileName, fname);

            char pathBuffer[256];
            strcpy(pathBuffer, "RESOURCE\\MODELS\\");
            strcat(pathBuffer, fname);
            pathBuffer[strlen(pathBuffer) - 2] = 'f';

            HANDLE resourceFile =
                CreateFileA(pathBuffer, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
            if (resourceFile == INVALID_HANDLE_VALUE)
                return -1;

            DWORD numberRead;
            ENGINE_GEOM_FILEHDR geomFileHeader;
            ReadFile(resourceFile, &geomFileHeader, sizeof(geomFileHeader), &numberRead, 0);

            m_records[index].m_lodCount = geomFileHeader.m_lodCount;
            m_records[index].m_bsp.m_fileOffset = (LONG)geomFileHeader.m_bspOffset;
            m_records[index].m_bounds.m_min = geomFileHeader.m_min;
            m_records[index].m_bounds.m_extent = geomFileHeader.m_extent;
            m_records[index].m_bounds.m_radius = geomFileHeader.m_radius;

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

                texTable[loopNum] = lpContext->CreateTexture(texName);
                lpContext->BindTexture(texTable[loopNum], 0);
                g_server.NotifyExclusiveLayer();
            }

            if (geomFileHeader.m_materialCount <= 0)
            {
                __asm { int 3 }
            }

            ENGINE_GEOM_MATERIAL *materialArray = new ENGINE_GEOM_MATERIAL[geomFileHeader.m_materialCount];
            ENGINE_GEOM_SUBRECORD **subRecordTable = new ENGINE_GEOM_SUBRECORD *[geomFileHeader.m_materialCount];

            for (loopNum = 0; loopNum < geomFileHeader.m_materialCount; ++loopNum)
            {
                ReadFile(resourceFile, &materialArray[loopNum], sizeof(materialArray[loopNum]), &numberRead, 0);
                subRecordTable[loopNum] = new ENGINE_GEOM_SUBRECORD[materialArray[loopNum].m_subRecordCount];
                ReadFile(resourceFile, subRecordTable[loopNum],
                         sizeof(ENGINE_GEOM_SUBRECORD) * materialArray[loopNum].m_subRecordCount, &numberRead, 0);

                int k;
                for (k = 0; k < materialArray[loopNum].m_subRecordCount; ++k)
                {
                    subRecordTable[loopNum][k].m_textureIndex = texTable[subRecordTable[loopNum][k].m_textureIndex];
                }
            }

            int totalLodLength = 0;
            int lodCountFromHeader = geomFileHeader.m_lodCount;
            LONG dataPos = SetFilePointer(resourceFile, 0, 0, FILE_CURRENT);
            int lodDupCounts[8] = {0, 0, 0, 0, 0, 0, 0, 0};
            int lodLoopCounter;
            int subNodeIndex;

            for (lodLoopCounter = 0; lodLoopCounter < lodCountFromHeader; ++lodLoopCounter)
            {
                int lodHeaderPair[2];
                ReadFile(resourceFile, lodHeaderPair, sizeof(lodHeaderPair), &numberRead, 0);
                totalLodLength += offsetof(ENGINE_GEOM_LOD, m_submeshes);

                for (subNodeIndex = 0; subNodeIndex < lodHeaderPair[0]; ++subNodeIndex)
                {
                    g_server.NotifyExclusiveLayer();

                    ENGINE_GEOM_SUBHDR submeshHeader;
                    ReadFile(resourceFile, &submeshHeader, sizeof(submeshHeader), &numberRead, 0);
                    totalLodLength += sizeof(ENGINE_GEOM_SUBMESH *);
                    int keyBlockSize = sizeof(ENGINE_GEOM_ANIMATION_KEY) * (int)submeshHeader.m_animationKeyCount;
                    SetFilePointer(resourceFile,
                                   keyBlockSize + sizeof(ENGINE_GEOM_RAW_VERTEX) * submeshHeader.m_vertexCount
                                       + ((sizeof(ENGINE_GEOM_INDEX_TRIANGLE) * submeshHeader.m_indexCount) >> 1),
                                   0, FILE_CURRENT);
                    if (submeshHeader.m_vertexCount > 256)
                        SetFilePointer(resourceFile,
                                       (sizeof(ENGINE_GEOM_INDEX_TRIANGLE) * submeshHeader.m_indexCount) >> 1, 0,
                                       FILE_CURRENT);

                    totalLodLength +=
                        keyBlockSize
                        + (sizeof(GeometryVertex) * submeshHeader.m_vertexCount + sizeof(ENGINE_GEOM_SUBMESH))
                        + sizeof(ENGINE_GEOM_INDEX_TRIANGLE) * submeshHeader.m_indexCount;
                    if (submeshHeader.m_flags & 1)
                    {
                        totalLodLength += keyBlockSize
                                          + (sizeof(GeometryVertex) * submeshHeader.m_vertexCount
                                             + sizeof(ENGINE_GEOM_SUBMESH) + sizeof(ENGINE_GEOM_SUBMESH *))
                                          + sizeof(ENGINE_GEOM_INDEX_TRIANGLE) * submeshHeader.m_indexCount;
                        ++lodDupCounts[lodLoopCounter];
                    }
                }
            }

            ENGINE_GEOM_LOD *outputPtr = (ENGINE_GEOM_LOD *)new byte[totalLodLength];
            if (!outputPtr)
                return -1;

            SetFilePointer(resourceFile, dataPos, 0, FILE_BEGIN);

            for (lodLoopCounter = 0; lodLoopCounter < lodCountFromHeader; ++lodLoopCounter)
            {
                int lodHeaderPair[2];
                ReadFile(resourceFile, lodHeaderPair, sizeof(lodHeaderPair), &numberRead, 0);

                m_records[index].m_lods[lodLoopCounter] = outputPtr;
                m_records[index].m_lods[lodLoopCounter]->m_submeshCount =
                    lodHeaderPair[0] + lodDupCounts[lodLoopCounter];
                m_records[index].m_lods[lodLoopCounter]->m_totalSize = totalLodLength;

                ENGINE_GEOM_SUBMESH **submeshTable = m_records[index].m_lods[lodLoopCounter]->m_submeshes;
                ENGINE_GEOM_SUBMESH *submeshOut =
                    GeomSubmeshFromSlot(&m_records[index]
                                             .m_lods[lodLoopCounter]
                                             ->m_submeshes[lodHeaderPair[0] + lodDupCounts[lodLoopCounter]]);
                int maxKeyFrames = 0;

                for (subNodeIndex = 0; subNodeIndex < lodHeaderPair[0]; ++subNodeIndex)
                {
                    submeshTable[subNodeIndex] = submeshOut;
                    ENGINE_GEOM_SUBMESH *meshRef = submeshOut;

                    ENGINE_GEOM_SUBHDR meshHeader;
                    ReadFile(resourceFile, &meshHeader, sizeof(meshHeader), &numberRead, 0);

                    ENGINE_GEOM_RAW_VERTEX *raw = new ENGINE_GEOM_RAW_VERTEX[meshHeader.m_vertexCount];
                    ReadFile(resourceFile, raw, sizeof(ENGINE_GEOM_RAW_VERTEX) * meshHeader.m_vertexCount, &numberRead,
                             0);

                    GeometryVertex *vertexData = GeomVertices(submeshOut);
                    int vertexLoop;
                    for (vertexLoop = 0; vertexLoop < meshHeader.m_vertexCount; ++vertexLoop)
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

                    submeshOut = GeomSubmeshAfterVertices(submeshOut, meshHeader.m_vertexCount);
                    word *indicesPtr = GeomIndexWords(submeshOut);
                    if (meshHeader.m_vertexCount > 256)
                    {
                        ReadFile(resourceFile, submeshOut, sizeof(ENGINE_GEOM_INDEX_TRIANGLE) * meshHeader.m_indexCount,
                                 &numberRead, 0);
                    }
                    else
                    {
                        ReadFile(resourceFile, submeshOut,
                                 (sizeof(ENGINE_GEOM_INDEX_TRIANGLE) * meshHeader.m_indexCount) >> 1, &numberRead, 0);
                        int jj;
                        for (jj = 0; jj < 3 * (int)meshHeader.m_indexCount; ++jj)
                        {
                            *(indicesPtr + 3 * (int)meshHeader.m_indexCount - jj - 1) =
                                (word) * ((byte *)indicesPtr + 3 * (int)meshHeader.m_indexCount - jj - 1);
                        }
                    }

                    submeshOut = GeomSubmeshAfterIndices(submeshOut, (int)meshHeader.m_indexCount);
                    ReadFile(resourceFile, submeshOut,
                             sizeof(ENGINE_GEOM_ANIMATION_KEY) * (int)meshHeader.m_animationKeyCount, &numberRead, 0);
                    submeshOut = GeomSubmeshAfterAnimationKeys(submeshOut, (int)meshHeader.m_animationKeyCount);

                    memset(meshRef->m_zero54, 0, sizeof(meshRef->m_zero54));
                    meshRef->m_center = meshHeader.m_center;
                    meshRef->m_radius = meshHeader.m_radius;
                    meshRef->m_textureHandle = texTable[meshHeader.m_materialIndex];
                    meshRef->m_vertexCount = meshHeader.m_vertexCount;
                    meshRef->m_indexCount = meshHeader.m_indexCount;
                    meshRef->m_animationKeyCount = meshHeader.m_animationKeyCount;
                    meshRef->m_flags = meshHeader.m_flags;
                    meshRef->m_name = meshHeader.m_name;

                    memcpy(&meshRef->m_material, &materialArray[meshHeader.m_materialIndex],
                           sizeof(meshRef->m_material));
                    meshRef->m_subRecords =
                        new ENGINE_GEOM_SUBRECORD[materialArray[meshHeader.m_materialIndex].m_subRecordCount];
                    memcpy(meshRef->m_subRecords, subRecordTable[meshHeader.m_materialIndex],
                           sizeof(ENGINE_GEOM_SUBRECORD) * materialArray[meshHeader.m_materialIndex].m_subRecordCount);

                    if ((int)meshHeader.m_animationKeyCount > maxKeyFrames)
                        maxKeyFrames = (int)meshHeader.m_animationKeyCount;
                }

                int duplicateIdx = subNodeIndex;
                for (subNodeIndex = 0; subNodeIndex < lodHeaderPair[0]; ++subNodeIndex)
                {
                    if (submeshTable[subNodeIndex]->m_flags & 1)
                    {
                        submeshTable[subNodeIndex]->m_flags &= ~1u;
                        submeshTable[duplicateIdx++] = submeshOut;

                        int copySize = GeomSubmeshByteSpan(submeshTable[subNodeIndex], submeshTable[subNodeIndex + 1]);
                        memcpy(submeshOut, submeshTable[subNodeIndex], copySize);
                        submeshOut->m_flags |= 0x40u;

                        GeometryVertex *dupVertices = GeomVertices(submeshOut);
                        int vIndex;
                        for (vIndex = 0; vIndex < submeshOut->m_vertexCount; ++vIndex)
                        {
                            dupVertices[vIndex].m_nx = -dupVertices[vIndex].m_nx;
                            dupVertices[vIndex].m_ny = -dupVertices[vIndex].m_ny;
                            dupVertices[vIndex].m_nz = -dupVertices[vIndex].m_nz;
                        }

                        ENGINE_GEOM_INDEX_TRIANGLE *dupIndexData =
                            GeomIndexTrianglesAfterVertices(submeshOut, submeshOut->m_vertexCount);
                        int swapIndex;
                        for (swapIndex = 0; swapIndex < (int)submeshOut->m_indexCount; ++swapIndex)
                        {
                            word saved = dupIndexData[swapIndex].m_index[1];
                            dupIndexData[swapIndex].m_index[1] = dupIndexData[swapIndex].m_index[2];
                            dupIndexData[swapIndex].m_index[2] = saved;
                        }

                        submeshOut = GeomSubmeshAfterBytes(submeshOut, copySize);
                    }
                }

                m_records[index].m_lods[lodLoopCounter]->m_maxAnimationKeyCount = (dword)maxKeyFrames;
                if (maxKeyFrames > 0)
                    m_records[index].m_bounds.m_radius = m_records[index].m_bounds.m_radius * 3.0f;
                outputPtr = GeomLodFromSubmesh(submeshOut);
            }

            delete[] materialArray;
            delete[] subRecordTable;

            if (m_records[index].m_bsp.m_fileOffset)
            {
                SetFilePointer(resourceFile, m_records[index].m_bsp.m_fileOffset, 0, FILE_BEGIN);
                m_records[index].m_bsp.m_root = LoadGeometry(index, resourceFile);
            }

            CloseHandle(resourceFile);
        }

        if ((int)m_records[index].m_lods[0]->m_maxAnimationKeyCount > 0)
        {
            int nn;
            for (nn = 0; nn < m_records[index].m_lodCount; ++nn)
            {
                int innerIndex;
                ENGINE_GEOM_LOD *lodModelPtr = m_records[index].m_lods[nn];
                for (innerIndex = 0; innerIndex < (int)m_records[index].m_lods[nn]->m_submeshCount; ++innerIndex)
                {
                    ENGINE_GEOM_SUBMESH **submeshRefs =
                        m_records[index].m_lods[m_records[index].m_animIndex]->m_submeshes;
                    ENGINE_GEOM_SUBMESH *meshRef = submeshRefs[innerIndex];
                    word *indicesPtr = GeomIndexWordsAfterVertices(meshRef, meshRef->m_vertexCount);
                    ENGINE_GEOM_ANIMATION_KEY *key =
                        GeomAnimationKeysAfterIndices(indicesPtr, (int)meshRef->m_indexCount);
                    NormalizeAngles(key);
                }
            }
        }

        ComputeAnimation(index, 0.0f);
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
