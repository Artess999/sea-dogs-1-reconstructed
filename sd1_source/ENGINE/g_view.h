#ifndef _G_VIEW_H_
#define _G_VIEW_H_

// Typed inline view accessors for shared engine objects.  Several subsystems
// describe the same global object with different method views; these helpers
// keep the call sites free of C-style pointer casts.
template <class T>
inline T * ViewAs(void * object)
{
    return reinterpret_cast<T *>(object);
}

template <class T>
inline T * ViewAddress(unsigned long address)
{
    return reinterpret_cast<T *>(address);
}

#endif
