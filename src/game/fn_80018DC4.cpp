#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
char* ts_PopActor(void*, void*, int);   // script object argument
extern float lbl_8034678C[];
void fn_8011E308(void*, int);
void* fn_80086358(void*, int);
int fn_8011B9B8(void*, int, int, float);
int fn_8011B814(void*, int, int);
}

// Script (object): reset the object's controller (+0x5bfc), select slot 0x6a, and reset its
// +0x5bf8 component.
extern "C" void Avatar__RemoveWeapon(char* a, void* b) {
    int one = 1;
    char* o = ts_PopActor(a, b, 0);
    char* s = o + 0x5bfc;
    fn_8011E308(s, 0);
    fn_80086358(o + 0x5c4c, 0x6a);
    F(int, s, 0x3a4) = one;
    fn_8011B9B8(F(void*, o, 0x5bf8), 0, 0, 1.0f);
    fn_8011B814(F(void*, o, 0x5bf8), 0, 0);
}
