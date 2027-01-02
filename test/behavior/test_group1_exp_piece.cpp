#include "test_framework.h"
#include <windows.h>
#include <stdarg.h>
#include <string.h>
#include "fake_api.h"
#include "message_cursor.h"
#include "exp_piece/exp_piece.h"

class ExpPieceService : public FakeService
{
public:
    ExpPieceService() : m_traceFraction(1.0f), m_writeNormal(true) {}

    float m_traceFraction;
    bool m_writeNormal;

    virtual float TraceModel(dword, dword, dword, dword, dword, dword normalOut, dword, dword)
    {
        if (m_writeNormal)
        {
            float *normal = (float *)normalOut;
            normal[0] = 0.0f;
            normal[1] = 1.0f;
            normal[2] = 0.0f;
        }
        return m_traceFraction;
    }
};

class ExpPieceVapi : public FakeVapi
{
public:
    ExpPieceVapi()
        : m_sendCount(0), m_eventCount(0), m_eventRef(-99), m_x(0.0), m_y(0.0), m_z(0.0), m_fireEntity(0), m_service(0)
    {
    }

    int m_sendCount;
    int m_eventCount;
    long m_eventRef;
    double m_x;
    double m_y;
    double m_z;
    GAME_ENTITY *m_fireEntity;
    ExpPieceService *m_service;

    virtual void *GetService(long, long)
    {
        return m_service;
    }

    virtual long GetLayerId()
    {
        return 0;
    }

    virtual long LoadResourceByName(long, const char *)
    {
        return 5;
    }

    virtual long CreateEntityDefault(const char *, long, long)
    {
        return 20;
    }

    virtual dword GetEntity(dword handle)
    {
        if (handle == 20)
            return (dword)m_fireEntity;
        return 0;
    }

    virtual long __cdecl Send_Message(long message, long, long, char *fmt, ...)
    {
        if (message == MSG_ENGINE_SET_DATA && fmt && fmt[0] == 'l' && fmt[1] == 'f' && fmt[2] == 'f' && fmt[3] == 'f')
        {
            va_list args;
            va_start(args, fmt);
            m_eventRef = va_arg(args, long);
            m_x = va_arg(args, double);
            m_y = va_arg(args, double);
            m_z = va_arg(args, double);
            va_end(args);
            ++m_eventCount;
        }
        ++m_sendCount;
        return 0;
    }

    virtual void *__cdecl Send_Event_For_Reply(long message, long, long, char *fmt, ...)
    {
        if (message == MSG_ENGINE_SET_DATA && fmt && fmt[0] == 'l' && fmt[1] == 'f' && fmt[2] == 'f' && fmt[3] == 'f')
        {
            va_list args;
            va_start(args, fmt);
            m_eventRef = va_arg(args, long);
            m_x = va_arg(args, double);
            m_y = va_arg(args, double);
            m_z = va_arg(args, double);
            va_end(args);
            ++m_eventCount;
        }
        return (void *)77;
    }
};

SD1_TEST(exp_piece_process_message_keeps_three_coordinates)
{
    ExpPieceService service;
    ExpPieceVapi api;
    api.m_service = &service;
    EXP_PIECE *piece = new EXP_PIECE;
    SD1_CHECK_INT(piece->Init(&api), 1);

    struct
    {
        MESSAGE_HEAD head;
        dword payload[9];
    } message;
    memset(&message, 0, sizeof(message));
    message.head.type = MSG_ENGINE_SET_DATA;
    message.payload[0] = 9;
    float values[6] = {1.5f, 2.5f, 3.5f, 0.0f, 0.0f, 0.0f};
    memcpy(&message.payload[1], values, sizeof(values));
    float scale = 1.0f;
    memcpy(&message.payload[7], &scale, sizeof(scale));
    float spread = 0.0f;
    memcpy(&message.payload[8], &spread, sizeof(spread));

    for (int attempt = 0; attempt < 32 && api.m_eventCount == 0; ++attempt)
        piece->ProcessMessage((LPBYTE)&message);
    SD1_CHECK(api.m_eventCount > 0);
    SD1_CHECK_INT(api.m_eventRef, piece->m_id);
    SD1_CHECK_NEAR(api.m_x, 1.5, 0.0001);
    SD1_CHECK_NEAR(api.m_y, 2.5, 0.0001);
    SD1_CHECK_NEAR(api.m_z, 3.5, 0.0001);
    delete piece;
}

SD1_TEST(exp_piece_execute_fire_event_uses_initialized_identifier)
{
    ExpPieceService service;
    service.m_traceFraction = 0.5f;
    ExpPieceVapi api;
    api.m_service = &service;
    EXP_PIECE *piece = new EXP_PIECE;
    SD1_CHECK_INT(piece->Init(&api), 1);
    piece->m_value[0] = 0.0f;
    piece->m_value[1] = 2.0f;
    piece->m_value[2] = 0.0f;
    piece->m_vx = 4.0f;
    piece->m_vy = 0.0f;
    piece->m_vz = 0.0f;
    piece->m_lifetimeMs = 1000;
    api.m_eventCount = 0;
    SD1_CHECK_INT(piece->Execute(16), 1);
    SD1_CHECK(api.m_eventCount > 0);
    SD1_CHECK_INT(api.m_eventRef, 0);
    delete piece;
}
