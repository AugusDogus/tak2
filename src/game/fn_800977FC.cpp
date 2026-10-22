#include "port/types.h"
// ppcdiff-run: --sane PPC_RETSEQ=fn_802AB650=0x92000000/0x92100000 PPC_RET=fn_802AB73C=0x92200000 PPC_POKE=0x92200000=0x41000000,0x92100080=0x92300000 PPC_AFTER=fn_802AB73C:a3+0=1
// ppcdiff-run: --sane PPC_RETSEQ=fn_802AB650=0x92000000/0x92100000 PPC_RET=fn_802AB73C=0x92200000 PPC_POKE=0x92200000=0,0x92100080=0x92300000 PPC_AFTER=fn_802AB73C:a3+0=0
// ppcdiff-run: --sane PPC_RETSEQ=fn_802AB650=0x92000000/0x92100000 PPC_RET=fn_802AB73C=0 PPC_AFTER=fn_802AB73C:a3+0=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_RETSEQ=fn_802AB650=0x92000000/0x92100000 PPC_RET=fn_802AB73C=0x92200000 PPC_POKE=0x92200000=0x41000000,0x92100080=0x92300000 PPC_AFTER=fn_802AB73C:a3+0=1
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
extern "C" {
char* fn_802AB650(void*, void*);                   // pop an object / int argument
float fn_802AB6B8(void*, void*);                 // pop a float argument
char* fn_802AB73C(void*, void*, S32*);           // out a3=1   pop a string argument (own flag out)
void fn_802AF10C(int tbl, S32* out, char* name); // out a2=1   bone lookup
extern const F32 lbl_803586A4[];               // 0
}
// Equivalent (62%): saved-register numbering and a second copy of the offset pointer in the original.
// Script (attachment, owner, bone name, x, y, z): the attachment's offset (+0x34) is set from the vector, its
// rotation offset (+0x40) cleared, the owner (+0xb4) and the bone index (+0xb8, 0 for no / empty name) stored.
extern "C" void fn_800977FC(char* a, void* b)
{
    char* att = (char*)fn_802AB650(a, b);
    Vec3f off;
    Vec3f* po = &off;
    char* owner = (char*)fn_802AB650(a, b);
    int own;
    char* name = fn_802AB73C(a, b, &own);
    po->x = fn_802AB6B8(a, b);
    po->y = fn_802AB6B8(a, b);
    po->z = fn_802AB6B8(a, b);
    int bone = 0;
    if (name != 0 && name[0] != 0) fn_802AF10C(F(S32, F(GP(char), owner, 0x80), 0xc), &bone, name);
    F(S32, att, 0xb8) = bone;
    F(Vec3f, att, 0x34) = *po;
    F(Vec3f, att, 0x40) = Vec3f(lbl_803586A4[0], lbl_803586A4[0], lbl_803586A4[0]);
    F(GP(char), att, 0xb4) = owner;
    if (own && name) delete[] name;
}
