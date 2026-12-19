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
void __fastcall nullsub_1(void *)
{
}

// ---------------------------------------------------------------------------
// MenuPath
// ---------------------------------------------------------------------------

// 0x1000EF00
MenuPath::MenuPath(const char * file, const char * dir, const char * lang)
{
    GetCurrentDirectoryA(0xFF, m_file);
    strcat(m_file, (const char *)&word_1001CE7C);
    if (dir)
        strcat(m_file, dir);
    if (file)
        strcat(m_file, file);

    m_language[0] = 0;
    if (lang)
        strcpy(m_language, lang);

    m_interface[0] = 0;
    if (lang)
        sprintf(m_interface, aResourceTextsS_0, lang);
}

// 0x1000EFE0
const char * MenuPath::ResolveTemplate(char * source)
{
    char destination[1024];
    char keyName[1024];
    char returned[1024];

    memset(destination, 0, sizeof(destination));
    const char * segment = source;
    const char * p = sub_1000EE30(source, asc_1001CEA4);
    const char * result = p;
    if (p)
    {
        do
        {
            strncat(destination, segment, (size_t)(p - segment - 1));
            segment = p;
            if (p && asc_1001CEA8[0])
            {
                unsigned int length = (unsigned int)strlen(p) + 1;
                char * key = keyName;
                int remaining = (int)length - 2;
                if (length != 1)
                {
                    char delim = asc_1001CEA8[0];
                    do
                    {
                        if (*segment == delim)
                            break;
                        *key++ = *segment++;
                    }
                    while (remaining--);
                }
                *key = 0;
                if (remaining > 0)
                    ++segment;
            }
            else
            {
                segment = 0;
            }
            returned[0] = 0;
            GetPrivateProfileStringA(AppName, keyName, Default, returned,
                                     0x400, m_interface);
            strcat(destination, returned);
            p = sub_1000EE30(segment, asc_1001CEB4);
        }
        while (p);
        if (segment)
            strcat(destination, segment);
        result = (const char *)(strlen(destination) + 1);
        memcpy(source, destination, (size_t)result);
    }
    return result;
}

// 0x1000F160
char * MenuPath::GetKeyByName(const char * name)
{
    char * result = m_value;
    m_value[0] = 0;
    if (name)
    {
        sprintf(m_value, aS_4, name);
        ResolveTemplate(m_value);
    }
    return result;
}

// 0x1000F1A0
const char * MenuPath::ResolveApp(const char * app, char * source)
{
    char returned[1024];
    char expanded[1024];
    char destination[1024];
    char keyName[1024];

    memset(destination, 0, sizeof(destination));
    const char * segment = source;
    const char * p = sub_1000EE30(source, asc_1001CEC8);
    const char * result = p;
    const char * next = 0;
    if (p)
    {
        while (1)
        {
            strncat(destination, segment, (size_t)(p - segment - 1));
            const char * keyPos = p;
            if (p && byte_1001CECC)
            {
                unsigned int length = (unsigned int)strlen(p) + 1;
                char * key = keyName;
                int remaining = (int)length - 2;
                if (length != 1)
                {
                    char delim = (char)byte_1001CECC;
                    do
                    {
                        if (*keyPos == delim)
                            break;
                        *key++ = *keyPos++;
                    }
                    while (remaining--);
                }
                *key = 0;
                if (remaining > 0)
                    ++keyPos;
                next = keyPos;
            }
            else
            {
                next = 0;
            }
            GetPrivateProfileStringA(app, keyName, (const char *)byte_1001F7FC,
                                     returned, 0x400, m_file);
            ResolveTemplate(returned);
            ResolveApp(app, returned);
            expanded[0] = 0;
            unsigned int out = 0;
            if (strlen(returned) != (unsigned int)-1)
            {
                unsigned int in = 0;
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
                }
                while (in < strlen(returned) + 1);
            }
            strcpy(returned, expanded);
            strcat(destination, returned);
            p = sub_1000EE30(next, asc_1001CED0);
            if (!p)
                break;
            segment = next;
        }
        if (next)
            strcat(destination, next);
        result = (const char *)(strlen(destination) + 1);
        memcpy(source, destination, (size_t)result);
    }
    return result;
}

