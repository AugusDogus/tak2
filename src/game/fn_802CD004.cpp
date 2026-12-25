#include "port/types.h"
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Obj { char pad[0x10]; VS8(a) VS8(b) VS8(c) VS8(d) VS3(e) virtual void Go(); };
extern "C" {
extern const F32 lbl_80385148[];
extern const F32 lbl_8038514C[];
extern const F32 lbl_80385150[];
extern const F32 lbl_80385154[];
extern const F32 lbl_80385158[];
extern const F32 lbl_8038515C[];
extern const F32 lbl_80385160[];
extern const F32 lbl_80385164[];
extern const F32 lbl_80385168[];
extern const F32 lbl_8038516C[];
extern const F32 lbl_80385170[];
extern const F32 lbl_80385174[];
extern const F32 lbl_80385178[];
void fn_802D1F1C(void*);
void fn_802C71CC(void*, int);
void fn_802C6DA8(void*, float, float);
void UiAnimator__Restart(void*, int);
}
#define P (F(char*, o, 0x178))
extern "C" void fn_802CD004(Obj* o, int arg, float t)
{
    F(int, o, 0x6a4c) = 1;
    fn_802D1F1C(P);
    if (arg == 0) {
        fn_802C71CC(P + 0x124, 1);
        fn_802C6DA8(P + 0x124, 0.0f, 0.0f);
        float f30 = t * 0.4f;
        fn_802C6DA8(P + 0x124, f30, 1.3f);
        float f31 = t * 0.6f;
        fn_802C6DA8(P + 0x124, f31, 0.9f);
        float f29 = 0.8f;
        float f28 = t * f29;
        fn_802C6DA8(P + 0x124, f28, 1.05f);
        fn_802C6DA8(P + 0x124, t, 1.0f);
        UiAnimator__Restart(P + 0x124, 0);
        fn_802C71CC(P + 0xf4, 1);
        fn_802C6DA8(P + 0xf4, 0.0f, 0.0f);
        fn_802C6DA8(P + 0xf4, f30, f29);
        fn_802C6DA8(P + 0xf4, f31, 1.1f);
        fn_802C6DA8(P + 0xf4, f28, 0.95f);
        fn_802C6DA8(P + 0xf4, t, 1.0f);
        UiAnimator__Restart(P + 0xf4, 0);
        fn_802C6DA8(P + 0x304, 0.0f, 0.0f);
        fn_802C6DA8(P + 0x304, t * 0.2f, 1.0f);
        UiAnimator__Restart(P + 0x304, 0);
        fn_802C71CC(P + 0x214, 1);
        fn_802C6DA8(P + 0x214, 0.0f, 1.8e+02f);
        fn_802C6DA8(P + 0x214, t * 0.5f, 0.0f);
        UiAnimator__Restart(P + 0x214, 0);
    }
    o->Go();
}
