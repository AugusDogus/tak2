#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern unsigned char lbl_80404D98, lbl_80404D99;     // caller's two hand nodes (lazily found)
extern char lbl_80345950[], lbl_8034595C[], lbl_803458C0[], lbl_803D5340[];
extern float lbl_80345968[], lbl_8034596C[], lbl_80345970[];
int fn_802AB650(void*, void*);
int fn_8023B958(void*, const char*, unsigned char*);
Vec3f fn_8023BF5C(void* actor, int node);
void fn_801CA6EC(void*, int, void*, void*, int);
void fn_802AB564(void*, void*, int);
}
struct NearQ { Vec3f pos; F32 radius; GP(char) best; };

// Script: nearest object if its named node is within reach of the caller's hand (arg0 picks
// the hand: 1 = second hand, 2 = first hand with short reach, other = first hand, long reach).
extern "C" void fn_80009198(char* a, void* b) {
    int mode = fn_802AB650(a, b);
    char* self = F(char*, a, 0xc8);
    if (lbl_80404D98 == 0xff) {
        fn_8023B958(self, lbl_80345950, &lbl_80404D98);
        fn_8023B958(self, lbl_8034595C, &lbl_80404D99);
    }
    int hand;
    float reach;
    switch (mode) {
    case 0:
    default: hand = lbl_80404D98; reach = lbl_80345968[0]; break;
    case 1: hand = lbl_80404D99; reach = lbl_8034596C[0]; break;
    case 2: hand = lbl_80404D98; reach = lbl_8034596C[0]; break;
    }
    NearQ q;
    q.best = 0;
    q.radius = lbl_80345970[0];
    q.pos = F(Vec3f, self, 0x34);
    fn_801CA6EC(lbl_803D5340, 0x10000, &q, self, 0);
    char* o = q.best;
    unsigned char n;
    fn_8023B958(o, lbl_803458C0, &n);
    Vec3f p1 = fn_8023BF5C(o, n);
    Vec3f p2 = fn_8023BF5C(self, hand);
    Vec3f d = p1 - p2;
    if (!(fn_8018CF54((d * d).Ref().Sum()) <= reach)) o = 0;
    fn_802AB564(a, b, (int)o);
}
