#ifndef _ACTION_EDITOR_H_
#define _ACTION_EDITOR_H_

#include <windows.h>
#include "d_types.h"
#include "idf_reader.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "quest_file.h"

// 0x38D payload: the selected item index at +0x10, then length/text at
// +0x18/+0x1C for ws_list string notifications (COMMON_H/message.h MESSAGE_STRING_1C).

// 0x393 edit-string payload: length at +0x10 and text at +0x14.

// 0x1F40 payload: a dword followed by the 0x48-byte area block at +0x14.
struct ACTION_MESSAGE_AREA
{
    MESSAGE_HEAD head;  // +0x00 .. +0x0F
    dword value;        // +0x10
    AREA_INFO info;     // +0x14 .. +0x5B
};

// Typed cursor over the message payload starting at message->reserved uses
// the shared MESSAGE_CURSOR_PTR union (COMMON_H/message_cursor.h).

// Binary IDF field and cached record layout shared by the items/goods reader.

// The exported action editor entity (0x46E0 bytes).
class ACTION_EDITOR : public Entity
{
public:
    virtual ~ACTION_EDITOR()
    {
    }

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual long Realize(dword, long);
    virtual dword ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual dword ProcessMessage(LPBYTE pData);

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

    dword m_id;                 // +0x004
    dword unk_08;               // +0x008
    dword m_flags;              // +0x00C
    byte pad_010[0x74];         // +0x010 .. +0x083
    VAPI *m_api;                // +0x084
    void *m_eventApi;           // +0x088
    QUEST_FILE m_quest;         // +0x08C .. +0x4BF
    long m_hmenu;               // +0x4C0
    long m_actionList;          // +0x4C4
    long m_nameEdit;            // +0x4C8
    long m_contentList;         // +0x4CC
    long m_rightList;           // +0x4D0
    long m_wizardEdit;          // +0x4D4
    char m_name[0x104];         // +0x4D8 .. +0x5DB
    RECT_F m_actionListRect;    // +0x5DC
    RECT_F m_contentListRect;   // +0x5EC
    RECT_F m_rightListRect;     // +0x5FC
    RECT_F m_wizardRect;        // +0x60C
    long m_fontHeight;          // +0x61C
    float m_lineHeight;         // +0x620
    long unk_624;               // +0x624
    long unk_628;               // +0x628
    long m_mode;                // +0x62C
    long unk_630;               // +0x630
    long unk_634;               // +0x634
    char m_buffer[0x4097];      // +0x638 .. +0x46CE (dword-aligned to +0x46D0)
    dword m_used;               // +0x46D0
    dword m_building;           // +0x46D4
    dword m_selectedType;       // +0x46D8
    int m_fieldIndex;           // +0x46DC
};

#include "ACTION_EDITOR_data.h"

#endif
