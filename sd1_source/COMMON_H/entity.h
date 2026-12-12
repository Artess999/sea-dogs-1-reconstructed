#ifndef _ENTITY_H_
#define _ENTITY_H_

#include "d_types.h"
#include "message.h"

// The v1 entity base: nine virtual slots, in this order (offsets 0x00..0x20).
// Slot 0 is the virtual destructor. The reference bodies show the return
// widths: dword returns, and the argument counts of the ret 4/8/0C stubs.
class Entity
{
public:
    Entity() {}
    ~Entity() {}
    // Slot 0 is a regular virtual method in the v1 frame: the derived and base
    // tables share it. It runs the destructor (the inlined vptr reset) and
    // optionally frees the object.
    virtual dword Delete(dword free)
    {
        this->~Entity();
        if (free & 1)
            operator delete(this);
        return (dword)this;
    }
    virtual dword Init(void * api) { (void)api; return 1; }
    virtual dword Execute(dword delta) { (void)delta; return 0; }
    virtual dword Realize(dword delta) { (void)delta; return 0; }
    virtual dword f4(dword a, dword b) { (void)a; (void)b; return 0; }
    virtual dword f5(dword a, dword b, dword c) { (void)a; (void)b; (void)c; return 0; }
    virtual dword ProcessMessage(MESSAGE * message) { (void)message; return 0; }
    virtual dword LoadState(dword state) { (void)state; return 0; }
    virtual dword CreateState(dword state, dword mode) { (void)state; (void)mode; return 0; }
};

#endif
