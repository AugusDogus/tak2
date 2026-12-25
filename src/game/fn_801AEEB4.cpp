// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern char lbl_803798E0[];              // vtable of the body base
extern char lbl_80379690[], lbl_80379750[];     // vtables of this class
int fn_802500A0(void*, void*);           // base constructor
}
struct V3 {
    F32 x, y, z;
    void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; }
};
struct M33 {
    F32 m[9];
    void SetIdentity()
    {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
    M33& operator=(const M33& b)
    {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
};
struct Col { char d[0x20]; GP(M33) rot; GP(V3) pos; void SetFrame(M33* r, V3* p) { rot = r; pos = p; } };
struct Actor {
    char d[0x30]; GP(char) vt; V3 pos; M33 rot; char p64[0x98 - 0x64]; GP(void) receiver; char p9c[0x138 - 0x9c];
    Col col; char p160[0x30];
};
struct Receiver { GP(char) vt; S32 f4; S32 count; void Init() { vt = lbl_803798E0; count = 1; f4 = 0; } };
struct Body : Actor {
    Receiver r;                          // 0x190
    F32 mass, scale;                     // 0x19c
    M33 m1a4, m1c8;
    V3 offset;                           // 0x1ec
    M33 toObject;                        // 0x1f8
    char p21c[0x2ac - 0x21c];
    V3 shapePos;                         // 0x2ac
    M33 shapeRot;                        // 0x2b8
    V3 shapeOff;                         // 0x2dc
    M33 shapeAxes;                       // 0x2e8
    V3 v30c, v318, v324, v330;
    char p33c[8];
    S32 f344;
};
// Constructor of a physics game object (o) of class `cls`: base part, the body sub-object at +0x190 (count 1,
// mass and scale 1, identity orientations, zero velocities and forces), the previous pose (+0x2ac position,
// +0x2b8 matrix) copied from the current one and hooked into the collision record (+0x138), and +0x98 pointing
// at the body. Returns o.
extern "C" Body* fn_801AEEB4(Body* o, void* cls)
{
    fn_802500A0(o, cls);
    o->r.Init();
    o->r.vt = lbl_80379690;
    o->vt = lbl_80379750;
    o->mass = 1.0f;
    o->scale = 1.0f;
    o->m1a4.SetIdentity();
    o->m1c8.SetIdentity();
    o->offset.Zero();
    o->toObject.SetIdentity();
    o->v30c.Zero();
    o->v318.Zero();
    o->v324.Zero();
    o->v330.Zero();
    o->shapeOff.Zero();
    o->shapeAxes.SetIdentity();
    o->shapePos = o->pos;
    o->shapeRot = o->rot;
    o->col.SetFrame(&o->shapeRot, &o->shapePos);
    o->f344 = 0;
    o->receiver = &o->r;
    return o;
}
