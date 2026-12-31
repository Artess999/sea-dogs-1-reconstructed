#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "MENU.h"
#include "MENU_path.h"
#include "MENU_2d.h"

void __fastcall MenuEmptyCallback(void *)
{
}

LOCALIZED_PATH::LOCALIZED_PATH(const char *file, const char *dir, const char *lang)
{
    GetCurrentDirectoryA(sizeof(m_dir) - 1, m_dir);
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
        sprintf(m_ini, "RESOURCE\\TEXTS\\%s\\INI\\interface.ini", lang);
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

void LOCALIZED_PATH::ResolveTemplate(char *source)
{
    char destination[1024];
    char keyName[1024];
    char returned[1024];

    memset(destination, 0, sizeof(destination));
    const char *segment = source;
    const char *cursor = FindLayoutToken(source, "#");
    if (cursor)
    {
        do
        {
            strncat(destination, segment, (size_t)(cursor - segment - 1));
            const char *next = SplitTemplateToken(cursor, keyName, g_strTemplateCloseMarker);
            segment = next;
            returned[0] = 0;
            GetPrivateProfileStringA("main", keyName, g_strDefaultProfileValue, returned, sizeof(returned), m_ini);
            strcat(destination, returned);
            cursor = FindLayoutToken(segment, "#");
        } while (cursor);
        if (segment)
            strcat(destination, segment);
        strcpy(source, destination);
    }
}

char *LOCALIZED_PATH::GetKeyByName(const char *name)
{
    char *localizedKey = m_key;
    m_key[0] = 0;
    if (name)
    {
        sprintf(m_key, "#%s#", name);
        ResolveTemplate(m_key);
    }
    return localizedKey;
}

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
    const char *cursor = FindLayoutToken(source, "@");
    if (cursor)
    {
        do
        {
            strncat(destination, segment, (size_t)(cursor - segment - 1));
            const char *next = SplitTemplateToken(cursor, keyName, (const char *)&g_appTokenDelimiter);
            segment = next;
            GetPrivateProfileStringA(app, keyName, g_readKeyDefault, returned, sizeof(returned), m_dir);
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
                        char ch = returned[in];
                        if (ch == '$')
                        {
                            strcat(expanded, m_language);
                            out = (unsigned int)strlen(expanded);
                        }
                        else
                        {
                            expanded[out++] = ch;
                        }
                        expanded[out] = 0;
                        ++in;
                    } while (in < strlen(returned) + 1);
                }
                strcpy(returned, expanded);
            }
            strcat(destination, returned);
            cursor = FindLayoutToken(next, "@");
        } while (cursor);
        if (segment)
            strcat(destination, segment);
        strcpy(source, destination);
    }
}

#pragma warning(pop)

void LOCALIZED_PATH::ReadKey(const char *app, const char *key, char *out)
{
    char expanded[1024];

    GetPrivateProfileStringA(app, key, g_readKeyDefault, out, sizeof(m_key), m_dir);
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
                char ch = out[in];
                if (ch == '$')
                {
                    strcat(expanded, m_language);
                    outCount = (unsigned int)strlen(expanded);
                    expanded[outCount] = 0;
                }
                else
                {
                    expanded[outCount++] = ch;
                    expanded[outCount] = 0;
                }
                ++in;
            } while (in < strlen(out) + 1);
        }
        strcpy(out, expanded);
    }
}

char *LOCALIZED_PATH::GetKey(const char *app, const char *key)
{
    char expanded[1024];
    char *localizedKey = m_key;

    GetPrivateProfileStringA(app, key, g_getKeyDefault, localizedKey, sizeof(m_key), m_dir);
    ResolveTemplate(localizedKey);
    ResolveApp(app, localizedKey);
    unsigned int out = 0;
    expanded[0] = 0;
    if (localizedKey)
    {
        unsigned int in = 0;
        if (strlen(localizedKey) + 1 != 0)
        {
            do
            {
                char ch = localizedKey[in];
                if (ch == '$')
                {
                    strcat(expanded, m_language);
                    out = (unsigned int)strlen(expanded);
                    expanded[out] = 0;
                }
                else
                {
                    expanded[out++] = ch;
                    expanded[out] = 0;
                }
                ++in;
            } while (in < strlen(localizedKey) + 1);
        }
        strcpy(localizedKey, expanded);
    }
    return localizedKey;
}

