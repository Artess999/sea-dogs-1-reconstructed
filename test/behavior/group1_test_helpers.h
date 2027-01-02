#ifndef SD1_GROUP1_TEST_HELPERS_H
#define SD1_GROUP1_TEST_HELPERS_H

#include <windows.h>
#include <stdio.h>
#include <string.h>

static void Group1EnsureDir(const char *path)
{
    char buffer[MAX_PATH];
    strncpy(buffer, path, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = 0;
    for (char *cursor = buffer; *cursor; ++cursor)
    {
        if (*cursor == '\\' || *cursor == '/')
        {
            char saved = *cursor;
            *cursor = 0;
            if (strlen(buffer) > 0 && buffer[strlen(buffer) - 1] != ':')
                CreateDirectoryA(buffer, 0);
            *cursor = saved;
        }
    }
    CreateDirectoryA(buffer, 0);
}

static void Group1MakeTempDir(const char *name, char *outPath, int outCapacity)
{
    char tempRoot[MAX_PATH];
    GetTempPathA(sizeof(tempRoot), tempRoot);
    sprintf(outPath, "%sgroup1_%s_%lu", tempRoot, name, (unsigned long)GetCurrentProcessId());
    Group1EnsureDir(outPath);
    (void)outCapacity;
}

class Group1Cwd
{
public:
    Group1Cwd()
    {
        GetCurrentDirectoryA(sizeof(m_original), m_original);
    }

    ~Group1Cwd()
    {
        SetCurrentDirectoryA(m_original);
    }

    void ChangeTo(const char *path)
    {
        SetCurrentDirectoryA(path);
    }

private:
    char m_original[MAX_PATH];
};

#endif
