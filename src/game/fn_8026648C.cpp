#include "port/types.h"
struct T { S32 w[4]; };   // fn_8021D270 writes 4 words
struct S { char pad[4]; char name[0x20]; S32 pos[3]; F32 f30; S32 i34, i38; F32 f3c, f40, f44, f48;
    double Dist() { return f30; }
};
struct O { char pad[0x48]; F32 f48; char pad2[0x17c - 0x4c]; GP(char) p17c; S32 i180; };
extern "C" {
extern GP(char)* lbl_80405750;   // the pool: its first word is the current record
void fn_8021D270(T* out, GP(char)* pp);
char* fn_802C44FC(void*, T*, float, int);
char* fn_80265BB0(void*, int, void*, void*, float, float, float, float, float, int, int);
int fn_802C4864(char*, char*);
void* __builtin_new(unsigned);
}
extern "C" char* fn_8026648C(O* o, S* s) {
    if (!o->p17c) {
        void* m = __builtin_new(0x40);
        T t;
        fn_8021D270(&t, lbl_80405750);
        o->p17c = fn_802C44FC(m, &t, 5.0f, 0x30);
        if (!o->p17c) return 0;
    }
    float v;
    if (!(__builtin_fabsf(s->f30) < 0.0000001f)) v = s->Dist(); else v = o->f48;
    void* m2 = __builtin_new(0x60);
    char* r = fn_80265BB0(m2, o->i180++, s->name, s->pos, v, s->f3c, s->f40, s->f44, s->f48, s->i34, s->i38);
    fn_802C4864(o->p17c, r ? r + 0x2c : 0);
    return r;
}
