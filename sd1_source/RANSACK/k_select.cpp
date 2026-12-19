#include "RANSACK_trans.h"

// 0x1000A7B0
int RansackTransfer::SelectItem(int index)
{
    int result = m_selectionLocked;
    if (result < 0)
    {
        m_selectedIndex = index;
        char Buffer[256];
        RANSACK_TRANSFER_ITEM * item = &m_items[m_selectedIndex];
        RenderList();
        m_editDesc->SetText(m_items[m_selectedIndex].m_description);
        sprintf(Buffer, m_typeFormats[item->m_type],
                item->m_params[0], item->m_params[1], item->m_params[2],
                item->m_params[3], item->m_params[4]);
        result = m_editChars->SetText(Buffer);
        m_038 = 1;
    }
    return result;
}
