#include "port/types.h"
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
char* fn_802AB73C(void* o, int ch, S32* own);
void fn_8028D774(char* name, Vec3f* pos, Vec3f* dir, int a, int b, int c, float f1, float f2, float f3, float f4, int e, int f, int g, int h);
void fn_801BBA44(void* p);   // operator delete[]
}
struct Block { char pad[0x34]; Vec3f pos; Mtx33 rot; };
struct Owner { char pad[0xc8]; GP(Block) block; };
// Spawns the effect named by the channel argument at a point P given in the owner's local frame, pushing it along the direction D (rotated the same way) unless D is zero.
extern "C" void fn_801D6D9C(Owner* o, int ch)
{
    Vec3f P;
    Vec3f& p = P;
    Vec3f D;
    D.z = fn_802AB6B8(o, ch);
    D.y = fn_802AB6B8(o, ch);
    D.x = fn_802AB6B8(o, ch);
    p.z = fn_802AB6B8(o, ch);
    p.y = fn_802AB6B8(o, ch);
    P.x = fn_802AB6B8(o, ch);
    int own;
    char* name = fn_802AB73C(o, ch, &own);
    Block* b = o->block;
    P = P * b->rot;
    P += b->pos;
    D = D * b->rot;
    if (D.x == 0.0f && D.y == 0.0f && D.z == 0.0f)
        fn_8028D774(name, &P, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
    else
        fn_8028D774(name, &P, &D, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
    if (own && name) fn_801BBA44(name);
}
