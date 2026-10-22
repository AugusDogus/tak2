#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_VRET=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_802649BC=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_80264A50=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_VRET=0
#include "game/vtab.h"
struct V3 { F32 x, y, z; };
struct Mg { char pad[0x3c]; VS1(a) virtual int S1(char*); };
struct O { S32 a; GP(Mg) m; S32 h; };
extern "C" {
extern char lbl_80380504[];
extern char lbl_80380554[];
extern char lbl_8038058C[];
extern char lbl_80380594[];
extern char lbl_803805CC[];
extern const F32 lbl_80380618[];
int fn_80264A50(Mg*, int);
void fn_80264AB4(Mg*, S32*);
void fn_801B77D8(char*, ...);
int fn_8023B958(int, char*, unsigned char*);
V3 fn_8023BAB8(int, int);
void fn_8026410C(Mg*, int, V3*);
int fn_802649BC(Mg*, int);
}
extern "C" void fn_8023DC40(O* o, char* name)
{
    if (o->h) {
        if (fn_80264A50(o->m, o->h) == 0)
            fn_80264AB4(o->m, &o->h);
        else if (o->h) {
            fn_801B77D8(lbl_80380504, name);
            return;
        }
    }
    int p = o->m->S1(name);
    if (!p)
        fn_801B77D8(lbl_80380554, name);
    V3 v;
    float k = lbl_80380618[0];
    v.x = k;
    v.z = k;
    v.y = k;
    unsigned char buf[8];
    if (fn_8023B958(o->a, lbl_8038058C, buf)) {
        V3 t = fn_8023BAB8(o->a, buf[0]);
        v = t;
    } else
        fn_801B77D8(lbl_80380594);
    fn_8026410C(o->m, p, &v);
    if (!fn_802649BC(o->m, p))
        fn_801B77D8(lbl_803805CC, name);
    o->h = p;
}
