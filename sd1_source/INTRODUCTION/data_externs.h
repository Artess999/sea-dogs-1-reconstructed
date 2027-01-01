#include "api2d.h"
#include "ui_globals.h"
#ifndef _INTRO_DATA_EXTERNS_H_
#define _INTRO_DATA_EXTERNS_H_

extern char g_strDefaultValue[];
extern char g_iniKeyDelim[];
extern char g_atKeyDelim[];

#define INTRODUCTION_IMAGE_CACHE_PREFIX_CAPACITY 4
#define INTRODUCTION_DEFAULT_STRING_CAPACITY 12
#define INTRODUCTION_EMPTY_LANGUAGE_CAPACITY 4

extern int g_unkE834;
extern int g_unkE838;
extern char g_imageCachePrefix[INTRODUCTION_IMAGE_CACHE_PREFIX_CAPACITY];
extern char g_defaultStrings[INTRODUCTION_DEFAULT_STRING_CAPACITY];
extern char g_emptyLang[INTRODUCTION_EMPTY_LANGUAGE_CAPACITY];
extern char g_cacheNames[UI_SURFACE_CAPACITY][UI_SURFACE_PATH_CAPACITY];
extern short g_cacheTag;

#endif
