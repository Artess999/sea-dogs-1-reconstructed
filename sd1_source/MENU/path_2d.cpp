#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "MENU.h"
#include "MENU_path.h"
#include "MENU_2d.h"

// ---------------------------------------------------------------------------
// Empty callback stub used by AttachEditBoxButtons (0x1000EEF0).
// ---------------------------------------------------------------------------
void __fastcall MenuEmptyCallback(void *)
{
}

// ---------------------------------------------------------------------------
// LOCALIZED_PATH
// ---------------------------------------------------------------------------

// 0x1000EF00
LOCALIZED_PATH::LOCALIZED_PATH(const char *file, const char *dir, const char *lang)
{
    GetCurrentDirectoryA(0xFF, m_dir);
    strcat(m_dir, "\\");
    if (dir)
        strcat(m_dir, dir);
    if (file)
        strcat(m_dir, file);

    m_language[0] = 0;
    if (lang)
        strcpy(m_language, lang);

    m_ini[0] = 0;
    if (lang)
        sprintf(m_ini, g_strResourceTextsSIniInterfaceIni, lang);
}

static __inline char *SplitTemplateToken(const char *source, char *out, const char *delim)
{
    if (!source || !out || !delim)
        return 0;
    char *dst = out;
    int remaining = (int)strlen(source);
    while (remaining-- != 0)
    {
        if (*source == *delim)
            break;
        *dst++ = *source++;
    }
    *dst = 0;
    return remaining > 0 ? (char *)(source + 1) : (char *)source;
}

// 0x1000EFE0
void LOCALIZED_PATH::ResolveTemplate(char *source)
{
    char destination[1024];
    char keyName[1024];
    char returned[1024];

    memset(destination, 0, sizeof(destination));
    const char *segment = source;
    const char *p = FindLayoutToken(source, g_strTemplateOpenMarker);
    if (p)
    {
        do
        {
            strncat(destination, segment, (size_t)(p - segment - 1));
            const char *next = SplitTemplateToken(p, keyName, g_strTemplateCloseMarker);
            segment = next;
            returned[0] = 0;
            GetPrivateProfileStringA(g_strIniAppName, keyName, g_strDefaultProfileValue, returned, 0x400, m_ini);
            strcat(destination, returned);
            p = FindLayoutToken(segment, g_strNextTemplateOpenMarker);
        } while (p);
        if (segment)
            strcat(destination, segment);
        strcpy(source, destination);
    }
}

// 0x1000F160
char *LOCALIZED_PATH::GetKeyByName(const char *name)
{
    char *result = m_key;
    m_key[0] = 0;
    if (name)
    {
        sprintf(m_key, g_strS_2, name);
        ResolveTemplate(m_key);
    }
    return result;
}

// 0x1000F1A0
#pragma warning(push)
#pragma warning(disable : 4716)

void LOCALIZED_PATH::ResolveApp(const char *app, char *source)
{
    char returned[1024];
    char destination[1024];
    char expanded[1024];
    char keyName[1024];

    memset(destination, 0, sizeof(destination));
    const char *segment = source;
    const char *p = FindLayoutToken(source, g_strAppOpenMarker);
    if (p)
    {
        do
        {
            strncat(destination, segment, (size_t)(p - segment - 1));
            const char *next = SplitTemplateToken(p, keyName, (const char *)&g_appTokenDelimiter);
            segment = next;
            GetPrivateProfileStringA(app, keyName, (const char *)g_readKeyDefault, returned, 0x400, m_dir);
            ResolveTemplate(returned);
            ResolveApp(app, returned);
            unsigned int out = 0;
            expanded[0] = 0;
            if (returned)
            {
                unsigned int in = 0;
                if (strlen(returned) + 1 != 0)
                {
                    do
                    {
                        char c = returned[in];
                        if (c == '$')
                        {
                            strcat(expanded, m_language);
                            out = (unsigned int)strlen(expanded);
                        }
                        else
                        {
                            expanded[out++] = c;
                        }
                        expanded[out] = 0;
                        ++in;
                    } while (in < strlen(returned) + 1);
                }
                strcpy(returned, expanded);
            }
            strcat(destination, returned);
            p = FindLayoutToken(next, g_strNextAppOpenMarker);
        } while (p);
        if (segment)
            strcat(destination, segment);
        strcpy(source, destination);
    }
}

