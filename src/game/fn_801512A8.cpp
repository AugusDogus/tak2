#include "port/types.h"
extern "C" char lbl_8036D728[];
extern "C" char lbl_8036D820[];

struct AvatarState;
typedef void (AvatarState::*Handler)();
// functor bound to a member function of the state
struct Functor {
    GP(char) vt;
    GP(AvatarState) owner;
    Handler fn;
    void Init(AvatarState* o, Handler f) { vt = lbl_8036D820; owner = o; fn = f; }
};
struct AvatarState {
    S32 avatar;
    GP(char) vt;
    char d[0x108];
    Functor onA, onB;
    void A() asm("fn_8018277C");
    void B() asm("fn_8018278C");
};
extern "C" void fn_8013DBD8(AvatarState*, int, int);
// state constructor
extern "C" AvatarState* fn_801512A8(AvatarState* p, int a, int b) {
    fn_8013DBD8(p, a, b);
    p->vt = lbl_8036D728;
    p->onA.Init(p, &AvatarState::A);
    p->onB.Init(p, &AvatarState::B);
    return p;
}
