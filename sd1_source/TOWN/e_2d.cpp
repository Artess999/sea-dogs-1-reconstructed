#include <windows.h>
#include "api2d.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TOWN.h"

UI_2D::UI_2D(VAPI *api, void *cookie)
{
    g_twn2dApi = api;
    m_api = api;
    g_twn2dApi2d = static_cast<API2D *>(m_api->GetService(m_api->GetLayerId(), 1));
    g_twn2dSound = static_cast<SOUND_API *>(m_api->GetService(m_api->GetLayerId(), 3));
    g_twn2dDispatch = static_cast<VAPI_DISPATCH_OBJECT *>(m_api->GetCoreInterface(-1));
    m_active = -1;
    m_widgetCount = 0;
    m_mouseDown = 0;
    m_modal = 0;
    m_closeFlag = 0;
    m_viewportX = 0;
    m_viewportY = 0;
    m_callback = (UI_NOTIFY)cookie;
}

void UI_2D::SetViewport(int x, int y)
{
    m_viewportX = x;
    m_viewportY = y;
}

CButton *UI_2D::CreateButton(int id, RECT *rect, int state, int flags, UI_NOTIFY callback, dword userData)
{
    CButton *button = new CButton((API2D *)m_owner);
    if (!button)
        return 0;
    if (!button->Setup((dword)id, rect, (dword)state, (dword)flags, (UI_NOTIFY)callback, (dword)userData))
    {
        static_cast<CControl *>(button)->~CControl();
        operator delete(button);
        return 0;
    }
    m_widgets[m_widgetCount] = button;
    m_widgets[m_widgetCount]->m_type = 0;
    ++m_widgetCount;
    return button;
}

CEdit *UI_2D::CreateTextPanel(int tag, RECT *rect, FONT *font, const char *fontName, int fontSize, int surface,
                              UI_NOTIFY callback, dword user)
{
    CEdit *editBox = new CEdit;
    if (!editBox)
        return 0;
    editBox->m_font = font;
    if (!editBox->Setup((dword)tag, rect, fontName, fontSize, (dword)surface, (UI_NOTIFY)callback, (dword)user))
    {
        static_cast<CControl *>(editBox)->~CControl();
        operator delete(editBox);
        return 0;
    }
    m_widgets[m_widgetCount] = editBox;
    m_widgets[m_widgetCount++]->m_type = 2;
    return editBox;
}

CScrollBar *UI_2D::CreateEditBox(int id, RECT *rect, int pageSize, UI_NOTIFY callback, dword userData)
{
    CScrollBar *scrollBar = new CScrollBar;
    if (!scrollBar)
        return 0;
    scrollBar->m_flags |= 0x10;
    if (!scrollBar->Setup(id, rect, pageSize, (UI_NOTIFY)callback, (dword)userData))
    {
        scrollBar->Reset();
        operator delete(scrollBar);
        return 0;
    }
    m_widgets[m_widgetCount] = scrollBar;
    m_widgets[m_widgetCount++]->m_type = 1;
    return scrollBar;
}

void UI_2D::AttachEditBoxButtons(CScrollBar *edit, RECT *upRect, RECT *downRect, int state, int extraFlags)
{
    if (!edit)
        return;

    int widgetCount = m_widgetCount;
    int i;
    for (i = 0; i < widgetCount; ++i)
    {
        if (m_widgets[i] == edit)
            break;
    }
    if (i == widgetCount)
        return;

    int flags = extraFlags | 0x10;

    CButton *up = CreateButton(0, upRect, state, flags, (UI_NOTIFY)TWN_NoopCallback, (dword)edit);
    edit->m_scrollUp = up;
    up->SetWidth(60);

    CButton *down = CreateButton(1, downRect, state, flags, (UI_NOTIFY)TWN_NoopCallback, (dword)edit);
    edit->m_scrollDown = down;
    down->SetWidth(60);
}

