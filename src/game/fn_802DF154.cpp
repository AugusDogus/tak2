#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_80389F4C[], lbl_80389B48[], lbl_80389F54[], lbl_80389F60[];
int fn_80190C20(char* a, char* b);
}
extern "C" int fn_802DF154(int a, char* s)
{
    if (fn_80190C20(s, lbl_80389F4C) == 0) return 2;
    if (fn_80190C20(s, lbl_80389B48) == 0) return 6;
    if (fn_80190C20(s, lbl_80389F54) == 0) return 3;
    if (fn_80190C20(s, lbl_80389F60) == 0) return 7;
    return 1;
}
