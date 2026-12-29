#include <windows.h>
#include "api2d.h"
#include "STATUS.h"
char g_strFormatInt4_0[12] = "%d,%d,%d,%d";           // 0x100233e4
char g_strFormatInt2_5[6] = "%d,%d";                  // 0x10023400
char g_strTokenDelimiters[17] = ".,;:\"'()^%$!?<>&";  // 0x10023358
char g_strZero[2] = "0";                              // 0x100216dc

// Module string data, in reference order.

const char g_strLogCSStuffEditHelpCallback[48] = "CSStuff::EditHelpCallback(CEdit *e, char *Temp)";
const char g_strLogCSStuffButtonCallback[48] = "CSStuff::ButtonCallback(CButton *b, char *Temp)";
const char g_strLogCSStuffCalculateVirtualMoney[33] = "CSStuff::CalculateVirtualMoney()";
const char g_strLogCSStuffDrawCrew[20] = "CSStuff::DrawCrew()";
const char g_strLogCSStuffProcessMessage[62] = "CSStuff::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)";
const char g_strLogCSStuffFireCurrentOfficer[30] = "CSStuff::FireCurrentOfficer()";
const char g_strLogCSStuffProcessMessage_1[39] = "CSStuff::ProcessMessage(LPBYTE pMData)";
const char g_strLogCSStuffExecute[34] = "CSStuff::Execute(DWORD DeltaTime)";
const char g_strLogCSStuffRealize[19] = "CSStuff::Realize()";
const char g_strLogCSStuffProcessOfficersOrder[32] = "CSStuff::ProcessOfficersOrder()";
const char g_strLogCSStuffDelOneSkillPoint[28] = "CSStuff::DelOneSkillPoint()";
const char g_strLogCSStuffAddOneSkillPoint[28] = "CSStuff::AddOneSkillPoint()";
const char g_strLogCSStuffDrawSkills[22] = "CSStuff::DrawSkills()";
const char g_strLogCSStuffGetSkillDefine[36] = "CSStuff::GetSkillDefine(char *name)";
const char g_strLogCSStuffStart[17] = "CSStuff::Start()";
const char g_strLogCSStuffInit[16] = "CSStuff::Init()";
const char g_strLogCSShipEditShipNameCallback[56] = "void CSShip::EditShipNameCallback(CEdit *e, char *Temp)";
const char g_strLogCSShipEditHelpCallback[52] = "void CSShip::EditHelpCallback(CEdit *e, char *Temp)";
const char g_strLogCSShipButtonCallback[52] = "void CSShip::ButtonCallback(CButton *b, char *Temp)";
const char g_strLogCSShipProcessMessage_0[43] = "BOOL CSShip::ProcessMessage(LPBYTE pMData)";
const char g_strLogCSShipExecute[38] = "BOOL CSShip::Execute(DWORD DeltaTime)";
const char g_strLogCSShipRealize[23] = "BOOL CSShip::Realize()";
const char g_strLogCSShipDrawInfo[24] = "void CSShip::DrawInfo()";
const char g_strLogCSShipStart[21] = "void CSShip::Start()";
const char g_strLogCSShipStop[20] = "BOOL CSShip::Stop()";
const char g_strLogCSShipInit[20] = "void CSShip::Init()";
const char g_strLogCSShipDestructor[18] = "CSShip::~CSShip()";
const char g_strLogCSShipConstructor[17] = "CSShip::CSShip()";
const char g_strLogCSGoodsIsDrawTovars[29] = "void CSGoods::isDrawTovars()";
const char g_strLogCSGoodsNewTovarSelect[44] = "void CSGoods::NewTovarSelect(long numtovar)";
const char g_strLogCSGoodsScrollTovar[51] = "void CSGoods::Scroll_Tovar(CScroll *s, char *Temp)";
const char g_strLogCSGoodsEditHelpCallback[53] = "void CSGoods::EditHelpCallback(CEdit *e, char *Temp)";
const char g_strLogCSGoodsButtonCallback[53] = "void CSGoods::ButtonCallback(CButton *b, char *Temp)";
const char g_strLogCSGoodsProcessMessage_0[44] = "BOOL CSGoods::ProcessMessage(LPBYTE pMData)";
const char g_strLogCSGoodsExecute[39] = "BOOL CSGoods::Execute(DWORD DeltaTime)";
const char g_strLogCSGoodsDrawTovars[27] = "void CSGoods::DrawTovars()";
const char g_strLogCSGoodsCalculateVirtualWeight[39] = "long CSGoods::CalculateVirtualWeight()";
const char g_strLogCSGoodsRealize[24] = "BOOL CSGoods::Realize()";
const char g_strLogCSGoodsStart[22] = "void CSGoods::Start()";
const char g_strLogCSGoodsInit[21] = "void CSGoods::Init()";
const char g_strLogCSGoodsDestructor[20] = "CSGoods::~CSGoods()";
const char g_strLogCSGoodsConstructor[19] = "CSGoods::CSGoods()";
const char g_strLogCSChestScrollTovar[51] = "void CSChest::Scroll_Tovar(CScroll *s, char *Temp)";
const char g_strLogEditInvTextClearCursor[27] = "EditInvText->curmystr = 0;";
const char g_strLogEditInvTextSetText[28] = "EditInvText->SetText(str1);";
const char g_strLogLoadTextFromFile[41] = "LoadTextFromFile(str,str1,sizeof(str1));";
const char g_strSprintf[8] = "sprintf";
const char g_strLogCSChestNewInventorySelect[47] = "void CSChest::NewInventorySelect(long clikstr)";
const char g_strLogCSChestEditLetterCallback[55] = "void CSChest::EditLetterCallback(CEdit *e, char *Temp)";
const char g_strLogCSChestEditHelpCallback[53] = "void CSChest::EditHelpCallback(CEdit *e, char *Temp)";
const char g_strLogCSChestButtonCallback[53] = "void CSChest::ButtonCallback(CButton *b, char *Temp)";
const char g_strLogCSChestProcessMessage_0[44] = "BOOL CSChest::ProcessMessage(LPBYTE pMData)";
const char g_strLogCSChestDrawInventory[30] = "void CSChest::DrawInventory()";
const char g_strLogCSChestExecute[39] = "BOOL CSChest::Execute(DWORD DeltaTime)";
const char g_strLogCSChestRealize[24] = "BOOL CSChest::Realize()";
const char g_strLogCSChestStop[21] = "BOOL CSChest::Stop()";
const char g_strLogCSChestStart[22] = "void CSChest::Start()";
const char g_strLogCSChestInit[21] = "void CSChest::Init()";
const char g_strLogCSChestDestructor[20] = "CSChest::~CSChest()";
const char g_strLogCSChestConstructor[19] = "CSChest::CSChest()";
const char g_strLogStatusProcessMessage_0[61] = "STATUS::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)";
const char g_strLogStatusProcessMessage[38] = "STATUS::ProcessMessage(LPBYTE pMData)";
const char g_strLogStatusRealize[53] = "STATUS::Realize(DWORD DeltaTime,long viewport_index)";
const char g_strLogStatusFillPartyList[25] = "Status - fill party list";
const char g_strLogStatusGetIslandInfo[25] = "Status - Get island info";
const char g_strLogStatusGetPlayer[20] = "Status - Get player";
const char g_strLogStatusExecute[33] = "STATUS::Execute(DWORD DeltaTime)";
const char g_strLogStatusInit[32] = "BOOL STATUS::Init(void * __api)";
const char g_strLogCLogBookEditHelpCallback[49] = "CLogBook::EditHelpCallback(CEdit *e, char *Temp)";
const char g_strLogCLogBookButtonCallback[49] = "CLogBook::ButtonCallback(Cbutton *b, char *Temp)";
const char g_strLogCLogBookNewPage[30] = "CLogBook::NewPage(long delta)";
const char g_strLogCLogBookProcessMessage_0[40] = "CLogBook::ProcessMessage(LPBYTE pMData)";
const char g_strLogCLogBookExecute[20] = "CLogBook::Execute()";
const char g_strLogCLogBookRealize[20] = "CLogBook::Realize()";
const char g_strLogCLogBookListPages[29] = "CLogBook::ListPages(char *t)";
const char g_strLogCLogBookLoadFile[35] = "CLogBook::LoadFile(char *filename)";
const char g_strLogCLogBookSetCurrentQuest[39] = "void CLogBook::SetCurrentQuest(long q)";
const char g_strLogCLogBookStart[18] = "CLogBook::Start()";
const char g_strLogCLogBookInit[17] = "CLogBook::Init()";
const char g_strLogCLogBookProcessMessage[63] = "CLogBook::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)";
const char g_strLogCSChestProcessMessage[67] = "BOOL CSChest::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)";
const char g_strLogCSChestEditInventoryCallback[58] = "void CSChest::EditInventoryCallback(CEdit *e, char *Temp)";
const char g_strLogCSGoodsProcessMessage[67] = "BOOL CSGoods::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)";
const char g_strLogCSGoodsEditShipTovarCallback[58] = "void CSGoods::EditShipTovarCallback(CEdit *e, char *Temp)";
const char g_strLogCSShipProcessMessage[66] = "BOOL CSShip::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)";
const char g_strLogCSStuffGetSkills[70] = "CSStuff::GetSkills(long code, long *our_points, long *officer_points)";
char g_playerTitle[14] = "Jonh Gorynuch";                                                                  // 0x10021938

// Additional single-character/short literals not listed by IDA.

// Additional single-character/short literals not listed by IDA.
char g_iniKeyDelim[2] = "#";       // 0x1002339c
char g_atKeyDelim[2] = "@";        // 0x100233c0
