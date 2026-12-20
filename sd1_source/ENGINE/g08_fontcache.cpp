#include <windows.h>
#include <string.h>
#include "ENGINE_strings.h"
#include "g08_geometry.h"

// ---------------------------------------------------------------------------
// Font glyph-page cache.  Reference bodies: 0x4084D0 .. 0x408850.
// Pages are G05 FontTexturePage objects (ctor 0x40C850, Release 0x40C8A0,
// Init 0x40C8D0, Create 0x40CDD0, DrawText 0x40D0B0, SetColor 0x40D4D0,
// MeasureText 0x40D520, GetRefCount/AddRef/ReleaseRef 0x40D560..40D580).
// Local view matches G05 g05_gdi.h layout/signatures (size 0x2A90).
// ---------------------------------------------------------------------------
struct ENGINE_RENDERER;

class FontTexturePage
{
public:
    FontTexturePage();
    ~FontTexturePage();
    void AttachDevice(void *device);
    int Load(const char *faceName, int pointSize, int flags);
    int Draw(int x, int y, byte *text);
    dword SetColor(byte red, byte green, byte blue);
    int MeasureText(byte *text);
    int GetRefCount();
    void AddRef();
    void ReleaseRef();

    byte m_unk_00[0x28];              // +0x00 .. +0x27
    int m_clipEnabled;                // +0x28
    RECT m_clipRect;                  // +0x2C .. +0x3B
    dword m_unk_3C;                   // +0x3C
    int m_flags;                      // +0x40
    dword m_color;                    // +0x44
    int m_refCount;                   // +0x48
    int m_fontHeight;                 // +0x4C
    byte m_unk_50[0x2948 - 0x50];     // +0x50 .. +0x2947
    char m_faceKey[0x2A90 - 0x2948];  // +0x2948 .. +0x2A8F
};

FontTextureCache *FontTextureCache::Initialize()
{
    FontTextureCache *self = this;
    m_initialized = 0;
    m_device = 0;
    memset(m_pages, 0, sizeof(m_pages));
    m_current = -1;
    m_state[0] = 0;
    m_state[1] = 0;
    m_state[2] = 0;
    m_state[3] = 0;
    m_hasPose = 0;
    m_unk_420 = 0;
    return self;
}

dword FontTextureCache::SetDevice(void *device)
{
    if (!device)
        return 0;
    m_device = device;
    m_initialized = 1;
    return 1;
}

void FontTextureCache::ReleaseAllPages()
{
    for (int i = 0; i < 0x100; ++i)
    {
        FontTexturePage *page = m_pages[i];
        if (page)
        {
            page->~FontTexturePage();
            delete page;
        }
        m_pages[i] = 0;
    }
}

int FontTextureCache::LoadPage(const char *faceName, int number, int style)
{
    char name[256];
    wsprintfA(name, g_strFormatStringIntInt, faceName, number, style);

    int i;
    for (i = 0; i < 0x100; ++i)
    {
        FontTexturePage *page = m_pages[i];
        if (page && _strcmpi(name, page->m_faceKey) == 0 && style == page->m_flags)
        {
            page->AddRef();
            return i;
        }
    }

    for (i = 0; i < 0x100; ++i)
    {
        if (!m_pages[i])
        {
            FontTexturePage *page = new FontTexturePage;
            m_pages[i] = page;
            if (page)
            {
                page->AttachDevice((void *)m_device);
                if (page->Load(faceName, number, style))
                {
                    page->AddRef();
                    return i;
                }
                page->~FontTexturePage();
                delete page;
                m_pages[i] = 0;
            }
        }
    }
    return -1;
}

int FontTextureCache::SetCurrentPage(int index)
{
    if (index >= 0 && index < 0x100 && m_pages[index])
    {
        m_current = index;
        return index;
    }
    return m_current;
}

void FontTextureCache::ReleasePage(int index)
{
    if (index < 0 || index >= 0x100)
        return;
    FontTexturePage *page = m_pages[index];
    if (!page)
        return;
    page->ReleaseRef();
    if (page->GetRefCount() <= 0)
    {
        if (page)
        {
            page->~FontTexturePage();
            delete page;
        }
        m_pages[index] = 0;
    }
}

dword FontTextureCache::SetPose(const dword *state)
{
    m_hasPose = 0;
    if (!state)
        return 0;
    m_hasPose = 1;
    m_state[0] = state[0];
    m_state[1] = state[1];
    m_state[2] = state[2];
    m_state[3] = state[3];
    return state[3];
}

dword FontTextureCache::ApplyColor(byte red, byte green, byte blue)
{
    int index = m_current;
    if (index >= 0 && index < 0x100 && m_pages[index])
    {
        return m_pages[index]->SetColor(red, green, blue);
    }
    return (dword)index;
}

dword FontTextureCache::SetCurrentPageAux(dword value)
{
    int index = m_current;
    if (index < 0 || index >= 0x100)
        return (dword)index;
    FontTexturePage *page = m_pages[index];
    if (!page)
        return 0;
    page->m_unk_3C = value;
    return (dword)page;
}

dword FontTextureCache::GetCurrentPageFontHeight()
{
    int index = m_current;
    if (index < 0 || index >= 0x100)
        return 0;
    FontTexturePage *page = m_pages[index];
    if (!page)
        return 0;
    return (dword)page->m_fontHeight;
}

dword FontTextureCache::MeasureCurrentText(byte *text)
{
    int index = m_current;
    if (index < 0 || index >= 0x100)
        return 0;
    FontTexturePage *page = m_pages[index];
    if (!page)
        return 0;
    return (dword)page->MeasureText((byte *)text);
}

dword FontTextureCache::DrawCurrentPage(int x, int y, byte *text)
{
    int index = m_current;
    if (index < 0 || index >= 0x100)
        return 0;
    FontTexturePage *page = m_pages[index];
    if (!page)
        return 0;
    page->m_clipEnabled = (int)m_hasPose;
    page->m_clipRect.left = (LONG)m_state[0];
    page->m_clipRect.top = (LONG)m_state[1];
    page->m_clipRect.right = (LONG)m_state[2];
    page->m_clipRect.bottom = (LONG)m_state[3];
    return (dword)page->Draw(x, y, (byte *)text);
}
