#include "test_framework.h"
#include <windows.h>
#include <new.h>
#include <string.h>
#include "fake_api.h"
#include "Marker.h"
#include "Marker_Element.h"

class MarkerTestApi : public FakeVapi
{
public:
    MarkerTestApi() { entity = 0; }
    virtual dword GetEntity(dword) { return (dword)entity; }
    GAME_ENTITY *entity;
};

class MarkerTestService : public FakeService
{
public:
    virtual long LoadTextureResource(dword) { return 1; }
};

SD1_TEST(marker_element_constructor_initializes_draw_fields)
{
    char storage[sizeof(MARKER_ELEMENT)];
    memset(storage, 0x7F, sizeof(storage));
    MARKER_ELEMENT *element = new (storage) MARKER_ELEMENT;
    SD1_CHECK_NEAR(element->m_baseY, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(element->m_vertex.x, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(element->m_vertex.y, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(element->m_vertex.z, 0.0f, 0.0001f);
    SD1_CHECK_INT(element->m_dead, 1);
}

SD1_TEST(marker_element_missing_target_resets_position)
{
    MarkerTestApi api;
    MarkerTestService service;
    MARKER_ELEMENT element;
    element.m_api = &api;
    element.m_service = &service;
    element.Spawn(99);
    element.m_baseY = 5.0f;
    element.m_vertex.x = 3.0f;
    element.m_vertex.z = 4.0f;
    element.UpdatePosition();
    SD1_CHECK_NEAR(element.m_baseY, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(element.m_vertex.x, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(element.m_vertex.z, 0.0f, 0.0001f);
}

SD1_TEST(marker_process_message_guards_null_data)
{
    MARKER marker;
    SD1_CHECK_INT(marker.ProcessMessage(0), 0);
}
