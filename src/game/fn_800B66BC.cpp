// ppcdiff-run: --sane PPC_RETSEQ=fn_80190C20=0
// ppcdiff-run: --sane PPC_RETSEQ=fn_80190C20=1/0
// ppcdiff-run: --sane PPC_RETSEQ=fn_80190C20=1/1/0
// ppcdiff-run: --sane PPC_RETSEQ=fn_80190C20=1/1/1/0 PPC_RET=fn_801CC020=0x92000000
// ppcdiff-run: --sane PPC_RETSEQ=fn_80190C20=1/1/1/0 PPC_RET=fn_801CC020=0
// ppcdiff-run: --sane PPC_RETSEQ=fn_80190C20=1/1/1/1/0
// ppcdiff-run: --sane PPC_RETSEQ=fn_80190C20=1/1/1/1/1/0
// ppcdiff-run: --sane PPC_RETSEQ=fn_80190C20=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_RETSEQ=fn_80190C20=1/1/1/0 PPC_RET=fn_801CC020=0x92000000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
void fn_800B65C8(char*, int);                                  // set state
int fn_80190C20(const char*, const char*);                     // strcmp
Vec3f* fn_801CC020(char* reg, const char* name, int kind);     // in a1=0   named point of the level registry
extern char lbl_803D53E4[];                                    // level registry
extern const char lbl_8035BEA8[];                              // "holdingbridge"
extern const char lbl_8035BEB8[];                              // "freeze"
extern const char lbl_8035BEC0[];                              // "AttackActor"
extern const char lbl_8035BECC[];                              // "jumptopoint"
extern const char lbl_8035BED8[];                              // "catapultdriver"
extern const char lbl_8035BEE8[];                              // "idle"
}
// Script command of a creature (o): the command name selects a state (holdingbridge 0x12, freeze 0x16, AttackActor
// 0x17 with the target at +0x94c, jumptopoint 0x13 with the named point copied to +0x954, catapultdriver 0x1c,
// idle 1); an unknown command (or a missing point) sets nothing.
extern "C" void fn_800B66BC(char* o, char* cmd, char* target, char* arg)
{
    int state = -1;
    if (fn_80190C20(cmd, lbl_8035BEA8) == 0) {
        state = 0x12;
    } else if (fn_80190C20(cmd, lbl_8035BEB8) == 0) {
        state = 0x16;
    } else if (fn_80190C20(cmd, lbl_8035BEC0) == 0) {
        F(GP(char), o, 0x94c) = target;
        state = 0x17;
    } else if (fn_80190C20(cmd, lbl_8035BECC) == 0) {
        Vec3f* p = fn_801CC020(lbl_803D53E4, arg, 0);
        state = 0x13;
        if (p != 0) F(Vec3f, o, 0x954) = *p;
        else state = -1;
    } else if (fn_80190C20(cmd, lbl_8035BED8) == 0) {
        state = 0x1c;
    } else if (fn_80190C20(cmd, lbl_8035BEE8) == 0) {
        state = 1;
    }
    if (state != -1) fn_800B65C8(o, state);
}
