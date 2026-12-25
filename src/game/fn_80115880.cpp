// ppcdiff-run: --sane PPC_ARGS=f1=-0.5 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0,a1+0x224=0,0x80404EDC=0x92300000,0x923054a0=0x92400000,0x92400050=0,0x923000f0=0 PPC_RET=fn_8023B9D0=0x92500000
// ppcdiff-run: --sane PPC_ARGS=f1=-0.5 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0,a1+0x224=0,0x80404EDC=0x92300000,0x923054a0=0x92400000,0x92400050=0,0x923000f0=1 PPC_RET=fn_8023B9D0=0
// ppcdiff-run: --sane PPC_ARGS=f1=-0.5 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0,a1+0x224=0,0x80404EDC=0x92300000,0x923054a0=0x92400000,0x92400050=1
// ppcdiff-run: --sane PPC_ARGS=f1=-0.5 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0,a1+0x224=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=f1=-0.5 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0x1000
// ppcdiff-run: --sane PPC_ARGS=f1=0.5 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0x40,0x80404EDC=0x92300000,0x923000f0=1
// ppcdiff-run: --sane PPC_ARGS=f1=0.5 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0x40,0x80404EDC=0x92300000,0x923000f0=0
// ppcdiff-run: --sane PPC_ARGS=f1=0.5 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0x10,0x80404EDC=0x92300000,0x923000f0=0
// ppcdiff-run: --sane PPC_ARGS=f1=0.5 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0x18,0x80399940=0,0x80404EDC=0x92300000,0x923000f0=0
// ppcdiff-run: --sane PPC_ARGS=f1=0.5 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0x24,0x80399bb0=0,0x80404EDC=0x92300000,0x923000f0=0
// ppcdiff-run: --sane PPC_CMPVALS=1 PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=1,0x80399494=0,0x80404EDC=0x92300000,0x923000f0=0
// ppcdiff: vfill=0 vstk=0
#include "port/types.h"
#include "game/vtab.h"
struct Hud { char pad[0x198]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS8(h) VS8(i) VS8(j) VS8(k) VS8(l) VS8(m) VS8(n) VS8(o) VS2(p) virtual void Pulse(S32 a); };
struct LevelRef { S32 pad; S32 id; };
struct Game {
    char pad[0x3a0];
    GP(LevelRef) level;
    char p3a4[0x388c - 0x3a4];
    GP(Hud) hud;
};
struct Busy { char pad[0x50]; S32 on; };
struct LevelInfo { char pad[0x20]; U32 flags; char p24[0x34 - 0x24]; };
struct Screen {
    char pad[0xf0];
    S32 split;
    char pf4[0x54a0 - 0xf4];
    GP(Busy) busy;
    int IsSplit();
    int IsBusy() { int r = 1; if (!busy->on) r = 0; return r; }
};
struct Player {
    char pad[0x21c];
    F32 health, maxHealth, invulnerable;
    char p228[0x5bf8 - 0x228];
    GP(void) trail;
    char p5bfc[0x632c - 0x5bfc];
    U8 hitBone;
};
extern "C" {
extern GP(Game) lbl_80404F64;
extern GP(Screen) lbl_80404EDC;          // HUD / game state
extern LevelInfo lbl_80399440[];         // level table
void fn_80115A54(Player*, float);
void fn_80115CA4(Player*, float);
void fn_8011B0F8(void*, float, int);
void* fn_8023B9D0(Player*, int);
int fn_80286054(const char*, void*, void*, float, float);   // attached effect
}
static inline int NoDamage() { return lbl_80399440[lbl_80404F64->level->id].flags & 0x1000; }
inline int Screen::IsSplit()
{
    int r = 0;
    U32 f = lbl_80399440[lbl_80404F64->level->id].flags;
    if ((f & 0x10) || (split && (f & 0x40))) r = 1;
    return r;
}
// Changes the player's (pl) health by d. A loss (outside levels with flag 0x1000) is ignored while invulnerable
// (+0x224) or while the HUD is busy (+0x54a0 -> +0x50); otherwise the hit effect is attached to bone +0x632c and
// the trail owner gets -d * 100. Then the change is applied (fn_80115CA4), the shown value follows (+0x21c + d,
// not in flag-0x1000 levels) and, outside split-screen levels, levels 0x18 / 0x24 and flag-0x1000 levels, the HUD
// health widget (game +0x388c) pulses.
extern "C" void fn_80115880(Player* pl, float d)
{
    if (!(d >= 0.0f) && !NoDamage()) {
        if (pl->invulnerable != 0.0f || lbl_80404EDC->IsBusy()) return;
        void* bone = fn_8023B9D0(pl, pl->hitBone);
        if (bone) fn_80286054("Health", pl, bone, 1.0f, 0.0f);
        fn_8011B0F8(pl->trail, -d * 100.0f, 1);
    }
    fn_80115CA4(pl, d);
    if (!NoDamage()) fn_80115A54(pl, pl->health + d);
    if (lbl_80404EDC->IsSplit()) return;
    if (lbl_80404F64->level->id == 0x18 || lbl_80404F64->level->id == 0x24) return;
    if (NoDamage()) return;
    lbl_80404F64->hud->Pulse(0);
}
