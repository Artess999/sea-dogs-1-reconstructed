#include <windows.h>
#include <string.h>
#include "ZOMBI.h"

extern char g_month_jan[8];
extern char g_month_feb[9];
extern char g_month_mar[6];
extern char g_month_apr[6];
extern char g_month_may[4];
extern char g_month_jun[5];
extern char g_month_jul[5];
extern char g_month_aug[7];
extern char g_month_sep[10];
extern char g_month_oct[8];
extern char g_month_nov[9];
extern char g_month_dec[9];

char *g_months[12] = {g_month_jan, g_month_feb, g_month_mar, g_month_apr, g_month_may, g_month_jun,
                      g_month_jul, g_month_aug, g_month_sep, g_month_oct, g_month_nov, g_month_dec};

char g_month_jan[8] = "January";
char g_month_feb[9] = "February";
char g_month_mar[6] = "March";
char g_month_apr[6] = "April";
char g_month_may[4] = "May";
char g_month_jun[5] = "June";
char g_month_jul[5] = "July";
char g_month_aug[7] = "August";
char g_month_sep[10] = "September";
char g_month_oct[8] = "October";
char g_month_nov[9] = "November";
char g_month_dec[9] = "December";
int g_deadOne = 1;

GAME_ENTITY::GAME_ENTITY()
{
    memset(&m_matrix, 0, sizeof(m_matrix));
    memset(m_angles.v, 0, sizeof(m_angles.v));
    memset(m_value, 0, sizeof(m_value));
    m_active = 1;
    m_handle = -1;
}

BOOL GAME_ENTITY::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

long GAME_ENTITY::Execute(dword delta)
{
    return 0;
}

long GAME_ENTITY::ProcessMessage(LPBYTE pData)
{
    return 0;
}

long GAME_ENTITY::Realize(dword delta, long viewIndex)
{
    return 1;
}

dword GAME_ENTITY::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

dword GAME_ENTITY::SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5)
{
    m_value[0] = value0;
    m_value[1] = value1;
    m_value[2] = value2;
    m_value[3] = value3;
    m_value[4] = value4;
    m_value[5] = value5;
    return 1;
}