// 0x1000F410
const char * MenuPath::ReadKey(const char * app, const char * key, char * out)
{
    char expanded[1024];

    GetPrivateProfileStringA(app, key, (const char *)byte_1001F7FC, out,
                             0x400, m_file);
    ResolveTemplate(out);
    const char * result = ResolveApp(app, out);
    unsigned int outCount = 0;
    expanded[0] = 0;
    if (out)
    {
        unsigned int in = 0;
        if (strlen(out) != (unsigned int)-1)
        {
            do
            {
                char c = out[in];
                if (c == '$')
                {
                    strcat(expanded, m_language);
                    outCount = (unsigned int)strlen(expanded);
                }
                else
                {
                    expanded[outCount++] = c;
                }
                expanded[outCount] = 0;
                ++in;
            }
            while (in < strlen(out) + 1);
        }
        result = (const char *)(strlen(expanded) + 1);
        memcpy(out, expanded, (size_t)result);
    }
    return result;
}

// 0x1000F520
char * MenuPath::GetKey(const char * app, const char * key)
{
    char expanded[1024];
    char * value = m_value;

    GetPrivateProfileStringA(app, key, (const char *)byte_1001F800, value,
                             0x400, m_file);
    ResolveTemplate(value);
    ResolveApp(app, value);
    unsigned int out = 0;
    expanded[0] = 0;
    if (!value)
        return 0;
    unsigned int in = 0;
    if (strlen(value) != (unsigned int)-1)
    {
        do
        {
            char c = value[in];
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
        }
        while (in < strlen(value) + 1);
    }
    strcpy(value, expanded);
    return value;
}

// 0x1000F640
const char * MenuPath::GetKeyCopy(const char * app, const char * key, char * out)
{
    char expanded[1024];
    char * value = m_value;

    GetPrivateProfileStringA(app, key, (const char *)byte_1001F800, value,
                             0x400, m_file);
    ResolveTemplate(value);
    ResolveApp(app, value);
    unsigned int outCount = 0;
    expanded[0] = 0;
    if (value)
    {
        unsigned int in = 0;
        if (strlen(value) != (unsigned int)-1)
        {
            do
            {
                char c = value[in];
                if (c == '$')
                {
                    strcat(expanded, m_language);
                    outCount = (unsigned int)strlen(expanded);
                }
                else
                {
                    expanded[outCount++] = c;
                }
                expanded[outCount] = 0;
                ++in;
            }
            while (in < strlen(value) + 1);
        }
        strcpy(value, expanded);
    }

    int dst = 0;
    unsigned int i = 0;
    out[0] = 0;
    do
    {
        char c = value[i];
        if (c == '\\' && value[i + 1] == 'n')
        {
            out[dst++] = '\n';
            i += 2;
        }
        else
        {
            out[dst++] = c;
            ++i;
        }
    }
    while (i < strlen(value));
    out[dst] = 0;
    return ResolveTemplate(out);
}

// 0x1000F7A0
void MenuPath::GetText(char * source)
{
    if (source)
    {
        ResolveTemplate(source);
        char * value = m_value;
        strcpy(value, source);
        int dst = 0;
        source[0] = 0;
        unsigned int i = 0;
        do
        {
            char c = value[i];
            if (c == '\\' && value[i + 1] == 'n')
            {
                source[dst++] = '\n';
                i += 2;
            }
            else
            {
                source[dst++] = c;
                ++i;
            }
        }
        while (i < strlen(value));
        source[dst] = 0;
    }
}

// 0x1000F830
BOOL MenuPath::WriteKey(const char * app, const char * key, const char * value)
{
    WritePrivateProfileStringA(app, key, value, m_file);
    return WritePrivateProfileStringA(0, 0, 0, m_file);
}

// 0x1000F860
int MenuPath::GetInt(const char * app, const char * key, int * out)
{
    char expanded[1024];
    char * value = m_value;

    GetPrivateProfileStringA(app, key, (const char *)byte_1001F800, value,
                             0x400, m_file);
    ResolveTemplate(value);
    ResolveApp(app, value);
    unsigned int outCount = 0;
    expanded[0] = 0;
    if (value)
    {
        unsigned int in = 0;
        if (strlen(value) != (unsigned int)-1)
        {
            do
            {
                char c = value[in];
                if (c == '$')
                {
                    strcat(expanded, m_language);
                    outCount = (unsigned int)strlen(expanded);
                }
                else
                {
                    expanded[outCount++] = c;
                }
                expanded[outCount] = 0;
                ++in;
            }
            while (in < strlen(value) + 1);
        }
        strcpy(value, expanded);
    }
    return sscanf(value, aDDDD_1, out, out + 1, out + 2, out + 3);
}

