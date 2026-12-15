#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <fstream.h>
#include "DEMOLOGIC.h"

union DEMO_SHIP_POS
{
    float pos[6];          // +0x140 .. +0x157
    struct
    {
        float pos0;        // +0x140
        dword f144;        // +0x144
        float pos2;        // +0x148
        float pos3;        // +0x14C
        float pos4;        // +0x150
        float pos5;        // +0x154
    } dwordView;
};

struct DEMO_SHIP_DATA : public Entity
{
    byte  pad04[0x14];     // +0x04 .. +0x17
    dword f18;             // +0x18
    byte  pad1C[0x34];     // +0x1C .. +0x4F
    DEMOLOGIC_SHIP *ship;  // +0x50
    byte  pad54[0xEC];     // +0x54 .. +0x13F
    DEMO_SHIP_POS pos;     // +0x140 .. +0x157
    byte  pad158[0x28];    // +0x158 .. +0x17F
    dword f180;            // +0x180
};

struct DEMO_ISLAND_DATA
{
    void *vptr;            // +0x00
    byte  pad04[0x13C];    // +0x04 .. +0x13F
    float pos[6];          // +0x140 .. +0x157
};

struct DEMO_MODEL_DATA
{
    void *vptr;            // +0x00
    byte  pad04[0x08];     // +0x04 .. +0x0B
    dword flags;           // +0x0C
    dword tex;             // +0x10
    byte  pad14[0xFC];     // +0x14 .. +0x10F
    float a[3];            // +0x110 .. +0x11B
    float b[3];            // +0x11C .. +0x127
    dword zero[3];         // +0x128 .. +0x133
    float result;          // +0x134
    byte  pad138[0x08];    // +0x138 .. +0x13F
    float pos[6];          // +0x140 .. +0x157
};

struct DEMO_TOUCH_DATA
{
    void *vptr;            // +0x00
    byte  pad04[0x14];     // +0x04 .. +0x17
    dword f18;             // +0x18
};

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new DEMOLOGIC;
}

BOOL APIENTRY DllMain(HANDLE hinst, DWORD reason, LPVOID reserved)
{
    (void)hinst;
    (void)reason;
    (void)reserved;
    return TRUE;
}

dword DEMOLOGIC::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

DEMOLOGIC::~DEMOLOGIC()
{
    Cleanup();

    long id = m_api->v42("coordinator", 0);
    if (id >= 0)
        m_api->v37(id);
    id = m_api->v42("touch", 0);
    if (id >= 0)
        m_api->v37(id);
    id = m_api->v42("sea", 0);
    if (id >= 0)
        m_api->v37(id);
    id = m_api->v42("sky", 0);
    if (id >= 0)
        m_api->v37(id);
    id = m_api->v42("sun", 0);
    if (id >= 0)
        m_api->v37(id);
}

dword DEMOLOGIC::Init(void * api)
{
    m_api = (VAPI *)api;
    m_service2 = (SERVICE *)m_api->v59(m_api->v50(2));
    m_service2->v15(0.05f);

    m_api->v62(1, m_04, 0);
    m_0C = 1;

    for (int i = 0; i < 32; i++)
    {
        m_ships[i] = 0;
        m_shipIds[i] = -1;
    }
    for (i = 0; i < 16; i++)
        m_islandIds[i] = -1;
    for (i = 0; i < 32; i++)
        m_modelIds[i] = -1;

    m_modelCount = 0;
    m_islandCount = 0;
    m_shipCount = 0;
    m_titleId = -1;
    m_26C = 0;
    m_270 = 0x4E20;

    m_camera = m_api->v35("camera_follow", 0x200, 0);
    m_90 = 0;
    m_94 = 0;

    long size[6];
    m_api->v29(size);
    size[3] = 0;
    size[4] = 0;
    size[5] = 0;

    int band = size[1] * 17 / 100;

    DEMOLOGIC_VIEW view;
    view.mode = 0x0D;
    view.scale = 1.2f;
    view.handle = m_camera;
    view.f0C = -1;
    view.left = 0;
    view.top = band;
    view.right = size[0];
    view.bottom = size[1] - band;

    m_98 = m_api->v68(&view);

    return 1;
}

dword DEMOLOGIC::f5(dword a, dword b, dword c)
{
    (void)c;

    if (a == 0x100 && b == 0x1B)
    {
        void * ev = m_api->v60((void *)-1);

        if (ev)
        {
            (VAPI_EVENT_OF(ev))(ev, 0xBB9, 5, 0, "ss",
                               strlen("menu") + 1, "menu",
                               strlen(" ") + 1, " ");
        }
    }
    return 1;
}

