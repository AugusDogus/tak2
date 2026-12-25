#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument
int fn_8011551C(void*);
int fn_8023BD8C(void*, int);
void fn_8011E308(void*, int);
void* fn_80086358(void*, int);
}

// Script (object): unless busy, reset the controller and select slot 0x6a; otherwise set the
// controller's +0x3c0 flag and clear +0x3c4.
extern "C" void Avatar__LaunchWeaponNoShotDir(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    if (!F(int, o, 0x6374) && !fn_8023BD8C(o, fn_8011551C(o))) {
        char* s = o + 0x5bfc;
        int one = 1;
        fn_8011E308(s, 0);
        fn_80086358(o + 0x5c4c, 0x6a);
        F(int, s, 0x3a4) = one;
    } else {
        char* s = o + 0x5bfc;
        F(int, s, 0x3c4) = 0;
        F(int, s, 0x3c0) = 1;
    }
}
