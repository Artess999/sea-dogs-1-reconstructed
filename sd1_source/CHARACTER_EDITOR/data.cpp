#include "CHARACTER_EDITOR.h"

char *g_menuStrings[3] = {" Delete ", " Save_curent ", " Exit "};
char *g_fieldLabels[CHARACTER_EDITOR_FIELD_COUNT] = {
    "name:",     "file name:",  "nation:",  "relation:",     "class:",        "3D model:", "current dialog:",
    "ship:",     "speech set:", "address:", "character is:", "officer rank:", "Sailing:",  "Repair:",
    "Commerce:", "Accuracy:",   "Reload:",  "Coordination:", "Combat:",       "Defence:",  "Board Range:"};
byte g_fieldFlags[CHARACTER_EDITOR_FIELD_COUNT] = {0, 0, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0};
char *g_ranks[7] = {"NO_OFFICER_RANK", "FIRST_MATE", "BOATSWAIN", "MASTER_PURSER",
                    "MASTER_GUNNER",   "SURGEON",    "CARPENTER"};

char g_textBuffer[CHARACTER_EDITOR_TEXT_CAPACITY];
PLAYER g_characterData;
