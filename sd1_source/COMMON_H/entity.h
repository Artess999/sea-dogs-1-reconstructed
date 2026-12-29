#ifndef _ENTITY_H_
#define _ENTITY_H_

#include "d_types.h"
#include "message.h"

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
