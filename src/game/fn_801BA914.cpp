#include "port/types.h"
extern "C" {
extern char lbl_803D49A0[];
void fn_8019DD60(void*); void fn_8019DE3C(void*);
char* fn_801BA7E4(U32*, int); char* fn_801BA9B0(char*, int, int);
}
extern "C" char* fn_801BA914(char* p, int want) {
    fn_8019DD60(lbl_803D49A0);
    volatile U32* v = (U32*)p;
    do { v--; } while ((int)*v == -1);
    U32* q = (U32*)v;
    unsigned hdr = *q;
    unsigned s = hdr & 0x7ffffff;
    if (hdr & 0x4000000) s |= 0xf8000000;
    int d = (int)s - want;
    char* r;
    if (d > 0) r = fn_801BA7E4(q, d);
    else r = fn_801BA9B0(p, want, 1 << (hdr >> 27));
    fn_8019DE3C(lbl_803D49A0);
    return r;
}
