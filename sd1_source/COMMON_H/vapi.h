#ifndef _VAPI_H_
#define _VAPI_H_

#include "d_types.h"

// The v1 engine interface object. The slot order is the reference order;
// only the slots the module calls need a real signature. Slots 1..64:
//   0 = virtual destructor, so slot N is at vtable offset N*4.
class VAPI
{
public:
    virtual ~VAPI();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual dword v06(dword flag, void * value);
    virtual void v07();
    virtual dword v08(dword id);
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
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
    virtual dword v40(dword argument);
    virtual void v41();
    virtual void v42();
    virtual void v43();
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
    virtual void *v59(void *source);
    virtual void v60();
    virtual void v61();
    virtual dword v62(dword a, dword b, dword c);
    virtual void v63();
    virtual dword v64(dword a, void *b, dword c, dword d, dword e);
};

#endif
