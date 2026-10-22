#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
extern "C" {
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned int);
}
struct Pr { S32 a, b; };
struct PList {
    GP(Pr) data;
    S32 count, cap, grow, clearOnFree;
    void Insert(int i, const Pr& v) {
        if (count == cap) {
            int oldSize = count * sizeof(Pr);
            int newSize = (count + grow) * sizeof(Pr);
            Pr* nd = (Pr*)new char[newSize];
            if (!nd) return;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data) delete data;
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree) memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        Pr* d = data;
        Pr* at = d + i;
        int tail = count - i;
        if (tail) memmove(at + 1, at, tail * sizeof(Pr));
        d[i] = v;
        count++;
    }
    void Add(const Pr& v) { Insert(count, v); }
};
extern "C" Pr* fn_801CB364(int, int, int, int);
extern "C" int fn_802EC188(PList* l, int a, int b) {
    Pr* p = fn_801CB364(a, b, 0, 0);
    if (!p) return 0;
    Pr v = *p;
    l->Add(v);
    return l->count - 1;
}
