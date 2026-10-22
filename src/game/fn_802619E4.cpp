// ppcdiff-run: PPC_RET=fn_801B8BE8=0
// ppcdiff-run: PPC_RET=fn_801B8BE8=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
#include "port/types.h"
#include "game/vtab.h"
extern "C" { void fn_801C04B8(char* buf, char* f, int a, int b); int fn_801B8BE8(char* buf); extern char lbl_8038184C[]; }
struct Oo {
    char d[0x60];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS8(f3)
    VS1(f4)
    virtual int s33();
    virtual int s34();
};
extern "C" int fn_802619E4(Oo* o, int a) {
    char buf[0x100];
    char* fmt = lbl_8038184C;
    int s1 = o->s33();
    fn_801C04B8(buf, fmt, a, s1);
    if (fn_801B8BE8(buf)) return 1;
    int s2 = o->s34();
    fn_801C04B8(buf, fmt, a, s2);
    return fn_801B8BE8(buf);
}
