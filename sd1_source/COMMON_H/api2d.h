#ifndef _API2D_H_
#define _API2D_H_

#include <windows.h>
#include "d_types.h"

// The engine 2D/surface interface returned by VAPI::v59(VAPI::v50(), 1).
// Every module sees the same 15-slot vtable; only the called slots carry
// meaningful signatures.
class API2D
{
public:
    virtual ~API2D();                               // +0x00
    virtual void v01();                             // +0x04
    virtual dword v02(RECT * rect);                 // +0x08
    virtual dword v03(const char * name);           // +0x0C
    virtual void v04();                             // +0x10
    virtual dword v05(dword a, dword b, dword c, RECT * r1, RECT * r2,
                      dword flag);                  // +0x14
    virtual void v06();                             // +0x18
    virtual dword v07(dword surface, RECT * rect);  // +0x1C
    virtual dword v08(dword surface);               // +0x20
    virtual void v09(dword surface, void * data);   // +0x24
    virtual void v10();                             // +0x28
    virtual void *v11(dword surface);               // +0x2C
    virtual void v12(dword surface, HDC hdc);       // +0x30
    virtual HDC v13(dword surface);                 // +0x34
    virtual dword v14();                            // +0x38
};

#endif
