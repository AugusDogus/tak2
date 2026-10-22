#include "port/types.h"
struct O { char pad[0x14]; F32 f14, f18; };
extern "C" {
extern GP(void) lbl_804056A0;
extern char lbl_8037EF3C[];
extern F32 lbl_8037EF98[];
extern char lbl_8037EF44[];
extern F32 lbl_80405710;
extern char lbl_8037EF50[];
extern F32 lbl_80405714;
extern char lbl_8037EF58[];
extern F32 lbl_80405718;
extern char lbl_8037EF64[];
extern F32 lbl_8040571C;
extern char lbl_8037EF70[];
extern F32 lbl_80405720;
extern char lbl_8037EF80[];
extern F32 lbl_80405724;
extern char lbl_8037EF8C[];
extern F32 lbl_80405728;
void fn_801C1D78(void*, char*);
void fn_801C211C(void*, char*, char*);
void fn_801C2AE0(float, void*, char*, char*, F32*, int, int, int, int);
void fn_801C21FC(void*, char*);
}
extern "C" void fn_802118E4(O* o, char* nm) {
    char* t = lbl_8037EF3C;
    fn_801C1D78(lbl_804056A0, t);
    fn_801C211C(lbl_804056A0, t, nm);
    fn_801C2AE0(lbl_8037EF98[0], lbl_804056A0, t, lbl_8037EF44, &lbl_80405710, 0, 0, -1, 0);
    fn_801C2AE0(lbl_8037EF98[0], lbl_804056A0, t, lbl_8037EF50, &lbl_80405714, 0, 0, -1, 0);
    fn_801C2AE0(lbl_8037EF98[0], lbl_804056A0, t, lbl_8037EF58, &lbl_80405718, 0, 0, -1, 0);
    fn_801C2AE0(lbl_8037EF98[0], lbl_804056A0, t, lbl_8037EF64, &lbl_8040571C, 0, 0, -1, 0);
    fn_801C2AE0(lbl_8037EF98[0], lbl_804056A0, t, lbl_8037EF70, &lbl_80405720, 0, 0, -1, 0);
    fn_801C2AE0(lbl_8037EF98[0], lbl_804056A0, t, lbl_8037EF80, &lbl_80405724, 0, 0, -1, 0);
    fn_801C2AE0(lbl_8037EF98[0], lbl_804056A0, t, lbl_8037EF8C, &lbl_80405728, 0, 0, -1, 0);
    fn_801C21FC(lbl_804056A0, nm);
    fn_801C1D78(lbl_804056A0, t);
    fn_801C1D78(lbl_804056A0, t);
    o->f14 = lbl_80405714;
    o->f18 = lbl_80405710;
}
