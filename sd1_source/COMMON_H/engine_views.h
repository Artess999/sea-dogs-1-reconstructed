#ifndef _ENGINE_VIEWS_H_
#define _ENGINE_VIEWS_H_

#include <windows.h>
#include "d_types.h"
#include "entity.h"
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

// Full SEA entity view (15 slots), matching sea.dll SEA : SEA_BASE.
// Slots 0..8 are Entity, 9 SetValue, 10 SetAllValues, 11 WaveHeight,
// 12 SetSaved, 13 f9, 14 GetSaved.  Fields cover the +0x10 mesh pointer read
// by WaterTrail; the SEA_BASE fields at +0x04..+0x0F are opaque here.
class SEA_API : public Entity
{
public:
    virtual dword SetValue(dword index, float value);  // slot 9  +0x24
    virtual dword SetAllValues(float value0, float value1, float value2, float value3, float value4,
                               float value5);                      // slot 10 +0x28
    virtual float WaveHeight(float x, float z);                    // slot 11 +0x2C
    virtual dword SetSaved(dword value);                           // slot 12 +0x30
    virtual void f9(dword a, dword b, dword c, dword d, dword e);  // slot 13 +0x34
    virtual dword GetSaved();                                      // slot 14 +0x38

    byte pad_04[0x0C];  // +0x04 .. +0x0F
    void *m_mesh;       // +0x10 active mesh descriptor pointer
};

// Engine coordinator object returned by VAPI::v40(coordinatorHandle).
// Full 18-slot COORDINATOR view matching coordinator.dll COORDINATOR : Entity:
// slots 0..8 are Entity, 9 GetValue, 10 SetValue, 11 GetFloat, 12 SetFloat,
// 13 GetInt, 14 SetInt, 15 GetVec3, 16 SetVec3, 17 GetData.
// GetInt returns dword to match COORDINATOR::GetInt and BALLISTIC_COORD's
// unsigned shifts.  GetVec3/SetVec3 use VEC3 to keep the current module
// callers compiling; the coordinator owner header uses the layout-identical
// VEC3_UNION.
class COORDINATOR_API : public Entity
{
public:
    virtual dword GetValue(dword type, int index, dword *out);  // slot 9  +0x24
    virtual dword SetValue(dword type, int index, dword *in);   // slot 10 +0x28
    virtual float GetFloat(int index);                          // slot 11 +0x2C
    virtual dword SetFloat(int index, float value);             // slot 12 +0x30
    virtual dword GetInt(int index);                            // slot 13 +0x34
    virtual dword SetInt(int index, dword value);               // slot 14 +0x38
    virtual dword GetVec3(int index, VEC3 *out);                // slot 15 +0x3C
    virtual dword SetVec3(int index, const VEC3 *in);           // slot 16 +0x40
    virtual dword *GetData();                                   // slot 17 +0x44
};

// Render node returned by the context-2 service of CANNON/FORT_CANNON.
struct RENDER_NODE
{
    byte unk_00[0x08];
    dword kind;
    VEC3 pos;
    byte unk_18[0x0C];
    VEC3 color;
    float m_scale;
    float m_exponent;
};

// Render node variant using the union VEC3 layout.
struct RENDER_NODE_UNION
{
    char pad0[0x08];
    dword m_kind;
    VEC3_UNION pos;
    char pad1[0x0C];
    VEC3_UNION colour;
    float m_scale;
    float m_exponent;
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
    long left;
    long top;
    long right;
    long bottom;
    dword pad2[9];
};

// Key table returned by the dispatch event 3028.
class KEY_TABLE
{
public:
    dword Find(dword a, dword b);

    byte pad_000[0x104];

    struct KEY_ENTRY
    {
        dword m_type;
        dword unk_04;
        dword unk_08;
        dword code1;
        dword code2;
    } m_entries[96];
};

// Temporary compatibility alias for modules that still use the short
// coordinator view (GetFloat is slot 11 in both layouts).
typedef COORDINATOR_API COORDINATOR_VIEW;

#endif
