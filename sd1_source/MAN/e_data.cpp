#include <windows.h>
#include "MAN.h"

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

char * g_months[12] = { g_month_jan, g_month_feb, g_month_mar, g_month_apr, g_month_may, g_month_jun,
                        g_month_jul, g_month_aug, g_month_sep, g_month_oct, g_month_nov, g_month_dec };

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
char g_dateFormat[17] = "%s %d, %d, %d.%d";
