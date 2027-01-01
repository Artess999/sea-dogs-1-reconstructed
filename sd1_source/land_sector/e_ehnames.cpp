#include "LAND_SECTOR.h"
const char g_funcInit[] = "BOOL LAND_SECTOR::Init(void* _API)";
const char g_funcExecute[] = "long LAND_SECTOR::Execute(DWORD DeltaTime)";
const char g_funcProcDword[] = "long LAND_SECTOR::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)";
const char g_funcProcDword2[] = "long LAND_SECTOR::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)";
const char g_funcCheckDlg[] = "int LAND_SECTOR::Check_dlg(float x,float z,float ay)";
const char g_funcCheckExit[] = "int LAND_SECTOR::Check_exit(float x,float z,float ay,int mode)";
const char g_funcSetFantom[] = "void LAND_SECTOR::setfantom()";
const char g_funcSetZombie[] = "int LAND_SECTOR::setzombie(long entity_id1,PLAYER* pl_ptr)";
const char g_funcLoadLocation[] = "int LAND_SECTOR::LoadLocation(void)";
const char g_funcLoadPoint[] = "void LAND_SECTOR::loadpoint(FILE * f_id,int i)";
const char g_funcLoadLocFile[] = "int LAND_SECTOR::LoadLocatinFile(char *name)";
const char g_funcLoadLocSound[] = "void LAND_SECTOR::LoadLocSound(char *filename)";
const char g_funcCheckModelType[] = "int LAND_SECTOR::CheckModelType(char *name)";
const char g_funcLoadGoodsWeight[] = "void LAND_SECTOR::LoadGoodsWeight()";
const char g_funcCalcVirtualWeight[] = "long LAND_SECTOR::CalculateVirtualWeight(PLAYER *p)";
