#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "group3_mocks.h"
#include "BINOKULAR.h"

static Group3Service g_service;
static Group3Vapi g_api;

SD1_TEST(group3_binokular_init_checks_api_service_and_texture)
{
    BINOKULAR widget;
    widget.m_id = 0;
    widget.m_serviceId = 0;
    widget.m_flags = 0;
    widget.m_ready = 0;
    widget.m_texture = 0;
    widget.m_api = 0;
    widget.m_service = 0;

    SD1_CHECK_INT(widget.Init(0), 0);

    g_api.m_services[2] = 0;
    SD1_CHECK_INT(widget.Init(&g_api), 0);

    g_api.m_services[2] = &g_service;
    g_service.m_texture = INVALID_TEXTURE;
    SD1_CHECK_INT(widget.Init(&g_api), 0);

    g_service.m_texture = 77;
    SD1_CHECK_INT(widget.Init(&g_api), 1);
    SD1_CHECK_INT(widget.m_texture, 77);
}