#pragma warning(pop)

// 0x1000F410
void LOCALIZED_PATH::ReadKey(const char *app, const char *key, char *out)
{
    char expanded[1024];

    GetPrivateProfileStringA(app, key, (const char *)g_readKeyDefault, out, 0x400, m_dir);
    ResolveTemplate(out);
    ResolveApp(app, out);
    unsigned int outCount = 0;
    expanded[0] = 0;
    if (out)
    {
        unsigned int in = 0;
        if (strlen(out) + 1 != 0)
        {
            do
            {
                char c = out[in];
                if (c == '$')
                {
                    strcat(expanded, m_language);
                    outCount = (unsigned int)strlen(expanded);
                    expanded[outCount] = 0;
                }
                else
                {
                    expanded[outCount++] = c;
                    expanded[outCount] = 0;
                }
                ++in;
            } while (in < strlen(out) + 1);
        }
        strcpy(out, expanded);
    }
}

// 0x1000F520
char *LOCALIZED_PATH::GetKey(const char *app, const char *key)
{
    char expanded[1024];
    char *value = m_key;

    GetPrivateProfileStringA(app, key, (const char *)g_getKeyDefault, value, 0x400, m_dir);
    ResolveTemplate(value);
    ResolveApp(app, value);
    unsigned int out = 0;
    expanded[0] = 0;
    if (value)
    {
        unsigned int in = 0;
        if (strlen(value) + 1 != 0)
        {
            do
            {
                char c = value[in];
                if (c == '$')
                {
                    strcat(expanded, m_language);
                    out = (unsigned int)strlen(expanded);
                    expanded[out] = 0;
                }
                else
                {
                    expanded[out++] = c;
                    expanded[out] = 0;
                }
                ++in;
            } while (in < strlen(value) + 1);
        }
        strcpy(value, expanded);
    }
    return value;
}

// 0x1000F640
void LOCALIZED_PATH::GetKey(const char *app, const char *key, char *out)
{
    char expanded[1024];
    char *value = m_key;

    GetPrivateProfileStringA(app, key, (const char *)g_getKeyDefault, value, 0x400, m_dir);
    ResolveTemplate(value);
    ResolveApp(app, value);
    unsigned int outCount = 0;
    expanded[0] = 0;
    if (value)
    {
        unsigned int in = 0;
        if (strlen(value) + 1 != 0)
        {
            do
            {
                char c = value[in];
                if (c == '$')
                {
                    strcat(expanded, m_language);
                    outCount = (unsigned int)strlen(expanded);
                    expanded[outCount] = 0;
                }
                else
                {
                    expanded[outCount++] = c;
                    expanded[outCount] = 0;
                }
                ++in;
            } while (in < strlen(value) + 1);
        }
        strcpy(value, expanded);
    }

    int dst = 0;
    unsigned int i = 0;
    out[0] = 0;
    do
    {
        char c = m_key[i];
        if (c == '\\' && m_key[i + 1] == 'n')
        {
            out[dst++] = '\n';
            i += 2;
        }
        else
        {
            out[dst++] = c;
            ++i;
        }
    } while (i < strlen(m_key));
    out[dst] = 0;
    ResolveTemplate(out);
}

// 0x1000F7A0
void LOCALIZED_PATH::GetText(char *source)
{
    if (source)
    {
        ResolveTemplate(source);
        strcpy(m_key, source);
        int dst = 0;
        source[0] = 0;
        unsigned int i = 0;
        do
        {
            char c = m_key[i];
            if (c == '\\' && m_key[i + 1] == 'n')
            {
                source[dst++] = '\n';
                i += 2;
            }
            else
            {
                source[dst++] = c;
                ++i;
            }
        } while (i < strlen(m_key));
        source[dst] = 0;
    }
}

