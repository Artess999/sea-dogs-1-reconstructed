#ifndef _MESSAGE_H_
#define _MESSAGE_H_

#include "d_types.h"
#include "messages.h"

#define DIALOG_RECORD_BYTES 2196

struct MESSAGE_HEAD
{
    dword id;
    dword type;
    dword source;
    dword command;
};

struct MESSAGE
{
    MESSAGE_HEAD head;
    dword reserved;
    dword argument;
};

struct MESSAGE_EDIT
{
    MESSAGE_HEAD head;
    dword length;
    char text[1];
};

struct MESSAGE_STRING_PACKET
{
    MESSAGE base;
    dword length;
    char text[1];
};

struct MESSAGE_PAYLOAD_WORD
{
    dword firstWord;
    dword secondWord;
    dword thirdWord;
};

struct MESSAGE_PAYLOAD_RECT
{
    dword reserved;
    RECT_F rect;
};

struct MESSAGE_PAYLOAD_FLOAT
{
    float value;
};

struct MESSAGE_PAYLOAD_STRING
{
    dword length;
    char text[1];
};

struct MESSAGE_PAYLOAD_VALUE_TEXT
{
    float value;
    dword reserved;
    char text[1];
};

struct MESSAGE_PAYLOAD_RANGE
{
    long value;
    long min;
    long max;
};

struct MESSAGE_PAYLOAD_LIST
{
    dword count;
    dword reserved;
    dword items[1];
};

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
