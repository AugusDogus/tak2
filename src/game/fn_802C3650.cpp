#include "port/types.h"
#include "game/vtab.h"
struct E { GP(void) vt; S32 a; char b[0x20]; GP(char) p24; GP(char) p28; GP(char) p2c; };
struct O { GP(void) vt; S32 v4; GP(E) e; S32 vc; S32 v10; S32 v14; };
extern "C" { extern char lbl_80384BC0[]; extern char lbl_80384BF0[]; }
extern "C" O* fn_802C3650(O* o, int a, int n)
{
    int cnt = n;
    o->v10 = cnt;
    o->vc = cnt;
    o->v14 = cnt;
    o->vt = lbl_80384BC0;
    o->v4 = a;
    char* m = (char*)new char[n * 0x5c];
    int left = n - 1;
    char* p = m;
    if (n) {
        char* q = m + 4;
        do {
            *(S32*)(q + 0x20) = (int)(p + 0x2c);
            *(S32*)(q + 0x24) = (int)(p + 0x50);
            p += 0x5c;
            *(GP(char)*)(q - 4) = lbl_80384BF0;
            *(S32*)q = 2;
            q += 0x5c;
        } while (left-- != 0);
    }
    o->e = (E*)m;
    return o;
}
