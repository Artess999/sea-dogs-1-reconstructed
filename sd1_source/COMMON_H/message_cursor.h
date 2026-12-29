#ifndef _MESSAGE_CURSOR_H_
#define _MESSAGE_CURSOR_H_

#include "message.h"

struct CVECTOR;

struct MESSAGE_CURSOR
{
    MESSAGE_HEAD head;
    MESSAGE_PAYLOAD payload;
};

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
