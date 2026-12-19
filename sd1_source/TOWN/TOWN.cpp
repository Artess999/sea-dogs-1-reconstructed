#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "TOWN.h"
#include "trade.h"
#include "shipyard.h"

struct TOWN_EVENT_TEXT
{
    MESSAGE_HEAD head;          // +0x00
    dword reserved;             // +0x10
    char text[1];               // +0x14
};

class TOWN : public Entity
{
public:
    virtual ~TOWN();
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword a, dword b, dword c);
    virtual dword ProcessMessage(MESSAGE * message);

    dword m_id;                 // +0x04
    dword m_08;                 // +0x08
    dword m_flags;              // +0x0C
    byte  pad_010[0x40];        // +0x10 .. +0x4F
    void *m_ship;               // +0x50
    byte  pad_054[0x30];        // +0x54 .. +0x83
    dword m_cursorImage;        // +0x84
};

__declspec(dllexport) Entity * __cdecl CreateEntity(char *)
{
    return new TOWN;
}

TOWN::~TOWN()
{
    TWN_ReleaseSurfaces();
    if (lpFileName)
        delete lpFileName;
    if (ArgList)
        delete ArgList;
    if (dword_1001F538)
        delete static_cast<TWN_WINDOW *>(dword_1001F538);
    if (dword_1001F52C)
        delete static_cast<TWN_TRADE *>(dword_1001F52C);
    if (dword_1001F534)
        delete static_cast<TWN_SHIPYARD *>(dword_1001F534);
    if (dword_1001DC78)
        delete static_cast<TWN_DATA *>(dword_1001DC78);
}

int TWN_SetTime(int t);
void __fastcall TWN_NullSub1(void *)
{
}

int TWN_SetTime(int t)
{
    dword_1001D030 = (dword)t;
    return t;
}

dword TOWN::Init(void * apiArg)
{
    TOWN_API * api = reinterpret_cast<TOWN_API *>(apiArg);
    dword_1001F508 = api;
    if (!api)
        return 0;

    dword_1001F510 = reinterpret_cast<TOWN_API2D *>(
        api->v59(api->v50(1)));
    if (!dword_1001F510)
        return 0;

    dword_1001F514 = reinterpret_cast<TOWN_SOUND_API *>(
        api->v59(api->v50(3)));
    if (!dword_1001F514)
        return 0;

    dword_1001F50C = reinterpret_cast<TOWN_DISPATCH *>(
        api->v60((dword)-1));
    if (!dword_1001F50C)
        return 0;

    TWN_RegisterApi2D(dword_1001F510);
    api->v62(1, m_id, 0);
    m_flags = 1;
    dword_1001F31C = (dword)-1;
    m_cursorImage = (dword)-1;

    dword screen[2];
    api->v29(screen);
    dword_1001DC08 = 0;
    dword_1001DC0C = 0;
    dword_1001DC10 = screen[0];
    dword_1001DC14 = screen[1];

    dword surface = (dword)TWN_CreateSurface(
        reinterpret_cast<RECT *>(&dword_1001DC08));
    dword_1001F31C = surface;
    if ((int)surface < 0)
        return 0;

    flt_1001F194 = (float)screen[0] * 0.00125f;
    flt_1001F1D8 = (float)screen[1] * 0.0016666667f;
    TWN_SetCurrentSurface(surface);
    TWN_SetScale(flt_1001F194, flt_1001F1D8);
    TWN_SetCurrentSurface(dword_1001F31C);

    dword_1001F35C = reinterpret_cast<dword>(api->v31());

    char Buffer[256];
    char v34[256];
    sprintf(Buffer, aResourceIniTow);
    if (!TWN_FileExists(Buffer))
    {
        OutputDebugStringA(aErrorNotFoundI);
        return 0;
    }

    TOWN_GAME_INFO * gameInfo =
        reinterpret_cast<TOWN_GAME_INFO *>(dword_1001F35C);
    lpFileName = new TWN_PATH(Buffer, unk_1001F560, gameInfo->m_name);
    lpFileName->ReadKey(aCommon_7, aPath, ReturnedString);
    const char * cursorPath = lpFileName->GetKey(aCommon_8, aCursor);
    m_cursorImage = (dword)TWN_LoadImage(cursorPath, ReturnedString);

    dword_1001DC78 = new TWN_DATA;
    dword_1001DC78->CheckAll();

    ArgList = new TWN_FONT(dword_1001F508, dword_1001F510);
    ArgList->m_scale = flt_1001F1D8;

    dword_1001F52C = new TWN_TRADE;
    dword_1001F534 = new TWN_SHIPYARD;
    dword_1001F538 = new TWN_WINDOW;

    dword_1001ED90 = (dword)-1;
    dword_1001F518 = 1;
    dword_1001C160 = 1;
    dword_1001F360[1] = static_cast<TWN_TRADE *>(dword_1001F52C);
    dword_1001F360[2] = static_cast<TWN_SHIPYARD *>(dword_1001F534);

    for (int row = 0; row < 32; ++row)
    {
        for (int col = 0; col < 8; ++col)
        {
            sprintf(v34, aFramesSDTga, aUpLine[col], row);
            unk_1001ED94[row][col] =
                (dword)TWN_LoadImage(v34, unk_1001F564);
        }
    }
    for (int decorRow = 0; decorRow < 10; ++decorRow)
    {
        for (int decorCol = 0; decorCol < 7; ++decorCol)
        {
            sprintf(v34, aFramesDecorSDT, aLeft[decorCol], decorRow);
            dword_1001F1DC[decorRow][decorCol] =
                (dword)TWN_LoadImage(v34, unk_1001F568);
        }
    }

    dword_1001DC1C = (dword)TWN_LoadImage(aTrans137Tga, ReturnedString);
    dword_1001DC70 = (dword)TWN_LoadImage(aWhite137Tga, ReturnedString);

    lpFileName->ReadKey(aCommon_9, aScrollUp, Buffer);
    dword_1001F334 = (dword)TWN_LoadImageVariant(Buffer, aNorTga,
                                                 ReturnedString);
    dword_1001F338 = (dword)TWN_LoadImageVariant(Buffer, aHiTga,
                                                 ReturnedString);
    dword_1001F33C = (dword)TWN_LoadImageVariant(Buffer, aDownTga,
                                                 ReturnedString);

    lpFileName->ReadKey(aCommon_10, aScrollDown, Buffer);
    dword_1001F348 = (dword)TWN_LoadImageVariant(Buffer, aNorTga_0,
                                                 ReturnedString);
    dword_1001F34C = (dword)TWN_LoadImageVariant(Buffer, aHiTga_0,
                                                 ReturnedString);
    dword_1001F350 = (dword)TWN_LoadImageVariant(Buffer, aDownTga_0,
                                                 ReturnedString);

    for (int i = 0; i < 3; ++i)
    {
        sprintf(Buffer, aScrollPolzunD, i);
        const char * sliderPath = lpFileName->GetKey(aCommon_11, Buffer);
        unk_1001F320[i] = (dword)TWN_LoadImage(sliderPath, ReturnedString);
    }

    dword_1001F508->v77(1, 0);
    DWORD tick = GetTickCount();
    TWN_SetTime((int)tick);
    dword_1001F514->v09(1.0f);
    return 1;
}