// 0x1000F830
void LOCALIZED_PATH::WriteKey(const char *app, const char *key, const char *value)
{
    WritePrivateProfileStringA(app, key, value, m_dir);
    WritePrivateProfileStringA(0, 0, 0, m_dir);
}

// 0x1000F860
int LOCALIZED_PATH::GetInt(const char *app, const char *key, int *out)
{
    char expanded[1024];
    char *value = m_key;

    GetPrivateProfileStringA(app, key, (const char *)g_getKeyDefault, value, 0x400, m_dir);
    ResolveTemplate(value);
    ResolveApp(app, value);
    unsigned int outCount = 0;
    expanded[0] = 0;
    if (value)
    {
        for (unsigned int in = 0; in < strlen(value) + 1; ++in)
        {
            char c = value[in];
            if (c == '$')
            {
                strcat(expanded, m_language);
                outCount = (unsigned int)strlen(expanded);
                expanded[outCount] = 0;
            }
            else
            {
                expanded[outCount++] = c;
                expanded[outCount] = 0;
            }
        }
        strcpy(value, expanded);
    }
    return sscanf(value, g_strFormatInt4_2, out, out + 1, out + 2, out + 3);
}

// 0x1000F990
int *LOCALIZED_PATH::GetIntList(const char *app, const char *key, int *out)
{
    char expanded[1024];
    char *value = m_key;

    GetPrivateProfileStringA(app, key, (const char *)g_getKeyDefault, value, 0x400, m_dir);
    ResolveTemplate(value);
    ResolveApp(app, value);
    unsigned int outCount = 0;
    expanded[0] = 0;
    if (value)
    {
        for (unsigned int in = 0; in < strlen(value) + 1; ++in)
        {
            char c = value[in];
            if (c == '$')
            {
                strcat(expanded, m_language);
                outCount = (unsigned int)strlen(expanded);
                expanded[outCount] = 0;
            }
            else
            {
                expanded[outCount++] = c;
                expanded[outCount] = 0;
            }
        }
        strcpy(value, expanded);
    }
    int x;
    int y;
    int width;
    int height;
    sscanf(value, g_strFormatInt4_3, &x, &y, &width, &height);
    out[0] = x;
    out[1] = y;
    out[2] = x + width;
    out[3] = y + height;
    return out;
}

// 0x1000FAE0
void LOCALIZED_PATH::GetRect(const char *app, const char *key, RECT *out, float sx, float sy)
{
    char expanded[1024];
    char *value = m_key;

    GetPrivateProfileStringA(app, key, (const char *)g_getKeyDefault, value, 0x400, m_dir);
    ResolveTemplate(value);
    ResolveApp(app, value);
    unsigned int outCount = 0;
    expanded[0] = 0;
    if (value)
    {
        for (unsigned int in = 0; in < strlen(value) + 1; ++in)
        {
            char c = value[in];
            if (c == '$')
            {
                strcat(expanded, m_language);
                outCount = (unsigned int)strlen(expanded);
                expanded[outCount] = 0;
            }
            else
            {
                expanded[outCount++] = c;
                expanded[outCount] = 0;
            }
        }
        strcpy(value, expanded);
    }
    int x;
    int y;
    int width;
    int height;
    sscanf(value, g_strFormatInt4_3, &x, &y, &width, &height);
    out->left = (LONG)(x * sx);
    out->top = (LONG)(y * sy);
    out->right = (LONG)((width + x) * sx);
    out->bottom = (LONG)((height + y) * sy);
}

