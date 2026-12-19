#ifndef _TRADE_INTERNAL_H_
#define _TRADE_INTERNAL_H_

#include "TOWN.h"
#include "trade.h"

// Sound API view: reference slot 1 plays a UI sound by name.
class TWN_TRADE_SOUND_API
{
public:
    virtual void slot0() = 0;
    virtual void Play(const char * name, dword a, dword b) = 0;
};

static TWN_TRADE_SHIP_VIEW * TradeShip53C()
{
    return reinterpret_cast<TWN_TRADE_SHIP_VIEW *>(dword_1001F53C);
}

static TWN_TRADE_SHIP_VIEW * TradeShip540()
{
    return reinterpret_cast<TWN_TRADE_SHIP_VIEW *>(dword_1001F540);
}

static TWN_TRADE_REGION_VIEW * TradeRegion528()
{
    return reinterpret_cast<TWN_TRADE_REGION_VIEW *>(dword_1001F528);
}

static int * TradeGoldPtr()
{
    return reinterpret_cast<int *>(dword_1001F544);
}

static const char * TradeGameLanguage()
{
    return reinterpret_cast<TOWN_GAME_INFO *>(dword_1001F35C)->m_name;
}

static void PlayTradeSound(const char * name)
{
    reinterpret_cast<TWN_TRADE_SOUND_API *>(dword_1001F514)->Play(name, 0, 0);
}

static void TriggerTradeButton(TWN_BUTTON * button)
{
    button->m_24 = 1;
    button->GetCallback();
}

static void ClearTradeButtonSurfaces(TWN_BUTTON * button)
{
    TWN_BUTTON_STATE * state =
        reinterpret_cast<TWN_BUTTON_STATE *>(button);
    for (int i = 0; i < 4; ++i)
        state->surfaces[i] = static_cast<dword>(-1);
}

#endif