dword TOWN::Realize(dword delta)
{
    if (!dword_1001F53C)
    {
        TWN_GAME_SHIP * ship =
            reinterpret_cast<TWN_GAME_SHIP *>(m_ship);
        dword_1001F53C = ship;
        if (!ship)
            return 0;

        dword_1001F540 = ship;
        dword_1001F550 = 0;

        int v4 = ship->field_3D8;
        int v5 = (v4 >= 0) ? v4 + 5 : v4 - 5;
        int v6 = 10 * (v5 / 10);
        dword_1001DC18 = v6;
        if (v6 < -30)
            dword_1001DC18 = (dword)-30;
        else if (v6 > 30)
            dword_1001DC18 = 30;

        dword_1001DC74 = (dword)(5 * ship->TWN_ShipCalc(2u));
        if ((int)dword_1001DC74 > 95)
            dword_1001DC74 = 95;

        TWN_REGION_TABLE * regions = ship->regions;
        if (regions && regions->count > 0)
        {
            int index = 0;
            while (_strcmpi(ship->islandName,
                            regions->entries[index].name))
            {
                ++index;
                if (index >= regions->count)
                    break;
            }
            if (index < regions->count)
            {
                TWN_REGION_ENTRY * entry = &regions->entries[index];
                dword_1001F528 = (dword)entry;
                dword v11 = ship->field_F0;
                dword v12 = ship->field_F4;
                dword v13 = ship->field_F8;
                if (!entry->field_310)
                {
                    entry->field_310 = v13;
                    entry->field_30C = v12 - 1;
                    entry->field_308 = v11;
                }
                TWN_TRADE * trade =
                    static_cast<TWN_TRADE *>(dword_1001F52C);
                trade->GenerateGoods(
                    (int)(v11 + 367 * (v13 - entry->field_310) +
                          31 * (v12 - entry->field_30C) -
                          entry->field_308),
                    (int)entry->field_310, (int)entry->field_30C,
                    (int)entry->field_308);
                entry->field_310 = v13;
                entry->field_308 = v11;
                entry->field_30C = v12;
            }
        }

        dword_1001C164 = (dword)TWN_LoadImage(aFace0Tga, aFaces);
        dword_1001F544 = reinterpret_cast<dword>(&ship->items[0]);
        strcpy(aJonhGorynuch, ship->title);
        dword_1001F54C = &ship->crewCur;
        dword_1001F548 = &ship->monthCount;

        int shipIndex = -1;
        TWN_DATA * world = dword_1001DC78;
        if (ship && world->m_shipCount > 0)
        {
            shipIndex = 0;
            while (_strcmpi(world->m_ships[shipIndex].filename,
                            ship->filename))
            {
                ++shipIndex;
                if (shipIndex >= world->m_shipCount)
                {
                    shipIndex = -1;
                    break;
                }
            }
        }
        dword_1001C168 = shipIndex;
        dword_1001DBE8[0] = ship;
        dword_1001EC7C = 1;
        int count = 1;
        for (int i = 0; i < 7; ++i)
        {
            TWN_GAME_SHIP * other = ship->fleet[i];
            if (other && strlen(other->filename))
            {
                dword_1001DBE8[count++] = other;
            }
        }
        dword_1001EC7C = count;
    }

    if (dword_1001F518)
    {
        if ((int)dword_1001ED90 < 0)
        {
            unk_1001DC20.UiAdd(dword_1001F360[dword_1001C160]);
            dword_1001F518 = 0;
            dword_1001ED90 = dword_1001C160;
        }
        else if (dword_1001F360[dword_1001ED90]->m_014)
        {
            unk_1001DC20.UiRemove(dword_1001F360[dword_1001ED90]);
            unk_1001DC20.UiAdd(dword_1001F360[dword_1001C160]);
            dword_1001F518 = 0;
            dword_1001ED90 = dword_1001C160;
        }
    }

    POINT Point;
    TWN_GetCursor(&Point);
    TWN_BlitBackground();
    unk_1001DC20.UiMouseMove((int)delta);

    dword frames = dword_1001F55C + 1;
    bool underLimit = (int)(delta + dword_1001F558) < 1000;
    dword_1001F524 = delta;
    dword_1001F558 += delta;
    dword_1001F55C = frames;
    if (!underLimit)
    {
        dword_1001F554 = frames;
        dword_1001F558 = 0;
        dword_1001F55C = 0;
    }
    return 1;
}

