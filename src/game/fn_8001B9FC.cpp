#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;              // game globals
extern GP(char) lbl_80404EDC;              // globals 2
extern S32 lbl_803D5298[];
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);
int fn_8005383C(void*, const char*);    // level index by name
extern F32 lbl_803468B0[];
void fn_80071A1C(void*, int);
void* fn_80066874(void);
void fn_80067674(void*, int, float);
void fn_800680E4(void*, int, int);
int fn_8029989C(int);
int fn_80299838(int);
}

// Script (level name): switch to the named level (fade 0.75); with fn_8029989C/fn_80299838
// active, also set globals +0x3910 to INT_MAX. The name is freed with scalar delete, as in the
// original.
extern "C" void fn_8001B9FC(char* a, void* b) {
    int own;
    char* name = fn_802AB73C(a, b, &own);
    int lvl = fn_8005383C(lbl_80404EDC, name);
    if (own) delete name;
    fn_80071A1C(F(void*, lbl_80404EDC, 0x54a4), lvl);
    fn_80067674(fn_80066874(), 1, lbl_803468B0[0]);
    fn_800680E4(fn_80066874(), lvl, 0);
    if (fn_8029989C(0) || fn_80299838(0)) F(int, lbl_80404F64, 0x3910) = 0x7fffffff;
}
