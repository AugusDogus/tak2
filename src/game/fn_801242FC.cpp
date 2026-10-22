#include "port/types.h"
// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0=0x92000000,0x92000030=0x92100000 PPC_VRET=0x92200000
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0=0x92000000,0x92000030=0x92100000 PPC_VRET=0x92200000
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
void fn_801BDA74(void*, void*, int);     // in a1=3 a2=3   debug line
extern const F32 lbl_80360A80[];       // 0.5
}
struct Owner { char pad[0x30]; VS8(a) virtual void a8(); virtual void a9(); virtual Vec3f* Pos(); };
// Equivalent (94.8%): the x/y stores of the last line end are scheduled in the other order.
// Debug cross (colour 5) of half a unit around the owner's position on each axis.
extern "C" void fn_801242FC(char* c)
{
    Vec3f* p = F(GP(Owner), c, 0)->Pos();
    Vec3f a;
    Vec3f b;
    a.Set(p->x + lbl_80360A80[0], p->y, p->z);
    b.Set(p->x - lbl_80360A80[0], p->y, p->z);
    fn_801BDA74(&a, &b, 5);
    a.Set(p->x, p->y + lbl_80360A80[0], p->z);
    b.Set(p->x, p->y - lbl_80360A80[0], p->z);
    fn_801BDA74(&a, &b, 5);
    a.Set(p->x, p->y, p->z + lbl_80360A80[0]);
    { float x = p->x; float y = p->y; b.Set(x, y, p->z - lbl_80360A80[0]); }
    fn_801BDA74(&a, &b, 5);
}
