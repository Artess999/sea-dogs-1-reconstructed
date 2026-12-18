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

extern int _fileinfo;
extern int _fmode;
extern int _charmax;
extern int __lc_id;
extern int _sys_nerr;
extern int _tls_index;
extern int _commode;
extern int _days;
extern int _tzname;
extern int _HUGE;
}

int ABORDAGE_Closure_CRT(const char *a, const char *b)
{
    int total = stricmp(a, b) + strcmpi(a, b) + fcloseall();
    total += (strchr(a, b[0]) != 0);
    total += abs(b[0]) + (int)labs(b[0]);
    total += _getpid() + _fileno(0) + _getdrives() + __init_collate();
    total += _seterrormode(0);
    total += _fileinfo + _fmode + _charmax + __lc_id + _sys_nerr;
    total += _tls_index + _commode + _days + _tzname + _HUGE;
    return total;
}
