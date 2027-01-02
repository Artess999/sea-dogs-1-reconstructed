#ifndef _QUEST_EDITOR_H_
#define _QUEST_EDITOR_H_

#include <windows.h>
#include <string.h>
#include "d_types.h"
#include "idf_reader.h"
#include "entity.h"
#include "entity_base.h"
#include "message.h"
#include "vapi.h"
#include "quest_file.h"

#define EDITOR_FILE_BUFFER_CAPACITY 16535

#define QUEST_EDITOR_COMMAND_COUNT 13
struct QUEST_MESSAGE_LIST_TAIL
{
    dword length;
    char text[1];
};

struct QUEST_MESSAGE_EDIT
{
    dword value;
    char text[1];
};

struct QUEST_MESSAGE_AREA
{
    dword value;
    AREA_INFO info;
};

class QUEST_EDITOR : public Entity, public ENTITY_BASE_FIELDS
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword delta, long viewportCode);
    virtual long ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual long ProcessMessage(LPBYTE pData);

    int BuildMenu();
    long BuildList(long oldHandle, RECT_F listRect, char *directory, char *fileFilter);

    void AppendDword(dword value)
    {
        if (m_used < 0 || m_used + (int)sizeof(value) > (int)sizeof(m_buffer))
        {
            return;
        }
        memcpy(m_buffer + m_used, &value, sizeof(value));
        m_used += (int)sizeof(value);
    }

    void AppendBytes(const void *sourceBytes, dword length)
    {
        if (!sourceBytes || m_used < 0 || length > (dword)(sizeof(m_buffer) - (size_t)m_used))
        {
            return;
        }
        memcpy(m_buffer + m_used, sourceBytes, length);
        m_used += (int)length;
    }

    dword ReadDword(dword offset) const
    {
        dword storedDword;
        memcpy(&storedDword, m_buffer + offset, sizeof(storedDword));
        return storedDword;
    }

    int BuildEdit();
    long BuildContent();
    long LoadContent(int recordIndex);
    int BuildQuestTypes();
    int BuildObjects();
    char *FormatContent();
    int BuildWizard();
    void BuildItems();
    void BuildDialogs();
    void BuildGoods();
    long CreateEdit(long oldHandle, RECT_F editRect);
    void BuildQuests();
    int BuildRanks();

    VAPI *m_api;
    void *m_eventApi;
    char m_name[MAX_PATH];
    RECT_F m_leftPaneRect;
    RECT_F m_rightPaneRect;
    RECT_F m_wizardRect;
    RECT_F m_contentListRect;
    RECT_F m_questListRect;
    RECT_F m_recordListRect;
    char m_buffer[EDITOR_FILE_BUFFER_CAPACITY];
    int m_used;
    dword m_building;
    int m_selectedType;
    int m_fieldIndex;
    long m_recordList;
    long m_editMode;
    long unk_42A0;
    long m_rightList;
    long m_questList;
    long m_hmenu;
    long m_nameEdit;
    long m_wizardEdit;
    long m_fontHeight;
    long m_rightMode;
    long m_contentList;
    float m_lineHeight;
};

#define QUEST_EDITOR_MENU_COUNT 4

#define QUEST_EDITOR_CONDITION_COUNT 5
#define QUEST_EDITOR_QUEST_TYPE_COUNT 26
#define QUEST_EDITOR_RANK_COUNT 7

#include "QUEST_EDITOR_data.h"

#endif
