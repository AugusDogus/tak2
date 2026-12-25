#include "port/types.h"
extern "C" char lbl_8036E418[];
extern "C" char lbl_8036E520[];
extern "C" char lbl_8036E508[];

struct AvatarZiplineState;
typedef void (AvatarZiplineState::*Handler)();
struct Timers { char d[0xe8]; Timers* Init() asm("fn_80119EA8"); };
// functor bound to a member function of the state; the two functors differ only in their vtable
struct Functor {
    GP(char) vt;
    GP(AvatarZiplineState) owner;
    Handler fn;
    void Init(char* v, AvatarZiplineState* o, Handler f) { vt = v; owner = o; fn = f; }
};
struct AvatarZiplineState {
    S32 avatar;
    GP(char) vt;
    S32 mode;
    Timers timers;
    Functor onA, onB;
    void A() asm("fn_80154BA0");
    void B() asm("fn_80154BCC");
};
// AvatarZiplineState constructor
extern "C" AvatarZiplineState* fn_8015445C(AvatarZiplineState* p, int a, int b) {
    p->avatar = a;
    p->vt = lbl_8036E418;
    p->mode = b;
    p->timers.Init();
    p->onA.Init(lbl_8036E520, p, &AvatarZiplineState::A);
    p->onB.Init(lbl_8036E508, p, &AvatarZiplineState::B);
    return p;
}
