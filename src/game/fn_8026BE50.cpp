// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern char lbl_803780A5[]; }
// Case-insensitive prefix comparison (stops at either end): 0 when equal so far, else difference of the first mismatching bytes.
extern "C" int fn_8026BE50(const char* a, const char* b)
{
    int c = *a;
    if (c) {
        int d = (unsigned char)*b;
        if (d) {
            do {
                int sa = (signed char)c;
                int la = sa;
                if (lbl_803780A5[sa] & 1) la = sa + 0x20;
                int sb = (signed char)d;
                int lb = sb;
                if (lbl_803780A5[sb] & 1) lb = sb + 0x20;
                if (la != lb) return sb - sa;
                c = *++a;
                b++;
                if (!c) break;
                d = (unsigned char)*b;
            } while (d);
        }
    }
    return 0;
}
