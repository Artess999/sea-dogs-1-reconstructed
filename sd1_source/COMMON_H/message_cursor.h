#ifndef _MESSAGE_CURSOR_H_
#define _MESSAGE_CURSOR_H_

#include "message.h"

// Typed cursor over the message buffer passed as LPBYTE to ProcessMessage.
struct MESSAGE_CURSOR
{
    MESSAGE_HEAD head;        // +0x00 .. +0x0F
    MESSAGE_PAYLOAD payload;  // +0x10 payload view
};

#endif
