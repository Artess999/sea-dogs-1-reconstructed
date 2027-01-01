#ifndef _S_STUFF_H_
#define _S_STUFF_H_

#include "STATUS.h"

#define STATUS_REPUTATION_COUNT 7
#define STATUS_REPUTATION_TEXT_CAPACITY 128
#define STATUS_SKILL_COUNT 9
#define STATUS_SKILL_TEXT_CAPACITY 512
#define STATUS_SKILL_ORDER_CAPACITY 64
#define STATUS_OFFICER_COUNT 6
#define STATUS_OFFICER_TEXT_CAPACITY 512
#define STATUS_OFFICER_NAME_CAPACITY 128
#define STATUS_COORDINATE_PAIR_CAPACITY 2
#define STATUS_IMAGE_STATE_COUNT 2
#define STATUS_CREW_TEXT_CAPACITY 512

enum STATUS_CREW_MODE
{
    STATUS_CREW_MODE_NONE = 0,
    STATUS_CREW_MODE_HIRE = 8,
    STATUS_CREW_MODE_FIRE = 9
};

class CSStuff : public UI_PANEL
{
public:
    CSStuff();
    ~CSStuff();

    virtual void Init();
    virtual void Start();

    virtual BOOL Stop()
    {
        return 1;
    }

    virtual BOOL Realize();
    virtual BOOL Execute(DWORD DeltaTime);
    virtual BOOL ProcessMessage(DWORD iMsg, DWORD wParam, DWORD lParam);

    void GetSkills(long code, long *our_points, long *officer_points);
    void DrawSkills();
    void AddOneSkillPoint();
    void DelOneSkillPoint();
    void ProcessOfficersOrder();
    void DrawOfficers();
    void FireCurrentOfficer();
    void DrawCrew();
    int CalculateVirtualMoney();

    static void __fastcall ButtonCallback(CButton *b, char *Temp);
    static void __fastcall EditHelpCallback(CEdit *e, char *Temp);
    static void __fastcall CrewEditCallback(CEdit *edit, char *userData);
    static void __fastcall OfficerEditCallback(CEdit *edit, char *userData);

    STATUS_ITEM_DESC m_buttons[STATUS_TITLE_COUNT];
    STATUS_ITEM_DESC m_titles[STATUS_TITLE_COUNT];
    byte pad_E860[0x18];
    RECT m_officerRect;
    int m_officerFirst;
    STATUS_LABEL_DESC m_labelCrewNum;
    byte pad_EA00[0x14];
    CEdit *m_editOfficer;
    byte pad_EA18[0x1C];
    CEdit *m_editCrewAvail;
    CEdit *m_editCrewHFire;
    CEdit *m_editCrewPrice;
    int unk_EA40;
    CEdit *m_editHireFire;
    CEdit *m_editSkillDesc;
    CEdit *m_editOfficerDesc;
    CEdit *m_editCrewHireOnTavern;
    byte pad_EA54[0x48];
    int m_skillAddPos[STATUS_COORDINATE_PAIR_CAPACITY];
    int m_skillDelPos[STATUS_COORDINATE_PAIR_CAPACITY];
    char m_reputationText[STATUS_REPUTATION_COUNT][STATUS_REPUTATION_TEXT_CAPACITY];
    char m_skillText[STATUS_SKILL_COUNT][STATUS_SKILL_TEXT_CAPACITY];
    char m_skillName[STATUS_SKILL_COUNT][STATUS_SKILL_TEXT_CAPACITY];
    char m_officerText[STATUS_OFFICER_COUNT][STATUS_OFFICER_TEXT_CAPACITY];
    char m_officerName[STATUS_OFFICER_COUNT][STATUS_OFFICER_NAME_CAPACITY];
    int m_lastSkillDesc;
    int m_lastOfficerDesc;
    int m_officerOrder[STATUS_OFFICER_COUNT];
    int m_reputationTextCount;
    int m_crewAmount;
    int m_crewValue;
    int m_crewMode;
    char m_textCrewAvailable[STATUS_CREW_TEXT_CAPACITY];
    char m_textCrewHire[STATUS_CREW_TEXT_CAPACITY];
    char m_textCrewFire[STATUS_CREW_TEXT_CAPACITY];
    char m_textCrewPrice[STATUS_CREW_TEXT_CAPACITY];
    UI_2D *m_wrapper;
    RECT m_officerRowRects[STATUS_OFFICER_COUNT];
    int m_selectedOfficer;
    STATUS_LABEL_DESC m_labelOfficerName;
    STATUS_LABEL_DESC m_labelOfficerType;
    STATUS_LABEL_DESC m_labelOfficerRank;
    STATUS_LABEL_DESC m_labelOfficerRankNum;
    STATUS_LABEL_DESC m_labelOfficerSalary;
    STATUS_LABEL_DESC m_labelOfficerGold;
    STATUS_LABEL_DESC m_labelOfficerGoldNum;
    STATUS_LABEL_DESC m_labelOfficerSkill;
    int m_officerImages[STATUS_OFFICER_COUNT][STATUS_IMAGE_STATE_COUNT];
    int m_officerDrawEnd;
    int m_officerDrawStart;
    STATUS_LABEL_DESC m_labelSkillName;
    STATUS_LABEL_DESC m_labelSkillPoints;
    byte pad_13884[8];
    int m_skillDxDy[STATUS_COORDINATE_PAIR_CAPACITY];
    int m_skillStartPos[STATUS_COORDINATE_PAIR_CAPACITY];
    int m_skillEStartPos[STATUS_COORDINATE_PAIR_CAPACITY];
    int m_skillBStartPos[STATUS_COORDINATE_PAIR_CAPACITY];
    RECT m_whiteRect;
    RECT m_skillsRect;
    RECT m_skillRowRects[STATUS_SKILL_COUNT];
    char m_skillOrder[STATUS_SKILL_COUNT][STATUS_SKILL_ORDER_CAPACITY];
    int m_skillOrderCount;
    int m_selectedSkill;
    int m_skillImages[STATUS_SKILL_COUNT][STATUS_IMAGE_STATE_COUNT];
    int m_skillFirst;
    int m_skillDrawStart;
    int m_skillDrawEnd;
};

void __fastcall LoadTextFromFile(char *fileName, void *buffer, unsigned int size);
void __fastcall STATUS_EditTextCallback(CEdit *edit, UI_PANEL *panel);
int __fastcall STATUS_FindShipIndex(PLAYER *player);

extern STATUS_TAVERN_INFO *g_tavernInfo;

#endif
