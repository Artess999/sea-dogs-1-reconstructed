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
// Edit/message payload with a text buffer at +0x14 (message reserved+4).
struct MESSAGE_EDIT
{
    MESSAGE_HEAD head;   // +0x00 .. +0x0F
    dword length;        // +0x10
    char  text[1];       // +0x14
};

struct MESSAGE_STRING_1C
{
    MESSAGE base;        // +0x00 .. +0x17
    dword   unk_18;      // +0x18
    char    text[1];     // +0x1C
};

// Common payload views. Their +0x00 is MESSAGE::reserved (message +0x10).
struct MESSAGE_PAYLOAD_WORD
{
    dword word0;         // +0x00 (= message +0x10)
    dword word1;         // +0x04 (= message +0x14)
    dword word2;         // +0x08 (= message +0x18)
};

struct MESSAGE_PAYLOAD_RECT
{
    dword  reserved;     // +0x00 (= message +0x10)
    RECT_F rect;         // +0x04 (= message +0x14)
};

struct MESSAGE_PAYLOAD_FLOAT
{
    float value;         // +0x00 (= message +0x10)
};

struct MESSAGE_PAYLOAD_STRING
{
    dword length;        // +0x00 (= message +0x10)
    char  text[1];       // +0x04 (= message +0x14)
};

struct MESSAGE_PAYLOAD_VALUE_TEXT
{
    float value;         // +0x00 (= message +0x10)
    dword reserved;      // +0x04 (= message +0x14)
    char  text[1];       // +0x08 (= message +0x18)
};

struct MESSAGE_PAYLOAD_RANGE
{
    long value;          // +0x00 (= message +0x10)
    long min;            // +0x04 (= message +0x14)
    long max;            // +0x08 (= message +0x18)
};

struct MESSAGE_PAYLOAD_LIST
{
    dword count;         // +0x00 (= message +0x10)
    dword reserved;      // +0x04 (= message +0x14)
    dword items[1];      // +0x08 (= message +0x18), variable length
};

// One pointer type for the per-message overlays above; the selected member
// names the fields of that message's payload.
union MESSAGE_PAYLOAD
{
    MESSAGE_PAYLOAD_WORD word;
    MESSAGE_PAYLOAD_RECT rect;
    MESSAGE_PAYLOAD_FLOAT floatValue;
    MESSAGE_PAYLOAD_STRING string;
    MESSAGE_PAYLOAD_VALUE_TEXT valueText;
    MESSAGE_PAYLOAD_RANGE range;
    MESSAGE_PAYLOAD_LIST list;
};

#endif
