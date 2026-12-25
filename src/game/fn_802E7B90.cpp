#include "port/types.h"
#include "game/vtab.h"
struct Src { char pad[0x18]; S32 i18, i1c; };
struct Sub { VS8(a) VS2(b) virtual void S10(); };
struct O {
    GP(Src) p0;
    char pad[8];
    Sub sub;
    S32 i10, i14, i18;
    GP(GP(char)) p1c;
    GP(GP(char)) p20;
};
extern "C" {
char* fn_80256CD0(Src*, int);
char* fn_80256D14(Src*, int);
int fn_80190E70(char*);
void fn_80190DEC(char*, char*);
void* __builtin_vec_new(unsigned);
}
extern "C" void fn_802E7B90(O* o) {
    o->i14 = o->p0->i18;
    o->i18 = o->p0->i1c;
    o->p1c = (GP(char)*)__builtin_vec_new(o->i14 * sizeof(GP(char)));
    o->p20 = (GP(char)*)__builtin_vec_new(o->i18 * sizeof(GP(char)));
    int i;
    for (i = 0; i < o->i14; i++) {
        char* s = fn_80256CD0(o->p0, i);
        if (s) {
            GP(char)* names = o->p1c;
            names[i] = (char*)__builtin_vec_new(fn_80190E70(s) + 1);
            fn_80190DEC(o->p1c[i], s);
        }
    }
    for (i = 0; i < o->i18; i++) {
        char* s = fn_80256D14(o->p0, i);
        if (s) {
            GP(char)* names = o->p20;
            names[i] = (char*)__builtin_vec_new(fn_80190E70(s) + 1);
            fn_80190DEC(o->p20[i], s);
        }
    }
    o->i10 = 0;
    Sub* sub = &o->sub;
    sub->S10();
}
