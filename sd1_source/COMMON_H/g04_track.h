#ifndef _COMMON_GEOMETRY_GROUP_H_
#define _COMMON_GEOMETRY_GROUP_H_

#include <string.h>
#include "d_types.h"
#include "game_vector.h"
#include "cvector.h"

struct GeometryGroupSubmesh
{
    int textureIndex;
    float scale;
    dword stageValue2;
    dword stageValue3;
    dword stageValue1;
};

struct GeometryGroupMaterial
{
    dword m_unk[9];
    int m_subRecordCount;
};

struct GeometryKeyframe
{
    GAME_VECTOR m_pos;
    GAME_VECTOR m_rot;
    float m_unk_18;
};

struct GeometryVertex
{
    float m_x;
    float m_y;
    float m_z;
    float m_u;
    float m_v;
    dword m_color;
    dword m_specular;
    float m_nx;
    float m_ny;
    float m_nz;
};

struct GeometryTriangleIndices
{
    word m_index[3];
};

struct GeometryGroup
{
    int m_count;
    int m_unk_04;
    int m_vertexCount;
    int m_triangleCount;
    float m_radius;
    CVECTOR m_center;
    dword m_flags;
    char m_name[4];
    GeometryGroupMaterial m_material;
    GeometryGroupSubmesh *m_subRecords;
    GAME_MATRIX m_matrix;
    GeometryVertex m_vertices[1];

    GeometryTriangleIndices *GetTriangles()
    {
        return reinterpret_cast<GeometryTriangleIndices *>(&m_vertices[m_vertexCount]);
    }

    GeometryKeyframe *GetKeyframes()
    {
        return reinterpret_cast<GeometryKeyframe *>(GetTriangles() + m_triangleCount);
    }

    GeometryKeyframe *KeyframeAt(int frame)
    {
        return GetKeyframes() + frame;
    }

    dword NameTag() const
    {
        dword tag;
        memcpy(&tag, m_name, sizeof(m_name));
        return tag;
    }
};

#endif
