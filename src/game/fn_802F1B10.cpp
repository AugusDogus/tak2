#include "port/types.h"
struct E { S32 c; E() {} };
struct P { S32 a, b; };
extern "C" P lbl_803E0350[];
struct O {
    E e1[4]; E e2[4]; char pad[0x34 - 0x20]; S32 a; char pad2[0x30]; P t[4];
    O() { a = 0; for (int i = 0; i < 4; i++) t[i] = lbl_803E0350[i]; }
};
inline void* operator new(unsigned, void* p) { return p; }
extern "C" void* fn_802F1B10(void* o) { return new (o) O; }
