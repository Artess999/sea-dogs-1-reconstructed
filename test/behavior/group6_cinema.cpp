#include "test_framework.h"
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "CINEMA.h"
#include "message_cursor.h"

class Group6CinemaService : public FakeService
{
public:
    Group6CinemaService()
    {
        m_gammaCalls = 0;
        m_boundsCalls = 0;
    }
    virtual void SetGamma(float) { ++m_gammaCalls; }
    virtual float GetBounds(dword, float *, float *)
    {
        ++m_boundsCalls;
        return 0.0f;
    }
    virtual long GetTrack(dword, dword, dword, dword) { return 0; }
    virtual float ComputeAnimation(dword, float) { return 0.0f; }
    int m_gammaCalls;
    int m_boundsCalls;
};

class Group6CinemaVapi : public FakeVapi
{
public:
    Group6CinemaVapi()
    {
        m_sunExists = 0;
        m_sunCreateCount = 0;
        m_sendMessage = 0;
        m_sendDestination = 0;
        m_createDefaultReturn = -1;
        m_entity = 0;
        m_entityHandle = 0;
        m_alphaBlenderId = -1;
        m_loadResourceCalls = 0;
        m_sendMessageReturn = 0;
        memset(m_lastCreatedName, 0, sizeof(m_lastCreatedName));
    }

    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 2)
            return &m_service;
        if (interfaceType == 3)
            return &m_sound;
        return 0;
    }
    virtual void GetScreenSize(void *size)
    {
        long *values = (long *)size;
        values[0] = 800;
        values[1] = 600;
    }
    virtual void *GetCoreInterface(long) { return this; }
    virtual long FindEntityByName(const char *name, const char *)
    {
        if (name && strcmp(name, "cinemasun") == 0)
            return m_sunExists ? 42 : -1;
        if (name && strcmp(name, "alphablender") == 0)
            return m_alphaBlenderId;
        return -1;
    }
    virtual long CreateEntityDefault(const char *name, long, long)
    {
        if (name)
        {
            strncpy(m_lastCreatedName, name, sizeof(m_lastCreatedName) - 1);
            if (strcmp(name, "cinemasun") == 0)
                ++m_sunCreateCount;
        }
        return m_createDefaultReturn;
    }
    virtual dword GetEntity(dword handle) { return handle == (dword)m_entityHandle ? (dword)m_entity : 0; }
    virtual long LoadResourceByName(long, const char *) { ++m_loadResourceCalls; return 5; }
    virtual long __cdecl Send_Message(long message, long destination, long, char *, ...)
    {
        m_sendMessage = message;
        m_sendDestination = destination;
        return m_sendMessageReturn;
    }
    virtual dword __cdecl Send_Command(long, long, long, char *, ...) { return 0; }
    virtual long GetCameraSlotByIndex(long) { return 0; }
    virtual long RemoveCamera(dword) { return 0; }

    Group6CinemaService m_service;
    SOUND_API m_sound;
    int m_sunExists;
    int m_sunCreateCount;
    long m_sendMessage;
    long m_sendDestination;
    long m_createDefaultReturn;
    GAME_ENTITY *m_entity;
    dword m_entityHandle;
    long m_alphaBlenderId;
    int m_loadResourceCalls;
    long m_sendMessageReturn;
    char m_lastCreatedName[64];
};

static void group6WriteInt(FILE *stream, int value)
{
    fwrite(&value, sizeof(value), 1, stream);
}

static void group6WriteDword(FILE *stream, dword value)
{
    fwrite(&value, sizeof(value), 1, stream);
}

static void group6WriteHeader(FILE *stream, dword dataOffset, int eventCount, dword dataEnd, int trackCount)
{
    group6WriteDword(stream, dataOffset);
    group6WriteInt(stream, eventCount);
    group6WriteDword(stream, dataEnd);
    group6WriteInt(stream, trackCount);
}

