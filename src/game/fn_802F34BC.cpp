#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
extern "C" {
extern F32 lbl_80406404;
void fn_802F1B10(void*);
void fn_8029F1D4(int);
void fn_802F1B8C(void*, void*, float);
void fn_802F372C(void*, int);
}
struct T { S32 w[3]; unsigned char c[4]; S32 f10; S32 f14; S32 w2[5]; };
struct E { char pad[0x98]; };
struct O { char pad[0xc]; S32 f0c; char pad2[0x28 - 0x10]; GP(char) arr; U32 n; };
extern "C" int fn_802F34BC(O* o, T* src, unsigned n)
{
    if (n == 0 || src == 0 || o->f0c == 0)
        return 0;
    o->n = n;
    int k = n - 1;
    char* raw = new char[n * 0x98 + 8];
    char* p = raw + 8;
    *(U32*)(raw) = n;
    char* q = p;
    if (n) {
        do {
            fn_802F1B10(q);
            q += 0x98;
        } while (k-- != 0);
    }
    o->arr = p;
    fn_8029F1D4(o->f0c);
    for (unsigned i = 0; i < o->n;) {
        T t = src[i];
        int off = i * 0x98;
        i++;
        if (t.f14) {
            int a = t.c[0] + t.c[0];
            if (a < 0xff)
                a = 0xff;
            t.c[0] = a;
            int b = t.c[1] + t.c[1];
            if (b < 0xff)
                b = 0xff;
            t.c[1] = b;
            int c = t.c[2] + t.c[2];
            if (c < 0xff)
                c = 0xff;
            t.c[2] = c;
            int d = t.c[3] + t.c[3];
            if (d < 0xff)
                d = 0xff;
            t.c[3] = d;
        }
        fn_802F1B8C(o->arr + off, &t, lbl_80406404);
    }
    fn_802F372C(o, 0);
    return 1;
}
