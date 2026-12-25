// ppcdiff-run: --sane
#include "port/types.h"
struct FloatState;
typedef void (FloatState::*Handler)();
extern "C" {
extern char lbl_8036B190[];              // vtable of the component
extern char lbl_8036B298[], lbl_8036B280[];     // vtables of its event handlers (first one, the other six)
}
// functor bound to a member function of the state
struct Functor {
    GP(char) vt;
    GP(FloatState) owner;
    Handler fn;
    void Init(char* v, FloatState* o, Handler f) { vt = v; owner = o; fn = f; }
};
struct Sound { char d[8]; Sound* Init() asm("fn_8016A9F8"); };
struct FloatState {
    GP(char) owner;
    GP(char) vt;
    char d8[0xec];
    Sound snd[3];
    Functor on[7];
    S32 leanMode;
    F32 lean;
    S32 speedMode;
    F32 speed;
    F32 limit;
    char d190[0x14];
    S32 f1a4;
    void A() asm("fn_80169D38");
    void B() asm("fn_801696F8");
    void C() asm("fn_80169998");
    void D() asm("fn_80169B04");
    void E() asm("fn_80169BB0");
    void G() asm("fn_80169CA0");
    void H() asm("fn_80169C08");
};
extern "C" int fn_801680C8(FloatState* p, int a, int b);   // base component constructor
// Constructor of the float-riding player component (s) derived from the fn_801680C8 base: three sound handles
// (+0xf4, +0xfc, +0x104), seven event handlers (+0x10c..+0x16c) and the lean / speed limits cleared (+0x17c..
// +0x188, with +0x18c = 1000) and +0x1a4 = 0. Returns s.
extern "C" FloatState* fn_801691C0(FloatState* s, int a, int b)
{
    fn_801680C8(s, a, b);
    s->vt = lbl_8036B190;
    s->snd[0].Init();
    s->snd[1].Init();
    s->snd[2].Init();
    s->on[0].Init(lbl_8036B298, s, &FloatState::A);
    s->on[1].Init(lbl_8036B280, s, &FloatState::B);
    s->on[2].Init(lbl_8036B280, s, &FloatState::C);
    s->on[3].Init(lbl_8036B280, s, &FloatState::D);
    s->on[4].Init(lbl_8036B280, s, &FloatState::E);
    s->on[5].Init(lbl_8036B280, s, &FloatState::G);
    s->on[6].Init(lbl_8036B280, s, &FloatState::H);
    s->lean = 0.0f;
    s->speed = 0.0f;
    s->leanMode = 0;
    s->speedMode = 0;
    s->limit = 1000.0f;
    s->f1a4 = 0;
    return s;
}
