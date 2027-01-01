#include <windows.h>
#include "ui_globals.h"
#include "ui_controls.h"
#include "path.h"

dword g_wrapperApi = 0;
dword g_wrapperApi2d = 0;
dword g_wrapperSound = 0;
dword g_serviceApi = 0;
dword g_blendSrcPitch = 0;
dword g_blendDstPitch = 0;
dword g_blendWidth = 0;
dword g_blendHeight = 0;
dword g_blendRow = 0;
dword g_blendCol = 0;
dword g_blendTransparentColor = 0;
dword g_blendPixel0 = 0;
dword g_blendPixel1 = 0;
dword g_blendGreenMask = 0;
byte g_blendBlueShift = 0;
char g_emptyLang[4];

CControl::CControl()
{
}

CControl::~CControl()
{
}

void CControl::SetTitle(const char *)
{
}

dword CControl::ProcessMessage(int *, dword, dword, dword)
{
    return 0;
}

dword CControl::PointInRect(int *, int *)
{
    return 0;
}

void CControl::SetEnabled(dword)
{
}

dword CControl::SetWidth(dword)
{
    return 0;
}

dword CControl::OffsetRect(int, int)
{
    return 0;
}

CEdit::CEdit()
{
}

int CEdit::Setup(dword, RECT *, const char *, int, dword, UI_NOTIFY, dword)
{
    return 0;
}

void CEdit::Update()
{
}

dword CEdit::ProcessMessage(int *, dword, dword, dword)
{
    return 0;
}

void CEdit::SetEnabled(dword)
{
}

void CEdit::OnNotify()
{
}

LOCALIZED_PATH::~LOCALIZED_PATH()
{
}

LOCALIZED_PATH::LOCALIZED_PATH(const char *, const char *, const char *)
{
}

char *LOCALIZED_PATH::GetString(const char *, const char *)
{
    return m_key;
}
