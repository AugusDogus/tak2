// ppcdiff-run: --sane PPC_POKE=a1+0x18c=0x49
// ppcdiff-run: --sane PPC_POKE=a1+0x18c=0x5b
// ppcdiff-run: --sane PPC_POKE=a1+0x18c=0x5c
// ppcdiff-run: --sane PPC_POKE=a1+0x18c=0x5d
// ppcdiff-run: --sane PPC_POKE=a1+0x18c=0x5e
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern char lbl_803D617C[];              // light manager
void* memset(void*, int, unsigned long);
void* fn_801BB8D8(int);                  // new
void fn_802787E8(char*, void*);          // register a light
}
// Creates the glow light of a pickup (o): a zeroed 0xbc-byte light with a colour chosen by the pickup kind
// (+0x18c: 0x49 / 0x5b pale blue, 0x5c violet, 0x5d orange, otherwise white) at the owner's position (*o + 0x34),
// attenuation 0 / 0 / 0.5 (+0x50, +0x54, +0x58); it is registered, kept in +0x198 and enabled (+0x70 bit 0).
extern "C" void fn_8017D260(char* o)
{
    char* l = (char*)fn_801BB8D8(0xbc);
    memset(l, 0, 0xbc);
    Vec3f pos = F(Vec3f, F(GP(char), o, 0), 0x34);
    float r, g, b, a;
    switch (F(S32, o, 0x18c)) {
    case 0x49:
    case 0x5b: r = 0.59f; g = 0.92f; b = 0.99f; a = 1.0f; break;
    case 0x5c: r = 0.93f; g = 0.39f; b = 0.97f; a = 1.0f; break;
    case 0x5d: r = 1.0f; g = 0.65f; b = 0.18f; a = 1.0f; break;
    default: r = 1.0f; g = 1.0f; b = 1.0f; a = 1.0f; break;
    }
    F(F32, l, 0) = r;
    F(F32, l, 4) = g;
    F(F32, l, 8) = b;
    F(F32, l, 0xc) = a;
    F(S32, l, 0x4c) = 0;
    F(Vec3f, l, 0x10) = pos;
    F(F32, l, 0x54) = 0.0f;
    F(F32, l, 0x58) = 0.5f;
    F(F32, l, 0x50) = 0.0f;
    fn_802787E8(lbl_803D617C, l);
    F(GP(char), o, 0x198) = l;
    F(U32, l, 0x70) |= 1;
}
