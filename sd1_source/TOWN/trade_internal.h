#ifndef _TRADE_INTERNAL_H_
#define _TRADE_INTERNAL_H_

#include "TOWN.h"
#include "ui_types.h"
#include "sound_api.h"
#include "trade.h"

// Sound API view: reference slot 1 plays a UI sound by name.

static TWN_TRADE_SHIP_VIEW *TradeShip53C()
{
    return reinterpret_cast<TWN_TRADE_SHIP_VIEW *>(g_playerShip);
}

static TWN_TRADE_SHIP_VIEW *TradeShip540()
{
    return reinterpret_cast<TWN_TRADE_SHIP_VIEW *>(g_selectedShip);
}

static TWN_TRADE_REGION_VIEW *TradeRegion528()
{
    return reinterpret_cast<TWN_TRADE_REGION_VIEW *>(g_regionEntry);
}

static int *TradeGoldPtr()
{
    return reinterpret_cast<int *>(g_goldPtr);
}

static const char *TradeGameLanguage()
{
    return reinterpret_cast<TOWN_GAME_INFO *>(g_gameInfo)->m_name;
}

static void PlayTradeSound(const char *name)
{
    reinterpret_cast<SOUND_API *>(g_soundApi)->PlaySoundByName(name, 0, 0);
}

static void TriggerTradeButton(TWN_BUTTON *button)
{
    button->m_result = 1;
    button->GetCallback();
}

static void ClearTradeButtonSurfaces(TWN_BUTTON *button)
{
    UI_BUTTON_STATE *state = reinterpret_cast<UI_BUTTON_STATE *>(button);
    for (int i = 0; i < 4; ++i)
        state->surfaces[i] = static_cast<dword>(-1);
}

#endif
