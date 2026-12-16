#ifndef _CAM_TWN_H_
#define _CAM_TWN_H_

#include <math.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "log.h"

struct CAM_TWN_ENTITY;
class CAM_TWN_CONTROLS;

// The engine interface as this module reaches it. Only the slots the module
// calls have real signatures; the rest keep the vtable spacing. Slot 33
// (0x84) takes a float and an out pointer; v46 is the cdecl variadic event
// entry (member varargs pass this on the stack).
class CAM_TWN_API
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
    virtual dword v12();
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
    virtual void v33(float a, void * out);
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual dword v40(dword argument);
    virtual void v41();
    virtual dword v42(char * name, char * a);
    virtual dword v43();
    virtual void v44();
    virtual void v45();
    virtual void *v46(dword cmd, dword a, dword b, char * fmt, ...);
    virtual dword v47();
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
    virtual void v62(dword a, dword b, dword c);
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77(dword a, void * b);
    virtual void v78(void * a);
};

// The game's three-float vector. Normalization is the inline operator! built
// on operator/ (the reference inlines both, including their return temporaries).
struct CVECTOR
{
    union
    {
        struct { float x, y, z; };
        float v[3];
    };
    CVECTOR() {}
    CVECTOR(float a) { x = a; y = a; z = a; }
    CVECTOR(float _x, float _y, float _z)
    {
        x = _x;
        y = _y;
        z = _z;
    }
    friend inline CVECTOR operator / (const CVECTOR & v, float f)
    {
        return CVECTOR(v.x / f, v.y / f, v.z / f);
    }
    friend inline CVECTOR operator ! (const CVECTOR & v)
    {
        float len = (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
        return v / len;
    }
};

// The context-3 service object reached through VAPI v59(v50(3)).
class CAM_TWN_VIEW
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05(CVECTOR pos, CVECTOR angles);
};

// An engine entity looked up through VAPI v40; the camera reads its position
// at +0x140..+0x148 and its facing angle at +0x150.
struct CAM_TWN_ENTITY
{
    byte  unk_000[0x140];   // +0x000 .. +0x13F
    float x;                // +0x140
    float y;                // +0x144
    float z;                // +0x148
    float unk_14C;          // +0x14C
    float angle;            // +0x150
    float unk_154;          // +0x154
};

// A record of the control table returned by the 0xBD4 event.
struct CAM_TWN_CONTROL_ENTRY
{
    dword unk_00;             // +0x00
    byte  pad_04[0x08];     // +0x04 .. +0x0B
    dword unk_0C;             // +0x0C
    dword unk_10;             // +0x10
};

class CAM_TWN_CONTROLS
{
public:
    int Find(int type, int code);

    byte pad_000[0x104];                    // +0x000 .. +0x103
    CAM_TWN_CONTROL_ENTRY m_entries[0x60];  // +0x104 ..
};

class CAM_TWN_BASE : public Entity
{
public:
    CAM_TWN_BASE();

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword SetValue(dword index, float value);
    virtual dword Set6(float v0, float v1, float v2, float v3, float v4,
                       float v5);

    dword m_id;                 // +0x004
    dword m_08;                 // +0x008
    dword m_flags;              // +0x00C
    long  m_handle;             // +0x010
    dword m_14;                 // +0x014
    dword m_18;                 // +0x018
    byte  pad_01C[0x0C];        // +0x01C .. +0x027
    dword m_28;                 // +0x028
    byte  pad_02C[0x08];        // +0x02C .. +0x033
    dword m_34;                 // +0x034
    byte  pad_038[0x08];        // +0x038 .. +0x03F
    dword m_40;                 // +0x040
    byte  pad_044[0x0C];        // +0x044 .. +0x04F
    void *m_50;                 // +0x050
    byte  pad_054[0x30];        // +0x054 .. +0x083
    float m_matrix[16];         // +0x084 .. +0x0C3
    byte  pad_0C4[0x40];        // +0x0C4 .. +0x103
    dword unk_104[3];             // +0x104 .. +0x10F
    byte  pad_110[0x30];        // +0x110 .. +0x13F
    float m_value[6];           // +0x140 .. +0x157
};

class CAM_TWN : public CAM_TWN_BASE
{
public:
    virtual ~CAM_TWN()
    {
        unk_3E4 = 0;
        ((CAM_TWN_API *)m_api)->v62(0, m_id, 0);
    }

    virtual dword Init(void * _API);
    virtual dword Realize(dword time);
    virtual dword f5(dword Msg, dword wParam, dword lParam);
    virtual dword ProcessMessage(MESSAGE * pData);

