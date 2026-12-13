// PLAYER.dll links two module objects (two 0x0b/8447 Rich entries). The
// reference .text is covered entirely by the CRT, and .rdata/.data match a
// single translation unit, so this second object carries no code and no data -
// the same empty unit MODEL, Linker and FIRE use. It exists so the Rich table
// stays identical.
