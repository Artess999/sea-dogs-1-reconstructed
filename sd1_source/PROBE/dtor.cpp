#include <windows.h>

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
    char pad[0x480];
};

class Derived : public Base
{
  public:
    Derived()
    {
    }
    virtual ~Derived()
    {
    }
    virtual int Run();
};

int Derived::Run()
{
    return 1;
}

__declspec(dllexport) Base * Make(char * name)
{
    (void)name;
    return new Derived;
}

BOOL APIENTRY DllMain(HANDLE, DWORD, LPVOID)
{
    return TRUE;
}
