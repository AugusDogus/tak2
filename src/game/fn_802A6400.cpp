// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

struct S { char pad[3]; unsigned char b3; char pad1[3]; unsigned char b7; S32 i8; S32 ic; S32 i10; char pad2[4]; S32 i18; char pad3[3]; unsigned char b1f; char pad4[3]; unsigned char b23; U16 h24; unsigned char b26; char pad5; S32 i28; S32 i2c; };
struct Q { char pad[0x1c]; GP(char) q; };
struct E {
    char pad[4]; unsigned char b4; unsigned char b5, b6, b7, b8, b9; U16 ha; S32 ic; S32 i10, i14; char pad1[4]; GP(Q) q; char pad2[0x3c - 0x20];
    S32 i3c, i40; GP(char) i44;
};
struct O { char pad[0xf0]; GP(E) e[4]; char pad2[0x104 - 0x100]; S32 i104; };
extern "C" {
void* memcpy(void*, const void*, unsigned int);
void AnimScript__FreeStringVars(E*);
void fn_802A6344(E*, S*);
void AnimScript__MakeStackAbsolute(char*, E*);
void fn_802A5DD8(O*, int, int);
}
extern "C" int AnimScript__RestoreState(O* o, S* s, unsigned mask)
{
    int sum = 0;
    int i = 0;
    do {
        E* e = o->e[i];
        if (e && e->b5 && (mask & (1 << i))) {
            char* p = *(GP(char)*)((char*)e->q + 0x20);
            e->b9 = s->b7;
            e->b8 = s->b3;
            e->i3c = s->ic;
            e->i40 = s->i10;
            e->b6 = s->b1f;
            e->b7 = s->b23;
            if (e->ic)
                e->ic = (int)p + s->i8;
            e->i10 = s->i28;
            e->i14 = s->i2c;
            e->ha = s->h24;
            e->b4 = s->b26;
            o->i104 = s->i18;
            AnimScript__FreeStringVars(e);
            memcpy(e->i44, (char*)s + 0x34, e->i3c);
            fn_802A6344(e, s);
            AnimScript__MakeStackAbsolute(p, e);
            int stride = e->i40 + 0x34;
            int n = e->i3c + stride;
            n = n + (((n ^ 0xf) + 1) & 0xf);
            s = (S*)((char*)s + n);
            sum += n;
            fn_802A5DD8(o, i, 0);
        }
        i++;
    } while (i <= 3);
    return sum;
}
