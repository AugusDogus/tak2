// ppcdiff-run: PPC_FEWVALS=2
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
// Collects the non-zero entries of the pair at +0x3c that differ from the main one (+8) into the 3-slot list at +0x44 (main first), zero filling the rest.
extern "C" void fn_801FCC98(int arg0) {
    int n;
    int src;
    int dst;
    int end;
    int v;
    int p;
    int off;
    int off2;
    n = 0;
    if (*(S32*)(arg0 + 8) != 0) {
        *(S32*)(arg0 + 68) = *(S32*)(arg0 + 8);
        n = 1;
    }
    src = arg0 + 60;
    off = n * 4 + 68;
    dst = off + arg0;
    end = arg0 + 64;
    do {
        v = *(S32*)src;
        src += 4;
        if (v != 0 && v != *(S32*)(arg0 + 8)) {
            *(S32*)dst = v;
            n += 1;
            dst += 4;
        }
    } while (src <= end);
    if (n <= 2) {
        off2 = n * 4 + 68;
        p = off2 + arg0;
        n = 3 - n;
        do {
            *(S32*)p = 0;
            p += 4;
        } while (--n != 0);
    }
}