int UI_2D::Reset()
{
    int result = m_modal;
    if (result)
    {
        m_closeFlag = 1;
        return result;
    }
    if (m_callback)
        m_callback(this, 0);
    int widgetCount = m_widgetCount;
    for (int i = 0; i < widgetCount; ++i)
    {
        m_widgets[i]->m_result = 0;
        m_widgets[i]->Update();
        widgetCount = m_widgetCount;
    }
    m_closeFlag = 0;
    return widgetCount;
}

int UI_2D::SetModal(int mode)
{
    POINT point;
    point.x = 3000;
    point.y = 3000;
    if (mode == 0 && m_modal == 1)
    {
        m_modal = 0;
        if (m_callback)
            m_callback(this, 0);
        if (m_modal)
        {
            m_closeFlag = 1;
        }
        else
        {
            if (m_callback)
                m_callback(this, 0);
            int widgetCount = m_widgetCount;
            for (int i = 0; i < widgetCount; ++i)
            {
                m_widgets[i]->m_result = 0;
                m_widgets[i]->Update();
                widgetCount = m_widgetCount;
            }
            m_closeFlag = 0;
        }
    }
    m_modal = mode;
    return ProcessEvent(&point, 512, 3000, 3000);
}

int UI_2D::ProcessEvent(POINT *point, int event, int wParam, int lParam)
{
    if (m_widgetCount <= 0)
        return 1;
    if (m_modal)
        return 1;

    POINT localPoint;
    localPoint.x = point->x;
    localPoint.y = point->y;
    localPoint.x -= m_viewportX;
    localPoint.y -= m_viewportY;

    if (m_closeFlag)
    {
        if (m_callback)
            m_callback(this, 0);
        for (int i = 0; i < m_widgetCount; ++i)
        {
            m_widgets[i]->m_result = 0;
            m_widgets[i]->Update();
        }
        m_closeFlag = 0;
    }

    switch ((unsigned int)event)
    {
        case WM_LBUTTONDOWN:
        {
            m_mouseDown = 1;
            for (int i = 0; i < m_widgetCount; ++i)
            {
                if (m_widgets[i]->ProcessMessage((int *)&localPoint, WM_LBUTTONDOWN, wParam, lParam))
                {
                    if (m_active >= 0 && m_active != i)
                        m_widgets[m_active]->OnNotify();
                    m_active = i;
                    if (m_widgets[i]->m_type != 2)
                        break;
                }
            }
        }
        break;
        case WM_LBUTTONUP:
        {
            m_mouseDown = 0;
            if (m_active < 0)
            {
                for (int i = 0; i < m_widgetCount; ++i)
                    m_widgets[i]->ProcessMessage((int *)&localPoint, WM_LBUTTONUP, wParam, lParam);
            }
            else
            {
                m_widgets[m_active]->ProcessMessage((int *)&localPoint, WM_LBUTTONUP, wParam, lParam);
                if (m_widgets[m_active]->m_type != 2)
                    m_active = -1;
            }
        }
        break;
        case WM_RBUTTONDOWN:
        {
            for (int i = 0; i < m_widgetCount; ++i)
                m_widgets[i]->ProcessMessage((int *)&localPoint, WM_RBUTTONDOWN, wParam, lParam);
        }
        break;
        case WM_MOUSEMOVE:
        {
            if (m_moveX != localPoint.x || m_moveY != localPoint.y)
            {
                if (m_active < 0 || m_widgets[m_active]->m_type == 2)
                {
                    for (int i = 0; i < m_widgetCount; ++i)
                        m_widgets[i]->ProcessMessage((int *)&localPoint, WM_MOUSEMOVE, wParam, lParam);
                }
                else
                {
                    m_widgets[m_active]->ProcessMessage((int *)&localPoint, WM_MOUSEMOVE, wParam, lParam);
                }
                m_moveX = localPoint.x;
                m_moveY = localPoint.y;
            }
        }
        break;
        case WM_TIMER:
            if (m_active >= 0 && (m_widgets[m_active]->m_flags & 0x10))
                m_widgets[m_active]->ProcessMessage((int *)&localPoint, WM_TIMER, wParam, lParam);
            break;
        case WM_CHAR:
            if (m_active >= 0)
                m_widgets[m_active]->ProcessMessage((int *)&localPoint, WM_CHAR, wParam, lParam);
            break;
        case WM_PAINT:
        {
            for (int i = 0; i < m_widgetCount; ++i)
                m_widgets[i]->ProcessMessage((int *)&localPoint, WM_PAINT, wParam, lParam);
        }
        break;
        case WM_KEYDOWN:
        {
            if (m_active >= 0)
                m_widgets[m_active]->ProcessMessage((int *)&localPoint, WM_KEYDOWN, wParam, lParam);
            if (wParam == 9)
            {
                int widgetCount = m_widgetCount;
                int step = 0;
                if (widgetCount >= 0)
                {
                    for (; step <= widgetCount && widgetCount >= 0; ++step)
                    {
                        int next = m_active + step + 1;
                        if (next >= widgetCount)
                            next -= widgetCount;
                        CControl *control = m_widgets[next];
                        if (control->m_type == 2 && control->m_inputActive != 0)
                        {
                            if (m_active >= 0)
                                m_widgets[m_active]->OnNotify();
                            m_active = next;
                            break;
                        }
                    }
                }
            }
        }
        break;
        default:
            if (m_active >= 0)
                m_widgets[m_active]->ProcessMessage((int *)&localPoint, event, wParam, lParam);
            break;
    }

    m_drawPos = localPoint;
    return 1;
}

