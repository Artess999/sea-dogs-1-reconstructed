#ifndef _VIDEOCAMERA_H_
#define _VIDEOCAMERA_H_

#include <windows.h>
#include <vfw.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"

struct VIDEO_VEC3
{
    float x;
    float y;
    float z;

    VIDEO_VEC3()
    {
    }

    VIDEO_VEC3(float _x, float _y, float _z)
    {
        x = _x;
        y = _y;
        z = _z;
    }
};

// The 0x64-byte view descriptor passed to VAPI::v71.
struct VIDEO_VIEW_DESC
{
    dword mode;             // +0x00
    dword pad04;            // +0x04
    dword handle;           // +0x08
    dword flag;             // +0x0C
    float scale;            // +0x10
    char  pad14[0x1C];      // +0x14 .. +0x2F
    long  left;             // +0x30
    long  top;              // +0x34
    long  right;            // +0x38
    long  bottom;           // +0x3C
    char  pad40[0x1C];      // +0x40 .. +0x5B
    byte  flag5C;           // +0x5C
    char  pad5D[7];         // +0x5D .. +0x63
};

// Video mode description returned by VIDEO_SERVICE::s08(-1).
struct VIDEO_MODE
{
    dword pad00[2];         // +0x00 .. +0x07
    dword height;           // +0x08
    dword width;            // +0x0C
    dword pitch;            // +0x10
    char  pad14[0x40];      // +0x14 .. +0x53
    dword bpp;              // +0x54
    dword pad58;            // +0x58
    dword flag5C;           // +0x5C
};

// An engine object returned by VIDEO_API::v40.
struct VIDEO_OWNER
{
    char  pad00[0x1C4];     // +0x000 .. +0x1C3
    dword state;            // +0x1C4
};

struct VIDEO_ENTITY
{
    void **vptr;            // +0x00
    char  pad04[4];         // +0x04
    dword id;               // +0x08
    char  pad0C[4];         // +0x0C
    dword handle;           // +0x10
    char  pad14[0x3C];      // +0x14 .. +0x4F
    VIDEO_OWNER * owner;    // +0x50
    char  pad54[0x30];      // +0x54 .. +0x83
    float matrix[16];       // +0x84 .. +0xC3
    char  padC4[0x70];      // +0xC4 .. +0x133
    float radius;           // +0x134
    char  pad138[8];        // +0x138 .. +0x13F
    float pos[3];           // +0x140 .. +0x14B
    float pitch;            // +0x14C
    float yaw;              // +0x150
    float roll;             // +0x154
};

// The camera view object returned by VIDEO_API::v75.
struct VIDEO_VIEW
{
    char  pad00[0x18];      // +0x00 .. +0x17
    float x;                // +0x18
    float y;                // +0x1C
    float z;                // +0x20
    float pitch;            // +0x24
    float yaw;              // +0x28
    float roll;             // +0x2C
};

// The sea object reached through VIDEO_API::v40; slot 0x2C is GetHeight.
class VIDEO_SEA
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

// The mesh descriptor returned by VIDEO_SERVICE::s21.
struct VIDEO_MESH_INFO
{
    char pad00[0x0C];       // +0x00 .. +0x0B
    int  count;             // +0x0C
};

// The engine interface as this module reaches it. Only the slots the module
// calls carry real signatures; the rest keep the vtable spacing.
class VIDEO_API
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
    virtual void v31();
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
    virtual void v71(dword a, void * desc);
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void *v75(dword a);
    virtual void v76();
    virtual void v77(dword a, void * b);
    virtual dword v78(void * point);
};

// The engine service interface reached through VIDEO_API::v59(v50(kind)).
class VIDEO_SERVICE
{
public:
    virtual void s00();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05(VIDEO_VEC3 pos, VIDEO_VEC3 dir);
    virtual void s06();
    virtual void s07();
    virtual void *s08(dword id);
    virtual void s09(dword id, void * pixels);
    virtual void s10();
    virtual void *s11(dword id);
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15(float value);
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual long s20(dword handle);
    virtual void *s21(void * a, void * b, dword c, dword d);
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37(dword id);
};

// The GDI text overlay helper at object +0x274 (0xAC bytes).
class VIDEO_HUD
{
public:
    VIDEO_HUD();
    virtual ~VIDEO_HUD();

    void Tick(int delta);
    void InitFont(unsigned int width, unsigned int height);

    HFONT m_font;           // +0x04
    dword m_time;           // +0x08
    dword m_0C;             // +0x0C
    dword m_10;             // +0x10
    dword m_14;             // +0x14
    dword m_18;             // +0x18
    dword m_1C;             // +0x1C
    dword m_20;             // +0x20
    dword m_24;             // +0x24
    dword m_28;             // +0x28
    char  m_buf1[0x40];     // +0x2C .. +0x6B
    char  m_buf2[0x40];     // +0x6C .. +0xAB
};

