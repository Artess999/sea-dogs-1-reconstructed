#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "RANSACK.h"
#include "RANSACK_2d.h"
#include "RANSACK_path.h"
#include "RANSACK_data.h"
#include "RANSACK_win.h"
#include "RANSACK_widget.h"
#include "RANSACK_ship.h"
#include "RANSACK_trans.h"
#include "RANSACK_entity.h"

inline void * operator new(unsigned int, void * p)
{
    return p;
}

// 0x100022D0
__declspec(dllexport) Entity * CreateEntity(char *)
{
    return new RansackEntity;
}

// 0x10002340
RansackEntity::~RansackEntity()
{
    RansackReleaseSurfaces();
    if (lpFileName)
        delete lpFileName;
    if (ArgList)
        delete ArgList;
    if (dword_1001C058)
        delete static_cast<RansackTransfer *>(dword_1001C058);
    if (dword_1001C05C)
        delete static_cast<RansackShipExchange *>(dword_1001C05C);
    if (dword_1001C060)
        delete static_cast<RansackWindow *>(dword_1001C060);
    if (dword_1001A894)
        delete dword_1001A894;
    dword_1001C038->v69(m_88);
}

// 0x10002410
dword RansackEntity::Init(void * api)
{
    dword_1001C038 = reinterpret_cast<RANSACK_API *>(api);
    if (!api)
        return 0;

    dword_1001C03C = reinterpret_cast<RANSACK_DISPATCH *>(
        dword_1001C038->v60((dword)-1));
    if (!dword_1001C03C)
        return 0;

    RANSACK_API2D * api2d =
        reinterpret_cast<RANSACK_API2D *>(
            dword_1001C038->v59(dword_1001C038->v50(1)));
    dword_1001C040 = api2d;
    if (!api2d)
        return 0;
    RansackRegisterApi2D(api2d);
    dword_1001C038->v62(1, m_id, 0);

    RANSACK_SOUND_API * sound =
        reinterpret_cast<RANSACK_SOUND_API *>(
            dword_1001C038->v59(dword_1001C038->v50(3)));
    dword_1001C044 = sound;
    if (!sound)
        return 0;
    (reinterpret_cast<RANSACK_SOUND_API_VIEW *>(sound))->v09(1.0f);
    (reinterpret_cast<RANSACK_SOUND_API_VIEW *>(sound))->v04(aMain, 1);

    m_flags = 1;
    dword_1001BE34 = (dword)-1;
    m_cursorImage = (dword)-1;

    dword screenSize[2];
    dword_1001C038->v29(screenSize);
    dword_1001A828 = 0;
    dword_1001A82C = 0;
    dword_1001A830 = screenSize[0];
    dword_1001A834 = screenSize[1];
    dword_1001BE34 = (dword)RansackCreateSurface((RECT *)&dword_1001A828);
    if ((int)dword_1001BE34 < 0)
        return 0;

    flt_1001BCAC = (float)screenSize[0] * 0.00125f;
    flt_1001BCF0 = (float)screenSize[1] * 0.0016666667f;
    RansackSetCurrentSurface(dword_1001BE34);
    RansackSetScale(flt_1001BCAC, flt_1001BCF0);
    RansackSetCurrentSurface(dword_1001BE34);
    dword_1001BE74 = (dword)dword_1001C038->v31();

    char Buffer[256];
    char frameBuffer[256];
    sprintf(Buffer, aResourceIniRan);
    if (!RansackFileExists(Buffer))
    {
        OutputDebugStringA(OutputString);
        return 0;
    }

    RANSACK_GAME_INFO * gameInfo = reinterpret_cast<RANSACK_GAME_INFO *>(dword_1001BE74);
    lpFileName = new RansackPath(Buffer, unk_1001C080, gameInfo->m_name);
    lpFileName->ReadKey(aCommon_2, KeyName, ReturnedString);
    const char * cursorPath = lpFileName->GetKey(aCommon_3, aCursor);
    m_cursorImage = (dword)RansackLoadImage(cursorPath, ReturnedString);

    dword_1001A894 = new RansackWorld;
    dword_1001A894->CheckAll();

    ArgList = new RansackFont(dword_1001C038, dword_1001C040);
    ArgList->m_scale = flt_1001BCF0;

    void * transferMem = ::operator new(0xFA4C);
    if (transferMem)
        dword_1001C058 = new (transferMem) RansackTransfer();
    else
        dword_1001C058 = 0;

    void * exchangeMem = ::operator new(0x14084);
    if (exchangeMem)
        dword_1001C05C = new (exchangeMem) RansackShipExchange();
    else
        dword_1001C05C = 0;

    dword_1001C060 = new RansackWindow;

    dword_1001C048 = 1;
    dword_1001BE8C[0] = dword_1001C058;
    dword_1001BE8C[1] = dword_1001C05C;
    dword_1001B8A8 = (dword)-1;
    dword_10018210 = 0;

    for (int row = 0; row < 32; ++row)
    {
        for (int c = 0; c < 8; ++c)
        {
            sprintf(frameBuffer, aFramesSDTga, aUpLine[c], row);
            unk_1001B8AC[row][c] =
                (dword)RansackLoadImage(frameBuffer, unk_1001C084);
        }
    }

    for (int decorRow = 0; decorRow < 10; ++decorRow)
    {
        for (int decorCol = 0; decorCol < 7; ++decorCol)
        {
            sprintf(frameBuffer, aFramesDecorSDT, aLeft[decorCol], decorRow);
            dword_1001BCF4[decorRow][decorCol] =
                (dword)RansackLoadImage(frameBuffer, unk_1001C088);
        }
    }

    dword_1001A838 = (dword)RansackLoadImage(aTrans137Tga, ReturnedString);
    dword_1001A890 = (dword)RansackLoadImage(aWhite137Tga, ReturnedString);

    lpFileName->ReadKey(aCommon_4, aScrollUp, Buffer);
    dword_1001BE4C = (dword)RansackLoadImageVariant(Buffer, aNorTga, ReturnedString);
    dword_1001BE50 = (dword)RansackLoadImageVariant(Buffer, aHiTga, ReturnedString);
    dword_1001BE54 = (dword)RansackLoadImageVariant(Buffer, aDownTga, ReturnedString);
    lpFileName->ReadKey(aCommon_5, aScrollDown, Buffer);
    dword_1001BE60 = (dword)RansackLoadImageVariant(Buffer, aNorTga_0, ReturnedString);
    dword_1001BE64 = (dword)RansackLoadImageVariant(Buffer, aHiTga_0, ReturnedString);
    dword_1001BE68 = (dword)RansackLoadImageVariant(Buffer, aDownTga_0, ReturnedString);

    for (int slider = 0; slider < 3; ++slider)
    {
        sprintf(Buffer, aScrollPolzunD, slider);
        const char * sliderImage = lpFileName->GetKey(aCommon_6, Buffer);
        unk_1001BE38[slider] =
            (dword)RansackLoadImage(sliderImage, ReturnedString);
    }

    dword_1001C038->v77(1, 0);
    srand(GetTickCount());
    return 1;
}

