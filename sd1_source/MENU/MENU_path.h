#ifndef _MENU_PATH_H_
#define _MENU_PATH_H_

#include "MENU.h"

// Reference global at 0x1001F7F8 (zero-initialized default value used by
// ResolveTemplate).
extern char Default[4];

// 0x1000EE30 free helper (implemented in ui_controls.cpp): find a token in a
// string and return the character after it, skipping spaces.
const char * __fastcall sub_1000EE30(const char * str, const char * sub);

class MenuPath
{
  public:
    MenuPath(const char * file, const char * dir, const char * lang);                 // 0xEF00
    const char * ResolveTemplate(char * source);                                      // 0xEFE0
    char * GetKeyByName(const char * name);                                           // 0xF160
    const char * ResolveApp(const char * app, char * source);                         // 0xF1A0
    const char * ReadKey(const char * app, const char * key, char * out);             // 0xF410
    char * GetKey(const char * app, const char * key);                                // 0xF520
    const char * GetKeyCopy(const char * app, const char * key, char * out);          // 0xF640
    void GetText(char * source);                                                      // 0xF7A0
    BOOL WriteKey(const char * app, const char * key, const char * value);            // 0xF830
    int GetInt(const char * app, const char * key, int * out);                        // 0xF860
    int * GetIntList(const char * app, const char * key, int * out);                  // 0xF990
    void GetRect(const char * app, const char * key, RECT * out, float sx, float sy); // 0xFAE0
    void GetPoint(const char * app, const char * key, int * out, float sx, float sy); // 0xFC80

    char m_file[0x100];      // +0x000
    char m_value[0x400];     // +0x100
    char m_interface[0x100]; // +0x500
    char m_language[0x100];  // +0x600
};

#endif
