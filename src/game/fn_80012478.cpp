#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803D55F4[];             // settings/ini reader
char* fn_802AB73C(void*, void*, S32*);
void fn_801E1DF8(void*, int, int);
void fn_801E1DFC(void*);
void fn_801E1E00(void*, const char*);   // select section
char* fn_801E1E58(void*, const char*, int);  // lookup key
int fn_801E1E04(void*, const char*, int);    // lookup key as int
int fn_8018F71C(const char*);           // atoi
int fn_8018E730(const char*, const char*, ...);  // sscanf
int fn_80190E70(const char*);           // strlen
char* fn_80190DEC(char*, const char*);  // strcpy
char* fn_801BA0CC(int, int);            // aligned alloc
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
void fn_802AB5E4(void*, void*, const char*, int, int);  // return string (owned flag)
extern char lbl_80346634[];             // "%f"
extern F32 lbl_80346638;              // 0.0f
extern char lbl_80404DF8[4];            // ""
}
static inline void Open(char* a, const char* section) {
    fn_801E1DF8(lbl_803D55F4, F(int, F(char*, a, 0xc8), 0x1b4), 0);
    fn_801E1DFC(lbl_803D55F4);
    fn_801E1E00(lbl_803D55F4, section);
}

// Script (section, key): settings value as a string (a copy; "" or null if empty/missing).
extern "C" void fn_80012478(char* a, void* b) {
    int own1, own2;
    char* section = fn_802AB73C(a, b, &own1);
    char* key = fn_802AB73C(a, b, &own2);
    Open(a, section);
    char* r = fn_801E1E58(lbl_803D55F4, key, 0);
    if (own1 && section) delete[] section;
    if (own2 && key) delete[] key;
    if (!r) {
        fn_802AB5E4(a, b, 0, 0, 0);
    } else if (!*r) {
        fn_802AB5E4(a, b, lbl_80404DF8, 0, 0);
    } else {
        char* c = fn_801BA0CC(fn_80190E70(r) + 1, 8);
        fn_80190DEC(c, r);
        fn_802AB5E4(a, b, c, 0, 1);
    }
}
