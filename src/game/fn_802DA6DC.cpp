#include "port/types.h"
#include "game/vtab.h"
struct W { char pad[0x198]; VS8(a) VS3(b) virtual void S11(int, int, int, int, int); };
extern "C" void Sphere__SetTexture(char*, int, int, int, int, int);
extern "C" void fn_802DA6DC(char* o, int a, int b) {
    *(S32*)(o + 0x14) = a;
    *(S32*)(o + 0x18) = b;
    Sphere__SetTexture(o + 0x19c, a, b, 0, 1, 1);
    Sphere__SetTexture(o + 0x29d8, a, b, 0, 1, 1);
    Sphere__SetTexture(o + 0x338, a, b, 0, 1, 1);
    Sphere__SetTexture(o + 0xce0, a, b, 0, 1, 1);
    Sphere__SetTexture(o + 0x1688, a, b, 0, 1, 1);
    Sphere__SetTexture(o + 0x2030, a, b, 0, 1, 1);
    for (int i = 0; i < 5; i++) {
        ((W*)(o + 0x4d4 + i * 0x19c))->S11(a, b, 0, 1, 1);
        ((W*)(o + 0xe7c + i * 0x19c))->S11(a, b, 0, 1, 1);
        ((W*)(o + 0x1824 + i * 0x19c))->S11(a, b, 0, 1, 1);
        ((W*)(o + 0x21cc + i * 0x19c))->S11(a, b, 0, 1, 1);
    }
}
