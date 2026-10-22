#include "port/types.h"
extern "C" { extern const F32 lbl_803852A0[]; extern const F32 lbl_803852A4[]; void fn_802C6DA8(void* p, float a, float b); void fn_802C71EC(void* p, int a); void fn_802C722C(void* p, int a); void fn_802D32EC(void* p, float a, float b, float c, float d); }
extern "C" void fn_802D03C4(char* o) {
    char* b = o + 0x10000;
    char* n = *(GP(char)*)(b - 0x5578);
    if (n) {
        float k = lbl_803852A0[0];
        fn_802C6DA8(*(GP(char)*)(n + 0x17c) + 0xf4, k, *(F32*)(n + 0x4c));
        fn_802C6DA8(*(GP(char)*)(n + 0x17c) + 0xf4, k, lbl_803852A4[0]);
        fn_802C71EC(*(GP(char)*)(n + 0x17c) + 0xf4, 1);
        fn_802C722C(*(GP(char)*)(n + 0x17c) + 0xf4, 0);
        fn_802C6DA8(*(GP(char)*)(n + 0x17c) + 0x124, k, *(F32*)(n + 0x50));
        fn_802C6DA8(*(GP(char)*)(n + 0x17c) + 0x124, k, lbl_803852A4[0]);
        fn_802C71EC(*(GP(char)*)(n + 0x17c) + 0x124, 1);
        fn_802C722C(*(GP(char)*)(n + 0x17c) + 0x124, 0);
        fn_802D32EC(n + 0x18, *(F32*)(b - 0x5574), *(F32*)(b - 0x5570), *(F32*)(b - 0x556c), *(F32*)(b - 0x5568));
    }
}
