#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80405808=0x81000000,0x81000004=0x81000100,0x81000104=0 PPC_RETSEQ=fn_8028146C=0/0,fn_8030C710=1/0
// ppcdiff-run: PPC_POKE=0x80405808=0x81000000,0x81000004=0x81000100,0x81000104=0 PPC_RETSEQ=fn_8028146C=0/0,fn_8030C710=1/1 PPC_RET=fn_80280F04=0x82000000
// ppcdiff-run: PPC_POKE=0x80405808=0x81000000,0x81000004=0 PPC_RET=fn_8028146C=1
// ppcdiff-run: PPC_POKE=0x80405808=0 PPC_RET=fn_80280F04=0x82000000
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
extern "C" { extern struct Nd* lbl_80405808; int fn_8028146C(void* n, int a); int fn_8030C710(void* a, void* b, int c); void* fn_801BB8D8(unsigned n); Nd* fn_80280F04(void* p); void fn_8028110C(void* n, int a, int b); void fn_802814A0(void* n, int a); }
struct Nd { GP(Nd) p0; GP(Nd) p4; char name[1]; };
struct Big { char d[0x4c]; };
extern "C" Nd* fn_80280FA8(int a, char* name, int c) {
    Nd* n = lbl_80405808;
    if (n) {
        do {
            if (fn_8028146C(n, a)) return n;
            n = n->p4;
        } while (n);
    }
    n = lbl_80405808;
    while (n) {
        if (fn_8030C710((char*)n + 0xc, name, 9) == 0) goto found;
        n = n->p4;
    }
    n = fn_80280F04(fn_801BB8D8(0x4c));
    {
        Nd* old = lbl_80405808;
        n->p0 = 0;
        n->p4 = old;
        lbl_80405808 = n;
        fn_8028110C(n, (int)name, c);
    }
found:
    fn_802814A0(n, a);
    return n;
}
