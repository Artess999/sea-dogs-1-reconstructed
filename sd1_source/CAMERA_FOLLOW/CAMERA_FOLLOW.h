#ifndef _CAMERA_FOLLOW_H_
#define _CAMERA_FOLLOW_H_

#include <math.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "log.h"

struct CAMERA_VERTEX;
class CAMERA_FOLLOW_VIEW_API;
class CAMERA_FOLLOW_SERVICE;
class CAMERA_FOLLOW_COORDINATOR;
class CAMERA_FOLLOW_CONTROLS;

// The game's three-float vector.
struct CVECTOR
{
    union
    {
        struct { float x, y, z; };
        float v[3];
    };

    CVECTOR() {}
    CVECTOR(float a)
    {
        x = a; y = a; z = a;
    }
    CVECTOR(double a)
    {
        x = (float)a; y = (float)a; z = (float)a;
    }
    CVECTOR(float _x, float _y, float _z)
    {
        x = _x; y = _y; z = _z;
    }
    CVECTOR(double _x, double _y, double _z)
    {
        x = (float)_x; y = (float)_y; z = (float)_z;
    }

    inline CVECTOR& operator += (const CVECTOR & v)
    {
        x += v.x; y += v.y; z += v.z;
        return *this;
    }
    inline CVECTOR& operator -= (const CVECTOR & v)
    {
        x -= v.x; y -= v.y; z -= v.z;
        return *this;
    }
    inline CVECTOR& operator *= (const CVECTOR & v)
    {
        x *= v.x; y *= v.y; z *= v.z;
        return *this;
    }
    inline CVECTOR& operator /= (const CVECTOR & v)
    {
        x /= v.x; y /= v.y; z /= v.z;
        return *this;
    }
    friend inline float operator ~ (const CVECTOR & v)
    {
        return v.x * v.x + v.y * v.y + v.z * v.z;
    }
    friend inline CVECTOR operator ! (const CVECTOR & v)
    {
        float len = (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
        return v / len;
    }
    friend inline CVECTOR operator + (const CVECTOR & v)
    {
        return v;
    }
    friend inline CVECTOR operator + (const CVECTOR & v1, const CVECTOR & v2)
    {
        return CVECTOR(v1.x + v2.x, v1.y + v2.y, v1.z + v2.z);
    }
    friend inline CVECTOR operator - (const CVECTOR & v)
    {
        return CVECTOR(-v.x, -v.y, -v.z);
    }
    friend inline CVECTOR operator - (const CVECTOR & v1, const CVECTOR & v2)
    {
        return CVECTOR(v1.x - v2.x, v1.y - v2.y, v1.z - v2.z);
    }
    friend inline CVECTOR operator * (const CVECTOR & v1, const CVECTOR & v2)
    {
        return CVECTOR(v1.x * v2.x, v1.y * v2.y, v1.z * v2.z);
    }
    friend inline CVECTOR operator * (const CVECTOR & v1, float f)
    {
        return CVECTOR(v1.x * f, v1.y * f, v1.z * f);
    }
    friend inline CVECTOR operator * (float f, const CVECTOR & v1)
    {
        return CVECTOR(v1.x * f, v1.y * f, v1.z * f);
    }
    friend inline CVECTOR operator / (const CVECTOR & v1, const CVECTOR & v2)
    {
        return CVECTOR(v1.x / v2.x, v1.y / v2.y, v1.z / v2.z);
    }
    friend inline CVECTOR operator / (const CVECTOR & v1, float f)
    {
        return CVECTOR(v1.x / f, v1.y / f, v1.z / f);
    }
    friend inline CVECTOR operator ^ (const CVECTOR & v1, const CVECTOR & v2)
    {
        CVECTOR r;
        r.x = v1.y * v2.z - v1.z * v2.y;
        r.y = v1.z * v2.x - v1.x * v2.z;
        r.z = v1.x * v2.y - v1.y * v2.x;
        return r;
    }
    friend inline float operator | (const CVECTOR & v1, const CVECTOR & v2)
    {
        return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
    }
};

// Rendering mesh vertex as the context-2 service returns it: 10 floats,
// only x/y/z are used here.
struct Vertex3DF
{
    CVECTOR pos;            // +0x00 .. +0x0B
    float unk_0C[7];        // +0x0C .. +0x27
};

// Triangle slot descriptor (three vertex indices).
struct Triangle3DF
{
    unsigned short v[3];
};

struct CAMERA_MESH_INFO
{
    byte unk_00[0x0C];      // +0x00 .. +0x0B
    int  count;             // +0x0C
};

// One 8-byte result from the context-2 geometry query: entity id and packed
// (triangle index | part << 16).
struct CAMERA_MESH_ENTRY
{
    dword id;               // +0x00
    dword info;             // +0x04
};

struct CAMERA_OWNER
{
    byte pad_000[0x1C4];    // +0x000 .. +0x1C3
    dword state;            // +0x1C4
};

// An engine entity returned by CAMERA_FOLLOW_API::v40.
struct CAMERA_ENTITY
{
    void **vptr;            // +0x00
    byte  pad_004[4];       // +0x04
    dword id;               // +0x08
    byte  pad_00C[4];       // +0x0C
    dword handle;           // +0x10
    byte  pad_014[0x3C];    // +0x14 .. +0x4F
    CAMERA_OWNER *owner;    // +0x50
    byte  pad_054[0x30];    // +0x54 .. +0x83
    float matrix[16];       // +0x84 .. +0xC3
    byte  pad_0C4[0x44];    // +0xC4 .. +0x107
    float unk_108;          // +0x108
    byte  pad_10C[0x28];    // +0x10C .. +0x133
    float radius;           // +0x134
    byte  pad_138[8];       // +0x138 .. +0x13F
    float pos[3];           // +0x140 .. +0x14B
    float pitch;            // +0x14C
    float yaw;              // +0x150
    float roll;             // +0x154
};

// The camera view object returned by CAMERA_FOLLOW_API::v75.
struct CAMERA_VIEW
{
    byte  pad_000[0x18];    // +0x00 .. +0x17
    float x;                // +0x18
    float y;                // +0x1C
    float z;                // +0x20
    float pitch;            // +0x24
    float yaw;              // +0x28
    float roll;             // +0x2C
};

struct CAMERA_GAMEINFO
{
    byte  pad_000[0xA8];    // +0x00 .. +0xA7
    dword flags;            // +0xA8
};

// The 0x64-byte view descriptor passed to CAMERA_FOLLOW_API::v71.
struct CAMERA_VIEW_DESC
{
    dword mode;             // +0x00
    dword pad04;            // +0x04
    dword handle;           // +0x08
    dword flag;             // +0x0C
    float scale;            // +0x10
    byte  pad14[0x50];      // +0x14 .. +0x63
};

// The sea object reached through v40("sea"); slot 0x2C is WaveXZ.
class CAMERA_FOLLOW_SEA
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

// The engine interface as this module reaches it. Slots follow the reference
// layout (v00 at offset 0). The event slot at +0xB8 is invoked through the
// cdecl dispatch macro from vapi.h, like the other v1 modules.
class CAMERA_FOLLOW_API
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void *v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual CAMERA_GAMEINFO *v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual dword v35(char * name, dword a, dword b);
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void *v40(dword id);
    virtual void v41();
    virtual dword v42(char * name, dword a);
    virtual dword v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void *v50(dword kind);
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void *v59(void * source);
    virtual void *v60(void * a);
    virtual void v61();
    virtual dword v62(dword a, dword b, dword c);
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71(dword a, CAMERA_VIEW_DESC * desc);
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual CAMERA_VIEW *v75(dword a);
    virtual void v76();
    virtual void v77(dword a, dword b);
    virtual dword v78(void * point);
};

