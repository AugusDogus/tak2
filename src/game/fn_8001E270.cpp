#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_80404F64;
extern char* lbl_80404EDC;
extern char* lbl_80404E04;   // meters HUD
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);

extern char lbl_803469CC[];   // "worlds\\d_phnx\\meters.dbl"
void fn_800F09C4(void*, int);           // meters dtor
char* fn_800F04F4(void*);               // meters ctor
void* fn_801BB8D8(int);                 // new
int fn_80273AA0(const char*, int, int); // load database
void fn_800F1110(char*);
}

// Script: (re)create the meters HUD from worlds\d_phnx\meters.dbl.
extern "C" void fn_8001E270(void) {
    if (lbl_80404E04) fn_800F09C4(lbl_80404E04, 3);
    lbl_80404E04 = fn_800F04F4(fn_801BB8D8(0xa60));
    int db = fn_80273AA0(lbl_803469CC, 0, 0);
    char* m = lbl_80404E04;
    F(int, m, 0) = db;
    fn_800F1110(m);
}
