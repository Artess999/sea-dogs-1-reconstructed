#ifndef _G05_GEOM_TYPES_H_
#define _G05_GEOM_TYPES_H_

#include <stddef.h>
#include <windows.h>
#include "ENGINE_SERVER_TYPES.h"
#include "cvector.h"
#include "d_types.h"
#include "g04_track.h"
#include "game_vector.h"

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

#endif
