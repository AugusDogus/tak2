// ppcdiff-run: --sane
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
char* fn_80187BC8(char* d, char* s);     // assignment of the member at +0x10
}
static inline void Words(char* d, char* s, int from, int to)
{
    for (int o = from; o < to; o += 4) F(U32, d, o) = F(U32, s, o);
}
// Compiler-generated assignment of a 0x1ec-byte class (d = s): every member is copied, the member at +0x10 through
// its own operator; the two vptrs inside it (+0x198 and +0x1a8) are left alone. Returns d.
extern "C" char* fn_80181284(char* d, char* s)
{
    Words(d, s, 0, 0x10);
    fn_80187BC8(d + 0x10, s + 0x10);
    Words(d, s, 0x164, 0x198);
    F(U32, d, 0x19c) = F(U32, s, 0x19c);
    U32 vptr = F(U32, d, 0x1a8);
    Words(d, s, 0x1a0, 0x1a8);
    F(volatile U32, d, 0x1a8) = vptr;              // the original copies the whole member and puts its vptr back
    Words(d, s, 0x1ac, 0x1ec);
    return d;
}
