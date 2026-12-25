#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8037AC20[];              // bool variable vtable
char* Variable__Init(char*, int, const char*, int, int);   // variable base ctor
}
// Bool variable ctor: target.
extern "C" char* fn_801C530C(char* v, int flags, const char* name, S32* target, int a, int b)
{
    Variable__Init(v, flags, name, a, b);
    F(S32*, v, 0x40) = target;
    F(char*, v, 4) = lbl_8037AC20;
    return v;
}
