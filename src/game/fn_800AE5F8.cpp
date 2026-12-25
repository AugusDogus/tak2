// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000080=0x92100000,0x921000fc=1,0x92100000=0x00000001
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000080=0x92100000,0x921000fc=0,0x92100000=0,0x80404F64=0x92200000,0x922003a0=0x92300000,0x92300010=2,0x922003e4=2,0x922003dc=0x92400000,0x922003e0=0x92500000,0x9240032c=1,0x9250032c=5,0x92400420=0x92600000,0x92600010=0 PPC_RET=fn_8022961C=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000080=0x92100000,0x921000fc=0,0x92100000=0,0x80404F64=0x92200000,0x922003a0=0x92300000,0x92300010=2,0x922003e4=1,0x922003dc=0x92400000,0x9240032c=1,0x92400420=0x92600000,0x92600010=0 PPC_RET=fn_8022961C=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000080=0x92100000,0x921000fc=0,0x92100000=0,0x80404F64=0x92200000,0x922003a0=0x92300000,0x92300010=2,0x922003e4=2,0x922003dc=0x92400000,0x922003e0=0x92500000,0x9240032c=1,0x9250032c=1,0x92400420=0x92600000,0x92600010=0x92000000,0x92600014=0,0x92500420=0x92700000,0x92700010=0x92000000,0x92700014=0x3f800000 PPC_RET=fn_8022961C=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000080=0x92100000,0x921000fc=0,0x92100000=0,0x80404F64=0x92200000,0x922003a0=0x92300000,0x92300010=0
// ppcdiff-plain: off the player table of the game globals is random
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Shape { S32 kind; Vec3f lo, hi; F32 radius; GP(Mtx33) rot; GP(Vec3f) pos; };
struct Body { VS8(a) VS6(b) virtual Shape* GetShape(); };   // slot 14
struct Pair;
struct Trigger;
struct Hold;
extern "C" {
extern char lbl_803736A8[];              // vtable of the box pair query
extern char lbl_80344EA0[];              // vtable of pooled objects
int fn_8022961C(Pair*);                  // box against box
int fn_80153C80(Hold*, Trigger*);        // attach a hazard to a player's hold slot
}
struct Pool;
struct Pooled {
    GP(Pool) pool;
    S32 link[3];
    GP(char) vt;
    Pooled(Pool* p) { vt = lbl_80344EA0; pool = p; }
    ~Pooled() { vt = lbl_80344EA0; }
};
struct Pair : Pooled {
    S32 kind;
    GP(Shape) a;
    GP(Shape) b;
    Pair(Pool* p, int k, Shape* x, Shape* y) : Pooled(p) { kind = k; vt = lbl_803736A8; a = x; b = y; }
};
struct Pair3 : Pair {
    U32 flags;
    S32 hit;
    Vec3f pts[48];
    char pad268[0x3e0 - 0x268];
    Pair3(Shape* x, Shape* y) : Pair(0, 3, x, y) { flags = 0; }
    int Test() { return fn_8022961C(this); }
};
struct Model { S16 p0; U16 flags; char p4[0xfc - 4]; S32 anim; };
struct Entity { char p0[0x80]; GP(Model) model; char p84[0x190 - 0x84]; };
struct Trigger : Entity, Body { };
struct Hold { char p0[0x10]; GP(Trigger) held; F32 timer; };
struct Player : Entity, Body { char p194[0x32c - 0x194]; S32 state; char p330[0x420 - 0x330]; GP(Hold) hold; };
struct Players { char p0[0x10]; S32 count; };
struct Game {
    char p0[0x3a0];
    GP(Players) players;
    char p3a4[0x3dc - 0x3a4];
    GP(Player) player[2];
    U32 count;
    int Num() const { return players->count; }
    Player* Get(unsigned i) { return i < count ? player[i] : 0; }
};
struct Clock { F32 dt; S32 f4, f8, fc; };
extern "C" {
extern Clock lbl_803D5278;               // frame time
extern GP(Game) lbl_80404F64;
void fn_802A5A0C(Model*, int, U16);
}
// Per-frame update of the swing trigger: scrolls texture channel 3 of its model, and hands itself to the hold slot of
// every active player whose shape overlaps its own, unless that player holds it already.
extern "C" void fn_800AE5F8(Trigger* s)
{
    if (s->model->anim) fn_802A5A0C(s->model, 3, (U16)(lbl_803D5278.dt * 300.0f));
    if (s->model->flags & 1) return;
    for (int i = 0; i < lbl_80404F64->Num(); i++) {
        Player* p = lbl_80404F64->Get(i);
        if (p && p->state != 5) {
            Hold* h = p->hold;
            if (s == h->held && h->timer != 0.0f) return;
            int hit = 0;
            Shape* a = s->GetShape();
            Pair3 q(a, p->GetShape());
            hit = fn_8022961C(&q);
            if (hit) fn_80153C80(h, s);
        }
    }
}
