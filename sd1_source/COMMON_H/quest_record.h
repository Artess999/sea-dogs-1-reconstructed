#ifndef _QUEST_RECORD_H_
#define _QUEST_RECORD_H_

#include <string.h>
#include "d_types.h"

inline int QuestRecordHasBytes(const unsigned char *cursor, const unsigned char *recordEnd, size_t byteCount)
{
    return cursor <= recordEnd && (size_t)(recordEnd - cursor) >= byteCount;
}

inline int
ReadQuestRecordBytes(const unsigned char *&cursor, const unsigned char *recordEnd, void *destination, size_t byteCount)
{
    if (!QuestRecordHasBytes(cursor, recordEnd, byteCount))
    {
        return 0;
    }
    memcpy(destination, cursor, byteCount);
    cursor += byteCount;
    return 1;
}

inline int
ReadQuestRecordString(const unsigned char *&cursor, const unsigned char *recordEnd, char *destination, size_t capacity)
{
    dword length;
    if (!ReadQuestRecordBytes(cursor, recordEnd, &length, sizeof(length)))
    {
        return 0;
    }
    if ((size_t)length > capacity || !QuestRecordHasBytes(cursor, recordEnd, (size_t)length))
    {
        return 0;
    }
    memcpy(destination, cursor, (size_t)length);
    if ((size_t)length < capacity)
    {
        destination[length] = 0;
    }
    else
    {
        destination[capacity - 1] = 0;
    }
    cursor += length;
    return 1;
}

#endif
