#include "port/types.h"
// ppcdiff-run: --sane PPC_RETSEQ=fn_802AB650=0x92000000/0x92100000 PPC_RET=fn_802AB73C=0x92200000 PPC_POKE=0x92200000=0x41000000,0x92100080=0x92300000 PPC_AFTER=fn_802AB73C:a3+0=1
// ppcdiff-run: --sane PPC_RETSEQ=fn_802AB650=0x92000000/0x92100000 PPC_RET=fn_802AB73C=0x92200000 PPC_POKE=0x92200000=0,0x92100080=0x92300000 PPC_AFTER=fn_802AB73C:a3+0=0
// ppcdiff-run: --sane PPC_RETSEQ=fn_802AB650=0x92000000/0x92100000 PPC_RET=fn_802AB73C=0 PPC_AFTER=fn_802AB73C:a3+0=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_RETSEQ=fn_802AB650=0x92000000/0x92100000 PPC_RET=fn_802AB73C=0x92200000 PPC_POKE=0x92200000=0x41000000,0x92100080=0x92300000 PPC_AFTER=fn_802AB73C:a3+0=1
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
extern "C" {
char* fn_802AB650(void*, void*);                 // pop an object / int argument
float fn_802AB6B8(void*, void*);                 // pop a float argument
char* fn_802AB73C(void*, void*, S32*);           // out a3=1   pop a string argument (own flag out)
int fn_802AF10C(int tbl, S32* out, char* name);  // out a2=1   bone lookup
}
struct Attachment {
    char p0[0x34];
    Vec3f off, rot;    // 0x34, 0x40
    char p4c[0xb4 - 0x4c];
    GP(char) owner;    // 0xb4
    S32 bone;          // 0xb8
    void SetOffset(const Vec3f& v) { off = v; }
    void SetRotation(const Vec3f& v) { rot = v; }
};
// Script (attachment, owner, bone name, x, y, z): the attachment's offset is set from the vector, its rotation
// offset cleared, the owner and the bone index (0 for no / empty name) stored.
extern "C" void fn_800977FC(void* a, void* b)
{
    Attachment* att = (Attachment*)fn_802AB650(a, b);
    PORT_TEMP0(Vec3f, off);
    Vec3f* po = &off;
    char* owner = fn_802AB650(a, b);
    PORT_TEMP0(S32, own);
    char* name = fn_802AB73C(a, b, &own);
    po->x = fn_802AB6B8(a, b);
    po->y = fn_802AB6B8(a, b);
    po->z = fn_802AB6B8(a, b);
    PORT_TEMP(S32, bone) = 0;
    if (name != 0 && name[0] != 0) fn_802AF10C(F(S32, F(GP(char), owner, 0x80), 0xc), &bone, name);
    att->bone = bone;
    att->SetOffset(off);
    att->SetRotation(Vec3f(0.0f, 0.0f, 0.0f));
    att->owner = owner;
    if (own && name) delete[] name;
}
