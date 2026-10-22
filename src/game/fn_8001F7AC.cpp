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

extern F32 lbl_80346A28[];
extern char lbl_803469CC[];   // "worlds\\d_phnx\\meters.dbl"
char* fn_800EF2BC(void*, int, int, int, int, float);
int fn_80273AA0(const char*, int, int);
}
struct Meter {
    char pad[0xc];
    virtual void v0(); virtual void v1();
    virtual void Show(int);   // +0x18
};

// Script (player): create the player's 0x38-byte meter from meters.dbl and show it.
extern "C" void fn_8001F7AC(char* a, void* b) {
    int i = fn_802AB650(a, b);
    char* m = fn_800EF2BC(fn_801BB8D8(0x38), i, i * 0x1f4 + 0x37, 0x28, lbl_803A150C[i], lbl_80346A28[0]);
    F(int, m, 0x10) = fn_80273AA0(lbl_803469CC, 0, 0);
    ((Meter*)m)->Show(i);
}
