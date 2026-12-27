#ifndef _ENTITY_H_
#define _ENTITY_H_

#include "d_types.h"
#include "message.h"

// The v1 entity base: nine virtual slots, in this order (offsets 0x00..0x20).
// Slot 5 is ProcessMessage(DWORD,DWORD,DWORD) and slot 6 is ProcessMessage(LPBYTE).
// The two overloads are declared pointer-first because VC6 assigns overloaded
// virtuals in reverse declaration order; the resulting vtable order matches the
// reference (slot 5 +0x14 = three DWORDs, slot 6 +0x18 = LPBYTE).
// Slot 0 is the scalar deleting destructor: a virtual destructor puts exactly one
// entry there in VC6 (the vector deleting destructor folds into it), which is the
// reference's `mov [esi], <table>; test al, 1; call ??3; ret 4` body. The
// reference bodies show the argument counts of the ret 4/8/0C stubs; the
// reference signature strings spell Init as BOOL and Execute/Realize/
// ProcessMessage as long return values (e.g. `BOOL DAMAGE::Init`,
// `long DAMAGE::Execute(DWORD DeltaTime)`,
// `long DAMAGE::Realize(DWORD DeltaTime, long vp_ind)`,
// `long DAMAGE::ProcessMessage(BYTE* pData)`).
class Entity
{
public:
    Entity()
    {
    }

    virtual ~Entity()
    {
    }

    virtual BOOL Init(void *api)
    {
        return 1;
    }

    // Slot 2 (+0x08) stays the f2 placeholder: the reference body is a bare
    // zero return and there is no semantic name evidence for it.
    virtual dword f2(dword value)
    {
        return 0;
    }

    virtual long Execute(dword DeltaTime)
    {
        return 0;
    }

    virtual long Realize(dword DeltaTime, long viewportCode)
    {
        return 0;
    }

    virtual long ProcessMessage(LPBYTE pData)
    {
        return 0;
    }

    virtual long ProcessMessage(dword iMsg, dword wParam, dword lParam)
    {
        return 0;
    }

    virtual dword LoadState(dword state)
    {
        return 0;
    }

    virtual dword CreateState(dword state, dword mode)
    {
        return 0;
    }
};

#endif
