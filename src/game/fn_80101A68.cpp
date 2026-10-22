// ppcdiff: vfill=0 vstk=3
// ppcdiff-run: --sane PPC_POKE=a1+0x10=0
// ppcdiff-run: --sane PPC_VRET=0x92000000
// ppcdiff-run: PPC_FEWVALS=3 PPC_VRET=0x92000000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern char* lbl_8040572C;               // camera table
extern F32 lbl_80405710;                 // marker distance ahead of the camera
}
struct Actor { char pad[0x30]; VS8(a) VS2(b) virtual Vec3f* Centre(); };
struct Marker { char pad[0xc]; VS5(a) virtual void Place(Vec3f* p); };
// Places a marker (s; vptr +0xc) at its target's (+0x10) centre pushed lbl_80405710 along the camera's forward
// axis (camera table +0x4c, row 2) and raised by +0x14.
extern "C" void fn_80101A68(char* s)
{
    Actor* tgt = F(GP(Actor), s, 0x10);
    if (tgt == 0) return;
    F32* m = (F32*)(lbl_8040572C + 0x4c);
    float k = lbl_80405710;
    Vec3f p;
    p.x = m[6] * k;
    p.y = m[7] * k;
    p.z = m[8] * k;
    Vec3f* c = tgt->Centre();
    p.x = p.x + c->x;
    p.y = p.y + c->y;
    p.z = p.z + c->z;
    p.y = p.y + F(F32, s, 0x14);
    ((Marker*)s)->Place(&p);
}