// The AVI writer at object +0x1F4 (0x7C bytes).
class VIDEO_AVI
{
public:
    VIDEO_AVI();
    virtual ~VIDEO_AVI();

    byte Open(char * filename, unsigned int width, unsigned int height,
              byte compress);
    void Close();
    void Frame(unsigned int * pixels, int pitch, int format);
    byte WriteFrame();

    byte m_compress;            // +0x04
    char pad05[3];
    AVICOMPRESSOPTIONS m_opts;  // +0x08 .. +0x33
    byte m_open;                // +0x34
    char pad35[3];
    PAVIFILE m_file;            // +0x38
    PAVISTREAM m_stream;        // +0x3C
    PAVISTREAM m_compressed;    // +0x40
    BITMAPINFOHEADER m_bih;     // +0x44 .. +0x6B
    dword m_frame;              // +0x6C
    HGLOBAL m_hMem;             // +0x70
    void * m_buffer;            // +0x74
    int m_stride;               // +0x78
};

// The shared entity base (same layout as the other modules' base class).
class VIDEO_BASE : public Entity
{
public:
    VIDEO_BASE();

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword SetValue(dword index, float value);
    virtual dword Set6(dword a, dword b, dword c, dword d, dword e, dword f);

    dword m_04;             // +0x004
    dword m_08;             // +0x008
    dword m_flags;          // +0x00C
    long  m_10;             // +0x010
    dword m_14;             // +0x014
    dword m_18;             // +0x018
    char  pad1C[4];         // +0x01C .. +0x01F
    long  m_20;             // +0x020
    char  pad24[0x1C];      // +0x024 .. +0x03F
    dword m_40;             // +0x040
    char  pad44[0x40];      // +0x044 .. +0x083
    float m_matrix[16];     // +0x084 .. +0x0C3
    char  padC4[0x40];      // +0x0C4 .. +0x103
    float m_104[3];         // +0x104 .. +0x10F
    char  pad110[0x30];     // +0x110 .. +0x13F
    union
    {
        float f[6];
        dword u[6];
        struct
        {
            float pos[3];   // +0x140 .. +0x14B
            float pitch;    // +0x14C
            float yaw;      // +0x150
            float roll;     // +0x154
        };
    } m_values;             // +0x140 .. +0x157
};

class VideoCamera : public VIDEO_BASE
{
public:
    virtual ~VideoCamera();
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f5(dword msg, dword wparam, dword lparam);
    virtual dword ProcessMessage(MESSAGE * message);

    VIDEO_VEC3 MoveTo(VIDEO_VEC3 from, VIDEO_VEC3 to);
    float Collide(dword handle, float ** outVerts, dword ** outIdx,
                  float * point);

    float m_158;            // +0x158
    long  m_15C;            // +0x15C
    long  m_160;            // +0x160
    long  m_164;            // +0x164
    float m_168;            // +0x168
    long  m_targetIds[16];  // +0x16C .. +0x1AB
    byte  m_1AC;            // +0x1AC
    byte  m_1AD;            // +0x1AD
    char  pad1AE[2];        // +0x1AE .. +0x1AF
    float m_1B0;            // +0x1B0
    VIDEO_VEC3 m_1B4;       // +0x1B4 .. +0x1BF
    VIDEO_VEC3 m_1C0;       // +0x1C0 .. +0x1CB
    long  m_1CC;            // +0x1CC
    float m_1D0;            // +0x1D0
    float m_1D4;            // +0x1D4
    byte  m_1D8;            // +0x1D8
    byte  m_1D9;            // +0x1D9
    char  pad1DA[2];        // +0x1DA .. +0x1DB
    dword m_1DC;            // +0x1DC
    byte  m_1E0;            // +0x1E0
    char  pad1E1[3];        // +0x1E1 .. +0x1E3
    dword m_1E4;            // +0x1E4
    dword m_1E8;            // +0x1E8
    dword m_1EC;            // +0x1EC
    long  m_1F0;            // +0x1F0
    VIDEO_AVI m_writer;     // +0x1F4 .. +0x26F
    byte  m_270;            // +0x270
    char  pad271[3];        // +0x271 .. +0x273
    VIDEO_HUD m_hud;        // +0x274 .. +0x31F
    char  m_filename[0x100];// +0x320 .. +0x41F
    VIDEO_API * m_api;      // +0x420
    VIDEO_SERVICE * m_service1; // +0x424
    VIDEO_SERVICE * m_service;  // +0x428
    VIDEO_SERVICE * m_service3; // +0x42C
};

#endif