int __fastcall TWN_RegisterApi2D(API2D *api2d)
{
    g_renderer = api2d;
    for (int i = 0; i < (int)(UI_TRACKED_SURFACE_CAPACITY); ++i)
        g_trackedSurfaces[i] = (dword)-1234;
    return -1234;
}

void __fastcall TWN_SetCurrentSurface(dword surface)
{
    g_currentSurface = surface;
}

void __stdcall TWN_SetScale(float sx, float sy)
{
    g_scaleX = sx;
    g_scaleY = sy;
}

int __fastcall TWN_FileExists(const char *name)
{
    FILE *file = fopen(name, "r");
    if (file)
    {
        fclose(file);
        return 1;
    }
    return 0;
}

int TWN_BlitBackground()
{
    RECT src;
    RECT dst;
    int surface = g_draggedSurface;
    int dy = (int)g_dragOffsetY;
    int dx = (int)g_dragOffsetX;
    if (surface >= 0)
    {
        g_renderer->GetSpriteRect(surface, &src);
        dst = src;
        OffsetRect(&dst, dx, dy);
        TWN_ClipScreenRects(&src, &dst);
        return (int)g_renderer->DrawSpriteBlend(0, g_currentSurface, surface, &dst, &src, 0);
    }
}

void __fastcall TWN_ScaleRect(RECT *rect)
{
    rect->left = (int)(rect->left * g_scaleX);
    rect->right = (int)(rect->right * g_scaleX);
    rect->top = (int)(rect->top * g_scaleY);
    rect->bottom = (int)(rect->bottom * g_scaleY);
}

int __fastcall TWN_LoadImageVariant(const char *name, const char *suffix, const char *prefix)
{
    char base[256];
    char buffer[256];
    TWN_SplitToken(name, base, &g_assetDelimiter);
    sprintf(buffer, "%s%s", base, suffix);
    return TWN_LoadImage(buffer, prefix);
}

void TWN_ReleaseSurfaces()
{
    for (int i = 0; i < (int)g_trackedSurfaceCount; ++i)
    {
        if ((int)g_trackedSurfaces[i] >= 0)
            g_renderer->ReleaseSprite(g_trackedSurfaces[i]);
    }
    if (g_draggedSurface >= 0)
        g_renderer->ReleaseSprite(g_draggedSurface);
    g_trackedSurfaceCount = 0;
}

