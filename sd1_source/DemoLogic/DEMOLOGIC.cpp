#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <fstream.h>
#include "DEMOLOGIC.h"
#include "game_entity.h"
#include "ship_entity.h"
#include "message_cursor.h"

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new DEMOLOGIC;
}

static void CopyTextBounded(char *destination, int capacity, const char *source)
{
    if (capacity <= 0)
    {
        return;
    }
    if (!source)
    {
        source = "";
    }
    strncpy(destination, source, capacity - 1);
    destination[capacity - 1] = 0;
}

DEMOLOGIC::DEMOLOGIC()
{
    m_api = 0;
    m_renderService = 0;
    m_camera = 0;
    unk_90 = 0;
    unk_94 = 0;
    m_viewHandle = -1;
    m_shipCount = 0;
    m_islandCount = 0;
    m_modelCount = 0;
    m_touchPending = 0;
    m_elapsed = 0;
    m_duration = 0;
    m_titleId = -1;
    memset(m_ships, 0, sizeof(m_ships));
    memset(m_shipIds, 0xFF, sizeof(m_shipIds));
    memset(m_islandIds, 0xFF, sizeof(m_islandIds));
    memset(m_modelIds, 0xFF, sizeof(m_modelIds));
}

BOOL APIENTRY DllMain(HANDLE hinst, DWORD reason, LPVOID reserved)
{
    return TRUE;
}

long DEMOLOGIC::Realize(dword, long)
{
    return 1;
}

DEMOLOGIC::~DEMOLOGIC()
{
    if (!m_api)
    {
        return;
    }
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

BOOL DEMOLOGIC::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!m_api)
    {
        return 0;
    }
    m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_renderService)
    {
        return 0;
    }
    m_renderService->SetGamma(0.05f);

    m_api->SetWatcher(1, m_id, 0);
    m_flags = 1;

    int index;
    for (index = 0; index < (int)(DEMOLOGIC_SHIP_COUNT); index++)
    {
        m_ships[index] = 0;
        m_shipIds[index] = -1;
    }
    for (index = 0; index < (int)(DEMOLOGIC_ISLAND_ID_COUNT); index++)
        m_islandIds[index] = -1;
    for (index = 0; index < (int)(DEMOLOGIC_MODEL_ID_COUNT); index++)
        m_modelIds[index] = -1;

    m_modelCount = 0;
    m_islandCount = 0;
    m_shipCount = 0;
    m_titleId = -1;
    m_elapsed = 0;
    m_duration = 0x4E20;

    m_camera = m_api->CreateEntityDefault("camera_follow", 0x200, 0);
    unk_94 = 0;
    unk_90 = 0;

    long screenSize[6];
    m_api->GetScreenSize(screenSize);

    int bandHeight = screenSize[1] * 17 / 100;

    ENGINE_CAMERA_RECORD view;
    view.m_flags = 0x0D;
    view.m_fov = 1.2f;
    memset(&screenSize[3], 0, sizeof(screenSize) / 2);
    view.m_rect.top = bandHeight;
    view.m_rect.right = screenSize[0];
    view.m_rect.bottom = screenSize[1] - bandHeight;
    view.m_rect.left = screenSize[3];
    view.m_entityB = -1;
    view.m_entityA = m_camera;

    m_viewHandle = m_api->AddCamera(&view);

    return 1;
}

long DEMOLOGIC::ProcessMessage(dword msg, dword wparam, dword lparam)
{

    if (msg == WM_KEYDOWN && wparam == VK_ESCAPE)
    {
        void *event = m_api->GetCoreInterface(-1);

        if (event)
        {
            (VAPI_SEND_MESSAGE_OF(event))(event, MSG_CORE_SHOW_INTERFACE, 5, 0, "ss", strlen("menu") + 1, "menu",
                                          strlen(" ") + 1, " ");
        }
    }
    return 1;
}

