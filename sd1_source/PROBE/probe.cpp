// Toolchain probe: a tiny DLL whose Rich header and code shape identify the
// compiler build. Not part of any target.

#include <windows.h>

class Entity
{
public:
    Entity()
    {
    }

    virtual ~Entity()
    {
    }

    virtual int Execute(int n)
    {
        return n;
    }
};

class PROBE : public Entity
{
public:
    PROBE() : m_value(0)
    {
    }

    virtual ~PROBE()
    {
    }

    virtual int Execute(int n);

private:
    int m_value;
};

int PROBE::Execute(int n)
{
    int s = 0;
    for (int i = 0; i < n; ++i)
    {
        switch (i & 3)
        {
            case 0:
                s += i;
                break;
            case 1:
                s -= i * 2;
                break;
            case 2:
                s ^= i;
                break;
            default:
                s += 7;
                break;
        }
        s += (int)(s * 0.5f);
    }
    m_value = s;
    return s;
}

extern "C" __declspec(dllexport) Entity *__cdecl CreateEntity(char *name)
{
    (void)name;
    return new PROBE;
}

BOOL APIENTRY DllMain(HANDLE, DWORD, LPVOID)
{
    return TRUE;
}