void LOCALIZED_PATH::GetKey(const char *app, const char *key, char *out)
{
    char expanded[1024];
    char *localizedKey = m_key;

    GetPrivateProfileStringA(app, key, g_getKeyDefault, localizedKey, sizeof(m_key), m_dir);
    ResolveTemplate(localizedKey);
    ResolveApp(app, localizedKey);
    unsigned int outCount = 0;
    expanded[0] = 0;
    if (localizedKey)
    {
        unsigned int in = 0;
        if (strlen(localizedKey) + 1 != 0)
        {
            do
            {
                char ch = localizedKey[in];
                if (ch == '$')
                {
                    strcat(expanded, m_language);
                    outCount = (unsigned int)strlen(expanded);
                    expanded[outCount] = 0;
                }
                else
                {
                    expanded[outCount++] = ch;
                    expanded[outCount] = 0;
                }
                ++in;
            } while (in < strlen(localizedKey) + 1);
        }
        strcpy(localizedKey, expanded);
    }

    int dst = 0;
    unsigned int i = 0;
    out[0] = 0;
    do
    {
        char ch = m_key[i];
        if (ch == '\\' && m_key[i + 1] == 'n')
        {
            out[dst++] = '\n';
            i += 2;
        }
        else
        {
            out[dst++] = ch;
            ++i;
        }
    } while (i < strlen(m_key));
    out[dst] = 0;
    ResolveTemplate(out);
}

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
            char ch = m_key[i];
            if (ch == '\\' && m_key[i + 1] == 'n')
            {
                source[dst++] = '\n';
                i += 2;
            }
            else
            {
                source[dst++] = ch;
                ++i;
            }
        } while (i < strlen(m_key));
        source[dst] = 0;
    }
}

void LOCALIZED_PATH::WriteKey(const char *app, const char *key, const char *value)
{
    WritePrivateProfileStringA(app, key, value, m_dir);
    WritePrivateProfileStringA(0, 0, 0, m_dir);
}

int LOCALIZED_PATH::GetInt(const char *app, const char *key, int *out)
{
    char expanded[1024];
    char *localizedKey = m_key;

    GetPrivateProfileStringA(app, key, g_getKeyDefault, localizedKey, sizeof(m_key), m_dir);
    ResolveTemplate(localizedKey);
    ResolveApp(app, localizedKey);
    unsigned int outCount = 0;
    expanded[0] = 0;
    if (localizedKey)
    {
        for (unsigned int in = 0; in < strlen(localizedKey) + 1; ++in)
        {
            char ch = localizedKey[in];
            if (ch == '$')
            {
                strcat(expanded, m_language);
                outCount = (unsigned int)strlen(expanded);
                expanded[outCount] = 0;
            }
            else
            {
                expanded[outCount++] = ch;
                expanded[outCount] = 0;
            }
        }
        strcpy(localizedKey, expanded);
    }
    return sscanf(localizedKey, "%d,%d,%d,%d", out, out + 1, out + 2, out + 3);
}

int *LOCALIZED_PATH::GetIntList(const char *app, const char *key, int *out)
{
    char expanded[1024];
    char *localizedKey = m_key;

    GetPrivateProfileStringA(app, key, g_getKeyDefault, localizedKey, sizeof(m_key), m_dir);
    ResolveTemplate(localizedKey);
    ResolveApp(app, localizedKey);
    unsigned int outCount = 0;
    expanded[0] = 0;
    if (localizedKey)
    {
        for (unsigned int in = 0; in < strlen(localizedKey) + 1; ++in)
        {
            char ch = localizedKey[in];
            if (ch == '$')
            {
                strcat(expanded, m_language);
                outCount = (unsigned int)strlen(expanded);
                expanded[outCount] = 0;
            }
            else
            {
                expanded[outCount++] = ch;
                expanded[outCount] = 0;
            }
        }
        strcpy(localizedKey, expanded);
    }
    int x;
    int y;
    int width;
    int height;
    sscanf(localizedKey, g_rectFormat, &x, &y, &width, &height);
    out[0] = x;
    out[1] = y;
    out[2] = x + width;
    out[3] = y + height;
    return out;
}

void LOCALIZED_PATH::GetRect(const char *app, const char *key, RECT *out, float sx, float sy)
{
    char expanded[1024];
    char *localizedKey = m_key;

    GetPrivateProfileStringA(app, key, g_getKeyDefault, localizedKey, sizeof(m_key), m_dir);
    ResolveTemplate(localizedKey);
    ResolveApp(app, localizedKey);
    unsigned int outCount = 0;
    expanded[0] = 0;
    if (localizedKey)
    {
        for (unsigned int in = 0; in < strlen(localizedKey) + 1; ++in)
        {
            char ch = localizedKey[in];
            if (ch == '$')
            {
                strcat(expanded, m_language);
                outCount = (unsigned int)strlen(expanded);
                expanded[outCount] = 0;
            }
            else
            {
                expanded[outCount++] = ch;
                expanded[outCount] = 0;
            }
        }
        strcpy(localizedKey, expanded);
    }
    int x;
    int y;
    int width;
    int height;
    sscanf(localizedKey, g_rectFormat, &x, &y, &width, &height);
    out->left = (LONG)(x * sx);
    out->top = (LONG)(y * sy);
    out->right = (LONG)((width + x) * sx);
    out->bottom = (LONG)((height + y) * sy);
}

