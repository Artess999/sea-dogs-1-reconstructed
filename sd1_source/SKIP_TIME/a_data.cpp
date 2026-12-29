#include <windows.h>
#include "SKIP_TIME.h"

// Module initialized data in reference .data order.

char g_defaultFieldValue[2] = "0";

char *g_months[12] = {
    "January", "February", "March",     "April",   "May",      "June",
    "July",    "August",   "September", "October", "November", "December",
};

char g_monthTable[13][32] = {"",     "January", "February",  "March",   "April",    "May",     "July",
                             "June", "August",  "September", "October", "November", "December"};
