// Fakel.dll links two module objects (two 0x0b/8447 Rich entries) but the
// second one contributes no code and no data: the module range of the
// reference .text is fully covered by Fakel.cpp's bodies (0x10001000 to
// 0x10001430). This file reproduces that empty object, so the Rich table stays
// identical - the same empty unit MODEL, Linker and FIRE use.
