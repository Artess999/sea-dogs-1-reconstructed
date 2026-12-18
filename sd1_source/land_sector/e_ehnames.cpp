// Module exception-handler function-name strings (.rdata).
#include "LAND_SECTOR.h"

const char g_funcInit[35] = "BOOL LAND_SECTOR::Init(void* _API)";
const char g_funcExecute[43] = "long LAND_SECTOR::Execute(DWORD DeltaTime)";
const char g_funcProcDword[71] = "long LAND_SECTOR::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)";
const char g_funcProcDword2[71] = "long LAND_SECTOR::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)";
const char g_funcCheckDlg[53] = "int LAND_SECTOR::Check_dlg(float x,float z,float ay)";
const char g_funcCheckExit[63] = "int LAND_SECTOR::Check_exit(float x,float z,float ay,int mode)";
const char g_funcSetFantom[30] = "void LAND_SECTOR::setfantom()";
const char g_funcSetZombie[59] = "int LAND_SECTOR::setzombie(long entity_id1,PLAYER* pl_ptr)";
const char g_funcLoadLocation[36] = "int LAND_SECTOR::LoadLocation(void)";
const char g_funcLoadPoint[47] = "void LAND_SECTOR::loadpoint(FILE * f_id,int i)";
const char g_funcLoadLocFile[45] = "int LAND_SECTOR::LoadLocatinFile(char *name)";
const char g_funcLoadLocSound[47] = "void LAND_SECTOR::LoadLocSound(char *filename)";
const char g_funcCheckModelType[44] = "int LAND_SECTOR::CheckModelType(char *name)";
const char g_funcLoadGoodsWeight[36] = "void LAND_SECTOR::LoadGoodsWeight()";
const char g_funcCalcVirtualWeight[52] = "long LAND_SECTOR::CalculateVirtualWeight(PLAYER *p)";
