#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
extern "C" {
char* ts_PopInt(void*, void*);                 // pop an object / int argument
float ts_PopFloat(void*, void*);                 // pop a float argument
char* ts_PopString(void*, void*, S32*);           // out a3=1   pop a string argument (own flag out)
int Skeleton__FindBoneByName(int tbl, S32* out, char* name);  // out a2=1   bone lookup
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
extern "C" void Light__AttachToActor(void* a, void* b)
{
    Attachment* att = (Attachment*)ts_PopInt(a, b);
    PORT_TEMP0(Vec3f, off);
    Vec3f* po = &off;
    char* owner = ts_PopInt(a, b);
    PORT_TEMP0(S32, own);
    char* name = ts_PopString(a, b, &own);
    po->x = ts_PopFloat(a, b);
    po->y = ts_PopFloat(a, b);
    po->z = ts_PopFloat(a, b);
    PORT_TEMP(S32, bone) = 0;
    if (name != 0 && name[0] != 0) Skeleton__FindBoneByName(F(S32, F(GP(char), owner, 0x80), 0xc), &bone, name);
    att->bone = bone;
    att->SetOffset(off);
    att->SetRotation(Vec3f(0.0f, 0.0f, 0.0f));
    att->owner = owner;
    if (own && name) delete[] name;
}
