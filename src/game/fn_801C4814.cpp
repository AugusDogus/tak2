#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8037AE18[];              // float variable vtable
char* Variable__Init(char*, int, const char*, int, int);   // variable base ctor
void VarRealUnit__SetUnitName(char*, const char*);    // set format string
}
// Float variable ctor (plain setter): target, format, setter, extra.
extern "C" char* VarRealUnit__Init(char* v, int flags, const char* name, F32* target, const char* fmt,
                             int set, int get, int a, int b)
{
    Variable__Init(v, flags, name, a, b);
    F(F32*, v, 0x40) = target;
    F(char*, v, 4) = lbl_8037AE18;
    VarRealUnit__SetUnitName(v, fmt);
    F(int, v, 0x48) = 0;
    F(int, v, 0x50) = set;
    F(int, v, 0x54) = get;
    return v;
}
