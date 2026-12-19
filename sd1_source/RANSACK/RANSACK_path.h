#ifndef _RANSACK_PATH_H_
#define _RANSACK_PATH_H_

#include "RANSACK.h"

// Reference default string object at 0x1001C0B4 (zero-initialized).
extern char Default[4];

const char * __fastcall RansackFindToken(const char * text, const char * token);

class RansackPath
{
public:
    RansackPath(const char * file, const char * dir, const char * lang);
    const char * ResolveTemplate(char * source);
    const char * ResolveKey(char * buffer, const char * token);
    const char * ResolveApp(const char * app, char * source);
    const char * ReadKey(const char * app, const char * key, char * out);
    char * GetKey(const char * app, const char * key);
    const char * GetKeyInto(const char * app, const char * key, char * source);
    void GetRectKey(const char * app, const char * key, int * out,
                    float scaleX, float scaleY);
    void GetIntList(const char * app, const char * key, int * out, int count);

    char m_dir[0x100];       // +0x000 .. +0x0FF  main INI file path
    char m_value[0x1000];    // +0x100 .. +0x10FF temporary key value buffer
    char m_interface[0x100]; // +0x1100 .. +0x11FF interface.ini path
    char m_language[0x100];  // +0x1200 .. +0x12FF language folder name
};

#endif