SD1_TEST(cinema_init_sea_keeps_existing_cinemasun_entity_id)
{
    Group6CinemaVapi api;
    api.m_sunExists = 1;
    CINEMA_FRAME *frame = new CINEMA_FRAME;
    SD1_CHECK_INT(frame->Init(&api), 1);
    CINEMA_RECORD record;
    memset(&record, 0, sizeof(record));
    record.type = CINEMA_EVENT_INIT_SEA;
    frame->ApplyEvent(record, 0);
    SD1_CHECK_INT(api.m_sendMessage, MSG_ENGINE_SET_DATA);
    SD1_CHECK_INT(api.m_sendDestination, 42);
    SD1_CHECK_INT(api.m_sunCreateCount, 0);
    delete frame;
}

SD1_TEST(cinema_frame_init_sets_model_id_a_and_flicker_is_safe)
{
    Group6CinemaVapi api;
    CINEMA_FRAME *frame = new CINEMA_FRAME;
    SD1_CHECK_INT(frame->Init(&api), 1);
    SD1_CHECK(frame->m_modelIdA == -1);
    frame->m_flicker = 1;
    frame->m_state = CINEMA_FRAME_STATE_ACTIVE;
    frame->m_nextTime = -1;
    frame->Execute(16);
    SD1_CHECK(frame->m_modelIdA == -1);
    delete frame;
}

SD1_TEST(cinema_frame_load_model_handles_short_basename_and_null_alpha)
{
    Group6CinemaVapi api;
    GAME_ENTITY *entity = (GAME_ENTITY *)calloc(1, sizeof(GAME_ENTITY));
    api.m_entity = entity;
    api.m_entityHandle = 1;
    api.m_createDefaultReturn = 1;
    CINEMA_FRAME *frame = new CINEMA_FRAME;
    SD1_CHECK_INT(frame->Init(&api), 1);

    CINEMA_MODEL_RECORD shortRecord;
    memset(&shortRecord, 0, sizeof(shortRecord));
    strcpy(shortRecord.path, "a.cff");
    frame->LoadModel(&shortRecord);
    SD1_CHECK_INT(api.m_loadResourceCalls, 1);
    SD1_CHECK_INT(frame->m_modelIdA, -1);
    SD1_CHECK_INT((int)frame->m_modelTexB, 5);
    SD1_CHECK_INT((int)entity->m_flags, 0x402);

    CINEMA_MODEL_RECORD longRecord;
    memset(&longRecord, 0, sizeof(longRecord));
    strcpy(longRecord.path, "folder\\model_a.cff");
    entity->m_flags = 0;
    api.m_alphaBlenderId = 3;
    api.m_sendMessageReturn = 0;
    api.m_loadResourceCalls = 0;
    frame->LoadModel(&longRecord);
    SD1_CHECK_INT(api.m_loadResourceCalls, 1);
    SD1_CHECK(api.m_sendMessage == MSG_ALPHABLENDER_CREATE_ITEM);
    SD1_CHECK_INT(frame->m_modelIdA, 1);
    SD1_CHECK_INT((int)entity->m_flags, 0x802);
    free(entity);
    delete frame;
}

SD1_TEST(cinema_process_message_handles_null_and_terminates_path)
{
    Group6CinemaVapi api;
    CINEMA *cinema = new CINEMA;
    SD1_CHECK_INT(cinema->Init(&api), 1);
    SD1_CHECK_INT(cinema->ProcessMessage((LPBYTE)0), 0);
    char message[256];
    memset(message, 0, sizeof(message));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)message;
    cursor->head.type = MSG_ENGINE_SET_DATA;
    cursor->payload.word.firstWord = CINEMA_MESSAGE_PATH_CAPACITY - 1;
    char *name = (char *)&cursor->payload.word.secondWord;
    for (int i = 0; i < CINEMA_MESSAGE_PATH_CAPACITY - 1; ++i)
        name[i] = 'z';
    SD1_CHECK_INT(cinema->ProcessMessage((LPBYTE)message), 1);
    SD1_CHECK_INT(api.m_service.m_gammaCalls, 1);
    delete cinema;
}

