#include <windows.h>
#include <string.h>
#include "CORE.h"

char g_actionLogTerminalLookup[] = "message_terminal";
char g_actionLogTerminalCreate[] = "message_terminal";
char g_actionLogArgType[] = "s";
char g_tokenDelimiters[] = " \t\n\r";
SCRIPT_ARG_SLOT g_scriptArgs[CORE_SCRIPT_ARG_COUNT];
char g_eventText[CORE_EVENT_TEXT_COUNT][CORE_EVENT_TEXT_CAPACITY];

IDF::IDF()
{
    m_recordCount = 0;
    m_hFile = 0;
    m_cacheCount = 0;
    m_cacheNext = 0;
}

IDF::~IDF()
{
}

BOOL IDF::Open(const char *)
{
    return 0;
}

void IDF::Close()
{
}

const char *IDF::FindField(int, const char *)
{
    return 0;
}

int IDF::FindKey(const char *)
{
    return 0;
}

int IDF::FindRecord(const char *, const char *)
{
    return 0;
}

CORE_DIALOG::CORE_DIALOG()
{
}

CORE_DIALOG::~CORE_DIALOG()
{
}

int CORE_DIALOG::Load(const char *)
{
    return 0;
}

int CORE_DIALOG::SetState(char *, const char *, int)
{
    return 0;
}

int CORE_ACTION::FindCommand(char *, dword *)
{
    return -1;
}

int CORE_ACTION::FindArgDesc(char *, dword *)
{
    return -1;
}

int PLAYER::AddChild(PLAYER *)
{
    return 0;
}

int PLAYER::RemoveChild(PLAYER *)
{
    return 0;
}

int PLAYER::SetChildSlot(PLAYER *)
{
    return 0;
}

int PLAYER::RemoveChildSlot(PLAYER *)
{
    return 0;
}

int PLAYER::UpdateExperience(int)
{
    return 0;
}

int PLAYER::AddGoods(const char *, int)
{
    return 0;
}

int PLAYER::AddItem(const char *, int)
{
    return 0;
}

void GAME_DATE::Format(char *)
{
}
