#include "port/types.h"
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Elem {
    char pad[0x198];
    virtual void Destroy(int);      // vtable +0x8
};
extern "C" {
extern char lbl_803715E8[];             // vtable
extern GP(char) lbl_80404E9C;              // list of extras screens
void fn_801BC4C0(void*);                // free
void fn_800443C8(char*);
void fn_802D2124(void*, int);           // sprite destructor
void fn_802D6D6C(void*, int);           // text destructor
void fn_802CE3F8(void*, int);           // panel destructor
void fn_802CD700(void*, int);
}

// Extras screen destructor: free its buffer, unlink from the screen list, then destroy the
// members in reverse order (the page at +0x17400 inline, with its 12 items).
extern "C" void fn_80043D10(char* p, int flags) {
    F(char*, p, 0x198) = lbl_803715E8;
    if (F(void*, p, 0x4665c)) fn_801BC4C0(F(void*, p, 0x4665c));
    F(void*, p, 0x4665c) = 0;
    if (lbl_80404E9C == p) {
        lbl_80404E9C = F(char*, p, 0x46654);
    } else {
        for (char* n = lbl_80404E9C; n && F(char*, n, 0x46654); n = F(char*, n, 0x46654))
            if (F(char*, n, 0x46654) == p) F(char*, n, 0x46654) = F(char*, p, 0x46654);
    }
    fn_800443C8(p);
    fn_802D2124(p + 0x464a8, 2);
    fn_802D6D6C(p + 0x462bc, 2);
    fn_802CE3F8(p + 0x3b7b0, 2);
    char* pg = p + 0x17400;
    char* end = pg + 0x243ac;
    for (char* q = end; q != pg + 0x204ac; ) {
        q -= 0x540;
        ((Elem*)q)->Destroy(0);
    }
    fn_802D2124(pg + 0x20310, 2);
    fn_802CE3F8(pg + 0x15804, 2);
    fn_802CE3F8(pg + 0xacf8, 2);
    fn_802D6D6C(pg + 0xab0c, 2);
    fn_802CE3F8(pg, 2);
    fn_802CE3F8(p + 0xc8f4, 2);
    fn_802D6D6C(p + 0xc6fc, 2);
    fn_802D2124(p + 0xc560, 2);
    fn_802D2124(p + 0xc3b4, 2);
    fn_802D6D6C(p + 0xc1c8, 2);
    fn_802CD700(p + 0x6548, 2);
    fn_802D6D6C(p + 0x6350, 2);
    fn_802D2124(p + 0x61b4, 2);
    fn_802D2124(p + 0x6008, 2);
    fn_802D6D6C(p + 0x5e1c, 2);
    fn_802CD700(p + 0x19c, 2);
    fn_802D2124(p, flags);
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x80404E9C=0x92500000,0x9254665c=0x92600000,0x92546654=0x92510000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x80404E9C=0x92510000,0x92556654=0x92500000,0x92546654=0,0x9254665c=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x80404E9C=0x92510000,0x92556654=0x92520000,0x92566654=0,0x9254665c=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x80404E9C=0
