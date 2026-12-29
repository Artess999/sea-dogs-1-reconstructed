#ifndef _FLAG_H_
#define _FLAG_H_

#include <windows.h>
#include "d_types.h"
#include "engine_views.h"
#include "coordinator.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

struct FLAG_VEC4
{
    double x;
    double y;
    double z;
    double w;

    FLAG_VEC4()
    {
    }

    FLAG_VEC4(double xValue, double yValue, double zValue, double wValue);
    FLAG_VEC4(const FLAG_VEC4 &other);
    FLAG_VEC4 &operator=(const FLAG_VEC4 &other);
};

struct FLAG_POINT : FLAG_VEC4
{
    FLAG_POINT(double xValue, double yValue, double zValue);
};

struct FLAG_DIRECTION : FLAG_VEC4
{
    FLAG_DIRECTION(double xValue, double yValue, double zValue);
};

FLAG_VEC4 &__fastcall FLAG_AddVectors(FLAG_VEC4 &out, const FLAG_VEC4 &left, const FLAG_VEC4 &right);

inline FLAG_VEC4 FLAG_ScaleVec(const FLAG_VEC4 &vec, double scale, double wCoord)
{
    return FLAG_VEC4(vec.x * scale, vec.y * scale, vec.z * scale, wCoord);
}

inline FLAG_VEC4 FLAG_AddVec(const FLAG_VEC4 &left, const FLAG_VEC4 &right, double wCoord)
{
    return FLAG_VEC4(left.x + right.x, left.y + right.y, left.z + right.z, wCoord);
}

inline FLAG_VEC4 FLAG_SubVec(const FLAG_VEC4 &left, const FLAG_VEC4 &right, double wCoord)
{
    return FLAG_VEC4(left.x - right.x, left.y - right.y, left.z - right.z, wCoord);
}

inline FLAG_VEC4 FLAG_NegVec(const FLAG_VEC4 &vec)
{
    return FLAG_VEC4(-vec.x, -vec.y, -vec.z, 0.0);
}

inline FLAG_VEC4 FLAG_CrossVec(const FLAG_VEC4 &left, const FLAG_VEC4 &right)
{
    return FLAG_VEC4(left.y * right.z - left.z * right.y, left.z * right.x - left.x * right.z,
                     left.x * right.y - left.y * right.x, 0.0);
}

inline FLAG_POINT FLAG_PointSum(const FLAG_VEC4 &left, const FLAG_VEC4 &right)
{
    return FLAG_POINT(left.x + right.x, left.y + right.y, left.z + right.z);
}

inline FLAG_DIRECTION FLAG_DirScale(const FLAG_VEC4 &vec, double scale)
{
    return FLAG_DIRECTION(vec.x * scale, vec.y * scale, vec.z * scale);
}

inline FLAG_DIRECTION FLAG_DirCross(const FLAG_VEC4 &left, const FLAG_VEC4 &right)
{
    return FLAG_DIRECTION(left.y * right.z - left.z * right.y, left.z * right.x - left.x * right.z,
                          left.x * right.y - left.y * right.x);
}

inline FLAG_DIRECTION FLAG_DirNeg(const FLAG_VEC4 &vec)
{
    return FLAG_DIRECTION(-vec.x, -vec.y, -vec.z);
}

struct FLAG_SHIP
{
    byte pad_000[0x120];
    float m_boundsBY;
};

extern float g_waveBase;

struct FLAG_VIEW
{
    byte pad_000[0x18];
    CVECTOR pos;
    byte pad_024[0x20];
    float m_tan;
    byte pad_048[0x0C];
    int m_width;
};

struct FLAG_VERTEX
{
    float x;
    float y;
    float z;
    float m_normalX;
    float m_normalY;
    float m_normalZ;
    float u;
    float v;
    dword color;
    dword specular;
};

struct FLAG_FACE
{
    dword i0;
    dword i1;
    dword i2;
    dword color;
};

struct FLAG_MESH
{
    dword m_flags;
    FLAG_VERTEX *vertices;
    FLAG_FACE *faces;
    int vertexCount;
    int faceCount;
    dword unk_14;
    dword unk_18;
};

class FLAG : public GAME_ENTITY
{
public:
    virtual ~FLAG()
    {
        FLAG_MESH *mesh = (FLAG_MESH *)m_handle;
        if (mesh)
        {
            delete mesh->faces;
            delete mesh->vertices;
            delete mesh;
            m_handle = 0;
        }
    }

    virtual BOOL Init(void *api);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(LPBYTE pData);

    void RebuildMesh();
    int Render(dword timeAccum, dword viewIndex);
    void UpdateWave(dword delta);

    SERVICE *m_service;
    COORDINATOR *m_coordinator;
    int m_lastCoord;
    byte m_ready;
    byte pad_165[3];
    int m_timer;
    dword m_timeAccum;
    int m_countdown;
    int unk_174;
    dword m_segments;
    float m_width;
    float m_length;
    dword m_phase;
    dword m_waveTimer;
    float m_angleOffset;
    int m_waveActive;
    float m_waveStart;
    float m_waveTarget;
    float m_waveValue;
    int m_mode;
    int m_state;
    byte m_stopped;
    byte pad_1A9[3];
    VAPI *m_api;
};

#endif
