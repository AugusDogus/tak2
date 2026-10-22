#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_80264A80=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
#include "game/vtab.h"
struct Base { char pad0[0x20]; S32 h; char pad1[4]; VS2(a) virtual void S2(); };
struct O : Base {
    char pad2[0x34 - 0x2c]; char v34[0xc]; F32 f40; F32 f44; F32 f48; F32 f4c; F32 f50; S32 f54; S32 f58; S32 f5c;
};
struct M { char pad[0x3c]; VS1(a) virtual int S1(void*); };
extern "C" {
extern char lbl_80381DC8[];
void fn_802648D4(M*, int, float);
void fn_8026491C(M*, int, float);
void fn_8026422C(M*, int, float);
void fn_80264274(M*, int, float);
void fn_8026410C(M*, int, void*);
void fn_802642BC(M*, int, float);
void fn_802649BC(M*, int);
int fn_80264A80(M*, int);
void fn_8026A5CC(int, int);
int fn_8020CB54(int, int);
void fn_801B77D8(char*, ...);
}
extern "C" void fn_80265D7C(O* o, M* m, int a)
{
    int has = 1;
    if (o->h == 0)
        has = 0;
    if (has)
        o->S2();
    fn_802648D4(m, o->h = m->S1(o), o->f44);
    fn_8026491C(m, o->h, o->f48);
    fn_8026422C(m, o->h, o->f4c);
    fn_80264274(m, o->h, o->f50);
    fn_8026410C(m, o->h, o->v34);
    fn_802642BC(m, o->h, o->f40);
    fn_802649BC(m, o->h);
    if (fn_80264A80(m, o->h) == 0) {
        int b = 0;
        if (o->f54 && o->f58)
            b = 1;
        if (!b) {
            o->f54 = 5000;
            o->f58 = 10000;
            fn_801B77D8(lbl_80381DC8, o, 5000, 10000);
        }
    }
    int p = fn_80264A80(m, o->h);
    if (p == 0) {
        if (o->h)
            fn_8026A5CC(o->h, 3);
        o->h = p;
    }
    int t = o->f54;
    int b = 0;
    if (t && o->f58)
        b = 1;
    if (b)
        o->f5c = a + fn_8020CB54(t, o->f58);
}