// 0x1000F990
int * MenuPath::GetIntList(const char * app, const char * key, int * out)
{
    char expanded[1024];
    char * value = m_value;

    GetPrivateProfileStringA(app, key, (const char *)byte_1001F800, value,
                             0x400, m_file);
    ResolveTemplate(value);
    ResolveApp(app, value);
    unsigned int outCount = 0;
    expanded[0] = 0;
    if (value)
    {
        unsigned int in = 0;
        if (strlen(value) != (unsigned int)-1)
        {
            do
            {
                char c = value[in];
                if (c == '$')
                {
                    strcat(expanded, m_language);
                    outCount = (unsigned int)strlen(expanded);
                }
                else
                {
                    expanded[outCount++] = c;
                }
                expanded[outCount] = 0;
                ++in;
            }
            while (in < strlen(value) + 1);
        }
        strcpy(value, expanded);
    }
    int v23 = 0;
    int v20 = 0;
    int v21 = 0;
    int v22 = 0;
    sscanf(value, aDDDD, &v23, &v20, &v21, &v22);
    int v15 = v23;
    int v16 = v21;
    int v17 = v20;
    out[0] = v23;
    out[2] = v16 + v15;
    int v18 = v22;
    out[1] = v17;
    out[3] = v18 + v17;
    return out;
}

// 0x1000FAE0
void MenuPath::GetRect(const char * app, const char * key, RECT * out,
                       float sx, float sy)
{
    char expanded[1024];
    char * value = m_value;

    GetPrivateProfileStringA(app, key, (const char *)byte_1001F800, value,
                             0x400, m_file);
    ResolveTemplate(value);
    ResolveApp(app, value);
    unsigned int outCount = 0;
    expanded[0] = 0;
    if (value)
    {
        unsigned int in = 0;
        if (strlen(value) != (unsigned int)-1)
        {
            do
            {
                char c = value[in];
                if (c == '$')
                {
                    strcat(expanded, m_language);
                    outCount = (unsigned int)strlen(expanded);
                }
                else
                {
                    expanded[outCount++] = c;
                }
                expanded[outCount] = 0;
                ++in;
            }
            while (in < strlen(value) + 1);
        }
        strcpy(value, expanded);
    }
    int v24 = 0;
    int v22 = 0;
    int v21 = 0;
    int v20 = 0;
    sscanf(value, aDDDD, &v24, &v22, &v21, &v20);
    out->left = (LONG)(v24 * sx);
    out->top = (LONG)(v22 * sy);
    out->right = (LONG)((v21 + v24) * sx);
    out->bottom = (LONG)((v20 + v22) * sy);
}

// 0x1000FC80
void MenuPath::GetPoint(const char * app, const char * key, int * out,
                        float sx, float sy)
{
    char expanded[1024];
    char * value = m_value;

    GetPrivateProfileStringA(app, key, (const char *)byte_1001F800, value,
                             0x400, m_file);
    ResolveTemplate(value);
    ResolveApp(app, value);
    unsigned int outCount = 0;
    expanded[0] = 0;
    if (value)
    {
        unsigned int in = 0;
        if (strlen(value) != (unsigned int)-1)
        {
            do
            {
                char c = value[in];
                if (c == '$')
                {
                    strcat(expanded, m_language);
                    outCount = (unsigned int)strlen(expanded);
                }
                else
                {
                    expanded[outCount++] = c;
                }
                expanded[outCount] = 0;
                ++in;
            }
            while (in < strlen(value) + 1);
        }
        strcpy(value, expanded);
    }
    sscanf(value, aDD_4, out, out + 1);
    out[0] = (int)(out[0] * sx);
    out[1] = (int)(out[1] * sx);
}

// ---------------------------------------------------------------------------
// Menu2D
// ---------------------------------------------------------------------------

// 0x1000FDC0
Menu2D::Menu2D(VAPI * api, void * cookie)
{
    dword_1001F7E8 = (dword)api;
    m_api = api;
    dword_1001F7EC = (dword)m_api->v59(m_api->v50(), 1);
    dword_1001F7F0 = (dword)m_api->v59(m_api->v50(), 3);
    dword_1001F7E4 = (dword)m_api->v60((dword)-1);
    m_active = -1;
    m_widgetCount = 0;
    m_mouseDown = 0;
    m_modal = 0;
    m_closeFlag = 0;
    m_viewportX = 0;
    m_viewportY = 0;
    m_cookie = cookie;
}

