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
char g_dateFormat[17] = "%s %d, %d, %d.%d";

// Module constants in reference .rdata order.
extern const float  g_pi = 3.1415927f;
extern const float  g_f_063 = 0.062831856f;
extern const float  g_f_neg01 = -0.1f;
extern const float  g_f_01 = 0.1f;
extern const float  g_f_zero = 0.0f;
extern const float  g_f_00015 = 0.0015f;
extern const double g_d_zero = 0.0;
extern const float  g_f_100 = 100.0f;
extern const float  g_f_05236 = 0.52359879f;
extern const float  g_f_pi2 = 1.5707964f;
extern const float  g_f_03 = 0.3f;
extern const float  g_f_20944 = 2.0943952f;
extern const double g_d_0091 = 0.09099999815225601;
extern const double g_d_025 = 0.25;
extern const float  g_f_042 = 0.42f;
extern const float  g_f_005236 = 0.052359879f;
extern const float  g_f_0395 = 0.395f;
extern const float  g_f_0375 = 0.375f;
extern const float  g_f_06 = 0.6f;
extern const double g_d_05 = 0.5;
extern const float  g_f_05 = 0.5f;
extern const float  g_f_1 = 1.0f;
extern const double g_d_0395 = 0.39499999955296516;
extern const float  g_f_07854 = 0.78539819f;
extern const double g_d_0375 = 0.375;
extern const double g_d_0275 = 0.2749999985098839;
extern const double g_d_0285 = 0.2849999964237213;
extern const float  g_f_2 = 2.0f;
extern const float  g_f_007854 = 0.078539819f;
extern const float  g_f_00012 = 0.0012f;
extern const float  g_f_00005 = 0.0005f;
extern const float  g_f_0001 = 0.001f;
extern const float  g_f_00001 = 0.00010000000474974513f;