void LOCALIZED_PATH::GetPoint(const char *app, const char *key, int *out, float sx, float sy)
{
    char expanded[1024];
    char *localizedKey = m_key;

    GetPrivateProfileStringA(app, key, g_getKeyDefault, localizedKey, sizeof(m_key), m_dir);
    ResolveTemplate(localizedKey);
    ResolveApp(app, localizedKey);
    unsigned int outCount = 0;
    expanded[0] = 0;
    if (localizedKey)
    {
        for (unsigned int in = 0; in < strlen(localizedKey) + 1; ++in)
        {
            char ch = localizedKey[in];
            if (ch == '$')
            {
                strcat(expanded, m_language);
                outCount = (unsigned int)strlen(expanded);
                expanded[outCount] = 0;
            }
            else
            {
                expanded[outCount++] = ch;
                expanded[outCount] = 0;
            }
        }
        strcpy(localizedKey, expanded);
    }
    sscanf(localizedKey, "%d,%d", out, out + 1);
    out[0] = (int)(out[0] * sx);
    out[1] = (int)(out[1] * sx);
}

UI_2D::UI_2D(VAPI *api, void *cookie)
{
    g_menu2dApi = (dword)api;
    m_api = api;
    g_menu2dApi2d = (dword)m_api->GetService(m_api->GetLayerId(), 1);
    g_menu2dSound = (dword)m_api->GetService(m_api->GetLayerId(), 3);
    g_menu2dDispatch = (dword)m_api->GetCoreInterface(-1);
    m_active = -1;
    m_widgetCount = 0;
    m_mouseDown = 0;
    m_modal = 0;
    m_closeFlag = 0;
    m_viewportX = 0;
    m_viewportY = 0;
    m_callback = (UI_NOTIFY)cookie;
}

CControl::~CControl()
{
}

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

void UI_2D::SetViewport(int x, int y)
{
    m_viewportX = x;
    m_viewportY = y;
}

int CScrollBar::Reset()
{
    m_enabled = 1;
    m_pageSize = 0;
    m_callback = 0;
    CControl::~CControl();
    return 0;
}

int UI_2D::SelectWidget(CControl *control)
{
    int active = m_active;
    if (active >= 0)
    {
        CControl *old = m_widgets[active];
        if (old != control)
        {
            old->OnNotify();
            m_active = -1;
        }
    }
    int widgetCount = m_widgetCount;
    int result = 0;
    if (widgetCount > 0)
    {
        for (; result < widgetCount; ++result)
        {
            if (m_widgets[result] == control)
            {
                if (m_active == result)
                    return result;
                m_active = result;
            }
        }
    }
    return result;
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
        int widgetCount = m_widgetCount;
        for (int i = 0; i < widgetCount; ++i)
        {
            m_widgets[i]->m_result = 0;
            m_widgets[i]->Update();
            widgetCount = m_widgetCount;
        }
        m_closeFlag = 0;
    }

    switch ((unsigned int)event)
    {
        case WM_KEYDOWN:
        {
            if (m_active >= 0)
                m_widgets[m_active]->ProcessMessage((int *)&localPoint, 0x100, wParam, lParam);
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
            break;
        }
        case WM_PAINT:
        {
            for (int i = 0; i < m_widgetCount; ++i)
                m_widgets[i]->ProcessMessage((int *)&localPoint, WM_PAINT, wParam, lParam);
            break;
        }
        case WM_CHAR:
        {
            if (m_active >= 0)
                m_widgets[m_active]->ProcessMessage((int *)&localPoint, 0x102, wParam, lParam);
            break;
        }
        case WM_TIMER:
        {
            if (m_active >= 0 && (m_widgets[m_active]->m_flags & 0x10))
                m_widgets[m_active]->ProcessMessage((int *)&localPoint, 0x113, wParam, lParam);
            break;
        }
        case WM_MOUSEMOVE:
        {
            if (m_moveX != localPoint.x || m_moveY != localPoint.y)
            {
                if (m_active < 0 || m_widgets[m_active]->m_type == 2)
                {
                    for (int i = 0; i < m_widgetCount; ++i)
                        m_widgets[i]->ProcessMessage((int *)&localPoint, 512, wParam, lParam);
                }
                else
                {
                    m_widgets[m_active]->ProcessMessage((int *)&localPoint, 512, wParam, lParam);
                }
                m_moveX = localPoint.x;
                m_moveY = localPoint.y;
            }
            break;
        }
        default:
        {
            if (m_active >= 0)
                m_widgets[m_active]->ProcessMessage((int *)&localPoint, event, wParam, lParam);
            break;
        }
        case WM_RBUTTONDOWN:
        {
            for (int i = 0; i < m_widgetCount; ++i)
                m_widgets[i]->ProcessMessage((int *)&localPoint, 516, wParam, lParam);
            break;
        }
        case WM_LBUTTONUP:
        {
            m_mouseDown = 0;
            if (m_active < 0)
            {
                for (int i = 0; i < m_widgetCount; ++i)
                    m_widgets[i]->ProcessMessage((int *)&localPoint, 514, wParam, lParam);
            }
            else
            {
                m_widgets[m_active]->ProcessMessage((int *)&localPoint, 514, wParam, lParam);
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
                if (m_widgets[i]->ProcessMessage((int *)&localPoint, 513, wParam, lParam))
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

    m_drawPos = localPoint;
    return 1;
}
