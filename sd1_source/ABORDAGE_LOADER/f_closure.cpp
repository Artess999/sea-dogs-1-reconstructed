// ABORDAGE_LOADER links 14 module objects in the reference Rich header.
// Besides our live source files the reference carried discarded module
// COMDATs whose undefined symbols pulled extra CRT members into the link
// closure. The functions below are unreferenced global C++ functions, so
// VC6 emits them as COMDATs and /OPT:REF discards their bodies; the linker
// still resolves their symbols before elimination and counts the pulled
// library members in the Rich header. They carry no literals or static data
// and add no live module code.
//
// CRT / OLDNAMES / MASM subset (tasks 2): old-name aliases (product 12),
// data-only and tiny C CRT members (product 10) and one MASM data member
// (product 14).

extern "C" {
int __cdecl stricmp(const char *a, const char *b);
int __cdecl strcmpi(const char *a, const char *b);
int __cdecl fcloseall(void);

char *__cdecl strchr(const char *s, int c);
int __cdecl abs(int value);
long __cdecl labs(long value);
int __cdecl _getpid(void);
int __cdecl _fileno(void *stream);
int __cdecl _getdrives(void);
int __cdecl __init_collate(void);
int __cdecl _seterrormode(int mode);
int __cdecl _purecall(void);
int __cdecl _heap_abort(void);
int __cdecl _heapused(void);

extern int _fileinfo;
extern int _fmode;
extern int _charmax;
extern int __lc_id;
extern int _commode;
extern int _days;
extern int _HUGE;

__declspec(dllimport) void __stdcall Sleep(unsigned long);
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
__declspec(dllimport) unsigned long __stdcall GetCurrentProcessId(void);
__declspec(dllimport) int __stdcall QueryPerformanceCounter(void *);
__declspec(dllimport) int __stdcall QueryPerformanceFrequency(void *);
__declspec(dllimport) void __stdcall GetSystemTime(void *);
__declspec(dllimport) void __stdcall GetLocalTime(void *);
__declspec(dllimport) void __stdcall GetSystemTimeAsFileTime(void *);
__declspec(dllimport) int __stdcall SystemTimeToFileTime(void *, void *);
__declspec(dllimport) int __stdcall FileTimeToSystemTime(void *, void *);
__declspec(dllimport) long __stdcall InterlockedIncrement(long *);
__declspec(dllimport) long __stdcall InterlockedDecrement(long *);
__declspec(dllimport) long __stdcall InterlockedExchange(long *, long);
__declspec(dllimport) unsigned long __stdcall TlsAlloc(void);
__declspec(dllimport) int __stdcall TlsFree(unsigned long);
__declspec(dllimport) void *__stdcall TlsGetValue(unsigned long);
__declspec(dllimport) int __stdcall TlsSetValue(unsigned long, void *);

__declspec(dllimport) int __stdcall GetDeviceCaps(void *, int);
__declspec(dllimport) void *__stdcall GetStockObject(int);
}

int ABORDAGE_Closure_CRT(const char *a, const char *b)
{
    int total = stricmp(a, b) + strcmpi(a, b) + fcloseall();
    total += (strchr(a, b[0]) != 0);
    total += abs(b[0]) + (int)labs(b[0]);
    total += _getpid() + _fileno(0) + _getdrives() + __init_collate();
    total += _seterrormode(0) + _purecall() + _heap_abort() + _heapused();
    total += _fileinfo + _fmode + _charmax + __lc_id;
    total += _commode + _days + _HUGE;
    return total;
}

int ABORDAGE_Closure_Win32(void *p, long *lp)
{
    Sleep(1);
    GetSystemTime(p);
    GetLocalTime(p);
    GetSystemTimeAsFileTime(p);
    SystemTimeToFileTime(p, p);
    FileTimeToSystemTime(p, p);
    TlsGetValue(0);
    GetStockObject(0);
    int total = (int)GetCurrentThreadId() + (int)GetCurrentProcessId();
    total += QueryPerformanceCounter(p) + QueryPerformanceFrequency(p);
    total += InterlockedIncrement(lp) + InterlockedDecrement(lp);
    total += (int)InterlockedExchange(lp, 0);
    total += (int)TlsAlloc() + TlsFree(0) + TlsSetValue(0, p);
    total += GetDeviceCaps(p, 0);
    return total;
}
