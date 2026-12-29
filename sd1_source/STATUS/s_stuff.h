#ifndef _S_STUFF_H_
#define _S_STUFF_H_

#include "STATUS.h"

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

    STATUS_ITEM_DESC m_buttons[64];
    STATUS_ITEM_DESC m_titles[64];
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
    int m_skillAddPos[2];
    int m_skillDelPos[2];
    char m_reputationText[7][0x80];
    char m_skillText[9][0x200];
    char m_skillName[9][0x200];
    char m_officerText[6][0x200];
    char m_officerName[6][0x80];
    int m_lastSkillDesc;
    int m_lastOfficerDesc;
    int m_officerOrder[6];
    int m_reputationTextCount;
    int m_crewAmount;
    int m_crewValue;
    int m_crewMode;
    char m_textCrewAvailable[0x200];
    char m_textCrewHire[0x200];
    char m_textCrewFire[0x200];
    char m_textCrewPrice[0x200];
    UI_2D *m_wrapper;
    RECT m_officerRowRects[6];
    int m_selectedOfficer;
    STATUS_LABEL_DESC m_labelOfficerName;
    STATUS_LABEL_DESC m_labelOfficerType;
    STATUS_LABEL_DESC m_labelOfficerRank;
    STATUS_LABEL_DESC m_labelOfficerRankNum;
    STATUS_LABEL_DESC m_labelOfficerSalary;
    STATUS_LABEL_DESC m_labelOfficerGold;
    STATUS_LABEL_DESC m_labelOfficerGoldNum;
    STATUS_LABEL_DESC m_labelOfficerSkill;
    int m_officerImages[6][2];
    int m_officerDrawEnd;
    int m_officerDrawStart;
    STATUS_LABEL_DESC m_labelSkillName;
    STATUS_LABEL_DESC m_labelSkillPoints;
    byte pad_13884[8];
    int m_skillDxDy[2];
    int m_skillStartPos[2];
    int m_skillEStartPos[2];
    int m_skillBStartPos[2];
    RECT m_whiteRect;
    RECT m_skillsRect;
    RECT m_skillRowRects[9];
    char m_skillOrder[9][0x40];
    int m_skillOrderCount;
    int m_selectedSkill;
    int m_skillImages[9][2];
    int m_skillFirst;
    int m_skillDrawStart;
    int m_skillDrawEnd;
};

void __fastcall LoadTextFromFile(char *fileName, void *buffer, unsigned int size);
void __fastcall STATUS_EditTextCallback(CEdit *edit, UI_PANEL *panel);
int __fastcall STATUS_FindShipIndex(PLAYER *player);

extern STATUS_TAVERN_INFO *g_tavernInfo;

#endif
