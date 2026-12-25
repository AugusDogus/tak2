// ppcdiff: vfill=1 vstk=1
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=1
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=2
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=8
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0x15
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0x26
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0x27
#include "port/types.h"
struct State;
typedef void (State::*Handler)();
// functor bound to a member function of the state
struct Functor {
    GP(char) a, b;
    GP(State) owner;
    Handler fn;
    void Init(State* o, Handler f) { owner = o; fn = f; }
};
struct Prop { char p0[4]; virtual void Set(S32*); };
struct Player {
    char p0[0x22c]; char sub22c[0x190];
    GP(Functor) onB; GP(Functor) onA; GP(Functor) onC; GP(Functor) onD;
    char p3cc[0x14];
    GP(Functor) onE;
    void SetE(int x) { S32 v = x; ((Prop*)(Functor*)onE)->Set(&v); }
};
struct State {
    GP(Player) pl;
    char p4[0x124];
    char aim[0x518];
    char c640[0x348];
    char c988[0x140];
    char cac8[0x4d4];
    char cf9c[0x268];
    char c1204[0x178];
    char c137c[0x154];
    char c14d0[0x138];
    char c1608[0x234];
    char c183c[0x21c];
    char c1a58[0x18c];
    char c1be4[0x200];
    char c1de4[0x850];
    char c2634[0x1b0];
    S32 mode;
    char p27e8[0x8];
    F32 f27f0;
    S32 f27f4;
    F32 f27f8;
    char p27fc[0x8];
    F32 f2804;
    char p2808[0xd0];
    F32 f28d8;
    char p28dc[0x4];
    U8 toeL;
    U8 toeR;
    char p28e2[0x7e];
    S32 f2960;
    char p2964[0x4];
    S32 f2968;
    char p296c[0x14];
    S32 f2980;
    char p2984[0x40];
    Functor onA;
    char p29d8[0x44];
    Functor onB;
    char p2a30[0x4];
    Functor onC;
    char p2a48[0x4];
    Functor onD;
    char p2a60[0x4];
    Functor onE;
    void A() asm("fn_8013A7AC");
    void B() asm("fn_8013B4F4");
    void C() asm("fn_8013B5D8");
    void D() asm("fn_8013B658");
    void E() asm("fn_8013C298");
};
struct Level { S32 f0, id; };
struct Globs { char p0[0x3a0]; GP(Level) level; };
extern "C" {
extern GP(Globs) lbl_80404F64;               // game globals
int fn_8023B958(Player*, const char*, U8*);      // bone index by name
void fn_8013EA90(char*, char*);
void fn_8012AA54(char*);
void fn_801411A0(char*);
void fn_8015AEFC(char*);
void fn_80151334(char*);
void fn_80109420(char*);
void fn_801294E4(char*);
void fn_8013E604(char*);
void fn_80160970(char*);
void fn_801590F4(char*);
void fn_8015AA0C(char*);
void fn_8015E160(char*);
void fn_8015C918(char*);
void fn_8017C644(char*);
}
// Start-up of a player's weapon/ability block (s; *s = player): five probe objects (s+0x29c4, +0x2a1c, +0x2a34,
// +0x2a4c, +0x2a64) are bound to their methods and installed in the player (+0x3c0, +0x3bc, +0x3c4, +0x3c8,
// +0x3e0; the last is switched on); the thirteen ability components are initialised; the block's own state is
// cleared (+0x27e4 = 3) and, except in levels 2, 8, 0x15, 0x26, 0x27, the two hand bone indices are looked up.
extern "C" void fn_80130334(State* p)
{
    p->onA.Init(p, &State::A);
    p->pl->onA = &p->onA;
    p->onB.Init(p, &State::B);
    p->pl->onB = &p->onB;
    p->onC.Init(p, &State::C);
    p->pl->onC = &p->onC;
    p->onD.Init(p, &State::D);
    p->pl->onD = &p->onD;
    p->onE.Init(p, &State::E);
    p->pl->onE = &p->onE;
    p->pl->SetE(1);
    fn_8013EA90(p->aim, p->pl->sub22c);
    fn_8012AA54(p->c640);
    fn_801411A0(p->c988);
    fn_8015AEFC(p->cac8);
    fn_80151334(p->cf9c);
    fn_80109420(p->c1204);
    fn_801294E4(p->c137c);
    fn_8013E604(p->c14d0);
    fn_80160970(p->c1608);
    fn_801590F4(p->c183c);
    fn_8015AA0C(p->c1a58);
    fn_8015E160(p->c1be4);
    fn_8015C918(p->c1de4);
    fn_8017C644(p->c2634);
    p->mode = 3;
    p->f2960 = 0;
    p->f2968 = 0;
    p->f27f4 = 0;
    p->f27f0 = 0.0f;
    p->f27f8 = 0.0f;
    int lvl = lbl_80404F64->level->id;
    if (lvl != 2 && lvl != 8 && lvl != 0x15 && lvl != 0x26 && lvl != 0x27) {
        fn_8023B958(p->pl, "toesleft", &p->toeL);
        fn_8023B958(p->pl, "toesright", &p->toeR);
    }
    p->f2980 = 0;
    p->f28d8 = 0.0f;
    p->f2804 = 0.0f;
}
