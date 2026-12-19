#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "MENU.h"
#include "MENU_helpers.h"
#include "MENU_font.h"
#include "MENU_path.h"
#include "MENU_world.h"
#include "w_controls.h"
#include "w_credits.h"
#include "w_loadgame.h"
#include "w_mainmenu.h"
#include "w_messagebox.h"
#include "w_options.h"
#include "w_savegame.h"
#include "w_entity.h"

// Reference 0x1001CFD0: timestamp global written by sub_10012F2D.
extern dword dword_1001CFD0;
int __cdecl sub_10012F2D(int ticks);

// 0x10005740
__declspec(dllexport) Entity * CreateEntity(char *)
{
    return new MenuEntity;
}

// 0x100057D0 (non-deleting destructor; scalar deleting destructor 0x10005780
// is emitted by the compiler for the virtual destructor).
MenuEntity::~MenuEntity()
{
    sub_10011A10();

    if (dword_1001F788)
        delete dword_1001F788;
    if (lpFileName)
        delete lpFileName;
    if (ArgList)
        delete ArgList;
    if (dword_1001F790)
        delete dword_1001F790;
    if (dword_1001F794)
        delete dword_1001F794;
    if (dword_1001F78C)
        delete dword_1001F78C;
    if (dword_1001F79C)
        delete dword_1001F79C;
    if (dword_1001F7A0)
        delete dword_1001F7A0;
    if (dword_1001F7A4)
        delete dword_1001F7A4;
    if (dword_1001DBFC)
        delete dword_1001DBFC;
}

// 0x10005930
dword MenuEntity::Init(void * api)
{
    dword_1001F768 = reinterpret_cast<VAPI *>(api);
    if (!dword_1001F768)
        return 0;

    dword_1001F76C = reinterpret_cast<MenuDispatch *>(
        dword_1001F768->v60((dword)-1));
    if (!dword_1001F76C)
        return 0;

    dword_1001F770 = reinterpret_cast<MenuAPI2D *>(
        dword_1001F768->v59(dword_1001F768->v50(), 1));
    sub_10011850(dword_1001F770);

    dword_1001F768->v62(1, m_id, 0);

    dword_1001F774 = reinterpret_cast<MenuSoundAPI *>(
        dword_1001F768->v59(dword_1001F768->v50(), 3));
    if (!dword_1001F774)
        return 0;

    dword_1001F778 = dword_1001F768->v59(dword_1001F768->v50(), 4);
    if (!dword_1001F778)
        return 0;

    m_flags = 1;
    dword_1001F464 = (dword)-1;
    m_cursorImage = (dword)-1;

    dword screenSize[2];
    dword_1001F768->v29(screenSize);

    dword_1001DB90.left = 0;
    dword_1001DB90.top = 0;
    dword_1001DB90.right = (LONG)screenSize[0];
    dword_1001DB90.bottom = (LONG)screenSize[1];

    dword_1001F464 = (dword)sub_10011A70(&dword_1001DB90);
    if ((int)dword_1001F464 < 0)
        return 0;

    flt_1001F2DC = (float)screenSize[0] * flt_1001A240;
    flt_1001F320 = (float)screenSize[1] * flt_1001A23C;

    sub_10011870(dword_1001F464);
    sub_10011880(flt_1001F2DC, flt_1001F320);
    sub_10011870(dword_1001F464);

    dword_1001F4A4 = dword_1001F768->v31();
    MENU_GAME_INFO * gameInfo =
        reinterpret_cast<MENU_GAME_INFO *>(dword_1001F4A4);
    const char * language = gameInfo->language;
    if (!gameInfo)
        language = aEnglish;
    strcpy(byte_1001F50C, language);

    char Buffer[256];
    sprintf(Buffer, aResourceIniMen);
    if (!sub_100118A0(Buffer))
    {
        OutputDebugStringA(OutputString);
        return 0;
    }

    lpFileName = new MenuPath(Buffer, unk_1001F7C0, gameInfo->language);
    lpFileName->ReadKey(aCommon, aPath, ReturnedString);
    m_cursorImage = (dword)sub_10011B50(
        lpFileName->GetKey(aCommon_0, aCursor), ReturnedString);

    dword_1001DBFC = new MenuWorld;
    dword_1001DBFC->CheckAll();

    ArgList = new MenuFont(dword_1001F768, dword_1001F770);
    ArgList->m_scale = flt_1001F320;

    dword_1001F788 = new MainMenuWindow;
    dword_1001F78C = new OptionsWindow;
    dword_1001F790 = new SaveGameWindow;
    dword_1001F794 = new LoadGameWindow;
    dword_1001F79C = new MessageBoxWindow;
    dword_1001F7A0 = new KeyControlsWindow;
    CreditsWindow * credits = new CreditsWindow;

    dword_1001F4BC[0] = dword_1001F788;
    dword_1001F4BC[1] = dword_1001F78C;
    dword_1001F4BC[2] = dword_1001F790;
    dword_1001F4BC[3] = dword_1001F794;
    dword_1001F4BC[5] = dword_1001F7A0;
    dword_1001F7A4 = credits;
    dword_1001F4BC[6] = credits;

    dword_1001EDF4 = (dword)-1;
    dword_1001F77C = 1;
    dword_1001B7B0 = 0;

    dword_1001DBA0 = sub_10011B50(aTrans137Tga, ReturnedString);
    dword_1001DBF8 = sub_10011B50(aWhite137Tga, ReturnedString);

    lpFileName->ReadKey(aCommon_1, aScrollUp, Buffer);
    dword_1001F47C = sub_10011970(Buffer, aNorTga, ReturnedString);
    dword_1001F480 = sub_10011970(Buffer, aHiTga, ReturnedString);
    dword_1001F484 = sub_10011970(Buffer, aDownTga, ReturnedString);

    lpFileName->ReadKey(aCommon_2, aScrollDown, Buffer);
    dword_1001F490 = sub_10011970(Buffer, aNorTga_0, ReturnedString);
    dword_1001F494 = sub_10011970(Buffer, aHiTga_0, ReturnedString);
    dword_1001F498 = sub_10011970(Buffer, aDownTga_0, ReturnedString);

    for (int i = 0; i < 3; ++i)
    {
        sprintf(Buffer, aScrollPolzunD, i);
        const char * sliderName = lpFileName->GetKey(aCommon_3, Buffer);
        unk_1001F468[i] = (dword)sub_10011B50(sliderName, ReturnedString);
    }

    dword_1001F768->v77(1, 0);
    dword_1001F774->v09(1.0f);
    sub_10012F2D((int)GetTickCount());
    return 1;
}

