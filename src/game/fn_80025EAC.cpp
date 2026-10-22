#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_8040572C;              // cameras (0xe0 bytes each)
int fn_802AB650(void*, void*);
char* fn_801D5FBC(void*, void*, int);
void* fn_8021467C(void*, int);          // camera mode object by id

void fn_80103000(void*, int);
}
struct Cam { char data[0xe0]; char* Modes() { return data + 0x70; } };

// Script (player, v): fn_80103000(that player's camera mode 13, v).
extern "C" void fn_80025EAC(char* a, void* b) {
    char* p = fn_801D5FBC(a, b, 0);
    int v = fn_802AB650(a, b);
    fn_80103000(fn_8021467C(((Cam*)lbl_8040572C)[F(int, p, 0x60fc)].Modes(), 0xd), v);
}
