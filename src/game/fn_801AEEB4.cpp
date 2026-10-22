// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_803798E0[];              // vtable of the body base
extern char lbl_80379690[], lbl_80379750[];     // vtables of this class
void fn_802500A0(char*, char*);          // base constructor
}
static inline void Identity(char* o, int off)
{
    for (int i = 0; i < 9; i++) F(F32, o, off + i * 4) = (i == 0 || i == 4 || i == 8) ? 1.0f : 0.0f;
}
static inline void Zero3(char* o, int off)
{
    F(F32, o, off) = 0.0f;
    F(F32, o, off + 8) = 0.0f;
    F(F32, o, off + 4) = 0.0f;
}
// Constructor of a physics game object (o) of class `cls`: base part, the body sub-object at +0x190 (count 1,
// mass and scale 1, identity orientations, zero velocities and forces), the previous pose (+0x2ac position,
// +0x2b8 matrix) copied from the current one and hooked into the collision record (+0x138), and +0x98 pointing
// at the body. Returns o.
extern "C" char* fn_801AEEB4(char* o, char* cls)
{
    fn_802500A0(o, cls);
    F(GP(char), o, 0x190) = lbl_803798E0;
    F(S32, o, 0x198) = 1;
    F(S32, o, 0x194) = 0;
    F(GP(char), o, 0x190) = lbl_80379690;
    F(GP(char), o, 0x30) = lbl_80379750;
    F(F32, o, 0x19c) = 1.0f;
    F(F32, o, 0x1a0) = 1.0f;
    Identity(o, 0x1a4);
    Identity(o, 0x1c8);
    Zero3(o, 0x1ec);
    Identity(o, 0x1f8);
    Zero3(o, 0x30c);
    Zero3(o, 0x318);
    Zero3(o, 0x324);
    Zero3(o, 0x330);
    Zero3(o, 0x2dc);
    Identity(o, 0x2e8);
    U32 x = F(U32, o, 0x34), z = F(U32, o, 0x3c), y = F(U32, o, 0x38);
    F(U32, o, 0x2ac) = x;
    F(U32, o, 0x2b0) = y;
    F(U32, o, 0x2b4) = z;
    for (int i = 0; i < 9; i++) F(F32, o, 0x2b8 + i * 4) = F(F32, o, 0x40 + i * 4);
    F(GP(char), o, 0x15c) = o + 0x2ac;
    F(GP(char), o, 0x158) = o + 0x2b8;
    F(S32, o, 0x344) = 0;
    F(GP(char), o, 0x98) = o + 0x190;
    return o;
}
