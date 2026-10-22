// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x9200388c=0x92100000,0x9216cf28=1
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x9200388c=0x92100000,0x9216cf28=0,a1+0=0
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x9200388c=0x92100000,0x9216cf28=0,a1+8=1 PPC_RET=fn_800543DC=1,fn_80054500=1,fn_80054618=1
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x9200388c=0x92100000,0x9216cf28=0,a1+8=1 PPC_RET=fn_800543DC=0,fn_80054500=0,fn_80054618=0
// ppcdiff-run: PPC_ARGS=a1=0x92200000 PPC_POKE=0x80404F64=0x92000000,0x9200388c=0x92100000,0x9216cf28=0,0x92200000=0x92300000,0x92200008=1,0x92300000=0,0x92300004=0,0x92300008=0,0x923000e4=0 PPC_RET=fn_800543DC=1,fn_80054500=1,fn_80054618=1
// ppcdiff-run: PPC_POKE=0x80404F64=0x92000000,0x9200388c=0x92100000,0x9216cf28=0,a1+8=0
// ppcdiff-run: PPC_ARGS=a1=0x92200000 PPC_POKE=0x80404F64=0x92000000,0x9200388c=0x92100000,0x9216cf28=0,0x92200000=0x92300000,0x92200008=0,0x923000e4=0
// ppcdiff: vfill=0 vstk=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char* lbl_80404F64;
struct BtnPair { S32 pad; S32 mask; };
extern BtnPair lbl_8035FF84[19];         // pad / button of each input slot
int fn_800543DC(char*, int, int);        // pressed
int fn_80054500(char*, int, int);        // released
unsigned fn_80054618(char*, int, int);   // held
}
struct Handler { virtual void Call(); };
struct Analog { virtual void Call(float x, float y); };
struct Slot { GP(Handler) press; GP(Handler) release; GP(Handler) hold; };
struct Table { Slot slots[19]; GP(Analog) stick; };
// Dispatches the pad state to an input handler table (o: table +0, pad +4, enabled +8), unless the HUD's pause
// flag (game +0x388c -> +0x6cf28) is set: for each of the 19 input slots the press / release / hold handlers run
// when their button test passes, then the stick handler gets the pad's stick (+4, +8); a disabled table only
// feeds the stick handler zeros.
extern "C" void fn_80119978(char* o)
{
    if (F(S32, F(GP(char), lbl_80404F64, 0x388c), 0x6cf28) != 0) return;
    if (F(GP(Table), o, 0) == 0) return;
    if (F(S32, o, 8) != 0) {
        for (int i = 0; i < 19; i++) {
            if (F(GP(Table), o, 0)->slots[i].press != 0 && fn_800543DC(F(GP(char), o, 4), lbl_8035FF84[i].pad, lbl_8035FF84[i].mask) != 0)
                F(GP(Table), o, 0)->slots[i].press->Call();
            if (F(GP(Table), o, 0)->slots[i].release != 0 && fn_80054500(F(GP(char), o, 4), lbl_8035FF84[i].pad, lbl_8035FF84[i].mask) != 0)
                F(GP(Table), o, 0)->slots[i].release->Call();
            if (F(GP(Table), o, 0)->slots[i].hold != 0 && fn_80054618(F(GP(char), o, 4), lbl_8035FF84[i].pad, lbl_8035FF84[i].mask) != 0)
                F(GP(Table), o, 0)->slots[i].hold->Call();
        }
        Analog* a = F(GP(Table), o, 0)->stick;
        if (a != 0) {
            char* pad = F(GP(char), o, 4);
            a->Call(F(F32, pad, 4), F(F32, pad, 8));
        }
    } else {
        Analog* a = F(GP(Table), o, 0)->stick;
        if (a != 0) a->Call(0.0f, 0.0f);
    }
}
