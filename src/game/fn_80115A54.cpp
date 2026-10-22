// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_POKE=a1+0x224=0,a1+0x220=0x3f800000,a1+0x32c=11,a1+0x210=0 PPC_ARGS=f1=0.0 PPC_RET=fn_8013D230=1,fn_8012A23C=0,fn_80152B88=0
// ppcdiff-run: --sane PPC_POKE=a1+0x224=0,a1+0x220=0x3f800000,a1+0x32c=11,a1+0x210=0 PPC_ARGS=f1=0.5 PPC_RET=fn_8013D230=1,fn_8012A23C=0,fn_80152B88=0
// ppcdiff-run: --sane PPC_POKE=a1+0x224=0,a1+0x220=0x3f800000,a1+0x32c=11,a1+0x210=0 PPC_ARGS=f1=0.0 PPC_RET=fn_8013D230=0,fn_8012A23C=0,fn_80152B88=0
// ppcdiff-run: --sane PPC_POKE=a1+0x224=0,a1+0x220=0x3f800000,a1+0x32c=4,a1+0x210=0 PPC_ARGS=f1=0.0 PPC_RET=fn_8013D230=0,fn_8012A23C=1,fn_80152B88=0
// ppcdiff-run: --sane PPC_POKE=a1+0x224=0,a1+0x220=0x3f800000,a1+0x32c=4,a1+0x210=0 PPC_ARGS=f1=0.0 PPC_RET=fn_8013D230=0,fn_8012A23C=0,fn_80152B88=0
// ppcdiff-run: --sane PPC_POKE=a1+0x224=0,a1+0x220=0x3f800000,a1+0x32c=8,a1+0x210=0 PPC_ARGS=f1=0.0 PPC_RET=fn_8013D230=0,fn_8012A23C=0,fn_80152B88=3
// ppcdiff-run: --sane PPC_POKE=a1+0x224=0,a1+0x220=0x3f800000,a1+0x32c=8,a1+0x210=0 PPC_ARGS=f1=0.0 PPC_RET=fn_8013D230=0,fn_8012A23C=0,fn_80152B88=1
// ppcdiff-run: --sane PPC_POKE=a1+0x224=0,a1+0x220=0x3f800000,a1+0x32c=1,a1+0x210=3 PPC_ARGS=f1=0.0 PPC_RET=fn_8013D230=0,fn_8012A23C=0,fn_80152B88=0
// ppcdiff-run: --sane PPC_POKE=a1+0x224=0,a1+0x220=0x3f800000,a1+0x32c=1,a1+0x210=0 PPC_ARGS=f1=0.005 PPC_RET=fn_8013D230=0,fn_8012A23C=0,fn_80152B88=0
// ppcdiff-run: --sane PPC_POKE=a1+0x224=0,a1+0x220=0x3f800000,a1+0x32c=1,a1+0x210=0 PPC_ARGS=f1=0.1 PPC_RET=fn_8013D230=0,fn_8012A23C=0,fn_80152B88=0
// ppcdiff-run: --sane PPC_POKE=a1+0x224=0,a1+0x220=0x3f800000,a1+0x32c=1,a1+0x210=0 PPC_ARGS=f1=0.5 PPC_RET=fn_8013D230=0,fn_8012A23C=0,fn_80152B88=0
// ppcdiff-run: --sane PPC_POKE=a1+0x224=0,a1+0x220=0x3f800000,a1+0x32c=1,a1+0x210=0 PPC_ARGS=f1=2.0 PPC_RET=fn_8013D230=0,fn_8012A23C=0,fn_80152B88=0
// ppcdiff-run: --sane PPC_POKE=a1+0x224=0,a1+0x220=0x3f800000,a1+0x32c=1,a1+0x210=0 PPC_ARGS=f1=1.0 PPC_RET=fn_8013D230=0,fn_8012A23C=0,fn_80152B88=0
// ppcdiff-run: --sane PPC_POKE=a1+0x224=0x3f800000,a1+0x21c=0x3f000000 PPC_ARGS=f1=0.25
// ppcdiff-run: --sane PPC_POKE=a1+0x224=0x3f800000,a1+0x21c=0x3f000000,a1+0x220=0x3f800000 PPC_ARGS=f1=0.75
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern char lbl_803D5340[];              // message hub
void fn_8010F108(char*, int);
int fn_801187FC(char*, int, int, int, int, int);   // start a move
void fn_80119448(char*);
int fn_8012A23C(char*);                  // riding a carrier
int fn_8013D230(void*);
int fn_80152B88(char*);
void fn_801CA6EC(void*, int, void*, void*, void*);  // send a message
}
static inline bool OEq(float a, float b) { return OLe(a, b) && OGe(a, b); }
// Set the player's health (+0x21c) to h: while +0x224 is non-zero a value lower than the
// current one is ignored; it is capped at the maximum +0x220, kept at 0.05 or more in state 0xb with an active
// shield, and values under 0.01 count as 0. The health class +0x210 follows (0 full, 1 above 0.2, 2 above 0); at 0
// the player dies once: the death message 0xa0096 is sent and the death move started (0x7600 in state 8 with
// mode 3, else 0), +0x210 = 3.
extern "C" void fn_80115A54(char* pl, float h)
{
    if (!OEq(F(F32, pl, 0x224), 0.0f) && OLt(h, F(F32, pl, 0x21c))) return;
    F(F32, pl, 0x21c) = h;
    if (!OLe(h, F(F32, pl, 0x220))) F(F32, pl, 0x21c) = F(F32, pl, 0x220);
    if (F(S32, pl, 0x32c) == 0xb && fn_8013D230(F(GP(void), pl, 0x438)) == 1) {
        float v = F(F32, pl, 0x21c);
        if (!OLe(0.05f, v)) v = 0.05f;
        F(F32, pl, 0x21c) = v;
    }
    if (!OGe(F(F32, pl, 0x21c), 0.01f)) F(F32, pl, 0x21c) = 0.0f;
    float v = F(F32, pl, 0x21c);
    if (!OLt(v, 1.0f)) { F(S32, pl, 0x210) = 0; return; }
    if (!OLe(v, 0.2f)) { F(S32, pl, 0x210) = 1; return; }
    if (!OLe(v, 0.0f)) { F(S32, pl, 0x210) = 2; return; }
    if (F(S32, pl, 0x210) == 3) return;
    bool carried = false;
    if (F(S32, pl, 0x32c) == 4 && fn_8012A23C(F(GP(char), pl, 0x41c)) != 0) carried = true;
    fn_8010F108(pl, 0);
    if (carried) {
        fn_801CA6EC(lbl_803D5340, 0xa0096, 0, pl, 0);
        fn_801187FC(pl, 0, 1, 1, 0, 1);
    } else if (F(S32, pl, 0x32c) == 8 && fn_80152B88(pl + 0x43b4) == 3) {
        fn_801187FC(pl, 0x7600, 1, 1, 0, 1);
        fn_801CA6EC(lbl_803D5340, 0xa0096, 0, pl, 0);
    } else {
        fn_801187FC(pl, 0, 1, 1, 0, 1);
        fn_801CA6EC(lbl_803D5340, 0xa0096, 0, pl, 0);
    }
    F(S32, pl, 0x210) = 3;
    fn_80119448(pl);
}
