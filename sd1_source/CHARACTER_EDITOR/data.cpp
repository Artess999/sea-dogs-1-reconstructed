// CHARACTER_EDITOR module static data in reference address order.
#include "CHARACTER_EDITOR.h"

extern char g_strDelete[];

char *g_menuStrings[3] = {g_strDelete, " Save_curent ", " Exit "};
char *g_fieldLabels[21] = {
    "name:",     "file name:",  "nation:",  "relation:",     "class:",        "3D model:", "current dialog:",
    "ship:",     "speech set:", "address:", "character is:", "officer rank:", "Sailing:",  "Repair:",
    "Commerce:", "Accuracy:",   "Reload:",  "Coordination:", "Combat:",       "Defence:",  "Board Range:"};
byte g_fieldFlags[21] = {0, 0, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0};
char *g_ranks[7] = {"NO_OFFICER_RANK", "FIRST_MATE", "BOATSWAIN", "MASTER_PURSER",
                    "MASTER_GUNNER",   "SURGEON",    "CARPENTER"};

char g_strDelete[9] = " Delete ";
char *g_months[12] = {"January", "February", "March",     "April",   "May",      "June",
                      "July",    "August",   "September", "October", "November", "December"};

char g_textBuffer[0x104];
PLAYER g_characterData;
