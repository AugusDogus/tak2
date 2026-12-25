#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8037AE18[];              // float variable vtable
extern char lbl_8037AEA8[];              // variable base vtable
}
// Float variable dtor: free the format string.
extern "C" void VarRealUnit__Destroy(char* v, int del)
{
    F(char*, v, 4) = lbl_8037AE18;
    if (F(char*, v, 0x44)) delete[] F(char*, v, 0x44);
    F(char*, v, 4) = lbl_8037AEA8;
    if (del & 1) operator delete(v);
}
