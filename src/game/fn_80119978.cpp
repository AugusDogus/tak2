#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char* gWorld;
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
    if (F(S32, F(GP(char), gWorld, 0x388c), 0x6cf28) != 0) return;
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
