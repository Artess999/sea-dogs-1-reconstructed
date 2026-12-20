#include <windows.h>
#include "SAIL.h"

// Module initialized .data block.
char g_coordinatorInit[] = "coordinator";
char g_coordinator[] = "coordinator";
char g_sailInit[] = "sail";
char g_sail[] = "sail";
char g_sailclothInit[] = "Sailcloth";
char g_sailcloth[] = "Sailcloth";
char g_resourceDesc[] = "RESOURCE\\DESC\\";

// Date/format block kept by the original module data.
extern char g_month_jan[];
extern char g_month_feb[];
extern char g_month_mar[];
extern char g_month_apr[];
extern char g_month_may[];
extern char g_month_jun[];
extern char g_month_jul[];
extern char g_month_aug[];
extern char g_month_sep[];
extern char g_month_oct[];
extern char g_month_nov[];
extern char g_month_dec[];

char * g_months[12] = { g_month_jan, g_month_feb, g_month_mar, g_month_apr, g_month_may, g_month_jun,
                        g_month_jul, g_month_aug, g_month_sep, g_month_oct, g_month_nov, g_month_dec };
char g_month_jan[] = "January";
char g_month_feb[] = "February";
char g_month_mar[] = "March";
char g_month_apr[] = "April";
char g_month_may[] = "May";
char g_month_jun[] = "June";
char g_month_jul[] = "July";
char g_month_aug[] = "August";
char g_month_sep[] = "September";
char g_month_oct[] = "October";
char g_month_nov[] = "November";
char g_month_dec[] = "December";
char g_dateFormat[] = "%s %d, %d, %d.%d";

// Module BSS tables.
signed char g_noise[0x4000];
dword g_noiseIndex;
float g_colorScale[25];
byte g_scaleReady;
float g_colorScaleLod1[15];
byte g_scaleReadyLod1;
