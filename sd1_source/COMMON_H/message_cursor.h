#ifndef _MESSAGE_CURSOR_H_
#define _MESSAGE_CURSOR_H_

#include "message.h"

struct CVECTOR;

// Typed cursor over the message buffer passed as LPBYTE to ProcessMessage.
struct MESSAGE_CURSOR
{
    MESSAGE_HEAD head;        // +0x00 .. +0x0F
    MESSAGE_PAYLOAD payload;  // +0x10 payload view
};

// One pointer-view cursor over the message payload starting at reserved
// (message +0x10).  Every member is a pointer so the union stays 4 bytes.
union MESSAGE_CURSOR_PTR
{
    dword *words;
    MESSAGE_CURSOR *cursor;
    int *ints;
    float *floats;
    char *chars;
    char *text;
    byte *bytes;
    CVECTOR *vecs;
    void **pointers;
    RECT_F *rect;
    MESSAGE_PAYLOAD_RECT *rectPayload;
    MESSAGE_PAYLOAD *payload;
    MESSAGE_PAYLOAD_STRING *string;
};

#endif
