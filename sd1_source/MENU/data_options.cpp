// Extra module globals owned by the Options/MessageBox range (reference
// 0x1001EDF8, 0x1001EC00, 0x1001F7D4..0x1001F7DF).
#include "MENU.h"
#include "w_options.h"

// Reference 0x1001EDF8: 0xE4-byte engine settings image copied from the game
// info block (v31) by OptionsWindow::Create.  Fields overlay the individual
// reference addresses named in w_options.h:
//   +0x04 0x1001EDFC, +0x08 0x1001EE00, +0x0C 0x1001EE04,
//   +0x10 0x1001EE08, +0x14 0x1001EE0C, +0x1C 0x1001EE14,
//   +0x20 0x1001EE18, +0x24 0x1001EE1C, +0x28 0x1001EE20,
//   +0x6C 0x1001EE64, +0x70 0x1001EE68, +0x74 g_optionLanguageBuffer (0x1001EE6C),
//   +0x98 0x1001EE90, +0xA8 0x1001EEA0.
MENU_GAME_SETTINGS g_optionSettings = {0};

// Reference 0x1001EC00: second 0xE4-byte copy of the same settings image.
MENU_GAME_SETTINGS g_optionBackupSettings = {0};

// Reference 0x1001F7D4/0x1001F7D8/0x1001F7DC: zero-initialized buffers passed
// as captions to the three slider buttons (empty strings).
char g_soundSliderLabel[4] = {0};
char g_musicSliderLabel[4] = {0};
char g_gammaSliderLabel[4] = {0};
