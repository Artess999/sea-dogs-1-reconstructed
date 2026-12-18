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

char * g_months[12] =
{
    g_month_jan, g_month_feb, g_month_mar, g_month_apr,
    g_month_may, g_month_jun, g_month_jul, g_month_aug,
    g_month_sep, g_month_oct, g_month_nov, g_month_dec
};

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

ZOMBI_BASE::ZOMBI_BASE()
{
    memset(m_matrix, 0, sizeof(m_matrix));
    memset(unk_104, 0, sizeof(unk_104));
    memset(m_value, 0, sizeof(m_value));
    m_18 = 1;
    m_handle = -1;
}

dword ZOMBI_BASE::Init(void * api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

dword ZOMBI_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword ZOMBI_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword ZOMBI_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

dword ZOMBI_BASE::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

dword ZOMBI_BASE::Set6(float v0, float v1, float v2, float v3, float v4,
                       float v5)
{
    m_value[0] = v0;
    m_value[1] = v1;
    m_value[2] = v2;
    m_value[3] = v3;
    m_value[4] = v4;
    m_value[5] = v5;
    return 1;
}
