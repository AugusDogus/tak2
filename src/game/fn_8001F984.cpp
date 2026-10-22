#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;
extern GP(char) lbl_80405778;
extern S32 lbl_803A150C[];   // player colours
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);
void* fn_801BB8D8(int);                 // new
int fn_8018E650(char*, const char*, ...);     // sprintf

void fn_8006D5D8(void*, const char*, int);
void* fn_800EF000(void*, const char*, int, int, int, float, float);
}

// Script (result): show the end-of-round banner (0/1 player wins, 2 you win, 3 lose, 4 tie),
// play the winner's character line and count the win.
extern "C" void fn_8001F984(char* a, void* b) {
    char buf[0x40];
    int w = 0;
    int r = fn_802AB650(a, b);
    switch (r) {
    case 4:
        fn_8018E650(buf, "Tie Game");
        F(int, F(char*, lbl_80404EDC, 0xdc), 0x94) = 2;
        w = 2;
        break;
    case 0:
    case 1:
        fn_8018E650(buf, "Player %d Wins", r + 1);
        F(int, F(char*, lbl_80404EDC, 0xdc), 0x94) = r;
        w = r;
        break;
    case 2:
        fn_8018E650(buf, "You Win");
        F(int, F(char*, lbl_80404EDC, 0xdc), 0x94) = w;
        break;
    case 3:
        fn_8018E650(buf, "Sorry, Try Again");
        F(int, F(char*, lbl_80404EDC, 0xdc), 0x94) = 1;
        w = 1;
        break;
    }
    char* st = F(char*, lbl_80404EDC, 0xdc);
    if (F(int, st, 0x94) <= 1) {
        const char* line;
        switch (F(int, st, 0x94) == 0 ? F(int, st, 0x20) : F(int, st, 0x24)) {
        case 0: default: line = "tak_080a"; break;
        case 1: line = "JBV_080"; break;
        case 2: line = "LOK_080a"; break;
        case 3: line = "jib_080"; break;
        case 4: line = "FLO_080"; break;
        case 5: line = "FAU_080"; break;
        case 6: line = "DJU_080"; break;
        case 7: line = "TLA_080"; break;
        }
        if (F(int, lbl_80404EDC, 0xf0) || F(int, F(char*, lbl_80404EDC, 0xdc), 0x94) == 0)
            fn_8006D5D8(lbl_80404F64, line, 1);
    }
    if (F(int, F(char*, lbl_80404EDC, 0xdc), 0x94) == 0) F(int, F(char*, lbl_80404EDC, 0xdc), 0x8c)++;
    if (F(int, F(char*, lbl_80404EDC, 0xdc), 0x94) == 1) F(int, F(char*, lbl_80404EDC, 0xdc), 0x90)++;
    fn_800EF000(fn_801BB8D8(0x18), buf, 0x140, 0xdc, lbl_803A150C[w], 1.0f, -1.0f);
}
