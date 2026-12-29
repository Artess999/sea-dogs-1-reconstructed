#ifndef _TRADE_INTERNAL_H_
#define _TRADE_INTERNAL_H_

#include "TOWN.h"
#include "ui_types.h"
#include "sound_api.h"
#include "trade.h"

static PLAYER *TradePlayerShip()
{
    return g_playerShip;
}

static PLAYER *TradeSelectedShip()
{
    return g_selectedShip;
}

static TWN_REGION_ENTRY *TradeRegionStock()
{
    return g_regionEntry;
}

static int *TradeGoldPtr()
{
    return g_goldPtr;
}

static const char *TradeGameLanguage()
{
    return g_gameInfo->language;
}

static void PlayTradeSound(const char *name)
{
    g_soundApi->PlaySoundByName(name, 0, 0);
}

static void ClearTradeButtonSurfaces(CButton *button)
{
    memset(button->m_btnSurfaces, 0xFF, sizeof(button->m_btnSurfaces));
}

#endif
