#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
char* fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);
void* fn_801BB8D8(int);                 // new

extern char lbl_80346F84[];   // "Mummy_Fire_Small"
extern F32 lbl_80346F98[];
int fn_80285F8C(const char*, int, int, int, float);
int fn_80285920(void*, int, int, int, float);
}
struct Anim {
    char pad[0x48];
    virtual void v0();
    virtual int State();   // +0x10
};

// Script (fire): 1 while the mummy fire animation is idle (state word 0 or 2); when it is in
// state 1, start the small fire effect on both systems and push 0.
extern "C" void fn_80023728(char* a, void* b) {
    char* f = (char*)fn_802AB650(a, b);
    char* x = F(char*, f, 0);
    if (F(Anim*, x, 0)->State() == 0) {
        int s = F(int, F(char*, x, 0), 0);
        if (s == 2 || s == 0) fn_802AB564(a, b, 1);
    } else if (F(Anim*, x, 0)->State() == 1) {
        int p = F(int, f, 0xc);
        int q = F(int, f, 0x10);
        fn_80285F8C(lbl_80346F84, F(int, f, 0x8), p, q, lbl_80346F98[0]);
        fn_80285920(F(void*, F(char*, x, 0x30), 0x78), F(int, f, 0x8), p, q, lbl_80346F98[0]);
        fn_802AB564(a, b, 0);
    } else {
        fn_802AB564(a, b, 0);
    }
}
