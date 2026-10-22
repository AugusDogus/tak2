#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000080=0x92100000,0x921000fc=1,0x92100000=0x00000001
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000080=0x92100000,0x921000fc=0,0x92100000=0,0x80404F64=0x92200000,0x922003a0=0x92300000,0x92300010=2,0x922003e4=2,0x922003dc=0x92400000,0x922003e0=0x92500000,0x9240032c=1,0x9250032c=5,0x92400420=0x92600000,0x92600010=0 PPC_RET=fn_8022961C=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000080=0x92100000,0x921000fc=0,0x92100000=0,0x80404F64=0x92200000,0x922003a0=0x92300000,0x92300010=2,0x922003e4=1,0x922003dc=0x92400000,0x9240032c=1,0x92400420=0x92600000,0x92600010=0 PPC_RET=fn_8022961C=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000080=0x92100000,0x921000fc=0,0x92100000=0,0x80404F64=0x92200000,0x922003a0=0x92300000,0x92300010=2,0x922003e4=2,0x922003dc=0x92400000,0x922003e0=0x92500000,0x9240032c=1,0x9250032c=1,0x92400420=0x92600000,0x92600010=0x92000000,0x92600014=0,0x92500420=0x92700000,0x92700010=0x92000000,0x92700014=0x3f800000 PPC_RET=fn_8022961C=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000080=0x92100000,0x921000fc=0,0x92100000=0,0x80404F64=0x92200000,0x922003a0=0x92300000,0x92300010=0
// ppcdiff-plain: off the player table of the game globals is random
#define F(T, p, off) PORT_F(T, p, off)
#include "game/vtab.h"
extern "C" {
extern F32 lbl_803D5278;                 // frame time
extern GP(char) lbl_80404F64;
extern char lbl_803736A8[], lbl_80344EA0[];     // overlap query vtables (final, base)
int fn_80153C80(char*, char*);           // attach a hazard to a player's hold slot
int fn_8022961C(char*);                  // in a1=9 ign a1=1 a1=2 a1=3  run an overlap query (words 1-3 are never set)
void fn_802A5A0C(void*, int, unsigned);
}
struct Body { VS8(a) VS6(b) virtual char* Shape(); };   // slot 14
// Per-frame update of a grabbing hazard (s): scrolls its model's texture channel 3 by 300 * frame time while the
// model has one (+0x80 -> +0xfc), and unless the model is hidden (bit 0 of its +2) tests every active player
// (state +0x32c not 5): if the player's hold slot (+0x420) already holds this hazard with a running timer the
// update ends; otherwise an overlap query of kind 3 between the two bodies' shapes (+0x190, virtual 14) decides
// whether the hazard attaches to the slot.
extern "C" void fn_800AE5F8(char* s)
{
    char* m = F(GP(char), s, 0x80);
    if (F(S32, m, 0xfc) != 0) fn_802A5A0C(m, 3, (U16)(S32)(lbl_803D5278 * 300.0f));
    if (F(U16, F(GP(char), s, 0x80), 2) & 1) return;
    for (S32 i = 0; i < F(S32, F(GP(char), lbl_80404F64, 0x3a0), 0x10); i++) {
        char* g = lbl_80404F64;
        char* pl = (U32)i < F(U32, g, 0x3e4) ? (char*)F(GP(char), g, 0x3dc + i * 4) : (char*)0;
        if (pl == 0 || F(S32, pl, 0x32c) == 5) continue;
        char* slot = F(GP(char), pl, 0x420);
        if (F(GP(char), slot, 0x10) == s && F(F32, slot, 0x14) != 0.0f) return;
        char* a = ((Body*)(s + 0x190))->Shape();
        char* b = ((Body*)(pl + 0x190))->Shape();
        char q[0x3e4];
        F(S32, q, 0) = 0;
        F(GP(char), q, 0x10) = lbl_803736A8;
        F(GP(char), q, 0x18) = a;
        F(GP(char), q, 0x1c) = b;
        F(S32, q, 0x14) = 3;
        F(S32, q, 0x20) = 0;
        if (fn_8022961C(q) != 0) fn_80153C80(slot, s);
        F(GP(char), q, 0x10) = lbl_80344EA0;
    }
}
