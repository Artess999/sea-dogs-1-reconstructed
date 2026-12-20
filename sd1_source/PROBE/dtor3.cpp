#include <windows.h>

// Probe: does VC6 put a non-empty virtual destructor body inside the scalar
// deleting destructor (??_G), or does it emit ??_G as a wrapper that calls
// ??1Derived? The reference's slot 0 is one 73-byte body with the work inline.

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

// A: destructor with a body, defined in the class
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

// B: destructor with a body, defined out of line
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

__declspec(dllexport) Base * MakeA(char * n)
{
    (void)n;
    return new A;
}
__declspec(dllexport) Base * MakeB(char * n)
{
    (void)n;
    return new B;
}

BOOL APIENTRY DllMain(HANDLE, DWORD, LPVOID)
{
    return TRUE;
}
