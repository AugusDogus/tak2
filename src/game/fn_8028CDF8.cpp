#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
extern "C" {
extern char lbl_803831D4[];
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, unsigned int);
void* memmove(void*, const void*, unsigned int);
U16* fn_80274F60(int, char*, int, int);
char* fn_80275B34(U16*, int);
int fn_80190C20(char*, char*);
}
struct Id { U16 a, b; };
struct Ent {
    GP(char) s;
    Id id;
    void Set(char* x, Id y) { s = x; id = y; }
    Ent& operator=(const Ent& o) { Set(o.s, o.id); return *this; }
};
struct EList {
    GP(Ent) data;
    S32 count, cap, grow, clearOnFree;
    Ent& Get(int i)
    {
        int n = count;
        while (i < 0)
            i += n;
        while (i >= n)
            i -= n;
        return data[i];
    }
    void Insert(int i, const Ent& v)
    {
        if (count == cap) {
            int oldSize = count * sizeof(Ent);
            int newSize = (count + grow) * sizeof(Ent);
            Ent* nd = (Ent*)new char[newSize];
            if (!nd)
                return;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data)
                    delete data;
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree)
                memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        Ent* d = data;
        Ent* at = d + i;
        int tail = count - i;
        if (tail)
            memmove(at + 1, at, tail * sizeof(Ent));
        d[i] = v;
        count++;
    }
};
extern "C" void fn_8028CDF8(int a, int b, unsigned c, EList* l)
{
    U16* t = fn_80274F60(c & 0xffff, lbl_803831D4, a, 0);
    if (t) {
        for (int i = 0; i < *t; i++) {
            Ent e;
            e.s = fn_80275B34(t, i);
            e.id.a = b;
            e.id.b = i;
            int k;
            for (k = 0; k < l->count; k++)
                if (fn_80190C20(e.s, l->Get(k).s) <= 0) break;
            int idx = k;
            if (idx < 0 || idx > l->count) idx = l->count;
            l->Insert(idx, e);
        }
    }
}
