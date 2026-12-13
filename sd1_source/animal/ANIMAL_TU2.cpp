// Animal.dll links two module objects (two 0x0b/8447 Rich entries). Once the
// fifteen module bodies are in, .text, .rdata and .data are reproduced by
// ANIMAL.cpp alone, so the second object carries no code and no data - the same
// empty unit FIRE2, FIRE, MODEL and Linker use.