    int   CheckZombi();
    void  xyztoaxay(float x, float y, float z, float x1, float y1, float z1,
                    float * ax, float * ay);
    float chaek_free_pos(int id1, int id2);

    byte  pad_158[0x1F4 - 0x158];   // +0x158 .. +0x1F3
    CAM_TWN_API *m_api;             // +0x1F4
    byte  pad_1F8[0x2B8 - 0x1F8];   // +0x1F8 .. +0x2B7
    dword unk_2B8;                    // +0x2B8
    byte  pad_2BC[0x2CC - 0x2BC];   // +0x2BC .. +0x2CB
    dword unk_2CC;                    // +0x2CC
    dword unk_2D0;                    // +0x2D0
    byte  pad_2D4[0x2DC - 0x2D4];   // +0x2D4 .. +0x2DB
    dword unk_2DC;                    // +0x2DC
    byte  pad_2E0[0x330 - 0x2E0];   // +0x2E0 .. +0x32F
    float unk_330;                    // +0x330
    dword unk_334;                    // +0x334
    dword unk_338;                    // +0x338
    dword unk_33C;                    // +0x33C
    dword unk_340;                    // +0x340
    dword unk_344;                    // +0x344
    dword unk_348;                    // +0x348
    dword unk_34C;                    // +0x34C
    dword unk_350;                    // +0x350
    dword unk_354;                    // +0x354
    dword unk_358;                    // +0x358
    dword unk_35C;                    // +0x35C
    dword unk_360;                    // +0x360
    dword unk_364;                    // +0x364
    float unk_368;                    // +0x368
    float unk_36C;                    // +0x36C
    float unk_370;                    // +0x370
    dword unk_374;                    // +0x374
    float unk_378;                    // +0x378
    dword unk_37C;                    // +0x37C
    SERVICE *m_service2;                 // +0x380
    dword unk_384;                    // +0x384
    dword unk_388;                    // +0x388
    byte  pad_38C[0x3A0 - 0x38C];   // +0x38C .. +0x39F
    float unk_3A0;                    // +0x3A0
    float unk_3A4;                    // +0x3A4
    float unk_3A8;                    // +0x3A8
    dword unk_3AC;                    // +0x3AC
    byte  pad_3B0[0x3B8 - 0x3B0];   // +0x3B0 .. +0x3B7
    CAM_TWN_ENTITY *m_man;          // +0x3B8
    CAM_TWN_ENTITY *unk_3BC;          // +0x3BC
    float unk_3C0;                    // +0x3C0
    float unk_3C4;                    // +0x3C4
    float unk_3C8;                    // +0x3C8
    byte  pad_3CC[0x3D0 - 0x3CC];   // +0x3CC .. +0x3CF
    float unk_3D0;                    // +0x3D0
    byte  pad_3D4[0x3DC - 0x3D4];   // +0x3D4 .. +0x3DB
    dword unk_3DC;                    // +0x3DC
    dword unk_3E0;                    // +0x3E0
    byte  unk_3E4;                    // +0x3E4
    byte  pad_3E5[0x02];            // +0x3E5 .. +0x3E6
    byte  unk_3E7;                    // +0x3E7
    float unk_3E8;                    // +0x3E8
    float unk_3EC;                    // +0x3EC
    dword unk_3F0;                    // +0x3F0
    CAM_TWN_VIEW *m_view;            // +0x3F4
    dword unk_3F8;                    // +0x3F8
    dword unk_3FC;                    // +0x3FC
    dword unk_400;                    // +0x400
    dword unk_404;                    // +0x404
    dword unk_408;                    // +0x408
    dword unk_40C;                    // +0x40C
    float unk_410;                    // +0x410
    float unk_414;                    // +0x414
    float unk_418;                    // +0x418
    float unk_41C;                    // +0x41C
    float unk_420;                    // +0x420
    dword unk_424;                    // +0x424
    byte  pad_428[0x4F0 - 0x428];   // +0x428 .. +0x4EF
    dword unk_4F0;                    // +0x4F0
    byte  pad_4F4[0x04];            // +0x4F4 .. +0x4F7
    float unk_4F8;                    // +0x4F8
    dword unk_4FC;                    // +0x4FC
    dword unk_500;                    // +0x500
    dword unk_504;                    // +0x504
    byte  pad_508[0x08];            // +0x508 .. +0x50F
};

extern void *g_log;
extern CAM_TWN_CONTROLS *g_controls;

#endif
