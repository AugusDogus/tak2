#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_80389F6C[], lbl_80389F78[], lbl_80389F84[], lbl_80389F8C[], lbl_80389F98[], lbl_80389FA4[], lbl_80389FB0[];
int fn_80190C20(char* a, char* b);
}
extern "C" int fn_802DF1F0(int u, char* s)
{
    if (fn_80190C20(s, lbl_80389F6C) == 0) return 1;
    if (fn_80190C20(s, lbl_80389F78) == 0) return 2;
    if (fn_80190C20(s, lbl_80389F84) == 0) return 3;
    if (fn_80190C20(s, lbl_80389F8C) == 0) return 4;
    if (fn_80190C20(s, lbl_80389F98) == 0) return 5;
    if (fn_80190C20(s, lbl_80389FA4) == 0) return 6;
    if (fn_80190C20(s, lbl_80389FB0) == 0) return 7;
    return 0;
}
