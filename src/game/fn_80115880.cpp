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
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern char* lbl_80404F64;
extern char* lbl_80404EDC;               // HUD / game state
extern char lbl_80399440[];              // level table (0x34 bytes per level, flags at +0x20)
extern char lbl_8035FABC[];              // effect name
void fn_80115A54(char*, float);
void fn_80115CA4(char*, float);
void fn_8011B0F8(char*, float, int);
char* fn_8023B9D0(char*, int);
void* fn_80286054(const char*, void*, void*, float, float);   // attached effect
}
struct Hud { char pad[0x198]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS8(h) VS8(i) VS8(j) VS8(k) VS8(l) VS8(m) VS8(n) VS8(o) VS2(p) virtual void Pulse(S32 a); };
static inline U32 LevelFlags()
{
    return F(U32, lbl_80399440 + 0x20, F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4) * 0x34);
}
// Changes the player's (pl) health by d. A loss (outside levels with flag 0x1000) is ignored while invulnerable
// (+0x224) or while the HUD is busy (+0x54a0 -> +0x50); otherwise the hit effect is attached to bone +0x632c and
// the trail owner gets -d * 100. Then the change is applied (fn_80115CA4), the shown value follows (+0x21c + d,
// not in flag-0x1000 levels) and, outside split-screen levels, levels 0x18 / 0x24 and flag-0x1000 levels, the HUD
// health widget (game +0x388c) pulses.
extern "C" void fn_80115880(char* pl, float d)
{
    if (!OGe(d, 0.0f) && (LevelFlags() & 0x1000) == 0) {
        if (F(F32, pl, 0x224) != 0.0f) return;
        if (F(S32, F(GP(char), lbl_80404EDC, 0x54a0), 0x50) != 0) return;
        char* bone = fn_8023B9D0(pl, F(U8, pl, 0x632c));
        if (bone != 0) fn_80286054(lbl_8035FABC, pl, bone, 1.0f, 0.0f);
        fn_8011B0F8(F(GP(char), pl, 0x5bf8), -d * 100.0f, 1);
    }
    fn_80115CA4(pl, d);
    if ((LevelFlags() & 0x1000) == 0) fn_80115A54(pl, F(F32, pl, 0x21c) + d);
    U32 flags = LevelFlags();
    bool two = false;
    if ((flags & 0x10) || (F(S32, lbl_80404EDC, 0xf0) != 0 && (flags & 0x40))) two = true;
    if (two) return;
    S32 level = F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4);
    if (level == 0x18 || level == 0x24) return;
    if (F(U32, lbl_80399440 + 0x20, level * 0x34) & 0x1000) return;
    F(GP(Hud), lbl_80404F64, 0x388c)->Pulse(0);
}
