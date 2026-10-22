#include "port/types.h"
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Pair { S32 a, b; };
extern "C" {
extern char lbl_803715E8[];             // vtable
extern Pair lbl_8034D08C[];             // default
extern GP(char) lbl_80404E9C;              // list of extras screens
void fn_802D208C(void*);                // sprite constructor
void fn_802D04E0(void*);
void fn_802CE2C4(void*);                // panel constructor
char* fn_80043508(void*);               // extras page constructor
void fn_802D6D08(void*);                // text constructor
void fn_802D2230(void*, void*);         // attach child
}

// Extras screen constructor: builds its widgets, appends itself to the screen list.
extern "C" char* fn_80043BDC(char* p) {
    char* body;
    char* hdr = p + 0x19c;
    fn_802D208C(p);
    body = p + 0x6548;
    F(char*, p, 0x198) = lbl_803715E8;
    fn_802D04E0(hdr);
    fn_802D04E0(body);
    fn_802CE2C4(p + 0xc8f4);
    fn_80043508(p + 0x17400);
    fn_802CE2C4(p + 0x3b7b0);
    fn_802D6D08(p + 0x462bc);
    fn_802D208C(p + 0x464a8);
    F(Pair, p, 0x46660) = lbl_8034D08C[0];
    char* head = lbl_80404E9C;
    F(int, p, 0x4665c) = 0;
    F(char*, p, 0x46654) = 0;
    F(int, p, 0x46658) = 0;
    if (!head) {
        lbl_80404E9C = p;
    } else {
        char* n = head;
        while (F(char*, n, 0x46654)) n = F(char*, n, 0x46654);
        F(char*, n, 0x46654) = p;
    }
    fn_802D2230(p, body);
    fn_802D2230(p, hdr);
    fn_802D2230(p, p + 0x462bc);
    fn_802D2230(p, p + 0xc8f4);
    fn_802D2230(p, p + 0x17400);
    fn_802D2230(p, p + 0x3b7b0);
    return p;
}
