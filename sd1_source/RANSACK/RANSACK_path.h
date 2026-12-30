#ifndef _RANSACK_PATH_H_
#define _RANSACK_PATH_H_

#include "RANSACK.h"

extern char g_templateDefault[4];

const char *__fastcall RansackFindToken(const char *text, const char *token);

class RansackPath
{
public:
    RansackPath(const char *file, const char *dir, const char *lang);
    ~RansackPath();
    void ResolveTemplate(char *source);
    void ResolveKey(char *buffer, const char *token);
    const char *ResolveApp(const char *app, char *source);
    void ReadKey(const char *app, const char *key, char *out);
    char *GetKey(const char *app, const char *key);
    void GetKeyInto(const char *app, const char *key, char *source);
    void GetRectKey(const char *app, const char *key, int *out, float scaleX, float scaleY);

    __forceinline void GetRectKey(const char *app, const char *key, RECT *out, const float &scaleX, const float &scaleY)
    {
        GetRectKey(app, key, reinterpret_cast<int *>(out), scaleX, scaleY);
    }
    void GetIntList(const char *app, const char *key, int *out, int trailingDest);

    __forceinline void GetIntList(const char *app, const char *key, RECT *out, int trailingDest)
    {
        GetIntList(app, key, reinterpret_cast<int *>(out), trailingDest);
    }

    char m_dir[0x100];
    char m_value[0x1000];
    char m_interface[0x100];
    char m_language[0x100];
};

#endif
