#include "port/types.h"
struct Defs { S32 v0; S32 n4; S32 n8; char a[8]; U32 n14; char b[8]; GP(char) p20; };
struct E {
    char a[4]; U8 b4; U8 b5; S8 b6, b7, b8, b9; U16 ha; GP(S32) pc; S32 i10, i14, i18; GP(Defs) q; char b[8];
    GP(F32) p28; GP(U8) p2c; GP(F32) p30; GP(U8) p34; GP(S32) p38; S32 i3c, i40; GP(char) i44;
};
struct O { char a[0xf0]; GP(E) e[4]; char b[4]; S32 i104; };
struct S { S32 i0, i4, i8, ic, i10, i14, i18, i1c, i20; U16 h24; U8 b26; char a; S32 i28, i2c, i30; char data[1]; };
extern "C" {
extern char lbl_803D5C18[];
void* memcpy(void*, const void*, unsigned int);
void fn_802A5DD8(O*, int, int);
void AnimScript__MakeStackRelative(char*, E*);
void AnimScript__MakeStackAbsolute(char*, E*);
int strlen(const char*);
}
extern "C" unsigned fn_802A5FA4(O* o, S* s)
{
    unsigned mask = 0;
    for (int k = 0; k <= 3; k++) {
        E* e = 0;
        if (o->e[k] && o->e[k]->pc) e = o->e[k];
        if (!e) continue;
        memcpy(lbl_803D5C18, e->p28, e->q->n14 * 4);
        fn_802A5DD8(o, k, 1);
        if (e->b5) {
            char* base = o->e[k] ? (char*)o->e[k]->q->p20 : 0;
            mask |= 1 << k;
            s->i4 = e->b9;
            s->i0 = e->b8;
            s->ic = e->i3c;
            s->i10 = e->i40;
            if (e->pc) {
                s->i8 = (char*)e->pc - base;
                s->i14 = *e->pc;
            }
            s->i18 = o->i104;
            s->i1c = e->b6;
            s->i20 = e->b7;
            int i;
            for (i = e->b9 + 1; i < e->q->n8; i++) e->p38[i] = 0;
            for (i = e->b8 + 1; i < e->q->n4; i++) {
                U8* t = e->p34;
                F32* f = e->p30;
                t[i] = 0;
                f[i] = 0.0f;
            }
            AnimScript__MakeStackRelative(base, e);
            s->h24 = e->ha;
            s->i28 = e->i10;
            s->i2c = e->i14;
            s->b26 = e->b4;
            s->i30 = e->i18;
            memcpy((char*)s + 0x34, e->i44, e->i3c);
            AnimScript__MakeStackAbsolute(base, e);
            if (e->i40) {
                char* p = (char*)s + (e->i3c + 0x34);
                for (unsigned j = 0; j < e->q->n14; j++) {
                    if (e->p2c[j] == 5) {
                        char* str = *(GP(char)*)&e->p28[j];
                        unsigned n = strlen(str) + 1;
                        for (unsigned m = 0; m < n; m++) *p++ = *str++;
                    }
                }
            }
            int stride = e->i40 + 0x34;
            int n = e->i3c + stride;
            n += ((n ^ 0xf) + 1) & 0xf;
            s = (S*)((char*)s + n);
        }
        fn_802A5DD8(o, k, 0);
        memcpy(e->p28, lbl_803D5C18, e->q->n14 * 4);
    }
    return mask;
}
