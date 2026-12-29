#ifndef _D_TYPES_H_
#define _D_TYPES_H_

#ifndef WM_MOUSEWHEEL
#define WM_MOUSEWHEEL 0x020A
#endif

#ifndef VK_OEM_MINUS
#define VK_OEM_MINUS 0xBD
#endif
#ifndef VK_OEM_6
#define VK_OEM_6 0xDD
#endif

typedef unsigned long dword;
typedef unsigned short word;
typedef unsigned char byte;

enum
{
    INVALID_TEXTURE = -1,
    INVALID_FONT = -1
};

__inline dword TruncToDword(int value)
{
    return (dword)value;
}

__inline dword TruncToDword(long value)
{
    return (dword)value;
}

__inline dword TruncToDword(dword value)
{
    return value;
}

__inline dword LongToDword(long value)
{
    return (dword)value;
}

__inline dword ShortToDword(short value)
{
    return (dword)value;
}

__inline dword WordToDword(word value)
{
    return (dword)value;
}

__inline dword ByteToDword(byte value)
{
    return (dword)value;
}

__inline int DwordToInt(dword value)
{
    return (int)value;
}

__inline int FloatToInt(float value)
{
    return (int)value;
}

__inline int DoubleToInt(double value)
{
    return (int)value;
}

__inline int LongLongToInt(__int64 value)
{
    return (int)value;
}

__inline dword TruncToDword(float value)
{
    return TruncToDword(FloatToInt(value));
}

__inline dword TruncToDword(double value)
{
    return TruncToDword(DoubleToInt(value));
}

__inline int ShortToInt(short value)
{
    return value;
}

__inline int WordToInt(word value)
{
    return value;
}

__inline int SignedCharToInt(signed char value)
{
    return value;
}

__inline int ByteToInt(byte value)
{
    return value;
}

__inline float TruncToFloat(int value)
{
    return (float)value;
}

__inline float TruncToFloat(long value)
{
    return (float)value;
}

__inline float TruncToFloat(dword value)
{
    return TruncToFloat(DwordToInt(value));
}

__inline float TruncToFloat(float value)
{
    return TruncToFloat(FloatToInt(value));
}

__inline float TruncToFloat(double value)
{
    return TruncToFloat(DoubleToInt(value));
}

__inline float DwordToFloat(dword value)
{
    return (float)value;
}

__inline float UIntToFloat(unsigned int value)
{
    return (float)value;
}

__inline float ShortToFloat(short value)
{
    return value;
}

__inline float WordToFloat(word value)
{
    return value;
}

__inline float SignedCharToFloat(signed char value)
{
    return value;
}

__inline double TruncToDouble(int value)
{
    return (double)value;
}

__inline double TruncToDouble(long value)
{
    return (double)value;
}

__inline double TruncToDouble(dword value)
{
    return TruncToDouble(DwordToInt(value));
}

__inline double TruncToDouble(__int64 value)
{
    return TruncToDouble(LongLongToInt(value));
}

__inline double TruncToDouble(float value)
{
    return TruncToDouble(FloatToInt(value));
}

__inline double TruncToDouble(double value)
{
    return TruncToDouble(DoubleToInt(value));
}

__inline double DwordToDouble(dword value)
{
    return (double)value;
}

__inline double UIntToDouble(unsigned int value)
{
    return (double)value;
}

__inline double ShortToDouble(short value)
{
    return value;
}

__inline int PointerToInt(void *pointer)
{
    return DwordToInt((dword)pointer);
}

__inline dword FloatBitsToDword(float value)
{
    union
    {
        float f;
        dword d;
    } bits;

    bits.f = value;
    return bits.d;
}

__inline float PointerBitsToFloat(const void *value)
{
    union
    {
        const void *p;
        float f;
    } bits;

    bits.p = value;
    return bits.f;
}

__inline float DwordBitsToFloat(dword value)
{
    union
    {
        dword d;
        float f;
    } bits;

    bits.d = value;
    return bits.f;
}

struct RECT_F
{
    float left;
    float right;
    float bottom;
    float top;

    void Floor();
    void Offset(float dx, float dy);
    dword IsInside(long x, long y);
};

#ifndef null
#define null 0
#endif

#endif
