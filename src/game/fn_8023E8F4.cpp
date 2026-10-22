#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
struct E { S32 p; F32 m[9]; char pad[0x34 - 0x28]; };
struct O { S32 pad0; S32 p4; S32 n; GP(E) arr; };
extern "C" {
extern char lbl_803807C4[];
extern GP(void) lbl_804056A0;
int fn_8018E650(char*, ...);
void fn_801C1B80(void*, ...);
void fn_802AE88C(int, F32*);
}
extern "C" int fn_8023E8F4(O* o, int idx, int p) {
    float m[16];
    char buf[0x100];
    if (idx > 0 && idx < o->n) {
        if (p == 0) {
            fn_8018E650(buf, lbl_803807C4, idx, o->n - 1, o->p4);
            fn_801C1B80(lbl_804056A0, buf);
        } else {
            int off = idx * 0x34;
            *(S32*)((char*)(int)o->arr + off) = p;
            fn_802AE88C(p, m);
            E* e = (E*)((char*)(int)o->arr + off);
            e->m[0] = m[0]; e->m[1] = m[1]; e->m[2] = m[2];
            e->m[3] = m[4]; e->m[4] = m[5]; e->m[5] = m[6];
            e->m[6] = m[8]; e->m[7] = m[9]; e->m[8] = m[10];
            if (idx == 1) *(S32*)o->arr = *(S32*)(*(GP(char)*)((char*)o->arr + 0x34) + 0xc0);
            return 1;
        }
    }
    return 0;
}
