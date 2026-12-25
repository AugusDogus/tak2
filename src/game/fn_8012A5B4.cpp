// Player launch component constructor: base, vtable and 29 event handlers bound to this.
#include "port/types.h"
extern "C" char lbl_8036DB90[];   // vtable of this component
extern "C" char lbl_8036DC88[];   // vtable of the event handlers
struct State;
typedef void (State::*Handler)();
// functor bound to a member function of the state
struct Functor {
    GP(char) vt;
    GP(State) owner;
    Handler fn;
    void Init(State* o, Handler f) { vt = lbl_8036DC88; owner = o; fn = f; }
};
struct State {
    S32 avatar;
    GP(char) vt;
    char p8[0x108];
    Functor on[29];
    S32 f2e0;
    char p2e4[0x44];
    F32 f328;
    void H0() asm("fn_8012B7A8");
    void H1() asm("fn_8012B850");
    void H2() asm("fn_8012D504");
    void H3() asm("fn_8012C6E0");
    void H4() asm("fn_8012CE74");
    void H5() asm("fn_8012D098");
    void H6() asm("fn_8012D26C");
    void H7() asm("fn_8012D508");
    void H8() asm("fn_8012DA74");
    void H9() asm("fn_8012DCDC");
    void H10() asm("fn_8012DF40");
    void H11() asm("fn_8012C250");
    void H12() asm("fn_8012C274");
    void H13() asm("fn_8012C0E4");
    void H14() asm("fn_8012C018");
    void H15() asm("fn_8012C58C");
    void H16() asm("fn_8012E19C");
    void H17() asm("fn_8012B7A4");
    void H18() asm("fn_8012B6F4");
    void H19() asm("fn_8012B7A0");
    void H20() asm("fn_8012B63C");
    void H21() asm("fn_8012BF78");
    void H22() asm("fn_8012BFC8");
    void H23() asm("fn_8012E33C");
    void H24() asm("fn_8012E3D8");
    void H25() asm("fn_8012E5A8");
    void H26() asm("fn_8012ED8C");
    void H27() asm("fn_8012EE60");
    void H28() asm("fn_8012EF10");
};
extern "C" int fn_8013DBD8(State*, int, int);   // base component constructor
extern "C" State* fn_8012A5B4(State* p, int a, int b)
{
    fn_8013DBD8(p, a, b);
    p->vt = lbl_8036DB90;
    p->on[0].Init(p, &State::H0);
    p->on[1].Init(p, &State::H1);
    p->on[2].Init(p, &State::H2);
    p->on[3].Init(p, &State::H3);
    p->on[4].Init(p, &State::H4);
    p->on[5].Init(p, &State::H5);
    p->on[6].Init(p, &State::H6);
    p->on[7].Init(p, &State::H7);
    p->on[8].Init(p, &State::H8);
    p->on[9].Init(p, &State::H9);
    p->on[10].Init(p, &State::H10);
    p->on[11].Init(p, &State::H11);
    p->on[12].Init(p, &State::H12);
    p->on[13].Init(p, &State::H13);
    p->on[14].Init(p, &State::H14);
    p->on[15].Init(p, &State::H15);
    p->on[16].Init(p, &State::H16);
    p->on[17].Init(p, &State::H17);
    p->on[18].Init(p, &State::H18);
    p->on[19].Init(p, &State::H19);
    p->on[20].Init(p, &State::H20);
    p->on[21].Init(p, &State::H21);
    p->on[22].Init(p, &State::H22);
    p->on[23].Init(p, &State::H23);
    p->on[24].Init(p, &State::H24);
    p->on[25].Init(p, &State::H25);
    p->on[26].Init(p, &State::H26);
    p->on[27].Init(p, &State::H27);
    p->on[28].Init(p, &State::H28);
    p->f2e0 = 0;
    p->f328 = 0.0f;
    return p;
}
