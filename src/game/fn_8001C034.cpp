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
int fn_80119BE8(void*, int);
}

struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; };
struct PGlobals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
static inline char* Player(unsigned i) {
    return ((PGlobals*)lbl_80404F64)->Get(i);
}

// Script (i): fn_80119BE8(player i +0x330, 2) when input is enabled, else 0.
extern "C" void fn_8001C034(char* a, void* b) {
    int r = fn_80119BE8(F(void*, Player(fn_802AB650(a, b)), 0x330), 2);
    if (!lbl_803D5298[0]) r = 0;
    fn_802AB564(a, b, r);
}