// 0x10006120
dword MenuEntity::Realize(dword delta)
{
    if (!dword_1001F7A8)
    {
        dword_1001F7A8 = reinterpret_cast<void *>(
            MenuEventOf(dword_1001F76C)(dword_1001F76C, 3013, 5, 0, 0));
        if (!dword_1001F7A8)
            return 0;

        dword_1001B7B4 = (dword)sub_10011B50(aFace0Tga, aFaces);

        MENU_PLAYER * player =
            reinterpret_cast<MENU_PLAYER *>(dword_1001F7A8);
        dword_1001F7AC = reinterpret_cast<dword>(&player->m_profile.items[0]);
        strcpy(aJonhGorynuch, player->m_profile.title);
        dword_1001B7DC = (dword)player->m_profile.timeAccum;
    }

    if (dword_1001F77C)
    {
        bool switchScreen = false;
        if ((int)dword_1001EDF4 < 0)
        {
            switchScreen = true;
        }
        else
        {
            MenuWindowBase * oldWindow =
                dword_1001F4BC[(int)dword_1001EDF4];
            if (oldWindow->m_active)
            {
                unk_1001DBA8.Remove(
                    reinterpret_cast<MenuControl *>(oldWindow));
                switchScreen = true;
            }
        }

        if (switchScreen)
        {
            unk_1001DBA8.Add(reinterpret_cast<MenuControl *>(
                dword_1001F4BC[(int)dword_1001B7B0]));
            dword_1001F77C = 0;
            dword_1001EDF4 = dword_1001B7B0;
        }
    }

    POINT point;
    sub_10011960(&point);
    sub_100118D0();
    unk_1001DBA8.MouseMove((int)delta);

    dword frames = dword_1001F7BC + 1;
    dword_1001F784 = delta;
    dword_1001F7B8 += delta;
    dword_1001F7BC = frames;
    if ((int)dword_1001F7B8 >= 1000)
    {
        dword_1001F7B4 = frames;
        dword_1001F7B8 = 0;
        dword_1001F7BC = 0;
    }
    return 1;
}

// 0x10006280
dword MenuEntity::f4(dword, dword b)
{
    POINT point;
    sub_10011960(&point);
    if (dword_1001F768->v73(b))
        return 0;

    unk_1001DBA8.Update();
    dword_1001F770->v05(0, (dword)-2, dword_1001F464,
                        &dword_1001DB90, &dword_1001DB90, 0);
    return 1;
}

// 0x100062F0
dword MenuEntity::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;
    unk_1001DBA8.Notify((int)message);

    if (head.type == 23)
    {
        dword_1001F774->v09(1.0f);
        dword_1001F7A8 = 0;
        MenuEventOf(dword_1001F76C)(
            dword_1001F76C, 517, 5, 0, aSll,
            strlen(aMain) + 1, aMain_0, 10, 600);
        if ((int)dword_1001B7B0 >= 0)
        {
            dword_1001F77C = 1;
            if ((int)dword_1001EDF4 >= 0)
                dword_1001F4BC[(int)dword_1001EDF4]->Activate();
            dword_1001F768->v77(1, 0);
        }
    }
    return 1;
}

// 0x100063D0
dword MenuEntity::f5(dword a, dword b, dword c)
{
    unk_1001DBA8.Dispatch((int)a, (int)b, (int)c);
    return 1;
}

// 0x10012F2D
int __cdecl sub_10012F2D(int ticks)
{
    dword_1001CFD0 = ticks;
    return ticks;
}