// 0x10002B70
int __fastcall RansackSwitchScreen(int index)
{
    if (index >= 0)
    {
        int active = (int)dword_1001B8A8;
        dword_1001C048 = 1;
        dword_10018210 = (dword)index;
        if (active >= 0)
            return static_cast<RansackWindowBase *>(
                dword_1001BE8C[active])->Activate();
    }
    return 0;
}

// 0x10002BA0
dword RansackEntity::Realize(dword delta)
{
    if (!dword_1001C068)
        return 0;

    if (!dword_1001C064)
    {
        dword_1001C064 = (void *)m_ship;
        if (!dword_1001C064)
            return 0;

        RANSACK_PLAYER * player = reinterpret_cast<RANSACK_PLAYER *>(dword_1001C064);
        dword_1001C06C = (dword)&player->m_profile.items[0];
        strcpy(aJonhGorynuch, player->m_profile.title);
        dword_1001C070 = (dword)&player->m_ship.crewCur;
        dword_10018240 = (dword)player->m_profile.monthCount;

        int shipIndex = -1;
        if (player)
        {
            shipIndex = 0;
            if (dword_1001A894->m_shipCount <= 0)
            {
                shipIndex = -1;
            }
            else
            {
                while (_strcmpi(dword_1001A894->m_ships[shipIndex].filename,
                                player->m_ship.filename))
                {
                    ++shipIndex;
                    if (shipIndex >= dword_1001A894->m_shipCount)
                    {
                        shipIndex = -1;
                        break;
                    }
                }
            }
        }
        dword_10018218 = (dword)shipIndex;

        int targetShipIndex = -1;
        if (dword_1001C068 && dword_1001A894->m_shipCount > 0)
        {
            RANSACK_PLAYER * target = reinterpret_cast<RANSACK_PLAYER *>(dword_1001C068);
            targetShipIndex = 0;
            while (_strcmpi(dword_1001A894->m_ships[targetShipIndex].filename,
                            target->m_ship.filename))
            {
                ++targetShipIndex;
                if (targetShipIndex >= dword_1001A894->m_shipCount)
                {
                    targetShipIndex = -1;
                    break;
                }
            }
        }
        dword_1001821C = (dword)targetShipIndex;
    }

    if (dword_10018210 == 15)
    {
        if (dword_1001C068 && dword_10018CCC)
            (reinterpret_cast<RANSACK_PLAYER *>(dword_1001C068))->m_ship.hullCur = 0;
        RansackEventOf(dword_1001C03C)(dword_1001C03C, 3002, 5, 0, 0);
        return 1;
    }

    if (dword_1001C048)
    {
        if ((int)dword_1001B8A8 < 0)
        {
            unk_1001A840.UiAdd(dword_1001BE8C[dword_10018210]);
            dword_1001C048 = 0;
            dword_1001B8A8 = dword_10018210;
        }
        else
        {
            RansackWindowBase * oldWindow = static_cast<RansackWindowBase *>(
                dword_1001BE8C[dword_1001B8A8]);
            if (oldWindow->m_active)
            {
                unk_1001A840.UiRemove(dword_1001BE8C[dword_1001B8A8]);
                unk_1001A840.UiAdd(dword_1001BE8C[dword_10018210]);
                dword_1001C048 = 0;
                dword_1001B8A8 = dword_10018210;
            }
        }
    }

    POINT Point;
    RansackGetCursor(&Point);
    RansackBlitBackground();
    unk_1001A840.UiMouseMove((int)delta);

    dword frames = dword_1001C07C + 1;
    bool underLimit = (int)(delta + dword_1001C078) < 1000;
    dword_1001C050 = delta;
    dword_1001C078 += delta;
    dword_1001C07C = frames;
    if (!underLimit)
    {
        dword_1001C074 = frames;
        dword_1001C078 = 0;
        dword_1001C07C = 0;
    }
    return 1;
}