// Context-2 service (trace / mesh geometry).
class CAMERA_FOLLOW_SERVICE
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
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15(float value);
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual long s20(dword handle);
    virtual CAMERA_MESH_INFO *s21(Vertex3DF ** verts, unsigned short ** idx,
                                  dword handle, dword part);
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual dword s25(dword handle, dword value);
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual CAMERA_MESH_ENTRY *s31(CVECTOR * pos, CVECTOR * dir0,
                                   CVECTOR * dir1, int * count, int maxCount,
                                   dword * ids);
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37(dword id);
};

// Context-3 view service.
class CAMERA_FOLLOW_VIEW_API
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05(CVECTOR pos, CVECTOR angles);
};

// Coordinator object returned by v40(v42("coordinator", 0)).
class CAMERA_FOLLOW_COORDINATOR
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual dword v13(dword id);
};

// One 0x14-byte control binding record.
struct CAMERA_CONTROL_ENTRY
{
    dword unk_00;           // +0x00
    byte  pad_04[8];        // +0x04 .. +0x0B
    dword unk_0C;           // +0x0C
    dword unk_10;           // +0x10
};

class CAMERA_FOLLOW_CONTROLS
{
public:
    int Find(int type, int code);

    byte pad_000[0x104];                    // +0x000 .. +0x103
    CAMERA_CONTROL_ENTRY m_entries[0x60];   // +0x104 ..
};

