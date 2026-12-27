#ifndef _PATH_H_
#define _PATH_H_

#include <windows.h>
#include "d_types.h"

// Localized INI path helper (0x700 bytes): current directory plus file/dir in
// m_dir, the 0x400 key/value scratch buffer in m_key, the localized
// interface.ini path in m_ini and the language folder token in m_language.
class LOCALIZED_PATH
{
public:
    LOCALIZED_PATH(const char *file, const char *dir, const char *lang);
    ~LOCALIZED_PATH();

    dword GetIniString(const char *app, const char *key, char *out);
    void ResolveIni(char *source);
    void ResolveAt(const char *app, char *source);
    void ResolveTemplate(char *source);
    void ResolveKey(char *buffer, const char *key);
    void ResolveApp(const char *app, char *source);
    char *GetKey(const char *key);
    char *GetKey(const char *app, const char *key);
    void GetKey(const char *app, const char *key, char *out);
    char *GetKeyByName(const char *name);
    char *GetString(const char *app, const char *key);
    void ReadKey(const char *app, const char *key, char *out);
    void WriteKey(const char *app, const char *key, const char *value);
    void ResolveHashString(char *buffer, const char *text);
    void GetText(char *source);
    void GetText(const char *app, const char *key, char *source);
    int GetInt(const char *app, const char *key, int *out);
    int *GetIntList(const char *app, const char *key, int *out);
    void GetIntList(const char *app, const char *key, int *out, int trailingDest);
    void GetRect(const char *app, const char *key, RECT *out, float sx, float sy);
    void GetRect(const char *app, const char *key, int *out);
    void GetRectKey(const char *app, const char *key, int *out, float sx, float sy);
    void GetRectEx(const char *app, const char *key, int *out, float sx, float sy);
    void GetRectWithText(const char *app, const char *key, int *out, char *extra);
    void GetPoint(const char *app, const char *key, int *out, float sx, float sy);
    int GetPair(const char *app, const char *key, int *out);
    void GetPairScaled(const char *app, const char *key, int *out, float sx, float sy);

    char m_dir[0x100];       // +0x000
    char m_key[0x400];       // +0x100
    char m_ini[0x100];       // +0x500
    char m_language[0x100];  // +0x600
};

#endif
