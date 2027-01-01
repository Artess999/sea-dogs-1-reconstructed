#include "test_framework.h"

extern char *g_traceBuffer;
extern int g_traceLength;

void ClearTraceBuffer();
void AppendErrorMessage(const char *text);
void SetTraceMessage(const char *text);

char *g_traceBuffer = 0;
int g_traceLength = 0;

SD1_TEST(trace_buffer_append_and_clear)
{
    ClearTraceBuffer();
    SD1_CHECK(g_traceBuffer == 0);
    SD1_CHECK_INT(g_traceLength, 0);

    AppendErrorMessage("hello");
    SD1_CHECK_STR(g_traceBuffer, "hello");
    SD1_CHECK_INT(g_traceLength, 6);

    AppendErrorMessage(" world");
    SD1_CHECK_STR(g_traceBuffer, "hello world");
    SD1_CHECK_INT(g_traceLength, 12);

    AppendErrorMessage(0);
    SD1_CHECK_STR(g_traceBuffer, "hello world");

    ClearTraceBuffer();
    SD1_CHECK(g_traceBuffer == 0);
    SD1_CHECK_INT(g_traceLength, 0);

    AppendErrorMessage("");
    SD1_CHECK_STR(g_traceBuffer, "");
    SD1_CHECK_INT(g_traceLength, 1);
    ClearTraceBuffer();
}

SD1_TEST(set_trace_message_replaces_or_allocates)
{
    ClearTraceBuffer();
    SetTraceMessage(0);
    SD1_CHECK(g_traceBuffer == 0);
    SD1_CHECK_INT(g_traceLength, 0);

    SetTraceMessage("first");
    SD1_CHECK_STR(g_traceBuffer, "first");
    SD1_CHECK_INT(g_traceLength, 6);

    SetTraceMessage("xy");
    SD1_CHECK_STR(g_traceBuffer, "xy");
    SD1_CHECK_INT(g_traceLength, 6);

    SetTraceMessage("a much longer message");
    SD1_CHECK_STR(g_traceBuffer, "a much longer message");
    SD1_CHECK_INT(g_traceLength, 22);

    SetTraceMessage("");
    SD1_CHECK_STR(g_traceBuffer, "");
    SD1_CHECK_INT(g_traceLength, 22);

    ClearTraceBuffer();
}
