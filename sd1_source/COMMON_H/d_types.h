#ifndef _D_TYPES_H_
#define _D_TYPES_H_

// VC6 WinUser.h only defines WM_MOUSEWHEEL when _WIN32_WINNT >= 0x0400 or
// _WIN32_WINDOWS > 0x0400, neither of which is defined by the default build.
#ifndef WM_MOUSEWHEEL
#define WM_MOUSEWHEEL 0x020A
#endif

// VC6 WinUser.h also omits the newer OEM key aliases.
#ifndef VK_OEM_MINUS
#define VK_OEM_MINUS 0xBD
#endif
#ifndef VK_OEM_6
#define VK_OEM_6 0xDD
#endif

typedef unsigned long dword;
typedef unsigned short word;
typedef unsigned char byte;

// Shared invalid-handle sentinels for texture/surface and font slots.
enum
{
    INVALID_TEXTURE = -1,
    INVALID_FONT = -1
};

// Explicit scalar conversions used where a value changes representation.
// Keeping each conversion in one place avoids stacked casts in function bodies.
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

// Bit-preserving conversions for interface slots whose reference ABI carries a
// pointer or FP scalar in a generic 32-bit/float slot: float sound parameters
// pass as dword bits, and GetBounds' float index/out slots receive dword and
// pointer bits (see ENGINE_CORE_API::GetBounds). The parameter types stay in
// correspondence with ICoreApi, so call sites need these unavoidable ABI casts.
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

// A screen rectangle as the v1 engine passes it: two x bounds, then the lower
// and the upper y bound. The reference floors [0], [4], [C], [8] in that order,
// scales [0]/[4] by the screen width and [8]/[C] by its height.
struct RECT_F
{
    float left;    // +0x00
    float right;   // +0x04
    float bottom;  // +0x08
    float top;     // +0x0C

    void Floor();
    void Offset(float dx, float dy);
    dword IsInside(long x, long y);
};

// The engine control object returned by VAPI::v13(0). The WS controls only
// read its caption height at +0x1314.
struct WIDGET_OBJECT
{
    byte unk_0000[0x1314];  // +0x0000 .. +0x1313
    long fontHeight;        // +0x1314
};

#ifndef null
#define null 0
#endif

#endif
