#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
struct En { S32 a, b, c, d; };
struct OB { S32 n; virtual char* S0(int); };
struct O : OB { char pad[4]; GP(En) e; };
extern "C" {
int fn_801CE3A8(O*, char*, int);
void fn_80191044(char*, char*, int);
}
extern "C" int fn_80257444(O* o, char* buf, int idx, int len)
{
    int r = fn_801CE3A8(o, buf, len - 1);
    if (r >= 0 && o->e[r].c != 0)
        return r;
    char* name = 0;
    int n = o->n;
    if (idx >= 0) {
        if (idx < n) {
            name = o->S0(idx);
            if (name == 0 || o->e[idx].c == 0) {
                n = o->n;
                idx = -1;
            } else
                n = o->n;
        }
    }
    if (idx < 0 || idx >= n) {
        idx = 0;
        if (idx < n) {
            En* p = o->e;
            if (p->c == 0) {
                int j = 0;
                En* q = p;
                do {
                    j++;
                    if (j >= n)
                        break;
                    q++;
                } while (q->c == 0);
                idx = j;
                if (!(idx < n))
                    idx = 0;
            }
        } else
            idx = 0;
        name = o->S0(idx);
    }
    if (name == 0)
        buf[0] = 0;
    else {
        fn_80191044(buf, name, len - 1);
        buf[len - 1] = 0;
    }
    return idx;
}
