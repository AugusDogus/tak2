#include "port/types.h"
extern "C" {
extern char lbl_8036ABF8[];                   // vtable of this component
extern char lbl_8036AD38[], lbl_8036AD20[];   // vtables of the two state handler classes
extern char lbl_8036AD08[];                   // vtable of the animation event handlers
}
struct Player;
struct Board;
typedef void (Board::*Handler)();
// functors bound to a member function of the component; the classes differ only in their vtable
struct Functor {
    GP(char) vt;
    GP(Board) owner;
    Handler fn;
};
struct FunctorA : Functor { void Init(Board* o, Handler f) { vt = lbl_8036AD38; owner = o; fn = f; } };
struct FunctorB : Functor { void Init(Board* o, Handler f) { vt = lbl_8036AD20; owner = o; fn = f; } };
struct EventFunctor : Functor {
    void Clear() { vt = lbl_8036AD08; owner = 0; fn = 0; }
    EventFunctor* Set(Board* o, Handler f) { owner = o; fn = f; return this; }
};
struct Text { char d[0x1ec]; };
// Two arrays of seven elements whose empty constructors leave two empty loops; the element type and the exact place
// behind the trick tracker are not known.
struct Sample { F32 x, y, z; Sample() {} };
struct History { Sample a[7], b[7]; History() {} };
struct Board {
    GP(Player) pl;
    GP(char) vt;
    char base[0xe8];
    FunctorA onA;                             // +0xf0
    FunctorB onB, onC, onD, onE;
    U32 arg;                                  // +0x140
    EventFunctor freeze, repel, prone, wall;
    Text text[4];                             // +0x184
    char pad934[0xc];
    S32 f940;
    char pad944[0x28];
    S32 f96c;
    char pad970[8];
    S32 sounds[8];                            // +0x978
    char pad998[0xa5c - 0x998];
    char tricks[0x1f0];                       // +0xa5c
    History past;
    char pad2[0xcfc - 0xa5c - 0x1f0 - 0xa8];
    S32 fcfc, fd00;
    void A() asm("fn_801772D8");
    void B() asm("fn_801774A8");
    void C() asm("fn_801775EC");
    void D() asm("fn_801775F0");
    void E() asm("fn_801775F4");
    void Freeze() asm("BoardWallSplatFreeze");
    void Repel() asm("BoardWallSplatRepel");
    void Prone() asm("GetBoardProneOrientation");
    void Wall() asm("GetBoardWallOrientation");
};
#ifdef TAK2_HOST
#include <new>
#else
inline void* operator new(unsigned, void* p) { return p; }
#endif
extern "C" {
void ScriptThunk_BoardJumpLaunch(int, int, int);
int AvatarRegisterScriptFunction(Player*, void (*)(int, int, int), const char*, void*, int);   // register a named callback on the player
int AvatarRegisterScriptMethod(Player*, EventFunctor*, const char*, int);   // register a named member handler on the player
int fn_80119EA8(char*);                       // state slots constructor
int fn_80177B08(char*, Board*);               // trick tracker constructor
int CTextItem_ctor(Text*);                       // text widget constructor
}
// Constructor of the board-riding component s of a player: state slots, vtable, five state handlers bound to s, four
// animation event handlers, four text widgets and the trick tracker; then one plain callback and the four handlers
// are registered on the player by name.
extern "C" Board* fn_8016B340(Board* s, Player* owner, U32 arg)
{
    s->pl = owner;
    s->vt = lbl_8036ABF8;
    fn_80119EA8(s->base);
    s->onA.Init(s, &Board::A);
    s->onB.Init(s, &Board::B);
    s->onC.Init(s, &Board::C);
    s->onD.Init(s, &Board::D);
    s->onE.Init(s, &Board::E);
    s->arg = arg;
    s->freeze.Clear();
    s->repel.Clear();
    s->prone.Clear();
    s->wall.Clear();
    CTextItem_ctor(&s->text[0]);
    CTextItem_ctor(&s->text[1]);
    CTextItem_ctor(&s->text[2]);
    CTextItem_ctor(&s->text[3]);
    fn_80177B08(s->tricks, s);
    new (&s->past) History;
    s->fcfc = 0;
    s->fd00 = 0;
    s->sounds[0] = 0;
    s->sounds[1] = 0;
    s->sounds[3] = 0;
    s->sounds[2] = 0;
    s->sounds[4] = 0;
    s->sounds[5] = 0;
    s->sounds[6] = 0;
    s->sounds[7] = 0;
    s->f96c = 0;
    s->f940 = 1;
    AvatarRegisterScriptFunction(s->pl, ScriptThunk_BoardJumpLaunch, "BoardJumpLaunch", s, 0);
    AvatarRegisterScriptMethod(s->pl, s->freeze.Set(s, &Board::Freeze), "BoardWallSplatFreeze", 0);
    AvatarRegisterScriptMethod(s->pl, s->repel.Set(s, &Board::Repel), "BoardWallSplatRepel", 0);
    AvatarRegisterScriptMethod(s->pl, s->prone.Set(s, &Board::Prone), "GetBoardProneOrientation", 0);
    AvatarRegisterScriptMethod(s->pl, s->wall.Set(s, &Board::Wall), "GetBoardWallOrientation", 0);
    return s;
}