dword TOWN::f4(dword, dword b)
{
    POINT Point;
    TWN_GetCursor(&Point);
    if (!dword_1001F53C)
        return 0;
    if (dword_1001F508->v73(b))
        return 0;
    unk_1001DC20.UiUpdate();
    dword_1001F510->v05(0, (dword)-2, dword_1001F31C,
                        reinterpret_cast<RECT *>(&dword_1001DC08),
                        reinterpret_cast<RECT *>(&dword_1001DC08), 0);
    return 1;
}

dword TOWN::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;
    TOWN_EVENT_TEXT * ev = reinterpret_cast<TOWN_EVENT_TEXT *>(message);
    MESSAGE_HEAD head = message->head;
    unk_1001DC20.UiNotify((int)message);
    if (head.type == 14)
    {
        dword_1001F550 = 0;
        dword_1001F540 = dword_1001F53C;
        if (!_strcmpi(ev->text, aTrade_50))
        {
            dword_1001F518 = 1;
            dword_1001C160 = 1;
            if ((int)dword_1001ED90 >= 0)
                dword_1001F360[dword_1001ED90]->Activate();
            return 1;
        }
        if (!_strcmpi(ev->text, aShipyard_78))
        {
            dword_1001F518 = 1;
            dword_1001C160 = 2;
            if ((int)dword_1001ED90 >= 0)
                dword_1001F360[dword_1001ED90]->Activate();
        }
        return 1;
    }
    if (head.type != 23)
        return 1;

    dword_1001F514->v09(1.0f);
    dword_1001F53C = 0;
    if ((int)dword_1001ED90 >= 0)
    {
        if (dword_1001ED90 == 15)
        {
            TownEventOf(dword_1001F50C)(dword_1001F50C, 3002, 5, 0, 0);
        }
        else
        {
            dword_1001C160 = dword_1001ED90;
            TWN_WINDOW_BASE * window =
                dword_1001F360[dword_1001ED90];
            dword_1001F518 = 1;
            window->Activate();
        }
    }
    dword_1001F508->v77(1, 0);
    return 1;
}

dword TOWN::f5(dword a, dword b, dword c)
{
    unk_1001DC20.UiDispatch((int)a, (int)b, (int)c);
    return 1;
}

int __fastcall TWN_SwitchScreen(int index)
{
    int result;
    if (index >= 0)
    {
        if (index == 15)
        {
            return (int)TownEventOf(dword_1001F50C)(
                dword_1001F50C, 3002, 5, 0, 0);
        }
        result = (int)dword_1001ED90;
        dword_1001F518 = 1;
        dword_1001C160 = (dword)index;
        if ((int)dword_1001ED90 >= 0)
            return dword_1001F360[dword_1001ED90]->Activate();
    }
    return result;
}