// 0x1000FC80
void LOCALIZED_PATH::GetPoint(const char *app, const char *key, int *out, float sx, float sy)
{
    char expanded[1024];
    char *value = m_key;

    GetPrivateProfileStringA(app, key, (const char *)g_getKeyDefault, value, 0x400, m_dir);
    ResolveTemplate(value);
    ResolveApp(app, value);
    unsigned int outCount = 0;
    expanded[0] = 0;
    if (value)
    {
        for (unsigned int in = 0; in < strlen(value) + 1; ++in)
        {
            char c = value[in];
            if (c == '$')
            {
                strcat(expanded, m_language);
                outCount = (unsigned int)strlen(expanded);
                expanded[outCount] = 0;
            }
            else
            {
                expanded[outCount++] = c;
                expanded[outCount] = 0;
            }
        }
        strcpy(value, expanded);
    }
    sscanf(value, g_strFormatInt2_7, out, out + 1);
    out[0] = (int)(out[0] * sx);
    out[1] = (int)(out[1] * sx);
}

// ---------------------------------------------------------------------------
// UI_2D
// ---------------------------------------------------------------------------

// 0x1000FDC0
UI_2D::UI_2D(VAPI *api, void *cookie)
{
    g_menu2dApi = (dword)api;
    m_api = api;
    g_menu2dApi2d = (dword)m_api->GetService(m_api->GetLayerId(), 1);
    g_menu2dSound = (dword)m_api->GetService(m_api->GetLayerId(), 3);
    g_menu2dDispatch = (dword)m_api->GetCoreInterface(0xFFFFFFFF);
    m_active = -1;
    m_widgetCount = 0;
    m_mouseDown = 0;
    m_modal = 0;
    m_closeFlag = 0;
    m_viewportX = 0;
    m_viewportY = 0;
    m_callback = (UI_NOTIFY)cookie;
}

// 0x1000DF00. Defined in the same TU as UI_2D::~UI_2D so /Ob2 inlines the
// trivial base destructor (reference writes the base vptr and deletes).
CControl::~CControl()
{
}

// 0x1000FE60
UI_2D::~UI_2D()
{
    for (int i = 0; i < m_widgetCount; ++i)
    {
        if (m_widgets[i])
            delete m_widgets[i];
    }
    m_active = -1;
    m_widgetCount = 0;
    m_mouseDown = 0;
}

// 0x1000FEC0
void UI_2D::SetViewport(int x, int y)
{
    m_viewportX = x;
    m_viewportY = y;
}

// 0x10011540. Same TU as CControl::~CControl so the explicit base
// destructor call inlines to the reference base-vptr reset; CreateEditBox is
// in path_2d_widgets.cpp so /Ob2 keeps its call out-of-line.
int CScrollBar::Reset()
{
    m_enabled = 1;
    m_pageSize = 0;
    m_callback = 0;
    CControl::~CControl();
    return 0;
}

// 0x10010240
int UI_2D::SelectWidget(CControl *w)
{
    int active = m_active;
    if (active >= 0)
    {
        CControl *old = m_widgets[active];
        if (old != w)
        {
            old->OnNotify();
            m_active = -1;
        }
    }
    int count = m_widgetCount;
    int result = 0;
    if (count > 0)
    {
        for (; result < count; ++result)
        {
            if (m_widgets[result] == w)
            {
                if (m_active == result)
                    return result;
                m_active = result;
            }
        }
    }
    return result;
}

// 0x100102A0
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
    result = m_widgetCount;
    for (int i = 0; i < result; ++i)
    {
        m_widgets[i]->m_result = 0;
        m_widgets[i]->Update();
        result = m_widgetCount;
    }
    m_closeFlag = 0;
    return result;
}

// 0x10010300
int UI_2D::SetModal(int mode)
{
    POINT pt;
    pt.x = 3000;
    pt.y = 3000;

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
            int count = m_widgetCount;
            for (int i = 0; i < count; ++i)
            {
                m_widgets[i]->m_result = 0;
                m_widgets[i]->Update();
                count = m_widgetCount;
            }
            m_closeFlag = 0;
        }
    }
    m_modal = mode;
    return ProcessEvent(&pt, 512, 3000, 3000);
}

