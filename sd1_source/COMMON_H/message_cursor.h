#ifndef _MESSAGE_CURSOR_H_
#define _MESSAGE_CURSOR_H_

#include "message.h"

struct CVECTOR;

struct MESSAGE_CURSOR
{
    MESSAGE_HEAD head;
    MESSAGE_PAYLOAD payload;
};

struct MESSAGE_PAYLOAD_CURSOR
{
    dword *m_position;

    void SetPosition(void *position)
    {
        m_position = (dword *)position;
    }

    const dword &PeekWord() const
    {
        return *m_position;
    }

    const dword &PeekWord(int index) const
    {
        return m_position[index];
    }

    dword ReadWord()
    {
        dword value = *m_position;
        ++m_position;
        return value;
    }

    int PeekInt() const
    {
        return *(const int *)m_position;
    }

    const float &PeekFloat() const
    {
        return *(const float *)m_position;
    }

    const float &PeekFloat(int index) const
    {
        return ((const float *)m_position)[index];
    }

    const CVECTOR &PeekVector() const
    {
        return *(const CVECTOR *)m_position;
    }

    void *PeekPointer() const
    {
        return *(void *const *)m_position;
    }

    void *PeekPointer(int index) const
    {
        return ((void *const *)m_position)[index];
    }

    const RECT_F &PeekRect() const
    {
        return *(const RECT_F *)m_position;
    }

    const RECT_F &PeekPayloadRect() const
    {
        return *(const RECT_F *)(m_position + 1);
    }

    char *PeekText() const
    {
        return (char *)m_position;
    }

    char *PeekText(int byteOffset) const
    {
        return (char *)m_position + byteOffset;
    }

    byte *PeekBytes() const
    {
        return (byte *)m_position;
    }

    byte *PeekBytes(int byteOffset) const
    {
        return (byte *)m_position + byteOffset;
    }

    dword *PeekWords() const
    {
        return m_position;
    }

    void SkipBytes(int byteCount)
    {
        m_position = (dword *)((byte *)m_position + byteCount);
    }

    void SkipWords(dword wordCount)
    {
        m_position += wordCount;
    }

    void SkipFloats(dword floatCount)
    {
        m_position += floatCount;
    }
};

template <class T> inline T *MessagePayloadView(MESSAGE_PAYLOAD_CURSOR &cursor)
{
    return (T *)cursor.PeekBytes();
}

template <class T> inline T *MessagePayloadView(const void *payload)
{
    return (T *)payload;
}

#endif
