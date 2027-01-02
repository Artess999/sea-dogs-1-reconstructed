#include "test_framework.h"
#include <windows.h>
#include <new.h>
#include <string.h>
#include "fake_api.h"
#include "WS_SLIDER.h"
#include "ENGINE/ENGINE_SERVER_TYPES.h"

class Group5SliderService : public FakeService
{
public:
    Group5SliderService()
    {
        textureLoads = 0;
    }

    virtual long LoadTextureResource(dword)
    {
        ++textureLoads;
        return 7;
    }

    int textureLoads;
};

class Group5SliderApi : public FakeVapi
{
public:
    Group5SliderApi()
    {
        service = 0;
        font = 0;
        commandCount = 0;
        messageCount = 0;
        memset(&screen, 0, sizeof(screen));
        screen[0] = 800;
        screen[1] = 600;
    }

    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType) { return interfaceType == 2 ? service : 0; }
    virtual void *GetFont(dword) { return font; }
    virtual void GetScreenSize(void *screenSize)
    {
        long *size = (long *)screenSize;
        size[0] = screen[0];
        size[1] = screen[1];
    }
    virtual long CreateEntityDefault(const char *, long, long) { return 42; }
    virtual long SetWatcher(long, long, long) { return 0; }
    virtual dword __cdecl Send_Command(long, long, long, char *, ...)
    {
        ++commandCount;
        return 0;
    }
    virtual long __cdecl Send_Message(long, long, long, char *, ...)
    {
        ++messageCount;
        return 0;
    }

    Group5SliderService *service;
    ENGINE_FONT_DATA *font;
    long screen[2];
    int commandCount;
    int messageCount;
};

static void prepareSliderApi(Group5SliderApi &api, Group5SliderService &service, ENGINE_FONT_DATA &font)
{
    memset(&font, 0, sizeof(font));
    font.m_fontHeight = 12;
    api.service = &service;
    api.font = &font;
}

SD1_TEST(ws_slider_constructor_initializes_state)
{
    char storage[sizeof(WS_SLIDER)];
    memset(storage, 0x7F, sizeof(storage));
    WS_SLIDER *slider = new (storage) WS_SLIDER;
    SD1_CHECK(slider->m_api == 0);
    SD1_CHECK(slider->m_child == 0);
    SD1_CHECK_INT(slider->m_drag, -1);
    SD1_CHECK_INT(slider->m_knobX, 0);
    SD1_CHECK_INT(slider->m_dragOffset, 0);
    SD1_CHECK_INT(slider->m_ready, 0);
    SD1_CHECK_NEAR(slider->m_rect.left, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(slider->m_rect.right, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(slider->m_fillRect.top, 0.0f, 0.0001f);
    slider->~WS_SLIDER();
}

SD1_TEST(ws_slider_failed_init_destructor_does_not_touch_uninitialized_child)
{
    Group5SliderApi api;
    Group5SliderService service;
    api.service = &service;
    api.font = 0;

    char storage[sizeof(WS_SLIDER)];
    memset(storage, 0x7F, sizeof(storage));
    WS_SLIDER *slider = new (storage) WS_SLIDER;
    SD1_CHECK_INT(slider->Init(&api), 0);
    SD1_CHECK_INT(slider->m_child, 0);
    slider->~WS_SLIDER();
    SD1_CHECK_INT(api.commandCount, 0);
}

SD1_TEST(ws_slider_execute_before_rect_does_nothing)
{
    WS_SLIDER slider;
    slider.m_ready = 0;
    SD1_CHECK_INT(slider.Execute(100), 0);
}

SD1_TEST(ws_slider_empty_range_does_not_divide_by_zero)
{
    Group5SliderApi api;
    Group5SliderService service;
    ENGINE_FONT_DATA font;
    prepareSliderApi(api, service, font);

    WS_SLIDER *slider = new WS_SLIDER;
    SD1_CHECK_INT(slider->Init(&api), 1);
    slider->m_rect.left = 10.0f;
    slider->m_rect.right = 210.0f;
    slider->m_rect.top = 0.0f;
    slider->m_rect.bottom = 20.0f;
    slider->m_handleW = 10;
    slider->m_margin = 0;
    slider->m_min = 5;
    slider->m_max = 5;

    slider->SetValue(5);
    SD1_CHECK_INT(slider->m_value, 5);
    SD1_CHECK_INT(slider->m_knobX, 10);

    slider->m_knobX = 77;
    slider->m_drag = 1;
    POINT point;
    point.x = 120;
    point.y = 10;
    slider->TrackPoint(&point);
    SD1_CHECK_INT(slider->m_value, 5);
    SD1_CHECK_INT(slider->m_knobX, 10);
    delete slider;
}
