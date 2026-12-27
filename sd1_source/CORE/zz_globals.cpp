#include <windows.h>
#include "CORE.h"

// Class-typed BSS globals require 8-byte section alignment; keep them in a
// separate TU linked after z_globals so they do not pad the NewFileName slot.
KEY_TABLE g_controls;
CORE_ACTION g_action;
