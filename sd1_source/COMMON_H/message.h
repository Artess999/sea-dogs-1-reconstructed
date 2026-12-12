#ifndef _MESSAGE_H_
#define _MESSAGE_H_

#include "d_types.h"

// The v1 message block delivered to Entity::ProcessMessage. Only the fields the
// module code touches are named; the rest is reserved.
struct MESSAGE
{
    dword id;        // +0x00
    dword type;      // +0x04
    dword source;    // +0x08
    dword command;   // +0x0C
    dword reserved;  // +0x10
    dword argument;  // +0x14
};

#endif
