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

// The v1 engine interface object shared by all modules. The slot order is the
// reference order; only the slots the modules call carry a real signature.
// Slot 0 is the virtual destructor, so slot N sits at vtable offset N*4.
class VAPI
{
public:
    virtual ~VAPI();
    virtual void v01(char * name, dword a);
    virtual void v02();
    virtual void v03(char * name, dword a);
    virtual void v04();
    virtual dword v05(const char * name, void * a);
    virtual dword v06(dword flag, void * value);
    virtual void v07();
    virtual dword v08(dword id);
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void *v12();
    virtual void *v13(dword a);
    virtual void v14();
    virtual void v15();
    virtual dword v16(char * file, char * work);
    virtual dword v17(dword font, void * rect);
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual dword v21(dword font, void * rect, void * data, dword flag);
    virtual void v22(void * a);
    virtual dword v23(RECT_F rect, dword flag);
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual dword v27(dword a, dword b);
    virtual dword v28(dword a, void * out);
    virtual dword v29(void * out);
    virtual void v30(dword a);
    virtual void *v31();
    virtual void v32(void * desc, dword flag);
    virtual void v33(float a, void * out);
    virtual dword v34(char * name, dword a, dword b);
    virtual dword v35(const char * name, dword a, dword b);
    virtual int v36(char * a, char * b, int c, int d, int e, int f);
    virtual dword v37(dword id);
    virtual dword v38();
    virtual void *v39(dword index);
    virtual dword v40(dword argument);
    virtual dword v41(dword a);
    virtual long v42(char * name, char * a);
    virtual long v43();
    virtual void v44(dword id, dword flag);
    virtual dword v45(dword cmd, dword a, dword b, void * fmt, ...);
    virtual void *v46(dword cmd, dword a, dword b, void * fmt, ...);
    virtual dword v47(dword cmd, dword a, dword b, void * fmt, ...);
    virtual void v48();
    virtual void v49(dword a, dword b, dword c);
    virtual dword v50();
    virtual dword v51(dword a);
    virtual void v52(dword a);
    virtual void v53(dword target, dword a, dword b, dword c);
    virtual void v54(dword source, dword kind);
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void *v59(dword source, dword kind);
    virtual VAPI *v60(dword a);
    virtual void v61();
    virtual dword v62(dword a, dword b, dword c);
    virtual dword v63(dword a);
    virtual dword v64(dword a, dword b, dword c, dword d, dword e);
    virtual void v65(dword a);
    virtual dword v66();
    virtual dword v67();
    virtual dword v68(void * view);
    virtual void v69(dword a);
    virtual void v70(dword a, void * b, void * c);
    virtual void v71(dword a, void * desc);
    virtual void v72(dword a, dword b);
    virtual dword v73(dword a);
    virtual void v74();
    virtual void *v75(dword a);
    virtual dword v76(dword a);
    virtual void v77(dword a, void *b);
    virtual dword v78(void * rect);
    virtual void v79();
    virtual void v80();
    virtual dword v81(dword a, dword b);
    virtual void v82(dword a);
    virtual void v83(dword a);
    virtual dword v84(dword id, dword a, dword b, dword c);
    virtual dword *v85(dword id, void * out);
    virtual dword v86(dword a);
    virtual dword v87(const char * name, dword height, dword flags);
    virtual void v88(dword font);
    virtual dword v89(dword a);
    virtual void v90(dword a, dword b, dword c);
    virtual void v91(dword a);
    virtual dword v92();
    virtual dword v93(void * text);
    virtual void v94(dword x, dword y, void * text);
};

#endif
