#ifndef _SAIL_H_
#define _SAIL_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <fstream.h>
#include "d_types.h"
#include "entity.h"
#include "game_entity.h"
#include "camera.h"
#include "player_types.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"
#include "engine_views.h"
#include "coordinator.h"
#include "game_codes.h"

#define SAIL_NOISE_SAMPLE_COUNT 16384
#define SAIL_MATRIX_ELEMENT_COUNT 16

#define SAIL_FILE_SECTION_NAME_CAPACITY 32

#define SAIL_COLOR_SCALE_COUNT 25
#define SAIL_COLOR_SCALE_LOD1_COUNT 15
#define SAIL_FACE_UV_FLOAT_COUNT 6
#define SAIL_TARGET_AXIS_COUNT 3
#define SAIL_RENDER_STORAGE_ALIGNMENT 16
#define SAIL_RENDER_STORAGE_SLACK (SAIL_RENDER_STORAGE_ALIGNMENT - 1)
enum SAIL_MESH_CAPACITY
{
    SAIL_MESH_LOD0_VERTEX_COUNT = 25,
    SAIL_MESH_LOD0_FACE_COUNT = 32,
    SAIL_MESH_LOD0_FACE8_COUNT = 8,
    SAIL_MESH_LOD0_FACE2_COUNT = 2,
    SAIL_MESH_LOD1_VERTEX_COUNT = 15,
    SAIL_MESH_LOD1_FACE_COUNT = 16
};

enum SAIL_DESC_TYPE
{
    SAIL_DESC_TYPE_LOD0_A = 0,
    SAIL_DESC_TYPE_LOD0_B = 1,
    SAIL_DESC_TYPE_LOD0_C = 2,
    SAIL_DESC_TYPE_LOD1_LOW = 3,
    SAIL_DESC_TYPE_FIXED_WIND = 4
};

struct SAIL_DESC_VERTEX;
struct SAIL_DESC_FACE;

enum SAIL_PATH_LAYOUT
{
    SAIL_RESOURCE_PREFIX_BYTES = sizeof("RESOURCE\\DESC\\")
};

struct SAIL_SECTION
{
    dword m_flags;
    SAIL_DESC_VERTEX *m_verts;
    SAIL_DESC_FACE *m_faces;
    int m_vertCount;
    int m_faceCount;
    dword unk_14;
    int unk_18;
};

struct SAIL_DESC
{
    dword m_key;
    dword m_type;
    float m_scale;
    GAME_VECTOR m_cornerA;
    GAME_VECTOR m_cornerB;
    GAME_VECTOR m_cornerC;
    GAME_VECTOR m_cornerD;
    int m_sectionCount;
};

struct SAIL_DESC_VERTEX
{
    SAIL_DESC_VERTEX()
    {
    }

    dword x;
    dword y;
    dword z;
    dword m_normalX;
    dword m_normalY;
    dword m_normalZ;
    float u;
    float v;
    dword color;
    dword specular;
};

struct SAIL_FILE_SECTION
{
    char m_name[SAIL_FILE_SECTION_NAME_CAPACITY];
    int m_vertCount;
    int m_faceCount;
};

struct SAIL_FILE_VERTEX
{
    dword x;
    dword y;
    dword z;
    dword m_normalX;
    dword m_normalY;
    dword m_normalZ;
    dword color;
};

struct SAIL_FILE_FACE
{
    unsigned short m_i0;
    unsigned short m_i1;
    unsigned short m_i2;
    unsigned short m_pad;
    float m_uv[SAIL_FACE_UV_FLOAT_COUNT];
};

struct SAIL_DESC_FACE
{
    dword m_i0;
    dword m_i1;
    dword m_i2;
    long m_tex;
};

#pragma pack(push, 1)

struct SAIL_TRI
{
    dword vertex0;
    dword vertex1;
    dword vertex2;
    dword color;
};

struct SAIL_VERTEX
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

struct SAIL_RENDER_VERTEX
{
    float pos;
    float vel;
    float force;
    float minPos;
    dword index;
    float baseX;
    float baseY;
    float baseZ;
};

struct SAIL_ACTIVE
{
    dword m_flags;
    SAIL_VERTEX *verts;
    SAIL_TRI *faces;
    int vertCount;
    int triCount;
    dword unk_14;
    int unk_18;
};

