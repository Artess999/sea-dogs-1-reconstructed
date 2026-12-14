// Fakels_Group.dll links two module objects (two 0x0b/8447 Rich entries) but
// the second one contributes no code and no data: the module range of the
// reference .text is fully covered by Fakels_Group.cpp's bodies. This file
// reproduces that empty object, so the Rich table stays identical - the same
// empty unit MODEL, Linker, FIRE, Fakel and Fakel2 use.
