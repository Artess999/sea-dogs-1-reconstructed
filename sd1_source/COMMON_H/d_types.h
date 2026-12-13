#ifndef _D_TYPES_H_
#define _D_TYPES_H_

typedef unsigned long dword;
typedef unsigned short word;
typedef unsigned char byte;

// A screen rectangle as the v1 engine passes it: two x bounds, then the lower
// and the upper y bound. The reference floors [0], [4], [C], [8] in that order,
// scales [0]/[4] by the screen width and [8]/[C] by its height.
struct RECT_F
{
    float left;     // +0x00
    float right;    // +0x04
    float bottom;   // +0x08
    float top;      // +0x0C

    void Floor();
    void Offset(float dx, float dy);
    dword IsInside(long x, long y);
};

#ifndef null
#define null 0
#endif

#endif
