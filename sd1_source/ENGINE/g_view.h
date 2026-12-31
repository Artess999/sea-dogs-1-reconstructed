#ifndef _G_VIEW_H_
#define _G_VIEW_H_

template <class T> inline T *ViewAs(void *pointer)
{
    return reinterpret_cast<T *>(pointer);
}

template <class T> inline T *ViewAddress(unsigned long address)
{
    return reinterpret_cast<T *>(address);
}

#endif
