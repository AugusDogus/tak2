#include "port/types.h"
struct Sub { char pad[0x17c]; GP(char) s; };
struct Cur { char pad[0x18]; char sub[0x34]; F32 f4c, f50; char pad1[0x120]; GP(char) p17c; };
struct O { char pad[0xaa84]; GP(Cur) cur; char pad2[8]; F32 fa; F32 fb; };
extern "C" {
extern F32 lbl_8038529C[];
void fn_802C6DA8(void*, float, float);
void fn_802C71EC(void*, int);
void UiAnimator__Restart(void*, int);
void CMenuItem_SetColor(void*, float, float, float, float);
}
extern "C" void fn_802D02E0(char* o)
{
    char* p = o + 0x10000;
    char* n = *(GP(char)*)(p - 0x557c);
    if (n) {
        float k = lbl_8038529C[0];
        char* q = p - 0x5554;
        fn_802C6DA8(*(GP(char)*)(n + 0x17c) + 0xf4, k, *(F32*)(n + 0x4c));
        fn_802C6DA8(*(GP(char)*)(n + 0x17c) + 0xf4, lbl_8038529C[0], *(F32*)(p - 0x5554));
        fn_802C71EC(*(GP(char)*)(n + 0x17c) + 0xf4, 1);
        UiAnimator__Restart(*(GP(char)*)(n + 0x17c) + 0xf4, 0);
        fn_802C6DA8(*(GP(char)*)(n + 0x17c) + 0x124, lbl_8038529C[0], *(F32*)(n + 0x50));
        fn_802C6DA8(*(GP(char)*)(n + 0x17c) + 0x124, lbl_8038529C[0], *(F32*)(q + 4));
        fn_802C71EC(*(GP(char)*)(n + 0x17c) + 0x124, 1);
        UiAnimator__Restart(*(GP(char)*)(n + 0x17c) + 0x124, 0);
        CMenuItem_SetColor(n + 0x18, *(F32*)(p - 0x5564), *(F32*)(p - 0x5560), *(F32*)(p - 0x555c), *(F32*)(p - 0x5558));
    }
}
