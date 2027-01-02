#include "RANSACK_trans.h"

int RansackTransfer::SelectItem(int index)
{
    if (m_selectionLocked >= 0)
        return m_selectionLocked;
    m_selectedIndex = index;
    char Buffer[256];
    GAME_GOODS *item = &m_items[m_selectedIndex];
    RenderList();
    m_editDesc->SetText(m_items[m_selectedIndex].m_description);
    sprintf(Buffer, m_typeFormats[item->m_type], item->m_params[0], item->m_params[1], item->m_params[2],
            item->m_params[3], item->m_params[4]);
    m_editChars->SetText(Buffer);
    m_redraw = 1;
    return m_selectedIndex;
}
