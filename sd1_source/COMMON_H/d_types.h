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

__inline dword TruncToDword(int sourceValue)
{
    return (dword)sourceValue;
}

__inline dword TruncToDword(long sourceValue)
{
    return (dword)sourceValue;
}

__inline dword TruncToDword(dword sourceValue)
{
    return sourceValue;
}

__inline dword LongToDword(long sourceValue)
{
    return (dword)sourceValue;
}

__inline dword ShortToDword(short sourceValue)
{
    return (dword)sourceValue;
}

__inline dword WordToDword(word sourceValue)
{
    return (dword)sourceValue;
}

__inline dword ByteToDword(byte sourceValue)
{
    return (dword)sourceValue;
}

__inline int DwordToInt(dword sourceValue)
{
    return (int)sourceValue;
}

__inline int FloatToInt(float sourceValue)
{
    return (int)sourceValue;
}

__inline int DoubleToInt(double sourceValue)
{
    return (int)sourceValue;
}

__inline int LongLongToInt(__int64 sourceValue)
{
    return (int)sourceValue;
}

__inline dword TruncToDword(float sourceValue)
{
    return TruncToDword(FloatToInt(sourceValue));
}

__inline dword TruncToDword(double sourceValue)
{
    return TruncToDword(DoubleToInt(sourceValue));
}

__inline int ShortToInt(short sourceValue)
{
    return sourceValue;
}

__inline int WordToInt(word sourceValue)
{
    return sourceValue;
}

__inline int SignedCharToInt(signed char sourceValue)
{
    return sourceValue;
}

__inline int ByteToInt(byte sourceValue)
{
    return sourceValue;
}

__inline float TruncToFloat(int sourceValue)
{
    return (float)sourceValue;
}

__inline float TruncToFloat(long sourceValue)
{
    return (float)sourceValue;
}

__inline float TruncToFloat(dword sourceValue)
{
    return TruncToFloat(DwordToInt(sourceValue));
}

__inline float TruncToFloat(float sourceValue)
{
    return TruncToFloat(FloatToInt(sourceValue));
}

__inline float TruncToFloat(double sourceValue)
{
    return TruncToFloat(DoubleToInt(sourceValue));
}

__inline float DwordToFloat(dword sourceValue)
{
    return (float)sourceValue;
}

__inline float UIntToFloat(unsigned int sourceValue)
{
    return (float)sourceValue;
}

__inline float ShortToFloat(short sourceValue)
{
    return sourceValue;
}

__inline float WordToFloat(word sourceValue)
{
    return sourceValue;
}

__inline float SignedCharToFloat(signed char sourceValue)
{
    return sourceValue;
}

__inline double TruncToDouble(int sourceValue)
{
    return (double)sourceValue;
}

__inline double TruncToDouble(long sourceValue)
{
    return (double)sourceValue;
}

__inline double TruncToDouble(dword sourceValue)
{
    return TruncToDouble(DwordToInt(sourceValue));
}

__inline double TruncToDouble(__int64 sourceValue)
{
    return TruncToDouble(LongLongToInt(sourceValue));
}

__inline double TruncToDouble(float sourceValue)
{
    return TruncToDouble(FloatToInt(sourceValue));
}

__inline double TruncToDouble(double sourceValue)
{
    return TruncToDouble(DoubleToInt(sourceValue));
}

__inline double DwordToDouble(dword sourceValue)
{
    return (double)sourceValue;
}

__inline double UIntToDouble(unsigned int sourceValue)
{
    return (double)sourceValue;
}

__inline double ShortToDouble(short sourceValue)
{
    return sourceValue;
}

__inline int PointerToInt(void *pointer)
{
    return DwordToInt((dword)pointer);
}

__inline dword FloatBitsToDword(float sourceValue)
{
    union
    {
        float floatValue;
        dword dwordValue;
    } bits;

    bits.floatValue = sourceValue;
    return bits.dwordValue;
}

__inline float PointerBitsToFloat(const void *pointer)
{
    union
    {
        const void *pointerValue;
        float floatValue;
    } bits;

    bits.pointerValue = pointer;
    return bits.floatValue;
}

__inline float DwordBitsToFloat(dword sourceValue)
{
    union
    {
        dword dwordValue;
        float floatValue;
    } bits;

    bits.dwordValue = sourceValue;
    return bits.floatValue;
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
