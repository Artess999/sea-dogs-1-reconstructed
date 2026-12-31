#ifndef _ACTION_EDITOR_H_
#define _ACTION_EDITOR_H_

#include <windows.h>
#include "d_types.h"
#include "idf_reader.h"
#include "entity.h"
#include "entity_base.h"
#include "message.h"
#include "vapi.h"
#include "quest_file.h"

#define EDITOR_FILE_BUFFER_CAPACITY 0x4097

struct ACTION_MESSAGE_AREA
{
    MESSAGE_HEAD head;
    dword value;
    AREA_INFO info;
};

class ACTION_EDITOR : public Entity, public ENTITY_BASE_FIELDS
{
public:
    virtual ~ACTION_EDITOR()
    {
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual long ProcessMessage(LPBYTE pData);

    int BuildMenu();
    long BuildActionList(long oldHandle, RECT_F listRect, char *directory, char *fileFilter);
    int BuildEdit();
    long BuildActionContent(char *name);
    void LoadActionRecord(char *name, int recordIndex);
    int BuildWizard();
    int BuildCommands();
    int BuildObjects();
    char *FormatAction();
    int BuildStates();
    void BuildItems();
    void BuildDialogs();
    void BuildQuests();
    void BuildDialogNodes();
    void BuildDialogLinks();
    void BuildGoods();
    int SaveAction();
    int DeleteActionRecord(int recordIndex);
    long CreateEdit(long oldHandle, RECT_F editRect);
    int FindFieldOffset(char *buffer, int bufferLength, byte targetType);

    VAPI *m_api;
    void *m_eventApi;
    QUEST_FILE m_quest;
    long m_hmenu;
    long m_actionList;
    long m_nameEdit;
    long m_contentList;
    long m_rightList;
    long m_wizardEdit;
    char m_name[MAX_PATH];
    RECT_F m_actionListRect;
    RECT_F m_contentListRect;
    RECT_F m_rightListRect;
    RECT_F m_wizardRect;
    long m_fontHeight;
    float m_lineHeight;
    long unk_624;
    long unk_628;
    long m_mode;
    long unk_630;
    long unk_634;
    char m_buffer[EDITOR_FILE_BUFFER_CAPACITY];
    int m_used;
    dword m_building;
    int m_selectedType;
    int m_fieldIndex;
};

#include "ACTION_EDITOR_data.h"

#define ACTION_EDITOR_MENU_COUNT 4
#define ACTION_EDITOR_COMMAND_COUNT 13
#define ACTION_EDITOR_QUEST_TYPE_COUNT 26

#endif