// 0x100103C0
int UI_2D::ProcessEvent(POINT *pt, int event, int wParam, int lParam)
{
    if (m_widgetCount <= 0)
        return 1;
    if (m_modal)
        return 1;

    POINT p;
    p.x = pt->x;
    p.y = pt->y;
    p.x -= m_viewportX;
    p.y -= m_viewportY;

    if (m_closeFlag)
    {
        if (m_callback)
            m_callback(this, 0);
        int count = m_widgetCount;
        for (int i = 0; i < count; ++i)
        {
            m_widgets[i]->m_result = 0;
            m_widgets[i]->Update();
            count = m_widgetCount;
        }
        m_closeFlag = 0;
    }

    switch ((unsigned int)event)
    {
        case WM_KEYDOWN:
        {
            if (m_active >= 0)
                m_widgets[m_active]->ProcessMessage((int *)&p, 0x100, wParam, lParam);
            if (wParam == 9)
            {
                int count = m_widgetCount;
                int step = 0;
                if (count >= 0)
                {
                    for (; step <= count && count >= 0; ++step)
                    {
                        int next = m_active + step + 1;
                        if (next >= count)
                            next -= count;
                        CControl *w = m_widgets[next];
                        if (w->m_type == 2 && w->m_inputActive != 0)
                        {
                            if (m_active >= 0)
                                m_widgets[m_active]->OnNotify();
                            m_active = next;
                            break;
                        }
                    }
                }
            }
            break;
        }
        case 0x0F:
        {
            for (int i = 0; i < m_widgetCount; ++i)
                m_widgets[i]->ProcessMessage((int *)&p, 15, wParam, lParam);
            break;
        }
        case WM_CHAR:
        {
            if (m_active >= 0)
                m_widgets[m_active]->ProcessMessage((int *)&p, 0x102, wParam, lParam);
            break;
        }
        case WM_TIMER:
        {
            if (m_active >= 0 && (m_widgets[m_active]->m_flags & 0x10))
                m_widgets[m_active]->ProcessMessage((int *)&p, 0x113, wParam, lParam);
            break;
        }
        case WM_MOUSEMOVE:
        {
            if (m_moveX != p.x || m_moveY != p.y)
            {
                if (m_active < 0 || m_widgets[m_active]->m_type == 2)
                {
                    for (int i = 0; i < m_widgetCount; ++i)
                        m_widgets[i]->ProcessMessage((int *)&p, 512, wParam, lParam);
                }
                else
                {
                    m_widgets[m_active]->ProcessMessage((int *)&p, 512, wParam, lParam);
                }
                m_moveX = p.x;
                m_moveY = p.y;
            }
            break;
        }
        default:
        {
            if (m_active >= 0)
                m_widgets[m_active]->ProcessMessage((int *)&p, event, wParam, lParam);
            break;
        }
        case WM_RBUTTONDOWN:
        {
            for (int i = 0; i < m_widgetCount; ++i)
                m_widgets[i]->ProcessMessage((int *)&p, 516, wParam, lParam);
            break;
        }
        case WM_LBUTTONUP:
        {
            m_mouseDown = 0;
            if (m_active < 0)
            {
                for (int i = 0; i < m_widgetCount; ++i)
                    m_widgets[i]->ProcessMessage((int *)&p, 514, wParam, lParam);
            }
            else
            {
                m_widgets[m_active]->ProcessMessage((int *)&p, 514, wParam, lParam);
                if (m_widgets[m_active]->m_type != 2)
                    m_active = -1;
            }
            break;
        }
        case WM_LBUTTONDOWN:
        {
            m_mouseDown = 1;
            for (int i = 0; i < m_widgetCount; ++i)
            {
                if (m_widgets[i]->ProcessMessage((int *)&p, 513, wParam, lParam))
                {
                    if (m_active >= 0 && m_active != i)
                        m_widgets[m_active]->OnNotify();
                    m_active = i;
                    if (m_widgets[i]->m_type != 2)
                        break;
                }
            }
            break;
        }
    }

    m_drawPos = p;
    return 1;
}
