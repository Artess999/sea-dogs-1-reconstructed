#ifndef _SERVICE_H_
#define _SERVICE_H_

#include "d_types.h"

// The object returned by VAPI slot 0xEC; the module calls slot 0x94 on it.
class SERVICE
{
public:
    virtual ~SERVICE();
    virtual dword v01(char * name, float * pos, dword a);
    virtual dword v02(dword handle, dword part, float * pos);
    virtual void v03(dword a, dword b);
    virtual void v04();
    virtual void v05();
    virtual dword v06(char * name);
    virtual void v07();
    virtual void v08();
    virtual void v09(float alpha);
    virtual dword v10(dword texture, void * face, dword flag);
    virtual dword v11(float x, float y, float z, float w, dword handle, float scale,
                       dword a, dword b, dword c);
    virtual dword v12(void * face, dword texture);
    virtual void v13(void * data);
    virtual void v14(dword handle);
    virtual void v15(float value);
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual double v19(dword handle, float * a, float * b);
    virtual long v20(dword handle);
    virtual void * v21(float * a, float * b, dword c, dword d);
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26(dword id);
    virtual dword v27(dword a, dword b);
    virtual dword v28(dword a, dword * out);
    virtual void * v29();
    virtual void v30();
    virtual void v31();
    virtual float v32(float * a, float * b, void * c, void * d, void * e,
                      float * f, dword g, void * h);
    virtual void v33();
    virtual void v34();
    virtual void v35(void * data);
    virtual dword v36(void * vec, dword * out);
    virtual dword v37(dword id);
    virtual long v38();
    virtual void v39(dword handle);
    virtual void *v40(dword handle);
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44(dword a, dword texture, dword b, dword c, dword d, void * s);
};

#endif