int __fastcall TWN_CreateSurface(RECT *rect)
{
    int surfaceIndex = (int)g_renderer->CreateSprite(rect);
    if (surfaceIndex >= 0)
    {
        dword index = g_trackedSurfaceCount;
        g_trackedSurfaces[index] = (dword)surfaceIndex;
        g_trackedSurfaceCount = index + 1;
    }
    return surfaceIndex;
}

int __fastcall TWN_CreateImage(const char *name, const char *prefix)
{
    char path[256];
    memcpy(path, &g_pathPrefixWordA, sizeof(g_pathPrefixWordA));
    memset(path + sizeof(g_pathPrefixWordA), 0, sizeof(path) - sizeof(g_pathPrefixWordA) - 1);
    strcat(path, prefix);
    strcat(path, name);
    if (!strlen(path))
        return -1;
    return (int)g_renderer->LoadSprite(path);
}

int __fastcall TWN_LoadImage(const char *name, const char *prefix)
{
    char path[256];
    memcpy(path, &g_pathPrefixWordB, sizeof(g_pathPrefixWordB));
    memset(path + sizeof(g_pathPrefixWordB), 0, sizeof(path) - sizeof(g_pathPrefixWordB) - 1);
    strcat(path, prefix);
    strcat(path, name);
    if (!strlen(path))
        return -1;

    for (int i = 0; i < (int)g_trackedSurfaceCount; ++i)
    {
        if (TWN_FindToken(g_surfacePathCache[i], path))
            return (int)g_trackedSurfaces[i];
    }

    int imageIndex = (int)g_renderer->LoadSprite(path);
    if (imageIndex < 0)
        return -1234;
    dword index = g_trackedSurfaceCount;
    g_trackedSurfaces[index] = (dword)imageIndex;
    CopySurfacePath(g_surfacePathCache[index], path);
    g_trackedSurfaceCount++;
    return imageIndex;
}

void __fastcall TWN_ReadFile(const char *name, void *destinationBuffer, size_t size)
{
    memset(destinationBuffer, 0, size);
    FILE *file = fopen(name, "rb");
    if (file)
    {
        fread(destinationBuffer, size, 1, file);
        fclose(file);
    }
}

const char *__fastcall TWN_SplitToken(const char *source, char *out, const char *delim)
{
    if (!source || !out || !delim)
        return 0;
    char *dst = out;
    int length = (int)strlen(source);
    while (length--)
    {
        char delimiter = *delim;
        if (*source == delimiter)
            break;
        *dst++ = *source++;
    }
    *dst = 0;
    return length > 0 ? source + 1 : source;
}

void __fastcall TWN_ClipScreenRects(RECT *src, RECT *dst)
{
    int screenWidth = (int)(g_scaleX * 800.0f + 0.3f);
    int screenHeight = (int)(g_scaleY * 600.0f + 0.3f);
    int dstLeft = dst->left;
    int dstTop = dst->top;
    int width = dst->right - dst->left;
    int height = dst->bottom - dst->top;
    float scaleX = (float)width / (float)(src->right - src->left);
    float scaleY = (float)height / (float)(src->bottom - src->top);

    if (dstLeft < 0)
    {
        dst->left = 0;
        src->left = (int)((float)src->left - (float)dstLeft * scaleX);
    }
    if (dstTop < 0)
    {
        dst->top = 0;
        src->top = (int)((float)src->top - (float)dstTop * scaleY);
    }
    if (width + dstLeft > screenWidth)
    {
        dst->right = screenWidth;
        src->right = (int)((float)src->right - (float)(dstLeft + width - screenWidth) * scaleX);
    }
    if (dstTop + height > screenHeight)
    {
        dst->bottom = screenHeight;
        src->bottom = (int)((float)src->bottom - (float)(dstTop + height - screenHeight) * scaleY);
    }
}