SD1_TEST(cinema_cleanup_frames_and_set_frame_1_are_safe)
{
    Group6CinemaVapi api;
    CINEMA *cinema = new CINEMA;
    SD1_CHECK_INT(cinema->Init(&api), 1);
    cinema->m_frameCount = 2;
    cinema->m_frames[1] = 0;
    cinema->m_currentFrame = 1;
    cinema->Dispatch(CINEMA_EVENT_CLEANUP_FRAMES, 0);
    SD1_CHECK_INT(cinema->m_currentFrame, 0);
    SD1_CHECK_INT(cinema->m_frameCount, 1);
    cinema->Dispatch(CINEMA_EVENT_SET_FRAME_1, 0);
    SD1_CHECK_INT(cinema->m_currentFrame, 0);
    delete cinema;
}

SD1_TEST(cinema_frame_open_file_handles_malformed_and_empty_records)
{
    Group6CinemaVapi api;
    GAME_ENTITY *entity = (GAME_ENTITY *)calloc(1, sizeof(GAME_ENTITY));
    api.m_entity = entity;
    api.m_entityHandle = 1;
    api.m_createDefaultReturn = 1;
    CINEMA_FRAME *frame = new CINEMA_FRAME;
    SD1_CHECK_INT(frame->Init(&api), 1);
    entity->m_pos.x = 7.0f;
    entity->m_pos.y = 8.0f;
    entity->m_pos.z = 9.0f;
    entity->m_dir.x = 1.0f;
    entity->m_dir.y = 2.0f;
    entity->m_dir.z = 3.0f;
    const char *path = "sd1_source\\BUILD\\behavior\\group6_cinema_test.ani";

    DeleteFileA(path);
    FILE *stream = fopen(path, "wb");
    SD1_CHECK(stream != 0);
    if (stream)
    {
        group6WriteHeader(stream, 16, 0, 16, 0);
        fclose(stream);
    }
    frame->OpenFile(path);
    SD1_CHECK_INT(frame->m_trackCount, 0);
    SD1_CHECK(frame->m_tracks == 0);
    SD1_CHECK(frame->m_records == 0);
    SD1_CHECK_NEAR(entity->m_pos.x, 7.0f, 0.0001f);
    SD1_CHECK_NEAR(entity->m_pos.z, 9.0f, 0.0001f);
    SD1_CHECK_NEAR(entity->m_dir.y, 2.0f, 0.0001f);

    stream = fopen(path, "wb");
    if (stream)
    {
        group6WriteHeader(stream, 16, 0, 20, 0);
        group6WriteDword(stream, 0);
        fclose(stream);
    }
    frame->OpenFile(path);
    SD1_CHECK_INT(frame->m_eventCount, 0);
    SD1_CHECK(frame->m_records == 0);
    SD1_CHECK_INT(frame->m_nextTime, -1);

    stream = fopen(path, "wb");
    if (stream)
    {
        group6WriteHeader(stream, 16, 1, 32, 0);
        group6WriteDword(stream, 0);
        group6WriteInt(stream, 1);
        group6WriteDword(stream, 0x1000);
        group6WriteDword(stream, 0);
        fclose(stream);
    }
    frame->OpenFile(path);
    SD1_CHECK(frame->m_records == 0);
    SD1_CHECK_INT(frame->m_nextTime, -1);

    stream = fopen(path, "wb");
    if (stream)
    {
        group6WriteHeader(stream, 16, 1, 32, 0);
        group6WriteDword(stream, CINEMA_EVENT_SET_FOV);
        group6WriteInt(stream, 1);
        group6WriteDword(stream, 4);
        group6WriteDword(stream, 0);
        fclose(stream);
    }
    frame->OpenFile(path);
    SD1_CHECK(frame->m_records != 0);
    SD1_CHECK_INT(frame->m_eventCount, 1);
    SD1_CHECK_INT(frame->m_nextTime, 1);
    DeleteFileA(path);
    free(entity);
    delete frame;
}