static __inline SAIL_RENDER_VERTEX *AlignRenderStorage(byte *storage)
{
    dword address = (dword)storage;
    address = (address + SAIL_RENDER_STORAGE_SLACK) & ~(dword)SAIL_RENDER_STORAGE_SLACK;
    return (SAIL_RENDER_VERTEX *)address;
}

class SAIL_CLOTH
{
public:
    SAIL_CLOTH(SAIL_DESC *desc, int normalColor, int blockedColor);

    virtual void UpdateLod() = 0;
    virtual void Reset();
    virtual void ApplyColors(float *color, float *);
    virtual void Advance(int delta) = 0;
    virtual void TransitionForward() = 0;
    virtual void TransitionBackward() = 0;
    virtual void Block(unsigned int index) = 0;
    virtual void ChangeColors(int blockedColor, int normalColor) = 0;
    virtual byte GetWindAngleEnabled() = 0;
    virtual void SetWindAngleEnabled(byte value);
    virtual void Release() = 0;
    virtual byte IsFurled() = 0;

    void UpdateLevel(unsigned int level);
    void RandomWind();
    void UpdateWind(float, float);
    float GetAngle();

    SAIL_ACTIVE m_active;
    SAIL_ACTIVE m_next;
    SAIL_VERTEX *m_verts;
    SAIL_TRI *m_faces32;
    SAIL_TRI *m_faces8;
    SAIL_TRI *m_faces2;
    unsigned int m_level;
    SAIL_RENDER_VERTEX *m_render;
    float m_windMaxSpeed;
    float m_windForceBias;
    float m_windScale;
    float m_turbulence;
    float m_normalX;
    float m_normalY;
    float m_normalZ;
    float m_normalOffset;
    dword m_normalColor;
    dword m_blockedColor;
    dword m_mask;
    float m_scale;
};

class SAIL_MESH : public SAIL_CLOTH
{
public:
    SAIL_MESH(SAIL_DESC *desc, int normalColor, int blockedColor);

    virtual void UpdateLod();
    virtual void ApplyColors(float *color, float *);
    virtual void Block(unsigned int index);
    virtual void ChangeColors(int blockedColor, int normalColor);
    virtual byte GetWindAngleEnabled();
    virtual void SetWindAngleEnabled(byte value);
    virtual void Release();

    void BuildVertex(unsigned int gx, unsigned int gy, int index, SAIL_DESC *desc);
    void UpdateNeighbors(int index);

    byte m_renderStorage[SAIL_MESH_LOD0_VERTEX_COUNT * sizeof(SAIL_RENDER_VERTEX) + SAIL_RENDER_STORAGE_SLACK];
    SAIL_VERTEX m_vertices[SAIL_MESH_LOD0_VERTEX_COUNT];
    SAIL_TRI m_faces32Data[SAIL_MESH_LOD0_FACE_COUNT];
    SAIL_TRI m_faces8Data[SAIL_MESH_LOD0_FACE8_COUNT];
    SAIL_TRI m_faces2Data[SAIL_MESH_LOD0_FACE2_COUNT];
    byte m_windAngleEnabled;
    float m_invLengthAB;
    float m_invLengthAC;
};

class SAIL_MESH_LOD0 : public SAIL_MESH
{
public:
    SAIL_MESH_LOD0(SAIL_DESC *desc, int normalColor, int blockedColor, char startExpanded);

    virtual void UpdateLod();
    virtual void Advance(int delta);
    virtual void TransitionForward();
    virtual void TransitionBackward();
    virtual byte IsFurled();

    void UpdateVertexInterior(int index);
    void UpdateVertexLeftEdge(int index);
    void UpdateVertexRightEdge(int index);
    void UpdateVertexBottomEdge(int index);
    void UpdateVertexInteriorScaled(int index, float scale);
    void UpdateVertexLeftEdgeScaled(int index, float scale);
    void UpdateVertexRightEdgeScaled(int index, float scale);
    void UpdateVertexBottomEdgeScaled(int index, float scale);
    void MoveVertexToward(int target, int source, float factor);
    void AddVertexPosition(int target, int source);
    void CommitVertex(int index, float scale);

    float m_rowBlend1;
    float m_rowBlend2;
    float m_rowBlend3;
    float m_rowBlend4;
    byte m_transitionForward;
    byte m_transitionBackward;
    byte m_furled;
    byte m_transitionDirty;
    int m_savedLevel;
    int m_noiseTimer;
    unsigned int m_stepTimer;
};

