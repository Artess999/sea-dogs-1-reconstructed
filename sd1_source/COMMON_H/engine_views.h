#ifndef _ENGINE_VIEWS_H_
#define _ENGINE_VIEWS_H_

#include "d_types.h"
#include "vec3.h"

// Engine sea object returned by VAPI::v40(seaHandle): height lookup view.
class SEA_HEIGHT_API
{
public:
    virtual void s00();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s10();
    virtual float GetHeight(float x, float z);
};

// Sea view used by the sun/cinema-sun modules: slot 12 sets a surface handle.
class SEA_SURFACE_API
{
public:
    virtual void s00();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s10();
    virtual void s11();
    virtual dword s12(dword handle);
};

// Engine coordinator object returned by VAPI::v40(coordinatorHandle).
class COORDINATOR_API
{
public:
    virtual void c00();
    virtual void c01();
    virtual void c02();
    virtual void c03();
    virtual void c04();
    virtual void c05();
    virtual void c06();
    virtual void c07();
    virtual void c08();
    virtual void c09();
    virtual void c10();
    virtual float GetFloat(int index);
    virtual dword SetFloat(int index, float value);
    virtual int GetInt(int index);
    virtual dword SetInt(int index, dword value);
    virtual dword GetVec3(int index, VEC3 * out);
    virtual dword SetVec3(int index, const VEC3 * in);
};

// Render node returned by the context-2 service of CANNON/FORT_CANNON.
struct RENDER_NODE
{
    byte  unk_00[0x08];
    dword kind;
    VEC3  pos;
    byte  unk_18[0x0C];
    VEC3  color;
    float m_30;
    float m_34;
};

// Render node variant using the union VEC3 layout.
struct RENDER_NODE_UNION
{
    char       pad0[0x08];
    dword      m_kind;
    VEC3_UNION pos;
    char       pad1[0x0C];
    VEC3_UNION colour;
    float      m_30;
    float      m_34;
};

// View/camera state descriptor shared by MODULE_LOADER and SEA_SECTOR.
struct VIEW_STATE
{
    dword mode;
    dword pad0;
    dword handle;
    dword flag;
    float scale;
    dword pad1[7];
    long  left;
    long  top;
    long  right;
    long  bottom;
    dword pad2[9];
};

// Key table returned by the dispatch event 3028.
class KEY_TABLE
{
public:
    dword Find(dword a, dword b);

    byte  pad_000[0x104];
    struct KEY_ENTRY
    {
        dword unk_00;
        dword unk_04;
        dword unk_08;
        dword key;
        dword desc;
    } m_entries[96];
};

// Short coordinator view exposing only GetFloat.
class COORDINATOR_VIEW
{
public:
    virtual void c00();
    virtual void c01();
    virtual void c02();
    virtual void c03();
    virtual void c04();
    virtual void c05();
    virtual void c06();
    virtual void c07();
    virtual void c08();
    virtual void c09();
    virtual void c10();
    virtual float GetFloat(int index);
};

#endif
