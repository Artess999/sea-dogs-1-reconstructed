#ifndef _DIALOG_EDITOR_H_
#define _DIALOG_EDITOR_H_

#include <windows.h>
#include "d_types.h"
#include "entity.h"
#include "entity_base.h"
#include "message.h"
#include "service.h"
#include "vapi.h"

#define DIALOG_EDITOR_TEXT_CAPACITY 260

#define DIALOG_EDITOR_RECT_COUNT 5
class DIALOG_EDITOR : public Entity, public ENTITY_BASE_FIELDS
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual long ProcessMessage(LPBYTE pData);

    int BuildMenu();
    long BuildList(long old, RECT_F rect, char *group, char *filter);

    VAPI *m_api;
    void *m_eventApi;
    long m_hmenu;
    long m_list;
    long unk_94;
    long unk_98;
    long unk_9C;
    long m_terminal;
    long unk_A4;
    long unk_A8;
    char pad_0AC[8];
    char m_file[MAX_PATH];
    char pad_1B8[0x208];
    char m_captainName[DIALOG_EDITOR_TEXT_CAPACITY];
    char m_overlordName[DIALOG_EDITOR_TEXT_CAPACITY];
    char pad_5C8[8];
    long m_fontHeight;
    long unk_5D4;
    long unk_5D8;
    long unk_5DC;
    long unk_5E0;
    long unk_5E4;
    RECT_F m_rect[DIALOG_EDITOR_RECT_COUNT];
    long unk_638;
    long m_rebuild;
};

#endif
