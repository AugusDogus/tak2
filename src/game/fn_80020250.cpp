#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);

extern GP(const char) lbl_80390AEC[];   // character names (from id 24)
void fn_802AB5E4(void*, void*, const char*, int, int);  // return string
}

struct DinkyState { char pad[0x28]; S32 chr[2]; };

// Script (player): push the name of that player's dinky-game character.
extern "C" void fn_80020250(char* a, void* b) {
    int i = fn_802AB650(a, b);
    fn_802AB5E4(a, b, lbl_80390AEC[F(DinkyState*, lbl_80404EDC, 0xdc)->chr[i] - 0x18], 0, 0);
}