dword DEMOLOGIC::ProcessMessage(MESSAGE * message)
{
    MESSAGE_HEAD head = message->head;

    if (head.type == 0x0E)
    {
        char buffer[0x40];

        memcpy(buffer, &message->argument, message->reserved);
        Load(buffer);
    }
    return 1;
}

dword DEMOLOGIC::Load(const char * name)
{
    m_26C = 0;
    m_api->v62(0, m_camera, 0);

    char Str[256];
    long timer;
    DEMO_SHIP_DATA *ship;
    strcpy(Str, "Resource\\Desc\\");
    strcat(Str, name);

    char * dot = strrchr(Str, '.');
    if (dot)
    {
        if (_strcmpi(dot, ".dem") != 0)
            return 0;
    }
    else
    {
        strcat(Str, ".dem");
    }

    ifstream f(Str, ios::nocreate | ios::binary, filebuf::openprot);

    if (!f)
        return 0;

    dword version;
    f.read((char *)&version, 4);

    if (version == 1)
    {
        long coordId = m_api->v42("coordinator", 0);
        if (coordId < 0)
            coordId = m_api->v35("coordinator", 0, 0);

        if ((long)m_api->v42("touch", 0) >= 0)
        {
            long old = m_api->v42("touch", 0);
            m_api->v37(old);
        }

        m_api->v35("touch", 5, 0);

        if ((long)m_api->v42("sea", 0) < 0)
            m_api->v35("sea", 0x20, 0);

        if ((long)m_api->v42("sky", 0) < 0)
            m_api->v35("sky", 4, 0);

        long sunId = m_api->v42("sun", 0);
        if (sunId < 0)
            sunId = m_api->v35("sun", 5, 0);

        DEMO_TOUCH_DATA * touch = (DEMO_TOUCH_DATA *)m_api->v40(
            m_api->v42("touch", 0));
        touch->f18 = 0;

        dword marker;
        f.read((char *)&marker, 4);
        if (marker == 4)
        {
            float sunValue;
            f.read((char *)&sunValue, 4);

            long sun = m_api->v42("sun", 0);
            (VAPI_EVENT_OF(m_api))(m_api, 0x0E, sun, 0, "ffl",
                                  (double)sunValue, 0, 0, -1);
        }
        else
        {
            f.seekg(marker, ios::cur);
        }

        Entity * sunEntity = (Entity *)m_api->v40(sunId);
        if (sunEntity)
            sunEntity->f4(1, 0);

        Entity * coord = (Entity *)m_api->v40(coordId);
        if (coord)
            coord->Realize(1);

        dword marker2;
        f.read((char *)&marker2, 4);
        if (marker2 == 4)
        {
            f.read((char *)&timer, 4);
            m_270 = timer;
        }
        else
        {
            f.seekg(marker2, ios::cur);
        }

        char unused[4];
        f.read(unused, 4);

        int count;
        f.read((char *)&count, 4);

        for (int i = 0; i < count; i++)
        {
            if (f.peek() == -1)
                break;

            DEMOLOGIC_RECORD rec;
            f.read((char *)&rec, 0x70);

            if (rec.type == 1)
            {
                long shipId = m_api->v35("Ship", 4, 0);
                if (shipId >= 0)
                {
                    m_shipIds[m_shipCount] = shipId;

                    ship = (DEMO_SHIP_DATA *)m_api->v40(shipId);
                    if (ship)
                    {
                        ship->pos.pos[0] = rec.f[0];
                        ship->pos.pos[1] = rec.f[1];
                        ship->pos.pos[2] = rec.f[2];
                        ship->pos.pos[3] = rec.f[3];
                        ship->pos.pos[4] = rec.f[4];
                        ship->pos.pos[5] = rec.f[5];
                        ship->f18 = 0;

                        DEMOLOGIC_SHIP * logic = new DEMOLOGIC_SHIP;
                        logic->m_body.m_1BC = shipId;
                        m_ships[m_shipCount] = logic;
                        strcpy(logic->m_tail.name, rec.name);
                        logic->m_tail.m_518 = 100;
                        logic->m_tail.m_51C = 100;
                        logic->m_tail.m_520 = 1.0f;
                        ship->ship = logic;

                        double value = (rec.flag & 1) ? 0.1f : 0.0f;
                        (VAPI_EVENT_OF(m_api))(m_api, 0x0E, shipId, 0, "f",
                                              value);
                        m_shipCount++;
                    }
                }
            }
            else if (rec.type == 3)
            {
                long islandId = m_api->v35("island", 2, 0);
                if (islandId >= 0)
                {
                    m_islandIds[m_islandCount] = islandId;
                    (VAPI_EVENT_OF(m_api))(m_api, 0x0E, islandId, 0, "s",
                                          strlen(rec.name), rec.name);

                    DEMO_ISLAND_DATA * island =
                        (DEMO_ISLAND_DATA *)m_api->v40(islandId);
                    if (island)
                    {
                        island->pos[0] = rec.f[0];
                        island->pos[1] = rec.f[1];
                        island->pos[2] = rec.f[2];
                        island->pos[3] = rec.f[3];
                        island->pos[4] = rec.f[4];
                        island->pos[5] = rec.f[5];
                        m_islandCount++;
                    }
                }
            }
            else if (rec.type == 0)
            {
                long modelId = m_api->v35("model", 3, 0);
                if (modelId >= 0)
                {
                    m_modelIds[m_modelCount] = modelId;

                    DEMO_MODEL_DATA * model =
                        (DEMO_MODEL_DATA *)m_api->v40(modelId);
                    if (model)
                    {
                        dword handle = m_api->v06(1, rec.name);

                        model->flags |= 0x402;
                        model->tex = handle;
                        model->result = (float)m_service2->v19(
                            handle, model->b, model->a);
                        model->zero[0] = 0;
                        model->zero[1] = 0;
                        model->zero[2] = 0;

                        model->pos[0] = rec.f[0];
                        model->pos[1] = rec.f[1];
                        model->pos[2] = rec.f[2];
                        model->pos[3] = rec.f[3];
                        model->pos[4] = rec.f[4];
                        model->pos[5] = rec.f[5];
                        m_modelCount++;
                    }
                }
            }
            else if (rec.type == 2)
            {
                (VAPI_EVENT_OF(m_api))(m_api, 0x0E, m_camera, 0, "ffffff",
                                      (double)rec.f[0], (double)rec.f[1],
                                      (double)rec.f[2], (double)rec.f[3],
                                      (double)rec.f[4], (double)rec.f[5]);
            }
        }

        f.close();

        long touchId = m_api->v42("touch", 0);
        (void)m_api->v40(touchId);

        for (int round = 0; round < 40; round++)
        {
            for (int s = 0; s < m_shipCount; s++)
            {
                DEMO_SHIP_DATA * ship =
                    (DEMO_SHIP_DATA *)m_api->v40(m_shipIds[s]);
                if (ship)
                    ship->Realize(50);
                ship->pos.dwordView.f144 = ship->f180;
            }
        }

        m_titleId = m_api->v35("title", 0x200, 0);
        m_268 = 1;
    }

    return 1;
}