class SAIL_MESH_LOD1 : public SAIL_CLOTH
{
public:
    SAIL_MESH_LOD1(SAIL_DESC *desc, int normalColor, int blockedColor);

    virtual void UpdateLod();
    virtual void ApplyColors(float *color, float *);
    virtual void Block(unsigned int index);
    virtual void ChangeColors(int blockedColor, int normalColor);
    virtual byte GetWindAngleEnabled();
    virtual void Release();

    void BuildVertex(unsigned int gx, unsigned int gy, int renderIndex, int clothIndex, SAIL_DESC *desc);
    void CalcTargetPos(unsigned int gx, unsigned int gy, int index, SAIL_DESC *desc);
    void UpdateNeighbors(int index);

    byte m_renderStorage[SAIL_MESH_LOD1_VERTEX_COUNT * sizeof(SAIL_RENDER_VERTEX) + SAIL_RENDER_STORAGE_SLACK];
    SAIL_VERTEX m_vertices[SAIL_MESH_LOD1_VERTEX_COUNT];
    SAIL_TRI m_faces16Data[SAIL_MESH_LOD1_FACE_COUNT];
    SAIL_TRI m_faces4Data[4];
    SAIL_TRI m_faces1Data[1];
    byte pad_61B;
    float m_invLengthCB;
    float m_invLengthAB;
    float m_target[SAIL_MESH_LOD1_VERTEX_COUNT][SAIL_TARGET_AXIS_COUNT];
};

class SAIL_MESH_LOD1_LOW : public SAIL_MESH_LOD1
{
public:
    SAIL_MESH_LOD1_LOW(SAIL_DESC *desc, int normalColor, int blockedColor, char startExpanded);

    virtual void UpdateLod();
    virtual void Advance(int delta);
    virtual void TransitionForward();
    virtual void TransitionBackward();
    virtual byte IsFurled();

    void UpdateVertexFourNeighbors(int index, int neighborA, int neighborB);
    void UpdateVertexThreeNeighbors(int index, int neighborA, int neighborB);
    void UpdateVertexThreeNeighborsSmoothed(int index, int neighborA);
    void BlendTarget(int index);
    void CommitVertex(int index);

    float m_blendFactor;
    byte m_transitionForward;
    byte m_transitionBackward;
    byte m_furled;
    byte m_transitionDirty;
    int m_savedLevel;
    int m_noiseTimer;
    unsigned int m_stepTimer;
};

#pragma pack(pop)

#pragma pack(push, 1)

class SAIL : public GAME_ENTITY
{
public:
    SAIL();
    virtual ~SAIL();

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword delta, long viewIndex);
    virtual long ProcessMessage(LPBYTE pData);

    char LoadResource(const char *name, int key);
    SAIL_CLOTH *CreateCloth(char create, char startExpanded);
    void ReleaseCloth();
    float BlockRandom(int index);

    SAIL_DESC m_desc;
    dword m_colorA;
    dword m_colorB;
    SAIL_CLOTH *m_cloth;
    int m_sectionCount;
    SAIL_SECTION *m_sections;
    int m_lastCoordinatorState;
    float m_sailAngle;
    int m_ownerHandle;
    int m_slotIndex;
    float m_clothValueBias;
    float m_clothValueScale;
    float m_furlTimer;
    double m_wearAccum;
    double m_lastDate;
    dword unk_1D8;
    unsigned int m_lodTimer;
    unsigned int m_colorRefreshTimer;
    unsigned int m_windTimer;
    VAPI *m_api;
    SERVICE *m_renderService;
    SOUND_API *m_soundService;
    COORDINATOR *m_coordinator;
    PLAYER *m_timeObj;
    byte m_clothReleased;
    byte m_advanceRequested;
    byte pad_1FE[2];
};

#pragma pack(pop)

extern signed char g_noise[SAIL_NOISE_SAMPLE_COUNT];
extern dword g_noiseIndex;
extern float g_colorScale[SAIL_COLOR_SCALE_COUNT];
extern byte g_scaleReady;
extern float g_colorScaleLod1[SAIL_COLOR_SCALE_LOD1_COUNT];
extern byte g_scaleReadyLod1;

void InitNoise();

#endif