// 0x1000DF00. Defined in the same TU as Menu2D::~Menu2D so /Ob2 inlines the
// trivial base destructor (reference writes the base vptr and deletes).
MenuControl::~MenuControl()
{
}

// 0x1000FE60
Menu2D::~Menu2D()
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
void Menu2D::SetViewport(int x, int y)
{
    m_viewportX = x;
    m_viewportY = y;
}

// 0x1000FEE0
MenuButton * Menu2D::CreateButton(int a2, RECT * rc, int a4, int a5,
                                  int a6, int a7)
{
    MenuButton * w = new MenuButton(m_owner);
    if (!w)
        return 0;
    if (!w->Setup(a2, rc, a4, a5, a6, a7))
    {
        static_cast<MenuControl *>(w)->~MenuControl();
        operator delete(w);
        return 0;
    }
    int index = m_widgetCount;
    m_widgets[index] = w;
    MenuControl * slot = m_widgets[index];
    m_widgetCount = index + 1;
    slot->m_type = 0;
    return w;
}

// 0x1000FF80
MenuTextPanel * Menu2D::CreateTextPanel(int a2, RECT * rc, MenuFont * font,
                                        const char * fontName, int fontSize,
                                        int surface, int callback, int user)
{
    MenuTextPanel * w = new MenuTextPanel;
    if (!w)
        return 0;
    w->m_font = font;
    if (!w->Setup(a2, rc, fontName, fontSize, surface, callback, user))
    {
        static_cast<MenuControl *>(w)->~MenuControl();
        operator delete(w);
        return 0;
    }
    int index = m_widgetCount;
    m_widgets[index] = w;
    MenuControl * slot = m_widgets[index];
    m_widgetCount = index + 1;
    slot->m_type = 2;
    return w;
}

// 0x10010020
MenuEditBox * Menu2D::CreateEditBox(int a2, RECT * rc, int a4, int a5, int a6)
{
    MenuEditBox * w = new MenuEditBox;
    if (!w)
        return 0;
    w->m_28 |= 0x10;
    if (!w->Setup(a2, rc, a4, a5, a6))
    {
        w->Reset();
        operator delete(w);
        return 0;
    }
    int index = m_widgetCount;
    m_widgets[index] = w;
    MenuControl * slot = m_widgets[index];
    m_widgetCount = index + 1;
    slot->m_type = 1;
    return w;
}

// 0x100100C0
void Menu2D::AttachEditBoxButtons(MenuEditBox * edit, RECT * rc1, RECT * rc2,
                                  int a5, int a6)
{
    if (!edit)
        return;

    int count = m_widgetCount;
    int i;
    for (i = 0; i < count; ++i)
    {
        if (m_widgets[i] == edit)
            break;
    }
    if (i == count)
        return;

    int flags = a6 | 0x10;

    MenuButton * up = new MenuButton(m_owner);
    if (up)
    {
        if (!up->Setup(0, rc1, a5, flags, (int)nullsub_1, (int)edit))
        {
            static_cast<MenuControl *>(up)->~MenuControl();
            operator delete(up);
            up = 0;
        }
        else
        {
            int index = m_widgetCount;
            m_widgets[index] = up;
            MenuControl * slot = m_widgets[index];
            m_widgetCount = index + 1;
            slot->m_type = 0;
        }
    }
    edit->m_scrollUp = up;
    up->SetSize(60);

    MenuButton * down = new MenuButton(m_owner);
    if (down)
    {
        if (!down->Setup(1, rc2, a5, flags, (int)nullsub_1, (int)edit))
        {
            static_cast<MenuControl *>(down)->~MenuControl();
            operator delete(down);
            down = 0;
        }
        else
        {
            int index = m_widgetCount;
            m_widgets[index] = down;
            MenuControl * slot = m_widgets[index];
            m_widgetCount = index + 1;
            slot->m_type = 0;
        }
    }
    edit->m_scrollDown = down;
    down->SetSize(60);
}

