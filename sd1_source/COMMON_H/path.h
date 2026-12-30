#ifndef _PATH_H_
#define _PATH_H_

#include <windows.h>
#include "d_types.h"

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

    __forceinline int GetInt(const char *app, const char *key, RECT *out)
    {
        return GetInt(app, key, reinterpret_cast<int *>(out));
    }
    int *GetIntList(const char *app, const char *key, int *out);

    __forceinline int *GetIntList(const char *app, const char *key, RECT *out)
    {
        return GetIntList(app, key, reinterpret_cast<int *>(out));
    }
    void GetIntList(const char *app, const char *key, int *out, int trailingDest);

    __forceinline void GetIntList(const char *app, const char *key, RECT *out, int trailingDest)
    {
        GetIntList(app, key, reinterpret_cast<int *>(out), trailingDest);
    }
    void GetRect(const char *app, const char *key, RECT *out, float sx, float sy);
    void GetRect(const char *app, const char *key, RECT *out);
    void GetRectKey(const char *app, const char *key, int *out, float sx, float sy);

    __forceinline void GetRectKey(const char *app, const char *key, RECT *out, const float &sx, const float &sy)
    {
        int *coords = reinterpret_cast<int *>(out);
        GetRectKey(app, key, coords, sx, sy);
    }

    void GetRectEx(const char *app, const char *key, RECT *out, float sx, float sy);
    void GetRectWithText(const char *app, const char *key, RECT *out, char *extra);
    void GetPoint(const char *app, const char *key, int *out, float sx, float sy);

    __forceinline void GetPoint(const char *app, const char *key, POINT *out, const float &sx, const float &sy)
    {
        GetPoint(app, key, reinterpret_cast<int *>(out), sx, sy);
    }
    int GetPair(const char *app, const char *key, int *out);
    void GetPairScaled(const char *app, const char *key, int *out, float sx, float sy);

    char m_dir[0x100];
    char m_key[0x400];
    char m_ini[0x100];
    char m_language[0x100];
};

__forceinline int *RectToIntPtr(RECT *rect)
{
    return reinterpret_cast<int *>(rect);
}

#endif
