#include <windows.h>

class Base
{
  public:
    Base()
    {
    }
    ~Base()
    {
    }
    virtual unsigned long Delete(unsigned long free)
    {
        this->~Base();
        if (free & 1)
            operator delete(this);
        return (unsigned long)this;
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
