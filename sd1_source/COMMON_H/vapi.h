#ifndef _VAPI_H_
#define _VAPI_H_

#include "d_types.h"

// The engine interface's raw dispatch table. Unlike the thiscall methods of
// VAPI below, the entries at +0xB4/+0xB8/+0xBC are __cdecl functions that
// receive the interface pointer as their first stack argument.
typedef dword (__cdecl * VAPI_DISPATCH_CMD)(void * api, dword cmd, dword a,
                                            dword b, dword c);
typedef dword (__cdecl * VAPI_DISPATCH_EVENT)(void * api, dword cmd,
                                              dword target, dword id,
                                              char * fmt, ...);

struct VAPI_DISPATCH_TABLE
{
    void * unk_00[0xB4 / 4];          // +0x000 .. +0x0B3
    VAPI_DISPATCH_CMD cmd;            // +0x0B4
    VAPI_DISPATCH_EVENT event;        // +0x0B8
    VAPI_DISPATCH_EVENT eventRet;     // +0x0BC
};

struct VAPI_DISPATCH_OBJECT
{
    VAPI_DISPATCH_TABLE * table;      // +0x000
};

#define VAPI_CMD_OF(iface) \
    (((VAPI_DISPATCH_OBJECT *)(iface))->table->cmd)
#define VAPI_EVENT_OF(iface) \
    (((VAPI_DISPATCH_OBJECT *)(iface))->table->event)
#define VAPI_EVENT_RET_OF(iface) \
    (((VAPI_DISPATCH_OBJECT *)(iface))->table->eventRet)

// The v1 engine interface object. The slot order is the reference order;
// only the slots the module calls need a real signature. Slots 1..64:
//   0 = virtual destructor, so slot N is at vtable offset N*4.
class VAPI
{
public:
    virtual ~VAPI();
    virtual void v01(char * name, dword a);
    virtual void v02();
    virtual void v03(char * name, dword a);
    virtual void v04();
    virtual void v05();
    virtual dword v06(dword flag, void * value);
    virtual void v07();
    virtual dword v08(dword id);
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual dword v12();
    virtual dword v13(dword a);
    virtual void v14();
    virtual void v15();
    virtual dword v16(char * file, char * work);
    virtual dword v17(dword font, void * rect);
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual dword v21(dword font, void * rect, void * data, dword flag);
    virtual void v22();
    virtual dword v23(RECT_F rect, dword flag);
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual dword v27(dword a, dword b);
    virtual dword v28(dword a, dword * out);
    virtual dword v29(void * out);
    virtual void v30(dword a);
    virtual void *v31();
    virtual void v32(void * desc, dword flag);
    virtual void v33();
    virtual dword v34(char * name, dword a, dword b);
    virtual dword v35(char * name, dword a, dword b);
    virtual void v36();
    virtual dword v37(dword id);
    virtual void v38();
    virtual void v39();
    virtual dword v40(dword argument);
    virtual void v41();
    virtual dword v42(char * name, char * a);
    virtual dword v43();
    virtual void v44();
    virtual void v45(dword cmd, dword a, dword b, char * fmt, ...);
    virtual void *v46(dword cmd, dword a, dword b, char * fmt, ...);
    virtual dword v47(dword cmd, dword a, dword b, char * fmt, ...);
    virtual void v48();
    virtual void v49();
    virtual void *v50(dword kind);
    virtual void *v51(dword kind);
    virtual void v52(dword a);
    virtual void v53();
    virtual void v54(dword a);
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void *v59(void *source);
    virtual void *v60(void * a);
    virtual void v61();
    virtual dword v62(dword a, dword b, dword c);
    virtual void v63(dword a);
    virtual dword v64(dword a, void *b, dword c, dword d, dword e);
    virtual void v65(dword a);
    virtual void v66();
    virtual void v67();
    virtual dword v68(void * view);
    virtual void v69(dword a);
    virtual void v70();
    virtual void v71(dword a, void * desc);
    virtual void v72(dword a, dword b);
    virtual dword v73(dword a);
    virtual void v74();
    virtual dword v75(dword a);
    virtual void v76();
    virtual void v77(dword a, void *b);
    virtual void v78(void * rect);
    virtual void v79();
    virtual void v80();
    virtual void v81(dword a, dword b);
    virtual void v82();
    virtual void v83(dword a);
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual dword v89(dword a);
};

#endif
