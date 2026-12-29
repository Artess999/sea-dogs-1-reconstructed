#ifndef _DAMAGE_H_
#define _DAMAGE_H_

#include <windows.h>
#include <stdlib.h>
#include "d_types.h"
#include "cvector.h"
#include "face.h"
#include "entity.h"
#include "game_entity.h"
#include "player_types.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"
#include "log.h"
#include "ui_globals.h"

struct TSET_VERTEX
{
    float x;
    float y;
    float z;
    float nx;
    float ny;
    float nz;
    float u;
    float v;
    dword color;
    dword color2;
};

struct DAMAGE_SET
{
    dword m_vertex0;
    dword m_vertex1;
    dword m_vertex2;
    long m_texture;
};

struct DAMAGE_STAIN
{
    float m_elapsed;
    float m_duration;
    float m_invDuration;
    dword m_state;
    dword m_group;
};

struct DAMAGE_RENDER_INFO
{
    dword m_type;
    TSET_VERTEX *m_vertices;
    DAMAGE_SET *m_sets;
    int m_vertexCount;
    int m_stainCount;
    dword unk_14;
    dword unk_18;
};

struct DAMAGE_SEGMENT
{
    dword unk_00;
    dword m_modelId;
    dword m_vertexCount;
    int m_triangleCount;
};

struct DAMAGE_RAMP
{
    dword unk_00;
    byte *m_table;
};

struct DAMAGE_QUERY
{
    dword m_size;
    dword unk_04[24];
    dword m_result;
    dword unk_68[5];
};

struct DAMAGE_GEOMETRY;

struct DAMAGE_GEOMETRY_VTABLE
{
    void *unk_00[22];
    void(__stdcall *m_query)(DAMAGE_GEOMETRY *self, DAMAGE_QUERY *query);
};

struct DAMAGE_GEOMETRY
{
    DAMAGE_GEOMETRY_VTABLE *m_vtable;
};

struct DAMAGE_MODEL_OBJECT
{
    byte pad_000[0x118];
    DAMAGE_GEOMETRY *m_geometry;
};

struct DAMAGE_VIEW
{
    byte pad_000[0x18];
    float m_screenX;
    byte pad_01C[0x04];
    float m_screenY;
};

class DAMAGE : public GAME_ENTITY
{
public:
    virtual BOOL Init(void *_API);
    virtual long Execute(dword DeltaTime);
    virtual long Realize(dword DeltaTime, long vp_ind);
    virtual long ProcessMessage(BYTE *pData);

    void SetStain(long geoID, long sobj, long trg, float x, float y, float z);
    void FreeStain(UINT i);
    int FindFreeStain();
    void RestoreStain(long geoID, dword state);
    void MoveByNormal(UINT iTrg);
    void CopyVertex(TSET_VERTEX &vd, Vertex3DF &vs);

    static dword __fastcall CodeDamageState(int trg, float tx, float ty);
    static bool __fastcall DecodeDamageState(dword data, int &trg, float &tx, float &ty);

    VAPI *m_api;
    SERVICE *m_service;
    SOUND_API *m_soundService;
    GAME_ENTITY *m_entity;
    DAMAGE_RENDER_INFO m_render;
    TSET_VERTEX m_vertices[48];
    DAMAGE_SET m_sets[16];
    byte *m_colorRamp;
    DAMAGE_STAIN m_stains[16];
};

extern const char g_funcInit[];
extern const char g_funcProcess[];
extern const char g_funcExecute[];
extern const char g_funcRealize[];
extern const char g_funcCode[];
extern const char g_funcDecode[];
extern const char g_funcSetStain[];

extern const char g_funcFreeStain[];
extern const char g_funcFindFree[];
extern const char g_funcRestore[];
extern const char g_funcMoveByNormal[];
extern const char g_funcCopyVertex[];
#endif