void __fastcall TWN_ClipRects(RECT *src, RECT *dst, RECT *bounds)
{
    int boundsRight = bounds->right;
    int boundsBottom = bounds->bottom;
    int boundsLeft = bounds->left;
    int boundsTop = bounds->top;
    int dstLeft = dst->left;
    int dstTop = dst->top;
    int dstWidth = dst->right - dst->left;
    int dstHeight = dst->bottom - dst->top;
    int srcRight = src->right;
    int srcLeft = src->left;
    float sourceScaleX = (float)dstWidth / (float)(srcRight - srcLeft);
    int srcBottom = src->bottom;
    int srcTop = src->top;
    float sourceScaleY = (float)dstHeight / (float)(srcBottom - srcTop);
    if (sourceScaleX != 0.0f)
        sourceScaleX = 1.0f / sourceScaleX;
    if (sourceScaleY != 0.0f)
        sourceScaleY = 1.0f / sourceScaleY;
    if (dstLeft < boundsLeft)
    {
        dst->left = boundsLeft;
        src->left = (long)(srcLeft - (dstLeft - boundsLeft) * sourceScaleX);
    }
    if (dstTop < boundsTop)
    {
        dst->top = boundsTop;
        src->top = (long)(srcTop - (dstTop - boundsTop) * sourceScaleY);
    }
    if (dstWidth + dstLeft > boundsRight)
    {
        dst->right = boundsRight;
        src->right = (long)(srcRight - (dstLeft + dstWidth - boundsRight) * sourceScaleX);
    }
    if (dstTop + dstHeight > boundsBottom)
    {
        dst->bottom = boundsBottom;
        src->bottom = (long)(srcBottom - (dstTop + dstHeight - boundsBottom) * sourceScaleY);
    }
}

void __fastcall TWN_Blit(int surface, int x, int y, int blendFlags)
{
    if (surface >= 0)
    {
        RECT src;
        RECT dst;
        g_renderer->GetSpriteRect(surface, &src);
        dst = src;
        OffsetRect(&dst, x, y);
        TWN_ClipScreenRects(&src, &dst);
        g_renderer->DrawSpriteBlend(0, g_currentSurface, surface, &dst, &src, blendFlags);
    }
}

void __fastcall TWN_BlitImage(int surface, int image, int x, int y, int blendFlags)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        RECT dst;
        g_renderer->GetSpriteRect(image, &src);
        dst = src;
        OffsetRect(&dst, x, y);
        TWN_ClipScreenRects(&src, &dst);
        g_renderer->DrawSpriteBlend(0, surface, image, &dst, &src, blendFlags);
    }
}

void __fastcall TWN_BlitRect(int surface, int image, RECT *rect, int blendFlags)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        g_renderer->GetSpriteRect(image, &src);
        TWN_ClipScreenRects(&src, rect);
        g_renderer->DrawSpriteBlend(0, surface, image, rect, &src, blendFlags);
    }
}

void __fastcall TWN_BlitRectOffset(int surface, int image, RECT *rect, int dx, int dy, int blendFlags)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        g_renderer->GetSpriteRect(image, &src);
        OffsetRect(rect, dx, dy);
        TWN_ClipScreenRects(&src, rect);
        g_renderer->DrawSpriteBlend(0, surface, image, rect, &src, blendFlags);
    }
}

void __fastcall TWN_BlitImageRect(int surface, int image, RECT *rect, int dx, int dy, int blendFlags)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src = *rect;
        src.right -= src.left;
        src.left = 0;
        src.bottom -= src.top;
        src.top = 0;
        OffsetRect(&src, dx, dy);
        TWN_ClipScreenRects(rect, &src);
        g_renderer->DrawSpriteBlend(0, surface, image, &src, rect, blendFlags);
    }
}

