#include "port/types.h"
extern "C" { extern char lbl_80344CE0[]; void* fn_800034A0(void*, int); }
static inline void Init(char* p, int b) { *(S32*)p = b; *(GP(void)*)(p + 4) = lbl_80344CE0; }
extern "C" char* fn_80003AF4(char* p, int b) {
    Init(p, b);
    fn_800034A0(p + 0xc, b);
    *(S32*)(p + 8) = 0xc;
    return p;
}
