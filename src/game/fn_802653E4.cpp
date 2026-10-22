#include "port/types.h"
extern "C" { void fn_80265600(void* a, void* b); void fn_8026553C(void* a); void* fn_80265664(void* a); void* fn_80265480(void* o, int a); void fn_802650D8(void* o, float f); float fn_80265698(void* a); void fn_802652CC(void* o, int a, float f); extern const F32 lbl_80381D74[]; }
struct O { char pad[0xc]; S32 s; char pad2[0x98]; GP(void) pa8; };
extern "C" void fn_802653E4(O* o, int a) {
    char* b = (char*)o + 0x70;
    char* c = (char*)o + 0x38;
    fn_80265600(c, b);
    fn_8026553C(b);
    void* x = fn_80265664(c);
    if (x) {
        o->pa8 = fn_80265480(o, a);
        o->s = 2;
    } else {
        fn_802650D8(o, lbl_80381D74[0]);
        float f = fn_80265698(c);
        fn_802652CC(o, a, f); // f1 = the previous call's float result (protoscan LEFTOVER, 2026-10-07)
        o->pa8 = x;
    }
}
