#ifndef _RANSACK_PATH_H_
#define _RANSACK_PATH_H_

#include "RANSACK.h"

#define RANSACK_PATH_DIR_CAPACITY 0x100
#define RANSACK_PATH_VALUE_CAPACITY 0x1000
#define RANSACK_PATH_INTERFACE_CAPACITY 0x100
#define RANSACK_PATH_LANGUAGE_CAPACITY 0x100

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

    char m_dir[RANSACK_PATH_DIR_CAPACITY];
    char m_value[RANSACK_PATH_VALUE_CAPACITY];
    char m_interface[RANSACK_PATH_INTERFACE_CAPACITY];
    char m_language[RANSACK_PATH_LANGUAGE_CAPACITY];
};

#endif