// Payload overlay for the message types this module handles. The payload
// starts at MESSAGE::reserved (+0x10) and can be read as dwords or floats.
struct CAMERA_FOLLOW_MESSAGE
{
    MESSAGE_HEAD head;      // +0x00
    union
    {
        dword d[6];         // +0x10 ..
        float f[6];         // +0x10 ..
    };
};

class CAMERA_FOLLOW_BASE : public Entity
{
public:
    CAMERA_FOLLOW_BASE();

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword SetValue(dword index, float value);
    virtual dword Set6(float v0, float v1, float v2, float v3, float v4,
                       float v5);

    dword m_04;                 // +0x004
    dword m_08;                 // +0x008
    dword m_flags;              // +0x00C
    long  m_handle;             // +0x010
    dword m_14;                 // +0x014
    dword m_18;                 // +0x018
    byte  pad_01C[4];           // +0x01C .. +0x01F
    long  m_20;                 // +0x020
    byte  pad_024[0x10];        // +0x024 .. +0x033
    dword m_34;                 // +0x034
    byte  pad_038[8];           // +0x038 .. +0x03F
    dword m_40;                 // +0x040
    byte  pad_044[0x0C];        // +0x044 .. +0x04F
    void *m_50;                 // +0x050
    byte  pad_054[0x30];        // +0x054 .. +0x083
    float m_matrix[16];         // +0x084 .. +0x0C3
    byte  pad_0C4[0x40];        // +0x0C4 .. +0x103
    float m_104[3];             // +0x104 .. +0x10F
    byte  pad_110[0x30];        // +0x110 .. +0x13F
    union
    {
        float f[6];
        dword u[6];
        struct
        {
            float pos[3];       // +0x140 .. +0x14B
            float pitch;        // +0x14C
            float yaw;          // +0x150
            float roll;         // +0x154
        };
    } m_values;                 // +0x140 .. +0x157
};

extern void *g_log;
extern char g_geometryError[];
extern const char g_funcMoveName[];
extern const char g_funcTraceName[];

class CAMERA_FOLLOW : public CAMERA_FOLLOW_BASE
{
public:
    virtual ~CAMERA_FOLLOW()
    {
        m_1F4->v62(0, m_04, 0);
    }

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f5(dword Msg, dword wParam, dword lParam);
    virtual dword ProcessMessage(MESSAGE * message);

    CVECTOR Move(CVECTOR prev_pos, CVECTOR pos);
    float trace(long geoid, Vertex3DF ** _vrt, Triangle3DF ** _trg,
                CVECTOR * pos);

    CAMERA_GAMEINFO *m_158;             // +0x158
    float m_15C;                        // +0x15C
    long  m_160;                        // +0x160
    long  m_164;                        // +0x164
    long  m_168;                        // +0x168
    float m_16C;                        // +0x16C
    dword m_targetIds[16];              // +0x170 .. +0x1AF
    byte  m_1B0;                        // +0x1B0
    byte  m_1B1;                        // +0x1B1
    byte  m_1B2;                        // +0x1B2
    byte  pad_1B3;                      // +0x1B3
    float m_1B4;                        // +0x1B4
    CVECTOR m_1B8;                      // +0x1B8 .. +0x1C3
    CVECTOR m_1C4;                      // +0x1C4 .. +0x1CF
    long  m_1D0;                        // +0x1D0
    float m_1D4;                        // +0x1D4
    float m_1D8;                        // +0x1D8
    byte  m_1DC;                        // +0x1DC
    byte  m_1DD;                        // +0x1DD
    byte  pad_1DE[2];                   // +0x1DE .. +0x1DF
    dword m_1E0;                        // +0x1E0
    byte  m_1E4;                        // +0x1E4
    byte  pad_1E5[3];                   // +0x1E5 .. +0x1E7
    float m_1E8;                        // +0x1E8
    float m_1EC;                        // +0x1EC
    CAMERA_FOLLOW_COORDINATOR *m_1F0;   // +0x1F0
    CAMERA_FOLLOW_API *m_1F4;           // +0x1F4
    CAMERA_FOLLOW_SERVICE *m_1F8;       // +0x1F8
    CAMERA_FOLLOW_VIEW_API *m_1FC;      // +0x1FC
    CAMERA_FOLLOW_CONTROLS *m_200;      // +0x200
};

#endif
