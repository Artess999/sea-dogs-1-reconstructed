#ifndef _MESSAGE_TEXT_H_
#define _MESSAGE_TEXT_H_

#include <string.h>

inline long ClampMessageTextLength(long length, size_t capacity)
{
    if (length < 0)
        return 0;
    if ((size_t)length >= capacity)
        return (long)capacity - 1;
    return length;
}

inline long CopyMessageText(char *destination, size_t capacity, const char *source, long length)
{
    long copyLength = ClampMessageTextLength(length, capacity);
    memset(destination, 0, capacity);
    memcpy(destination, source, (size_t)copyLength);
    destination[copyLength] = 0;
    return copyLength;
}

inline long CopyMessageText(unsigned char *destination, size_t capacity, const char *source, long length)
{
    return CopyMessageText(reinterpret_cast<char *>(destination), capacity, source, length);
}

#endif
