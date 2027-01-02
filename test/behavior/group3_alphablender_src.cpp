#include <stdlib.h>

extern "C" void *group3_tracked_realloc(void *ptr, size_t size);

#define realloc group3_tracked_realloc
#include "../../sd1_source/AlphaBlender/c_item.cpp"
#include "../../sd1_source/AlphaBlender/d_render.cpp"
#include "../../sd1_source/AlphaBlender/b_alphablender.cpp"
#undef realloc
