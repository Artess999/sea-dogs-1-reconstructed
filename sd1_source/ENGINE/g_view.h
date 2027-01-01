#ifndef _G_VIEW_H_
#define _G_VIEW_H_

template <class ViewType> inline ViewType *ViewAs(void *pointer)
{
    return reinterpret_cast<ViewType *>(pointer);
}

template <class ViewType> inline ViewType *ViewAddress(unsigned long address)
{
    return reinterpret_cast<ViewType *>(address);
}

#endif
