#include "port/types.h"
struct Mtx44 { F32 m[4][4]; };
// Widget (vptr +0x198).
struct Widget {
    GP(struct Widget) parent;               // +0x00
    char pad04[0x11c];
    Mtx44 m;                             // +0x120 local, then world
    char pad160[0x38];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void LocalMatrix(struct Mtx44*);   // +0x218
};
extern "C" Mtx44* fn_8000FBA0(Mtx44*, const Mtx44*);   // copy
// Widget::UpdateMatrix: local matrix, then times the parent's world matrix.
extern "C" void fn_802D4C24(Widget* w)
{
    Mtx44* L = &w->m;
    w->LocalMatrix(L);
    Widget* p = w->parent;
    if (!p) return;
    const Mtx44* P = &p->m;
    Mtx44 r;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            r.m[i][j] = L->m[i][0] * P->m[0][j] + L->m[i][1] * P->m[1][j] + L->m[i][2] * P->m[2][j];
    r.m[0][3] = 0.0f;
    r.m[1][3] = 0.0f;
    r.m[2][3] = 0.0f;
    for (int j = 0; j < 3; j++)
        r.m[3][j] = L->m[3][0] * P->m[0][j] + L->m[3][1] * P->m[1][j] + L->m[3][2] * P->m[2][j] + P->m[3][j];
    r.m[3][3] = 1.0f;
    Mtx44 t;
    fn_8000FBA0(&t, &r);
    *L = t;
}
