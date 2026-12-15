#ifndef _FORT_H_
#define _FORT_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"

struct FORT_EVENT_DATA;
struct FORT_HANDLE_OBJECT;
struct FORT_TARGET_GROUP;
struct FORT_POINT;
class FORT_SERVICE;

// The engine interface as FORT reaches it. Slot N sits at vtable offset N*4
// (the virtual destructor occupies slot 0); only the entries the module calls
// carry a real signature, the rest keep the table spacing.
class FORT_API
{
public:
    virtual ~FORT_API();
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
    virtual void v33();
    virtual void v34();
    virtual dword v35(char * name, dword a, dword b);
    virtual void v36();
    virtual dword v37(dword id);
    virtual void v38();
    virtual void v39();
    virtual FORT_HANDLE_OBJECT * v40(dword argument);
    virtual void v41();
    virtual dword v42(char * name, char * arg);
    virtual void v43();
    virtual void v44();
    virtual void v45(dword cmd, dword a, dword b, char * fmt, ...);
    virtual FORT_EVENT_DATA * v46(dword cmd, dword a, dword b, char * fmt,
                                   ...);
    virtual dword v47(dword cmd, dword a, dword b, char * fmt, ...);
    virtual void v48();
    virtual void v49();
    virtual void * v50(dword kind);
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual FORT_SERVICE * v59(void * source);
    virtual FORT_API * v60(dword argument);
};

// The log object the catch blocks write their function names to.
class FORT_LOG
{
public:
    virtual void v00();
    virtual void v01(void * text);
};

// The object returned by the 0xBC5 event: the three dwords at +0xF0..+0xF8
// feed the target key.
struct FORT_EVENT_DATA
{
    byte  unk_00[0xF0];     // +0x000 .. +0x0EF
    dword unk_F0;           // +0x0F0
    dword unk_F4;           // +0x0F4
    dword unk_F8;           // +0x0F8
};

// The object returned by v40(handle); +0x20 holds the owning entity id.
struct FORT_HANDLE_OBJECT
{
    byte  unk_00[0x20];     // +0x00 .. +0x1F
    dword m_owner;          // +0x20
};

// The service interface as FORT reaches it (slots 0x04, 0x50, 0x54, 0x68).
class FORT_SERVICE
{
public:
    virtual ~FORT_SERVICE();
    virtual dword v01(char * name, float * position, dword a);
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
    virtual long v20(dword handle);
    virtual FORT_TARGET_GROUP * v21(FORT_POINT ** points, void ** other,
                                    dword handle, dword group);
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26(dword id);
};

struct FORT_SYSTEMDATA
{
    char  pad0[0x4F8];      // +0x000 .. +0x4F7
    char  name[0x20];       // +0x4F8 .. +0x517
    dword d_518;            // +0x518
    dword d_51C;            // +0x51C
    float f_520;            // +0x520
    char  pad1[0x29C];      // +0x524 .. +0x7BF
    dword d_7C0;            // +0x7C0
    char  pad2[0x38];       // +0x7C4 .. +0x7FB
    dword targets[16];      // +0x7FC .. +0x83B
};

struct FORT_HIT
{
    int group;              // +0x00
    int point;              // +0x04
};

struct FORT_RECORD
{
    int id;                 // +0x00 (object +0x16C)
    dword key;              // +0x04
    int count;              // +0x08
    FORT_HIT hits[128];     // +0x0C .. +0x40B
};

// One entry of a group's point array (0x28 bytes stride).
struct FORT_POINT
{
    float x;                // +0x00
    float y;                // +0x04
    float z;                // +0x08
    byte  unk_0C[0x08];     // +0x0C .. +0x13
    dword unk_14;           // +0x14
    dword unk_18;           // +0x18
    byte  unk_1C[0x0C];     // +0x1C .. +0x27
};

// The group object returned by v21; its point count is at +0x08.
struct FORT_TARGET_GROUP
{
    byte unk_00[0x08];      // +0x00 .. +0x07
    int  count;             // +0x08
};

// Message layout for type 0x19 (payload starts right after the 16-byte head).
struct FORT_MESSAGE_19
{
    MESSAGE_HEAD head;      // +0x00
    dword m_10;             // +0x10
    float m_14;             // +0x14
    float m_18;             // +0x18
    float m_1C;             // +0x1C
    dword m_20;             // +0x20
    float m_24;             // +0x24
    float m_28;             // +0x28
    dword m_2C;             // +0x2C
    dword m_30;             // +0x30
    dword m_34;             // +0x34
    dword m_38;             // +0x38
    dword m_3C;             // +0x3C
    float m_40;             // +0x40
};

// Message layout for type 0xF0AA.
struct FORT_MESSAGE_AA
{
    MESSAGE_HEAD head;      // +0x00
    float m_10;             // +0x10
    float m_14;             // +0x14
    float m_18;             // +0x18
    float m_1C;             // +0x1C
    float m_20;             // +0x20
};

class FORT_BASE : public Entity
{
public:
    FORT_BASE();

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
    char  pad0[0x0C];           // +0x01C .. +0x027
    dword m_28;                 // +0x028
    char  pad1[0x08];           // +0x02C .. +0x033
    dword m_34;                 // +0x034
    char  pad2[0x08];           // +0x038 .. +0x03F
    dword m_40;                 // +0x040
    char  pad3[0x0C];           // +0x044 .. +0x04F
    FORT_SYSTEMDATA *m_50;      // +0x050
    char  pad4[0x30];           // +0x054 .. +0x083
    float m_matrix[16];         // +0x084 .. +0x0C3
    char  pad5[0x40];           // +0x0C4 .. +0x103
    dword m_104[3];             // +0x104 .. +0x10F
    char  pad6[0x30];           // +0x110 .. +0x13F
    float m_value[6];           // +0x140 .. +0x157
};

class FORT : public FORT_BASE
{
public:
    virtual ~FORT()
    {
        if (m_164 != -1)
            m_api->v37((dword)m_164);
        if (m_168 != -1)
            m_api->v37((dword)m_168);
    }

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);

    void  FindTarget(float v0, float v1, float v2, float v3, float v4);
    char  UpdateTarget(dword value, int index);
    void  CollectTargets(int index, float x, float y, float z);
    void  ReleaseTargets(int index);

    FORT_API *m_api;            // +0x158
    FORT_SERVICE *m_service2;   // +0x15C
    FORT_SERVICE *m_service3;   // +0x160
    long  m_164;                // +0x164
    long  m_168;                // +0x168
    FORT_RECORD m_records[16];  // +0x16C .. +0x422B
};

#endif