long DEMOLOGIC::ProcessMessage(LPBYTE pData)
{
    if (!pData)
    {
        return 0;
    }

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;

    if (head.type == MSG_ENGINE_SET_DATA)
    {
        char loadName[0x40];
        dword copyLength = ((MESSAGE_CURSOR *)pData)->payload.word.firstWord;
        if (copyLength >= sizeof(loadName))
        {
            copyLength = sizeof(loadName) - 1;
        }
        memcpy(loadName, &((MESSAGE_CURSOR *)pData)->payload.word.secondWord, copyLength);
        loadName[copyLength] = 0;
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
    SHIP *ship;
    strcpy(path, "Resource\\Desc\\");
    if (strlen(path) + strlen(name) + 4 >= sizeof(path))
    {
        return 0;
    }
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
    file.read((char *)&version, sizeof(version));

    if (version == 1)
    {
        long coordinatorId = m_api->FindEntityByName("coordinator", 0);
        if (coordinatorId < 0)
            coordinatorId = m_api->CreateEntityDefault("coordinator", 0, 0);

        if ((long)m_api->FindEntityByName("touch", 0) >= 0)
        {
            m_api->DeleteEntity(m_api->FindEntityByName("touch", 0));
        }

        m_api->CreateEntityDefault("touch", 5, 0);

        if ((long)m_api->FindEntityByName("sea", 0) < 0)
            m_api->CreateEntityDefault("sea", 0x20, 0);

        if ((long)m_api->FindEntityByName("sky", 0) < 0)
            m_api->CreateEntityDefault("sky", 4, 0);

        long sunId = m_api->FindEntityByName("sun", 0);
        if (sunId < 0)
            sunId = m_api->CreateEntityDefault("sun", 5, 0);

        GAME_ENTITY *touchEntity = (GAME_ENTITY *)m_api->GetEntity(m_api->FindEntityByName("touch", 0));
        if (touchEntity)
        {
            touchEntity->m_active = 0;
        }

        dword marker;
        float sunValue;
        file.read((char *)&marker, sizeof(marker));
        if (marker != 4)
        {
            file.seekg(marker, ios::cur);
        }
        else
        {
            file.read((char *)&sunValue, sizeof(sunValue));

            long sunHandle = m_api->FindEntityByName("sun", 0);
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_DATA, sunHandle, 0, "ffl", (double)sunValue, 0, 0, -1);
        }

        Entity *sunEntity = (Entity *)m_api->GetEntity(sunId);
        if (sunEntity)
            sunEntity->Realize(1, 0);

        Entity *coordinatorEntity = (Entity *)m_api->GetEntity(coordinatorId);
        if (coordinatorEntity)
            coordinatorEntity->Execute(1);

        dword marker2;
        file.read((char *)&marker2, sizeof(marker2));
        if (marker2 != 4)
        {
            file.seekg(marker2, ios::cur);
        }
        else
        {
            file.read((char *)&duration, sizeof(duration));
            m_duration = duration;
        }

        char padBytes[4];
        file.read(padBytes, sizeof(padBytes));

        int recordCount;
        file.read((char *)&recordCount, sizeof(recordCount));
        if (!file || recordCount < 0)
        {
            recordCount = 0;
        }

        for (int recordIndex = 0; recordIndex < recordCount; recordIndex++)
        {
            if (file.peek() == -1)
                break;

            DEMOLOGIC_RECORD record;
            memset(&record, 0, sizeof(record));
            file.read((char *)&record, sizeof(record));
            if (!file)
            {
                break;
            }
            record.name[DEMOLOGIC_RECORD_NAME_CAPACITY - 1] = 0;

            if (record.type == DEMO_RECORD_SHIP)
            {
                if (m_shipCount >= DEMOLOGIC_SHIP_COUNT)
                {
                    continue;
                }
                long shipId = m_api->CreateEntityDefault("Ship", 4, 0);
                if (shipId >= 0)
                {
                    m_shipIds[m_shipCount] = shipId;

                    ship = (SHIP *)m_api->GetEntity(shipId);
                    if (ship)
                    {
                        ship->m_value[0] = record.values[0];
                        ship->m_value[1] = record.values[1];
                        ship->m_value[2] = record.values[2];
                        ship->m_value[3] = record.values[3];
                        ship->m_value[4] = record.values[4];
                        ship->m_value[5] = record.values[5];
                        ship->m_active = 0;

                        PLAYER *shipLogic = new PLAYER;
                        m_ships[m_shipCount] = shipLogic;
                        if (shipLogic)
                        {
                            shipLogic->m_profile.m_nodeHandle = shipId;
                            CopyTextBounded(shipLogic->m_ship.m_model, PLAYER_SHIP_MODEL_CAPACITY, record.name);
                            shipLogic->m_ship.m_hullMax = 100;
                            shipLogic->m_ship.m_hullCur = 100;
                            shipLogic->m_ship.m_hullRatio = 1.0f;
                            ship->m_owner = shipLogic;
                        }

                        double value = (record.flag & 1) ? 0.1f : 0.0f;
                        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_DATA, shipId, 0, "f", value);
                        m_shipCount++;
                    }
                }
            }
            else if (record.type == DEMO_RECORD_ISLAND)
            {
                if (m_islandCount >= DEMOLOGIC_ISLAND_ID_COUNT)
                {
                    continue;
                }
                long islandId = m_api->CreateEntityDefault("island", 2, 0);
                if (islandId >= 0)
                {
                    m_islandIds[m_islandCount] = islandId;
                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_DATA, islandId, 0, "s", strlen(record.name),
                                                  record.name);

                    GAME_ENTITY *island = (GAME_ENTITY *)m_api->GetEntity(islandId);
                    if (island)
                    {
                        island->m_value[0] = record.values[0];
                        island->m_value[1] = record.values[1];
                        island->m_value[2] = record.values[2];
                        island->m_value[3] = record.values[3];
                        island->m_value[4] = record.values[4];
                        island->m_value[5] = record.values[5];
                        m_islandCount++;
                    }
                }
            }
            else if (record.type == DEMO_RECORD_MODEL)
            {
                if (m_modelCount >= DEMOLOGIC_MODEL_ID_COUNT)
                {
                    continue;
                }
                long modelId = m_api->CreateEntityDefault("model", 3, 0);
                if (modelId >= 0)
                {
                    m_modelIds[m_modelCount] = modelId;

                    GAME_ENTITY *model = (GAME_ENTITY *)m_api->GetEntity(modelId);
                    if (model)
                    {
                        long handle = m_api->LoadResourceByName(VAPI_RESOURCE_TYPE_GEOMETRY, record.name);

                        model->m_flags |= 0x402;
                        model->m_handle = handle;
                        model->m_radius = m_renderService->GetBounds(handle, model->m_boundsB.v, model->m_boundsA.v);
                        memset(&model->unk_128, 0, sizeof(model->unk_128));

                        model->m_value[0] = record.values[0];
                        model->m_value[1] = record.values[1];
                        model->m_value[2] = record.values[2];
                        model->m_value[3] = record.values[3];
                        model->m_value[4] = record.values[4];
                        model->m_value[5] = record.values[5];
                        m_modelCount++;
                    }
                }
            }
            else if (record.type == DEMO_RECORD_CAMERA)
            {
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_DATA, m_camera, 0, "ffffff",
                                              (double)record.values[0], (double)record.values[1],
                                              (double)record.values[2], (double)record.values[3],
                                              (double)record.values[4], (double)record.values[5]);
            }
        }

        file.close();

        m_api->GetEntity(m_api->FindEntityByName("touch", 0));

        for (int round = 0; round < 40; round++)
        {
            for (int shipIndex = 0; shipIndex < m_shipCount; shipIndex++)
            {
                SHIP *ship = (SHIP *)m_api->GetEntity(m_shipIds[shipIndex]);
                if (ship)
                {
                    ship->Execute(50);
                    memcpy(&ship->m_bits[1], &ship->m_state.m_pos.y, sizeof(dword));
                }
            }
        }

        m_titleId = m_api->CreateEntityDefault("title", 0x200, 0);
        m_touchPending = 1;
    }

    return 1;
}

