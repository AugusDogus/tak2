// ppcdiff-run: --sane PPC_ARGS=f1=0.0
// ppcdiff-run: --sane PPC_ARGS=a2=1,f1=0.5 PPC_POKE=a1+0x1b8=1 PPC_RET=fn_80190C20=1
// ppcdiff-run: --sane PPC_ARGS=a2=1,f1=0.5 PPC_POKE=a1+0x1b8=2,a1+0x24=0x40000000 PPC_RET=fn_80190C20=0
// ppcdiff-run: --sane PPC_ARGS=a2=1,f1=0.5 PPC_POKE=a1+0x1b8=2,a1+0x24=0x3e000000 PPC_RET=fn_80190C20=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=2,f1=0.5 PPC_POKE=0x920001b8=0,0x920001a4=0x92100000,0x921001a0=0x10 PPC_RET=fn_80190C20=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=2,f1=0.5 PPC_POKE=0x920001b8=0,0x920001a4=0x92100000,0x921001a0=0x20 PPC_RET=fn_80190C20=0
// ppcdiff-run: --sane PPC_ARGS=a2=3 PPC_POKE=a1+0x1b8=0 PPC_CMPVALS=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern char lbl_8034BB90[];              // ""
S32 fn_8011C2E0(char* p, S32 id, U32 mask, S32 keep);
int fn_80190C20(const char*, const char*);   // strcmp
void fn_801C0BA4(const char*, char*, void*);   // sound on an object
void fn_8028D774(const char*, Vec3f*, int, int, int, int, float, float, float, float, int, int, int, int);   // spawn effect
}
// Uses up `amount` of inventory item `idx` (o: item table +0x1a4 with 0xd0-byte records - flags +0, use sound
// +0x3a, use effect +0x9e -, owner +0x21c, per-item amount / flags at +0x18 + idx * 0xc, current item +0x1b8):
// plays the item's sound and effect when named; the current item is switched away (fn_8011C2E0) with +0x14
// cleared; otherwise the amount drops (not below 0), the flag bits `mask` are cleared and an item with table flag
// 0x10 becomes the pending one (+4) with a 3 s delay (+0x10).
extern "C" void fn_8011BC54(char* o, int idx, U32 mask, float amount)
{
    if (amount == 0.0f) return;
    char* rec = F(GP(char), o, 0x1a4) + idx * 0xd0;
    if (fn_80190C20(rec + 0x3a, lbl_8034BB90) != 0)
        fn_801C0BA4(F(GP(char), o, 0x1a4) + idx * 0xd0 + 0x3a, F(GP(char), o, 0x21c), 0);
    if (fn_80190C20(F(GP(char), o, 0x1a4) + idx * 0xd0 + 0x9e, lbl_8034BB90) != 0)
        fn_8028D774(F(GP(char), o, 0x1a4) + idx * 0xd0 + 0x9e, (Vec3f*)(F(GP(char), o, 0x21c) + 0x34), 0, 0, 0, 0,
                    0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
    if (idx == F(S32, o, 0x1b8)) {
        fn_8011C2E0(o, 0, 0, 1);
        F(F32, o, 0x14) = 0.0f;
        return;
    }
    float v = F(F32, o, 0x18 + idx * 0xc);
    if (!OGe(v, amount)) F(F32, o, 0x18 + idx * 0xc) = 0.0f;
    else F(F32, o, 0x18 + idx * 0xc) = v - amount;
    F(U32, o, 0x1c + idx * 0xc) &= ~mask;
    if (F(U32, F(GP(char), o, 0x1a4), idx * 0xd0) & 0x10) {
        F(S32, o, 4) = idx;
        F(F32, o, 0x10) = 3.0f;
    }
}
