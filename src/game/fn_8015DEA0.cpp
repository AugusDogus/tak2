// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_ARGS=a3=1
// ppcdiff-run: --sane PPC_ARGS=a3=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_8015DE98(char*);                  // record size (64)
}
// Record layout (0x3c bytes).
struct Rec { F32 f0, f1, f2, f3, f4, f5, f6, f7, f8, f9; S32 a; S32 b; S32 c; S32 d; S32 w38; };
// The state's saved part: ten floats, four flag bits (the top bits of the word at +0x1c4) and a word.
struct Base { char pad[4]; VS5(v) virtual void Reset(); };   // vptr at +4, Reset is virtual 5
struct State : Base {
    char pad2[0x19c - 8];
    F32 f0, f1, f2, f3, f4, f5, f6, f7, f8, f9;
    U32 a : 1;
    U32 b : 1;
    U32 c : 1;
    U32 d : 1;
    U32 rest : 28;
    S32 w1c8;
};
// Save (saving != 0) or load the player state's (s) persistent part to / from a record; loading resets the
// state first. Returns the record size.
extern "C" int fn_8015DEA0(State* s, Rec* r, int saving)
{
    if (saving != 0) {
        r->f0 = s->f0;
        r->f1 = s->f1;
        r->f2 = s->f2;
        r->f3 = s->f3;
        r->f4 = s->f4;
        r->f5 = s->f5;
        r->f6 = s->f6;
        r->f7 = s->f7;
        r->f8 = s->f8;
        r->f9 = s->f9;
        r->a = s->a;
        r->b = s->b;
        r->c = s->c;
        r->d = s->d;
        r->w38 = s->w1c8;
    } else {
        s->Reset();
        s->f0 = r->f0;
        s->f1 = r->f1;
        s->f2 = r->f2;
        s->f3 = r->f3;
        s->f4 = r->f4;
        s->f5 = r->f5;
        s->f6 = r->f6;
        s->f7 = r->f7;
        s->f8 = r->f8;
        s->f9 = r->f9;
        s->a = r->a;
        s->b = r->b;
        s->c = r->c;
        s->d = r->d;
        s->w1c8 = r->w38;
    }
    return fn_8015DE98((char*)s);
}