// 0x10010240
int Menu2D::SelectWidget(MenuControl * w)
{
    int active = m_active;
    if (active >= 0)
    {
        MenuControl * old = m_widgets[active];
        if (old != w)
        {
            old->OnEvent();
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
int Menu2D::Reset()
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
        MenuControl * w = m_widgets[i];
        w->m_24 = 0;
        w->GetCallback();
        result = m_widgetCount;
    }
    m_closeFlag = 0;
    return result;
}

// 0x10010300
int Menu2D::SetModal(int mode)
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
                m_widgets[i]->m_24 = 0;
                m_widgets[i]->GetCallback();
                count = m_widgetCount;
            }
            m_closeFlag = 0;
        }
    }
    m_modal = mode;
    return ProcessEvent(&pt, 512, 3000, 3000);
}

// 0x100103C0
int Menu2D::ProcessEvent(POINT * pt, int event, int a4, int a5)
{
    if (m_widgetCount <= 0)
        return 1;
    if (m_modal)
        return 1;

    POINT p;
    p.x = pt->x - m_viewportX;
    p.y = pt->y - m_viewportY;

    if (m_closeFlag)
    {
        if (m_callback)
            m_callback(this, 0);
        int count = m_widgetCount;
        for (int i = 0; i < count; ++i)
        {
            m_widgets[i]->m_24 = 0;
            m_widgets[i]->GetCallback();
            count = m_widgetCount;
        }
        m_closeFlag = 0;
    }

    if (event > 0x200)
    {
        if (event == 0x201)
        {
            m_mouseDown = 1;
            for (int i = 0; i < m_widgetCount; ++i)
            {
                if (m_widgets[i]->Process(&p, 513, a4, a5))
                {
                    if (m_active >= 0 && m_active != i)
                        m_widgets[m_active]->OnEvent();
                    m_active = i;
                    if (m_widgets[i]->m_type != 2)
                        break;
                }
            }
        }
        else if (event == 0x202)
        {
            m_mouseDown = 0;
            if (m_active >= 0)
            {
                m_widgets[m_active]->Process(&p, 514, a4, a5);
                if (m_widgets[m_active]->m_type != 2)
                    m_active = -1;
            }
            else
            {
                for (int i = 0; i < m_widgetCount; ++i)
                    m_widgets[i]->Process(&p, 514, a4, a5);
            }
        }
        else if (event == 0x204)
        {
            for (int i = 0; i < m_widgetCount; ++i)
                m_widgets[i]->Process(&p, 516, a4, a5);
        }
        else if (m_active >= 0)
        {
            m_widgets[m_active]->Process(&p, event, a4, a5);
        }
    }
    else if (event == 512)
    {
        if (m_moveX != p.x || m_moveY != p.y)
        {
            if (m_active < 0 || m_widgets[m_active]->m_type == 2)
            {
                for (int i = 0; i < m_widgetCount; ++i)
                    m_widgets[i]->Process(&p, 512, a4, a5);
            }
            else
            {
                m_widgets[m_active]->Process(&p, 512, a4, a5);
            }
            m_moveX = p.x;
            m_moveY = p.y;
        }
    }
    else if (event > 0x102)
    {
        if (event == 0x113)
        {
            if (m_active >= 0 && (m_widgets[m_active]->m_28 & 0x10))
                m_widgets[m_active]->Process(&p, 0x113, a4, a5);
        }
        else if (m_active >= 0)
        {
            m_widgets[m_active]->Process(&p, event, a4, a5);
        }
    }
    else if (event == 0x102)
    {
        if (m_active >= 0)
            m_widgets[m_active]->Process(&p, 0x102, a4, a5);
    }
    else if (event == 0x0F)
    {
        for (int i = 0; i < m_widgetCount; ++i)
            m_widgets[i]->Process(&p, 15, a4, a5);
    }
    else if (event == 0x100)
    {
        if (m_active >= 0)
            m_widgets[m_active]->Process(&p, 0x100, a4, a5);
        if (a4 == 9)
        {
            int count = m_widgetCount;
            if (count >= 0)
            {
                for (int step = 0; step <= count; ++step)
                {
                    int next = m_active + step + 1;
                    if (next >= count)
                        next -= count;
                    MenuControl * w = m_widgets[next];
                    if (w->m_type == 2 && w->m_50 != 0)
                    {
                        if (m_active >= 0)
                            m_widgets[m_active]->OnEvent();
                        m_active = next;
                        break;
                    }
                }
            }
        }
    }
    else if (m_active >= 0)
    {
        m_widgets[m_active]->Process(&p, event, a4, a5);
    }

    m_drawX = p.x;
    m_drawY = p.y;
    return 1;
}
