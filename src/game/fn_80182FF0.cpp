// ppcdiff-run: --sane
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_8036E710[], lbl_8036A618[];     // vtables (base, final)
}
static inline void Words(char* d, char* s, int from, int to)
{
    for (int o = from; o < to; o += 4) F(U32, d, o) = F(U32, s, o);
}
// Compiler-generated copy constructor of a 0xe4-byte class with its vptr at +0x48 (d from s): the vptr is set
// (base, then final vtable) and every member copied. Returns d.
extern "C" char* fn_80182FF0(char* d, char* s)
{
    F(GP(char), d, 0x48) = lbl_8036E710;
    Words(d, s, 0, 0x2c);
    F(F32, d, 0x2c) = F(F32, s, 0x2c);
    F(F32, d, 0x30) = F(F32, s, 0x30);
    F(F32, d, 0x34) = F(F32, s, 0x34);
    F(U32, d, 0x38) = F(U32, s, 0x38);
    F(F32, d, 0x3c) = F(F32, s, 0x3c);
    F(U32, d, 0x40) = F(U32, s, 0x40);
    F(GP(char), d, 0x48) = lbl_8036A618;
    F(U32, d, 0x44) = F(U32, s, 0x44);
    Words(d, s, 0x4c, 0x5c);
    F(F32, d, 0x5c) = F(F32, s, 0x5c);
    Words(d, s, 0x60, 0xe0);
    F(F32, d, 0xe0) = F(F32, s, 0xe0);
    return d;
}
