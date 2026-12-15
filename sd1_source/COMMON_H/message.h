#ifndef _MESSAGE_H_
#define _MESSAGE_H_

#include "d_types.h"

// The v1 message header: the four fields every entity processes. The full
// message continues with the reserved dword and the per-message argument.
struct MESSAGE_HEAD
{
    dword id;        // +0x00
    dword type;      // +0x04
    dword source;    // +0x08
    dword command;   // +0x0C
};

struct MESSAGE
{
    MESSAGE_HEAD head;   // +0x00
    dword reserved;      // +0x10
    dword argument;      // +0x14
};

// List-selection messages (0x38D) carry a dword at +0x18 before the
// zero-terminated string payload at +0x1C.
struct MESSAGE_STRING_1C
{
    MESSAGE base;        // +0x00 .. +0x17
    dword   unk_18;      // +0x18
    char    text[1];     // +0x1C
};

#endif
