#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);

int fn_8004E554(int);
}
struct DinkyState { bool avail[8]; S32 sel[2]; };

// Script (dir, player): step the player's dinky character around the 8-slot ring in direction
// dir, skipping unavailable characters and (in two-player mode) the other player's pick.
extern "C" void fn_80020738(char* a, void* b) {
    int dir = fn_802AB650(a, b);
    int pl = fn_802AB650(a, b);
    int two = F(int, lbl_80404EDC, 0xf0);
    int cur;
    if (pl == 0) cur = F(DinkyState*, lbl_80404EDC, 0xdc)->sel[0];
    else cur = F(DinkyState*, lbl_80404EDC, 0xdc)->sel[1];
    char* g2 = lbl_80404EDC;
    int taken;
    do {
        switch (cur) {
        case 0: cur = 1; if (dir > 0) cur = 3; break;
        case 2: cur = 7; if (dir > 0) cur = 1; break;
        case 1: cur = 2; if (dir > 0) cur = 0; break;
        case 3: cur = 0; if (dir > 0) cur = 4; break;
        case 4: cur = 3; if (dir > 0) cur = 5; break;
        case 5: cur = 4; if (dir > 0) cur = 6; break;
        case 6: cur = 5; if (dir > 0) cur = 7; break;
        case 7: cur = 6; if (dir > 0) cur = 2; break;
        default: break;
        }
        if (cur > 7) cur = 0;
        if (cur < 0) cur = 7;
        if (!two) {
            taken = !F(DinkyState*, g2, 0xdc)->avail[cur];
        } else {
            DinkyState* st = F(DinkyState*, g2, 0xdc);
            taken = 0;
            if (!st->avail[cur] || (pl == 0 && cur == st->sel[1]) || (pl == 1 && cur == st->sel[0])) taken = 1;
        }
    } while (taken);
    if (pl == 0) {
        F(DinkyState*, lbl_80404EDC, 0xdc)->sel[0] = cur;
        F(int, lbl_80404EDC, 0xf4) = fn_8004E554(cur);
    } else {
        F(DinkyState*, lbl_80404EDC, 0xdc)->sel[1] = cur;
        F(int, lbl_80404EDC, 0xf8) = fn_8004E554(cur);
    }
    fn_802AB564(a, b, cur);
}