void __fastcall TWN_BlitScaled(int surface, int image, RECT *rect, int, int, int blendFlags)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src = *rect;
        RECT dst = *rect;
        RECT bounds;
        g_renderer->GetSpriteRect(surface, &bounds);
        TWN_ClipRects(&src, &dst, &bounds);
        g_renderer->DrawSpriteBlend(0, surface, image, &dst, &src, blendFlags);
    }
}

void __fastcall TWN_BlitRects(int surface, int image, RECT *dst, RECT *src, int blendFlags)
{
    if (surface >= -2 && image >= 0)
    {
        TWN_ClipScreenRects(src, dst);
        g_renderer->DrawSpriteBlend(0, surface, image, dst, src, blendFlags);
    }
}

UI_MANAGER::UI_MANAGER()
{
    m_count = 0;
    m_active = -1;
    m_pressed = -1;
    m_redrawAll = 0;
}

UI_MANAGER::~UI_MANAGER()
{
}

void UI_MANAGER::Add(void *widget)
{
    UI_WINDOW_BASE *widgetBase = static_cast<UI_WINDOW_BASE *>(widget);
    if (!widgetBase)
        return;
    int i;
    for (i = 0; i < m_count; ++i)
    {
        if (m_widgets[i] == widgetBase)
        {
            for (int j = i - 1; j >= 0; --j)
                m_widgets[j + 1] = m_widgets[j];
            m_widgets[0] = widgetBase;
            m_active = 0;
            m_pressed = 0;
            return;
        }
    }
    for (int j = m_count - 1; j >= 0; --j)
        m_widgets[j + 1] = m_widgets[j];
    int old = m_count;
    m_widgets[0] = widgetBase;
    m_count = old + 1;
    widgetBase->Show();
    m_active = 0;
    m_pressed = 0;
}

int UI_MANAGER::Remove(void *widget)
{
    UI_WINDOW_BASE *widgetBase = static_cast<UI_WINDOW_BASE *>(widget);
    if (widgetBase && widgetBase->Activate())
    {
        for (int i = 0; i < m_count; ++i)
        {
            if (m_widgets[i] == widgetBase)
            {
                m_active = 0;
                m_pressed = 0;
                for (int j = i; j < m_count; ++j)
                    m_widgets[j] = m_widgets[j + 1];
                m_count = m_count - 1;
                break;
            }
        }
    }
    int result = m_count;
    if (result > 0)
    {
        UI_WINDOW_BASE **widgetCursor = m_widgets;
        do
        {
            (*widgetCursor)->m_refresh = 1;
            ++widgetCursor;
        } while (--result);
    }
    return result;
}

int UI_MANAGER::Update()
{
    if (this->m_count <= 0)
        return 1;
    POINT point;
    TWN_GetCursor(&point);
    int target = -1;
    for (int i = 0; i < this->m_count; ++i)
    {
        UI_WINDOW_BASE *window = this->m_widgets[i];
        RECT rect = window->m_screenRect;
        OffsetRect(&rect, window->m_offsetX, window->m_offsetY);
        if (PtInRect(&rect, point))
        {
            target = i;
            break;
        }
    }
    if (target >= 0)
        this->m_widgets[target]->Input(15, 0, 0);
    for (int j = this->m_count - 1; j >= 0; --j)
    {
        if (this->m_redrawAll)
            this->m_widgets[j]->m_redraw = 1;
        this->m_widgets[j]->Update();
    }
    this->m_redrawAll = 0;
    return 1;
}