void DEMOLOGIC::Cleanup()
{
    int i;
    for (i = 0; i < m_shipCount; i++)
    {
        DEMO_SHIP_DATA * ship =
            (DEMO_SHIP_DATA *)m_api->v40(m_shipIds[i]);
        if (ship)
            ship->ship = 0;

        m_api->v83(m_shipIds[i]);
        m_api->v37(m_shipIds[i]);

        if (m_ships[i])
        {
            DEMOLOGIC_SHIP * logic = m_ships[i];
            delete logic;
            m_ships[i] = 0;
        }
        m_shipIds[i] = -1;
    }
    m_shipCount = 0;

    for (i = 0; i < m_islandCount; i++)
    {
        m_api->v83(m_islandIds[i]);
        m_api->v37(m_islandIds[i]);
        m_islandIds[i] = -1;
    }
    m_islandCount = 0;

    for (i = 0; i < m_modelCount; i++)
    {
        m_api->v37(m_modelIds[i]);
        m_modelIds[i] = -1;
    }
    m_modelCount = 0;

    if (m_titleId >= 0)
    {
        m_api->v37(m_titleId);
        m_titleId = -1;
    }

    if (m_94)
    {
        operator delete(m_94);
        m_94 = 0;
    }
    m_90 = 0;
}

dword DEMOLOGIC::Realize(dword delta)
{
    m_26C += delta;

    if (m_268)
    {
        m_268 = 0;

        ((DEMO_TOUCH_DATA *)m_api->v40(
            m_api->v42("touch", 0)))->f18 = 1;

        for (int i = 0; i < m_shipCount; i++)
        {
            DEMO_TOUCH_DATA * ship =
                (DEMO_TOUCH_DATA *)m_api->v40(m_shipIds[i]);
            if (ship)
                ship->f18 = 1;
        }
    }

    if (m_26C > m_270)
    {
        void * ev = m_api->v60((void *)-1);
        if (ev)
        {
            (VAPI_EVENT_OF(ev))(ev, 0xBB9, 5, 0, "ss",
                               strlen("menu") + 1, "menu",
                               strlen(" ") + 1, " ");
        }
    }

    return 1;
}
