// ppcdiff-run: PPC_POKE=a1+0x150=7,a1+0x164=0x81000000
// ppcdiff-run: PPC_POKE=a1+0x150=7,a1+0x164=0
// ppcdiff-run: PPC_POKE=a1+0x150=6
#include "port/types.h"
extern "C" char lbl_803D5340[];
extern "C" F32 lbl_803D527C[];
extern "C" GP(char) lbl_80404EDC;
extern "C" void fn_801CA6EC(char*, int, int, int, char*);
extern "C" void fn_8005559C(char*, int, int, float);
struct O { char pad[0x150]; S32 state; S32 id; char p2[0xc]; GP(char) obj; char p3[0xc]; F32 time; };
extern "C" void fn_80163EFC(O* p) {
    if (p->state != 7) return;
    char* o = p->obj;
    fn_801CA6EC(lbl_803D5340, 0x200b9, 0, p->id, o ? o + 0x194 : 0);
    p->state = 9;
    p->time = lbl_803D527C[0] + 2.0f;
    fn_8005559C(lbl_80404EDC + 0x516c, 0, 0, 0.0f);
}
