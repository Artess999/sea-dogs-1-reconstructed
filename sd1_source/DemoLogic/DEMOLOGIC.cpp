#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <fstream.h>
#include "DEMOLOGIC.h"
#include "message_cursor.h"

union DEMO_SHIP_POS
{
    float pos[6];  // +0x140 .. +0x157

    struct
    {
        float pos0;  // +0x140
        dword unk_144;  // +0x144
        float pos2;  // +0x148
        float pos3;  // +0x14C
        float pos4;  // +0x150
        float pos5;  // +0x154
    } dwordView;
};

struct DEMO_SHIP_DATA : public Entity
{
    byte pad_004[0x14];    // +0x04 .. +0x17
    dword active;          // +0x18
    byte pad_01C[0x34];    // +0x1C .. +0x4F
    DEMOLOGIC_SHIP *ship;  // +0x50
    byte pad_054[0xEC];    // +0x54 .. +0x13F
    DEMO_SHIP_POS pos;     // +0x140 .. +0x157
    byte pad_158[0x28];    // +0x158 .. +0x17F
    dword unk_180;         // +0x180
};

struct DEMO_ISLAND_DATA
{
    void *vptr;         // +0x00
    byte pad_004[0x13C];  // +0x04 .. +0x13F
    float pos[6];       // +0x140 .. +0x157
};

struct DEMO_MODEL_DATA
{
    void *vptr;         // +0x00
    byte pad_004[0x08];  // +0x04 .. +0x0B
    dword flags;        // +0x0C
    dword texture;      // +0x10
    byte pad_014[0xFC];  // +0x14 .. +0x10F
    float boundsA[3];    // +0x110 .. +0x11B
    float boundsB[3];    // +0x11C .. +0x127
    dword unk_128[3];    // +0x128 .. +0x133
    float meshRadius;    // +0x134
    byte pad_138[0x08];  // +0x138 .. +0x13F
    float pos[6];       // +0x140 .. +0x157
};

struct DEMO_TOUCH_DATA
{
    void *vptr;        // +0x00
    byte pad_004[0x14];  // +0x04 .. +0x17
    dword active;        // +0x18
};

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new DEMOLOGIC;
}

BOOL APIENTRY DllMain(HANDLE hinst, DWORD reason, LPVOID reserved)
{
    return TRUE;
}

dword DEMOLOGIC::Realize(dword, dword)
{
    return 1;
}

DEMOLOGIC::~DEMOLOGIC()
{
    Cleanup();

    long entityId = m_api->FindEntityByName("coordinator", 0);
    if (entityId >= 0)
        m_api->DeleteEntity(entityId);
    entityId = m_api->FindEntityByName("touch", 0);
    if (entityId >= 0)
        m_api->DeleteEntity(entityId);
    entityId = m_api->FindEntityByName("sea", 0);
    if (entityId >= 0)
        m_api->DeleteEntity(entityId);
    entityId = m_api->FindEntityByName("sky", 0);
    if (entityId >= 0)
        m_api->DeleteEntity(entityId);
    entityId = m_api->FindEntityByName("sun", 0);
    if (entityId >= 0)
        m_api->DeleteEntity(entityId);
}

dword DEMOLOGIC::Init(void *api)
{
    m_api = (VAPI *)api;
    m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    m_renderService->SetGamma(0.05f);

    m_api->SetWatcher(1, m_id, 0);
    unk_0C = 1;

    for (int index = 0; index < 32; index++)
    {
        m_ships[index] = 0;
        m_shipIds[index] = -1;
    }
    for (index = 0; index < 16; index++)
        m_islandIds[index] = -1;
    for (index = 0; index < 32; index++)
        m_modelIds[index] = -1;

    m_modelCount = 0;
    m_islandCount = 0;
    m_shipCount = 0;
    m_titleId = -1;
    m_elapsed = 0;
    m_duration = 0x4E20;

    m_camera = m_api->CreateEntityDefault("camera_follow", 0x200, 0);
    unk_90 = 0;
    unk_94 = 0;

    long screenSize[6];
    m_api->GetScreenSize(screenSize);
    screenSize[3] = 0;
    screenSize[4] = 0;
    screenSize[5] = 0;

    int bandHeight = screenSize[1] * 17 / 100;

    DEMOLOGIC_VIEW view;
    view.mode = 0x0D;
    view.scale = 1.2f;
    view.handle = m_camera;
    view.unk_0C = -1;
    view.left = 0;
    view.top = bandHeight;
    view.right = screenSize[0];
    view.bottom = screenSize[1] - bandHeight;

    m_viewHandle = m_api->AddCamera(&view);

    return 1;
}

dword DEMOLOGIC::ProcessMessage(dword msg, dword wparam, dword lparam)
{

    if (msg == 0x100 && wparam == 0x1B)
    {
        void *event = m_api->GetCoreInterface(-1);

        if (event)
        {
            (VAPI_SEND_MESSAGE_OF(event))(event, 0xBB9, 5, 0, "ss", strlen("menu") + 1, "menu", strlen(" ") + 1, " ");
        }
    }
    return 1;
}

