#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8037ABD8[];              // toggle variable vtable
char* fn_801C530C(char*, int, const char*, S32*, int, int);   // bool variable ctor
}
// Toggle variable ctor: a bool variable with flags 0xc.
extern "C" char* VarToggle__Init(char* v, const char* name, S32* target, int a, int b)
{
    fn_801C530C(v, 0xc, name, target, a, b);
    F(char*, v, 4) = lbl_8037ABD8;
    return v;
}
