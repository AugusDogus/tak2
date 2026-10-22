#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803D55F4[];             // settings/ini reader
char* fn_802AB73C(void*, void*, S32*);
void fn_801E1DF8(void*, int, int);
void fn_801E1DFC(void*);
void fn_801E1E00(void*, const char*);   // select section
char* fn_801E1E58(void*, const char*, int);  // lookup key
int fn_8018F71C(const char*);               // atoi
void fn_802AB564(void*, void*, int);
}

// Script (section, key): read key from section of the caller's settings (+0x1b4); returns
// its value as an int (0 if missing).
extern "C" void fn_800121B4(char* a, void* b) {
    int own;
    char* section = fn_802AB73C(a, b, &own);
    char* key = fn_802AB73C(a, b, &own);
    fn_801E1DF8(lbl_803D55F4, F(int, F(char*, a, 0xc8), 0x1b4), 0);
    fn_801E1DFC(lbl_803D55F4);
    fn_801E1E00(lbl_803D55F4, section);
    char* r = fn_801E1E58(lbl_803D55F4, key, 0);
    int v;
    if (r) v = fn_8018F71C(r);
    else v = 0;
    if (own) {
        if (section) delete[] section;
        if (key) delete[] key;
    }
    fn_802AB564(a, b, v);
}
