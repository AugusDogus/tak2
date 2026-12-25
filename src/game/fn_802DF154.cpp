#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_80389F4C[], lbl_80389B48[], lbl_80389F54[], lbl_80389F60[];
int strcasecmp(char* a, char* b);
}
extern "C" int MaterialLayer__ParseLightingMode(int a, char* s)
{
    if (strcasecmp(s, lbl_80389F4C) == 0) return 2;
    if (strcasecmp(s, lbl_80389B48) == 0) return 6;
    if (strcasecmp(s, lbl_80389F54) == 0) return 3;
    if (strcasecmp(s, lbl_80389F60) == 0) return 7;
    return 1;
}
