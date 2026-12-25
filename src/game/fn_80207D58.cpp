#include "port/types.h"
extern "C" {
int strlen(const char* s);                    // strlen
char* strncpy(char* d, const char* s, int n);   // strncpy
char* strcpy(char* d, const char* s);
extern char lbl_803D55A8[];
extern S32 gSurfaces;
int EnumTable__ResolveName(int a, char* b, int c, int d);
int fn_80257444(int a, char* b, int c, int d);
}
struct O { char pad[0x200]; S32 c200; };
extern "C" char* fn_80207D58(O* o, const char* s, int a) {
    if (strlen(s) != 0) strncpy(lbl_803D55A8, s, 0x40);
    else strcpy(lbl_803D55A8, "Default");
    lbl_803D55A8[0x3f] = 0;
    if (a) o->c200 = EnumTable__ResolveName(gSurfaces, lbl_803D55A8, -1, 0x40);
    else o->c200 = fn_80257444(gSurfaces, lbl_803D55A8, -1, 0x40);
    return lbl_803D55A8;
}
