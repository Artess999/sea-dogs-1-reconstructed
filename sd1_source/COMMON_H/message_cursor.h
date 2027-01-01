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
        m_position = static_cast<dword *>(position);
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
        return DwordToInt(*m_position);
    }

    const float &PeekFloat() const
    {
        return reinterpret_cast<const float &>(*m_position);
    }

    const float &PeekFloat(int index) const
    {
        return reinterpret_cast<const float &>(m_position[index]);
    }

    const CVECTOR &PeekVector() const
    {
        return reinterpret_cast<const CVECTOR &>(*m_position);
    }

    void *PeekPointer() const
    {
        return *reinterpret_cast<void *const *>(m_position);
    }

    void *PeekPointer(int index) const
    {
        return reinterpret_cast<void *const *>(m_position)[index];
    }

    const RECT_F &PeekRect() const
    {
        return *reinterpret_cast<const RECT_F *>(m_position);
    }

    const RECT_F &PeekPayloadRect() const
    {
        return *reinterpret_cast<const RECT_F *>(&m_position[1]);
    }

    char *PeekText() const
    {
        return reinterpret_cast<char *>(m_position);
    }

    char *PeekText(int byteOffset) const
    {
        return reinterpret_cast<char *>(&BytePosition()[byteOffset]);
    }

    byte *PeekBytes() const
    {
        return BytePosition();
    }

    byte *PeekBytes(int byteOffset) const
    {
        return &BytePosition()[byteOffset];
    }

    dword *PeekWords() const
    {
        return m_position;
    }

    void SkipBytes(int byteCount)
    {
        m_position = reinterpret_cast<dword *>(&BytePosition()[byteCount]);
    }

    void SkipWords(dword wordCount)
    {
        m_position += wordCount;
    }

    void SkipFloats(dword floatCount)
    {
        m_position += floatCount;
    }

    byte *BytePosition() const
    {
        return reinterpret_cast<byte *>(m_position);
    }
};

template <class Payload> inline Payload *MessagePayloadView(MESSAGE_PAYLOAD_CURSOR &cursor)
{
    return reinterpret_cast<Payload *>(cursor.PeekBytes());
}

template <class Payload> inline Payload *MessagePayloadView(void *payload)
{
    return static_cast<Payload *>(payload);
}

#endif