dword DEMOLOGIC::ProcessMessage(LPBYTE pData)
{
    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;

    if (head.type == 0x0E)
    {
        char loadName[0x40];

        memcpy(loadName, &((MESSAGE_CURSOR *)pData)->payload.word.word1, ((MESSAGE_CURSOR *)pData)->payload.word.word0);
        Load(loadName);
    }
    return 1;
}

dword DEMOLOGIC::Load(const char *name)
{
    m_elapsed = 0;
    m_api->SetWatcher(0, m_camera, 0);

    char path[256];
    long duration;
    DEMO_SHIP_DATA *ship;
    strcpy(path, "Resource\\Desc\\");
    strcat(path, name);

    char *extension = strrchr(path, '.');
    if (extension)
    {
        if (_strcmpi(extension, ".dem") != 0)
            return 0;
    }
    else
    {
        strcat(path, ".dem");
    }

    ifstream file(path, ios::nocreate | ios::binary, filebuf::openprot);

    if (!file)
        return 0;

    dword version;
    file.read((char *)&version, 4);

    if (version == 1)
    {
        long coordinatorId = m_api->FindEntityByName("coordinator", 0);
        if (coordinatorId < 0)
            coordinatorId = m_api->CreateEntityDefault("coordinator", 0, 0);

        if ((long)m_api->FindEntityByName("touch", 0) >= 0)
        {
            long oldTouchId = m_api->FindEntityByName("touch", 0);
            m_api->DeleteEntity(oldTouchId);
        }

        m_api->CreateEntityDefault("touch", 5, 0);

        if ((long)m_api->FindEntityByName("sea", 0) < 0)
            m_api->CreateEntityDefault("sea", 0x20, 0);

        if ((long)m_api->FindEntityByName("sky", 0) < 0)
            m_api->CreateEntityDefault("sky", 4, 0);

        long sunId = m_api->FindEntityByName("sun", 0);
        if (sunId < 0)
            sunId = m_api->CreateEntityDefault("sun", 5, 0);

        DEMO_TOUCH_DATA *touch = (DEMO_TOUCH_DATA *)m_api->GetEntity(m_api->FindEntityByName("touch", 0));
        touch->active = 0;

        dword marker;
        file.read((char *)&marker, 4);
        if (marker == 4)
        {
            float sunValue;
            file.read((char *)&sunValue, 4);

            long sunHandle = m_api->FindEntityByName("sun", 0);
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x0E, sunHandle, 0, "ffl", (double)sunValue, 0, 0, -1);
        }
        else
        {
            file.seekg(marker, ios::cur);
        }

        Entity *sunEntity = (Entity *)m_api->GetEntity(sunId);
        if (sunEntity)
            sunEntity->Realize(1, 0);

        Entity *coordinatorEntity = (Entity *)m_api->GetEntity(coordinatorId);
        if (coordinatorEntity)
            coordinatorEntity->Execute(1);

        dword marker2;
        file.read((char *)&marker2, 4);
        if (marker2 == 4)
        {
            file.read((char *)&duration, 4);
            m_duration = duration;
        }
        else
        {
            file.seekg(marker2, ios::cur);
        }

        char padBytes[4];
        file.read(padBytes, 4);

        int recordCount;
        file.read((char *)&recordCount, 4);

        for (int recordIndex = 0; recordIndex < recordCount; recordIndex++)
        {
            if (file.peek() == -1)
                break;

            DEMOLOGIC_RECORD record;
            file.read((char *)&record, 0x70);

            if (record.type == 1)
            {
                long shipId = m_api->CreateEntityDefault("Ship", 4, 0);
                if (shipId >= 0)
                {
                    m_shipIds[m_shipCount] = shipId;

                    ship = (DEMO_SHIP_DATA *)m_api->GetEntity(shipId);
                    if (ship)
                    {
                        ship->pos.pos[0] = record.values[0];
                        ship->pos.pos[1] = record.values[1];
                        ship->pos.pos[2] = record.values[2];
                        ship->pos.pos[3] = record.values[3];
                        ship->pos.pos[4] = record.values[4];
                        ship->pos.pos[5] = record.values[5];
                        ship->active = 0;

                        DEMOLOGIC_SHIP *shipLogic = new DEMOLOGIC_SHIP;
                        shipLogic->m_body.m_shipId = shipId;
                        m_ships[m_shipCount] = shipLogic;
                        strcpy(shipLogic->m_tail.name, record.name);
                        shipLogic->m_tail.unk_518 = 100;
                        shipLogic->m_tail.unk_51C = 100;
                        shipLogic->m_tail.unk_520 = 1.0f;
                        ship->ship = shipLogic;

                        double value = (record.flag & 1) ? 0.1f : 0.0f;
                        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x0E, shipId, 0, "f", value);
                        m_shipCount++;
                    }
                }
            }
            else if (record.type == 3)
            {
                long islandId = m_api->CreateEntityDefault("island", 2, 0);
                if (islandId >= 0)
                {
                    m_islandIds[m_islandCount] = islandId;
                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x0E, islandId, 0, "s", strlen(record.name), record.name);

                    DEMO_ISLAND_DATA *island = (DEMO_ISLAND_DATA *)m_api->GetEntity(islandId);
                    if (island)
                    {
                        island->pos[0] = record.values[0];
                        island->pos[1] = record.values[1];
                        island->pos[2] = record.values[2];
                        island->pos[3] = record.values[3];
                        island->pos[4] = record.values[4];
                        island->pos[5] = record.values[5];
                        m_islandCount++;
                    }
                }
            }
            else if (record.type == 0)
            {
                long modelId = m_api->CreateEntityDefault("model", 3, 0);
                if (modelId >= 0)
                {
                    m_modelIds[m_modelCount] = modelId;

                    DEMO_MODEL_DATA *model = (DEMO_MODEL_DATA *)m_api->GetEntity(modelId);
                    if (model)
                    {
                        dword handle = m_api->LoadResourceByName(1, record.name);

                        model->flags |= 0x402;
                        model->texture = handle;
                        model->meshRadius = m_renderService->GetBounds(reinterpret_cast<const float &>(handle),
                                                                       PointerBitsToFloat(model->boundsB),
                                                                       PointerBitsToFloat(model->boundsA));
                        model->unk_128[0] = 0;
                        model->unk_128[1] = 0;
                        model->unk_128[2] = 0;

                        model->pos[0] = record.values[0];
                        model->pos[1] = record.values[1];
                        model->pos[2] = record.values[2];
                        model->pos[3] = record.values[3];
                        model->pos[4] = record.values[4];
                        model->pos[5] = record.values[5];
                        m_modelCount++;
                    }
                }
            }
            else if (record.type == 2)
            {
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x0E, m_camera, 0, "ffffff", (double)record.values[0],
                                              (double)record.values[1], (double)record.values[2],
                                              (double)record.values[3], (double)record.values[4],
                                              (double)record.values[5]);
            }
        }

        file.close();

        long touchId = m_api->FindEntityByName("touch", 0);
        (void)m_api->GetEntity(touchId);

        for (int round = 0; round < 40; round++)
        {
            for (int shipIndex = 0; shipIndex < m_shipCount; shipIndex++)
            {
                DEMO_SHIP_DATA *ship = (DEMO_SHIP_DATA *)m_api->GetEntity(m_shipIds[shipIndex]);
                if (ship)
                    ship->Execute(50);
                ship->pos.dwordView.unk_144 = ship->unk_180;
            }
        }

        m_titleId = m_api->CreateEntityDefault("title", 0x200, 0);
        m_touchPending = 1;
    }

    return 1;
}