int UI_MANAGER::MouseMove(int delta)
{
    if (this->m_count <= 0)
        return 1;
    POINT point;
    TWN_GetCursor(&point);
    int target = 0;
    for (;;)
    {
        if (target >= this->m_count)
        {
            target = -1;
            break;
        }
        UI_WINDOW_BASE *window = this->m_widgets[target];
        RECT rect = window->m_screenRect;
        OffsetRect(&rect, window->m_offsetX, window->m_offsetY);
        if (PtInRect(&rect, point) || this->m_widgets[target]->m_modal)
            break;
        ++target;
    }
    if (this->m_active >= 0)
        target = this->m_active;
    if (this->m_active < 0 && this->m_pressed >= 0)
        target = this->m_pressed;
    if (target >= 0)
    {
        this->m_widgets[target]->MouseMove(delta);
    }
    return 1;
}

int UI_MANAGER::Notify(void *message)
{
    int widgetCount = this->m_count;
    for (int i = widgetCount - 1; i >= 0; --i)
    {
        UI_WINDOW_BASE *window = this->m_widgets[i];
        window->OnNotify(message);
    }
    return 1;
}

void UI_MANAGER::BringToFront(int index)
{
    if (index < 0)
        return;
    if (index >= this->m_count)
        return;
    if (this->m_widgets[0]->m_modal)
        return;
    UI_WINDOW_BASE *target = this->m_widgets[index];
    if (!target->m_canBringToFront)
        return;
    for (int i = 0; i < this->m_count; ++i)
    {
        if (this->m_widgets[i] == target)
        {
            for (int j = i - 1; j >= 0; --j)
                this->m_widgets[j + 1] = this->m_widgets[j];
            this->m_widgets[0] = target;
            return;
        }
    }
    this->m_active = 0;
    this->m_pressed = 0;
}

int UI_MANAGER::Dispatch(int event, int wParam, int lParam)
{
    if (this->m_count <= 0)
        return 1;
    if (event == WM_LBUTTONDOWN)
        this->m_pressed = -1;
    POINT point;
    TWN_GetCursor(&point);
    int index = 0;
    int hit;
    if (this->m_count > 0)
    {
        for (;;)
        {
            if (index >= this->m_count)
            {
                index = -1;
                break;
            }
            UI_WINDOW_BASE *window = this->m_widgets[index];
            RECT rect = window->m_screenRect;
            OffsetRect(&rect, window->m_offsetX, window->m_offsetY);
            if (PtInRect(&rect, point) || this->m_widgets[index]->m_modal)
                break;
            ++index;
        }
        hit = index;
    }
    else
    {
        hit = -1;
    }
    if (this->m_active >= 0)
        hit = this->m_active;
    if (this->m_active < 0 && this->m_pressed >= 0 && event != WM_MOUSEMOVE)
        hit = this->m_pressed;
    if (this->m_widgets[0]->m_modal && hit != 0)
        return 1;
    if (hit >= 0)
    {
        this->m_widgets[hit]->Input(event, wParam, lParam);
    }
    switch (event)
    {
        case WM_LBUTTONDOWN:
        {
            TWN_GetCursor(&point);
            index = 0;
            for (;;)
            {
                if (index >= this->m_count)
                {
                    index = -1;
                    break;
                }
                UI_WINDOW_BASE *window = this->m_widgets[index];
                RECT rect = window->m_screenRect;
                OffsetRect(&rect, window->m_offsetX, window->m_offsetY);
                if (PtInRect(&rect, point) || this->m_widgets[index]->m_modal)
                    break;
                ++index;
            }
            this->BringToFront(index);
            TWN_GetCursor(&point);
            index = 0;
            for (;;)
            {
                if (index >= this->m_count)
                {
                    index = -1;
                    break;
                }
                UI_WINDOW_BASE *window = this->m_widgets[index];
                RECT rect = window->m_screenRect;
                OffsetRect(&rect, window->m_offsetX, window->m_offsetY);
                if (PtInRect(&rect, point) || this->m_widgets[index]->m_modal)
                    break;
                ++index;
            }
            this->m_active = index;
            break;
        }
        case WM_LBUTTONUP:
        {
            this->m_pressed = this->m_active;
            this->m_active = -1;
            break;
        }
    }
    return 1;
}
