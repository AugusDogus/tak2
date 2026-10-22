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
    int n = o->p0->i18;
    o->i14 = n;
    o->i18 = o->p0->i1c;
    o->p1c = (GP(char)*)__builtin_vec_new(n << 2);
    o->p20 = (GP(char)*)__builtin_vec_new(o->i18 << 2);
    for (int i = 0, off = 0; i < o->i14; i++, off += 4) {
        char* s = fn_80256CD0(o->p0, i);
        if (s) {
            GP(char)* t = o->p1c;
            *(GP(char)*)((char*)t + off) = (char*)__builtin_vec_new(fn_80190E70(s) + 1);
            fn_80190DEC(*(GP(char)*)((char*)o->p1c + off), s);
        }
    }
    for (int i = 0, off = 0; i < o->i18; i++, off += 4) {
        char* s = fn_80256D14(o->p0, i);
        if (s) {
            GP(char)* t = o->p20;
            *(GP(char)*)((char*)t + off) = (char*)__builtin_vec_new(fn_80190E70(s) + 1);
            fn_80190DEC(*(GP(char)*)((char*)o->p20 + off), s);
        }
    }
    o->i10 = 0;
    Sub* sp = &o->sub;
    sp->S10();
}