void DEMOLOGIC::Cleanup()
{
    int index;
    for (index = 0; index < m_shipCount; index++)
    {
        DEMO_SHIP_DATA *ship = (DEMO_SHIP_DATA *)m_api->GetEntity(m_shipIds[index]);
        if (ship)
            ship->ship = 0;

        m_api->ExecuteChain(m_shipIds[index]);
        m_api->DeleteEntity(m_shipIds[index]);

        if (m_ships[index])
        {
            DEMOLOGIC_SHIP *shipLogic = m_ships[index];
            delete shipLogic;
            m_ships[index] = 0;
        }
        m_shipIds[index] = -1;
    }
    m_shipCount = 0;

    for (index = 0; index < m_islandCount; index++)
    {
        m_api->ExecuteChain(m_islandIds[index]);
        m_api->DeleteEntity(m_islandIds[index]);
        m_islandIds[index] = -1;
    }
    m_islandCount = 0;

    for (index = 0; index < m_modelCount; index++)
    {
        m_api->DeleteEntity(m_modelIds[index]);
        m_modelIds[index] = -1;
    }
    m_modelCount = 0;

    if (m_titleId >= 0)
    {
        m_api->DeleteEntity(m_titleId);
        m_titleId = -1;
    }

    if (unk_94)
    {
        operator delete(unk_94);
        unk_94 = 0;
    }
    unk_90 = 0;
}

dword DEMOLOGIC::Execute(dword delta)
{
    m_elapsed += delta;

    if (m_touchPending)
    {
        m_touchPending = 0;

        ((DEMO_TOUCH_DATA *)m_api->GetEntity(m_api->FindEntityByName("touch", 0)))->active = 1;

        for (int index = 0; index < m_shipCount; index++)
        {
            DEMO_TOUCH_DATA *touchData = (DEMO_TOUCH_DATA *)m_api->GetEntity(m_shipIds[index]);
            if (touchData)
                touchData->active = 1;
        }
    }

    if (m_elapsed > m_duration)
    {
        void *event = m_api->GetCoreInterface(-1);
        if (event)
        {
            (VAPI_SEND_MESSAGE_OF(event))(event, 0xBB9, 5, 0, "ss", strlen("menu") + 1, "menu", strlen(" ") + 1, " ");
        }
    }

    return 1;
}
