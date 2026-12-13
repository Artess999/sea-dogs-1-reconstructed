// MODEL.dll links two module objects (two 0x0b/8447 Rich entries) but the
// second one contributes no code and no data: the module range of the
// reference .text is fully covered by MODEL.cpp's bodies, and .rdata/.data
// match a single translation unit byte for byte. This file reproduces that
// empty object, so the Rich table stays identical.