// 0x10002DD0
dword RansackEntity::f4(dword, dword b)
{
    POINT Point;
    RansackGetCursor(&Point);
    if (!dword_1001C068)
        return 0;
    if ((reinterpret_cast<RANSACK_API_V73_VIEW *>(dword_1001C038))->v73(b))
        return 0;
    unk_1001A840.UiUpdate();
    dword_1001C040->v05(0, (dword)-2, dword_1001BE34,
                        (RECT *)&dword_1001A828,
                        (RECT *)&dword_1001A828, 0);
    return 1;
}

// 0x10002E50
dword RansackEntity::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;
    unk_1001A840.UiNotify((int)message);
    if (head.type == 23)
    {
        (reinterpret_cast<RANSACK_SOUND_API_VIEW *>(dword_1001C044))->v09(1.0f);
        dword_1001C038->v77(1, 0);
        dword_1001C048 = 1;
        dword_10018210 = 0;
        if ((int)dword_1001B8A8 >= 0)
            static_cast<RansackWindowBase *>(
                dword_1001BE8C[dword_1001B8A8])->Activate();
        (reinterpret_cast<RANSACK_TRANSFER_OVERLAY *>(dword_1001C058))->m_flagE890 = 1;
        return 1;
    }
    if (head.type != 2001)
        return 1;

    dword_1001C068 = (void *)message->reserved;
    if (!dword_1001C068)
        return 1;

    RANSACK_PLAYER * target = reinterpret_cast<RANSACK_PLAYER *>(dword_1001C068);
    target->m_state &= ~2u;
    if (dword_1001C03C && target->m_profile.isPlayer != 2)
    {
        RansackEventOf(dword_1001C03C)(dword_1001C03C, 21, 5, 0,
                                         aLl_1, 2011, target);
        target = reinterpret_cast<RANSACK_PLAYER *>(dword_1001C068);
    }
    target->m_ship.goods[0] = 0;
    target->m_ship.goods[1] = 0;
    target->m_ship.goods[2] = 0;
    return 1;
}

// 0x10002F80 (its shared return-1 epilogue is 0x10002FA2)
dword RansackEntity::f5(dword a, dword b, dword c)
{
    if (dword_1001C068)
        unk_1001A840.UiDispatch((int)a, (int)b, (int)c);
    return 1;
}
