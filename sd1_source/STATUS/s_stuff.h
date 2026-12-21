#ifndef _S_STUFF_H_
#define _S_STUFF_H_

#include "STATUS.h"

// Named view of the shared player record at the offsets CSStuff accesses
// outside the fields declared on STATUS_PLAYER in STATUS.h.
struct STUFF_PLAYER_VIEW
{
    byte unk_000[0x84];     // +0x000 .. +0x083
    int m_nextRank;         // +0x084 experience required for next rank (next rank display)
    byte unk_088[0xF0];     // +0x088 .. +0x177
    char m_officerName[0x20];  // +0x178 .. +0x197 (officer name text)
    char m_fireMessage[0x20];  // +0x198 .. +0x1B7 (fire message text)
    byte unk_1B8[0x14];     // +0x1B8 .. +0x1CB
    int m_rankNum;          // +0x1CC rank number
    int m_experience;       // +0x1D0 experience points (experience display)
    int m_gold;             // +0x1D4
    byte unk_1D8[0x200];    // +0x1D8 .. +0x3D7
    int m_reputationScore;  // +0x3D8
    int unk_3DC;            // +0x3DC
    int m_freeSkillPoints;  // +0x3E0
    byte unk_3E4[0xC4];     // +0x3E4 .. +0x4A7
    int m_locationType;     // +0x4A8
};

// The current tavern/port record referenced at 0x10025ED0.
typedef STATUS_TAVERN_INFO STUFF_TAVERN_INFO;

class CSStuff : public UI_PANEL
{
public:
    CSStuff();
    ~CSStuff();

    virtual dword Init();
    virtual dword Start();

    virtual dword Stop()
    {
        return 1;
    }

    virtual dword Realize();
    virtual dword Execute(dword DeltaTime);
    virtual dword ProcessMessage(dword iMsg, dword wParam, dword lParam);

    static void __stdcall GetSkills(long code, long *our_points, long *officer_points);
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

    STATUS_ITEM_DESC m_buttons[64];           // +0x0060 .. +0x745F
    STATUS_ITEM_DESC m_titles[64];            // +0x7460 .. +0xE85F
    byte pad_E860[0x18];                      // +0xE860 .. +0xE877
    RECT m_officerRect;                       // +0xE878 .. +0xE887
    int m_officerFirst;                       // +0xE888
    STATUS_LABEL_DESC m_labelCrewNum;         // +0xE88C .. +0xE9FF
    byte pad_EA00[0x14];                      // +0xEA00 .. +0xEA13
    CEdit *m_editOfficer;                     // +0xEA14
    byte pad_EA18[0x1C];                      // +0xEA18 .. +0xEA33
    CEdit *m_editCrewAvail;                   // +0xEA34
    CEdit *m_editCrewHFire;                   // +0xEA38
    CEdit *m_editCrewPrice;                   // +0xEA3C
    int unk_EA40;                             // +0xEA40
    CEdit *m_editHireFire;                    // +0xEA44
    CEdit *m_editSkillDesc;                   // +0xEA48
    CEdit *m_editOfficerDesc;                 // +0xEA4C
    CEdit *m_editCrewHireOnTavern;            // +0xEA50
    byte pad_EA54[0x48];                      // +0xEA54 .. +0xEA9B
    int m_skillAddPos[2];                     // +0xEA9C .. +0xEAA3
    int m_skillDelPos[2];                     // +0xEAA4 .. +0xEAAB
    char m_reputationText[7][0x80];           // +0xEAAC .. +0xEE2B
    char m_skillText[9][0x200];               // +0xEE2C .. +0x1002B
    char m_skillName[9][0x200];               // +0x1002C .. +0x1122B
    char m_officerText[6][0x200];             // +0x1122C .. +0x11E2B
    char m_officerName[6][0x80];              // +0x11E2C .. +0x1212B
    int m_lastSkillDesc;                      // +0x1212C
    int m_lastOfficerDesc;                    // +0x12130
    int m_officerOrder[6];                    // +0x12134 .. +0x1214B
    int m_reputationTextCount;                // +0x1214C
    int m_crewAmount;                         // +0x12150
    int m_crewValue;                          // +0x12154
    int m_crewMode;                           // +0x12158
    char m_textCrewAvailable[0x200];          // +0x1215C .. +0x1235B
    char m_textCrewHire[0x200];               // +0x1235C .. +0x1255B
    char m_textCrewFire[0x200];               // +0x1255C .. +0x1275B
    char m_textCrewPrice[0x200];              // +0x1275C .. +0x1295B
    STATUS_UI_WRAPPER *m_wrapper;             // +0x1295C
    RECT m_officerRowRects[6];                // +0x12960 .. +0x129BF
    int m_selectedOfficer;                    // +0x129C0
    STATUS_LABEL_DESC m_labelOfficerName;     // +0x129C4 .. +0x12B37
    STATUS_LABEL_DESC m_labelOfficerType;     // +0x12B38 .. +0x12CAB
    STATUS_LABEL_DESC m_labelOfficerRank;     // +0x12CAC .. +0x12E1F
    STATUS_LABEL_DESC m_labelOfficerRankNum;  // +0x12E20 .. +0x12F93
    STATUS_LABEL_DESC m_labelOfficerSalary;   // +0x12F94 .. +0x13107
    STATUS_LABEL_DESC m_labelOfficerGold;     // +0x13108 .. +0x1327B
    STATUS_LABEL_DESC m_labelOfficerGoldNum;  // +0x1327C .. +0x133EF
    STATUS_LABEL_DESC m_labelOfficerSkill;    // +0x133F0 .. +0x13563
    int m_officerImages[6][2];                // +0x13564 .. +0x13593
    int m_officerDrawEnd;                     // +0x13594
    int m_officerDrawStart;                   // +0x13598
    STATUS_LABEL_DESC m_labelSkillName;       // +0x1359C .. +0x1370F
    STATUS_LABEL_DESC m_labelSkillPoints;     // +0x13710 .. +0x13883
    byte pad_13884[8];                        // +0x13884 .. +0x1388B
    int m_skillDxDy[2];                       // +0x1388C .. +0x13893
    int m_skillStartPos[2];                   // +0x13894 .. +0x1389B
    int m_skillEStartPos[2];                  // +0x1389C .. +0x138A3
    int m_skillBStartPos[2];                  // +0x138A4 .. +0x138AB
    RECT m_whiteRect;                         // +0x138AC .. +0x138BB
    RECT m_skillsRect;                        // +0x138BC .. +0x138CB
    RECT m_skillRowRects[9];                  // +0x138CC .. +0x1395B
    char m_skillOrder[9][0x40];               // +0x1395C .. +0x13B9B
    int m_skillOrderCount;                    // +0x13B9C
    int m_selectedSkill;                      // +0x13BA0
    int m_skillImages[9][2];                  // +0x13BA4 .. +0x13BEB
    int m_skillFirst;                         // +0x13BEC
    int m_skillDrawStart;                     // +0x13BF0
    int m_skillDrawEnd;                       // +0x13BF4
};

// Shared helpers implemented by other STATUS translation units.
void __fastcall STATUS_LoadTextFromFile(char *fileName, void *buffer,
                                        unsigned int size);  // 0x10012E90
void __fastcall STATUS_EditTextCallback(CEdit *edit,
                                        UI_PANEL *panel);    // 0x100068C0
int __fastcall STATUS_FindShipIndex(STATUS_PLAYER *player);  // 0x10006CF0

// Module globals introduced by s_stuff.cpp.
extern STUFF_TAVERN_INFO *g_tavernInfo;  // 0x10025ED0

#endif
