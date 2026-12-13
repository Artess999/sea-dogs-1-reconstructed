// FIRE.dll links two module objects (two 0x0b/8447 Rich entries). Once the
// three large bodies are in, .text, .rdata and .data must be reproduced by
// FIRE.cpp alone, so the second object carries no code and no data - the same
// empty unit MODEL and Linker use.