void DEMOLOGIC::Cleanup()
{
    if (!m_api)
    {
        return;
    }
    int index;
    for (index = 0; index < m_shipCount; index++)
    {
        SHIP *ship = (SHIP *)m_api->GetEntity(m_shipIds[index]);
        if (ship)
            ship->m_owner = 0;

        m_api->ExecuteChain(m_shipIds[index]);
        m_api->DeleteEntity(m_shipIds[index]);

        if (m_ships[index])
        {
            PLAYER *shipLogic = m_ships[index];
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

long DEMOLOGIC::Execute(dword delta)
{
    m_elapsed += delta;

    if (m_touchPending)
    {
        m_touchPending = 0;

        GAME_ENTITY *touchEntity = (GAME_ENTITY *)m_api->GetEntity(m_api->FindEntityByName("touch", 0));
        if (touchEntity)
        {
            touchEntity->m_active = 1;
        }

        for (int index = 0; index < m_shipCount; index++)
        {
            GAME_ENTITY *touchData = (GAME_ENTITY *)m_api->GetEntity(m_shipIds[index]);
            if (touchData)
                touchData->m_active = 1;
        }
    }

    if (m_elapsed > m_duration)
    {
        void *event = m_api->GetCoreInterface(-1);
        if (event)
        {
            (VAPI_SEND_MESSAGE_OF(event))(event, MSG_CORE_SHOW_INTERFACE, 5, 0, "ss", strlen("menu") + 1, "menu",
                                          strlen(" ") + 1, " ");
        }
    }

    return 1;
}
