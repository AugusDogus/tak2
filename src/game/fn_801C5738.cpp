#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8037AB48[];              // vector variable vtable
char* Variable__Init(char*, int, const char*, int, int);   // variable base ctor
}
// Vector variable ctor: target and normalize flag.
extern "C" char* fn_801C5738(char* v, int flags, const char* name, F32* target, int normalize, int a, int b)
{
    Variable__Init(v, flags, name, a, b);
    F(F32*, v, 0x40) = target;
    F(int, v, 0x44) = normalize;
    F(char*, v, 4) = lbl_8037AB48;
    return v;
}
