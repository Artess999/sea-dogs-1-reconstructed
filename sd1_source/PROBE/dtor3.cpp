#include <windows.h>

int g_counter = 0;

extern "C" void g_work(int v)
{
    g_counter += v;
}

class Base
{
public:
    Base()
    {
    }

    virtual ~Base()
    {
    }

    virtual int Run()
    {
        return 0;
    }

    char pad[0x40];
};

class A : public Base
{
public:
    A()
    {
    }

    virtual ~A()
    {
        g_work(1);
    }

    virtual int Run()
    {
        return 1;
    }
};

class B : public Base
{
public:
    B()
    {
    }

    virtual ~B();

    virtual int Run()
    {
        return 2;
    }
};

B::~B()
{
    g_work(2);
}

__declspec(dllexport) Base *MakeA(char *n)
{
    return new A;
}

__declspec(dllexport) Base *MakeB(char *n)
{
    return new B;
}

BOOL APIENTRY DllMain(HANDLE, DWORD, LPVOID)
{
    return TRUE;
}
