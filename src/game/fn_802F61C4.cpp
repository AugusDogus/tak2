// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_RET=fn_801BA0CC=0x92100000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_8038B4E0[];              // vtable of the base
extern char lbl_8038B198[];              // vtable of this class
extern char lbl_8038A544[];              // default name
char* fn_80191044(char*, const char*, int);   // strncpy
char* fn_801BA0CC(int, int);             // aligned heap allocation
void fn_801BD8DC(void*, void*, void*, int);
void fn_8029AEA0(char*, int, int);
void* fn_802BD850(void*);
void fn_802BD944(void*, int);
void fn_802BDD68(void*, void*);
void fn_802C0BCC(char*);
void fn_802C0C28(void*, int, int, void*);     // in a4=1
void fn_80307C8C(char*);
void* memset(void*, int, unsigned);
}
// Constructor of a scene object (o): base part with a 0xb0-byte node and a 0x40-byte block, the default name, a
// zero position with radius 100000 and the matching box, the node flagged (0x1408, 1) with an identity matrix;
// then the derived part: a vertex format (+0x48, one 0x20-byte element description of kind 2) and a buffer
// (+0x4c) bound to it. Returns o.
extern "C" char* fn_802F61C4(char* o)
{
    F(GP(char), o, 0) = lbl_8038B4E0;
    F(GP(char), o, 0x40) = fn_801BA0CC(0xb0, 8);
    F(GP(char), o, 0x44) = fn_801BA0CC(0x40, 8);
    fn_80191044(o + 0x2c, lbl_8038A544, 0x13);
    F(U8, o, 0x3f) = 0;
    F(F32, o, 4) = 0.0f;
    F(F32, o, 8) = 0.0f;
    F(F32, o, 0xc) = 0.0f;
    F(F32, o, 0x10) = 100000.0f;
    float r = 100000.0f;
    float x0 = F(F32, o, 4) - r, y0 = F(F32, o, 8) - r, z0 = F(F32, o, 0xc) - r;
    F(F32, o, 0x14) = x0;
    F(F32, o, 0x1c) = z0;
    F(F32, o, 0x18) = y0;
    r = F(F32, o, 0x10);
    float x1 = F(F32, o, 4) + r, z1 = F(F32, o, 0xc) + r, y1 = F(F32, o, 8) + r;
    F(F32, o, 0x20) = x1;
    F(F32, o, 0x28) = z1;
    F(F32, o, 0x24) = y1;
    fn_801BD8DC(o, F(GP(void), o, 0x40), F(GP(void), o, 0x44), 1);
    char* n = F(GP(char), o, 0x40);
    F(U16, n, 2) = F(U16, n, 2) | 0x1408;
    n = F(GP(char), o, 0x40);
    F(U8, n, 1) = F(U8, n, 1) | 1;
    n = F(GP(char), o, 0x40);
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) F(F32, n, 0x10 + (i * 4 + j) * 4) = (i == j) ? 1.0f : 0.0f;
    fn_80307C8C(F(GP(char), o, 0x40));
    fn_8029AEA0(F(GP(char), o, 0x40), 0, 0);
    F(GP(char), o, 0) = lbl_8038B198;
    fn_802C0BCC(o + 0x48);
    fn_802BD850(o + 0x4c);
    F(S32, o, 0x68) = 0;
    F(U8, o, 0x78) = 0;
    F(U8, o, 0x79) = 0;
    S32 desc[8];
    memset(desc, 0, 0x20);
    desc[0] = 2;
    fn_802C0C28(o + 0x48, 0x20, 1, desc);
    fn_802BD944(o + 0x4c, 0);
    fn_802BDD68(o + 0x4c, o + 0x48);
    F(S32, o, 0x6c) = -1;
    return o;
}
