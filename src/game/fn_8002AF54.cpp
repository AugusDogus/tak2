#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_8040572C;              // cameras (0xe0 bytes each)
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);
char* fn_8021467C(void*, int);           // camera mode object by id

void fn_80104B8C(void*, float, float);
}
struct Cam { char data[0xe0]; char* Modes() { return data + 0x70; } };

// Script (player, a, b): fn_80104B8C(player camera mode 13, b, a).
extern "C" void fn_8002AF54(char* a, void* b) {
    char* p = fn_801D5FBC(a, b, 0);
    float x = fn_802AB6B8(a, b);
    float y = fn_802AB6B8(a, b);
    fn_80104B8C(fn_8021467C(((Cam*)lbl_8040572C)[F(int, p, 0x60fc)].Modes(), 0xd), y, x);
}
