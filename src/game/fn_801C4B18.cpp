#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8037ADD0[];              // int variable vtable
char* Variable__Init(char*, int, const char*, int, int);   // variable base ctor
}
// Integer variable ctor: target and flags word.
extern "C" char* fn_801C4B18(char* v, int flags, const char* name, S32* target, int mode, int a, int b)
{
    Variable__Init(v, flags, name, a, b);
    F(S32*, v, 0x40) = target;
    F(int, v, 0x44) = mode;
    F(char*, v, 4) = lbl_8037ADD0;
    return v;
}
