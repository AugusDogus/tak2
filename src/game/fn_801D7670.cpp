#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
char* fn_802AB73C(void* o, int ch, S32* own);
int fn_80293088(char* name, Vec3f* pos, Vec3f* dir, int a, int b, int c, int d, int e, int f);
void fn_802AB564(void* o, int ch, int v);
void fn_801BBA44(void* p);   // operator delete[]
}
// Creates the object named by the channel argument at point P (rotated by the 3x3 matrix at +0x40 of the owner's block and moved by +0x34), with direction D, and stores its handle in the channel.
extern "C" void fn_801D7670(char* o, int ch)
{
    Vec3f P;
    Vec3f* pp = &P;
    Vec3f D;
    D.z = fn_802AB6B8(o, ch);
    D.y = fn_802AB6B8(o, ch);
    D.x = fn_802AB6B8(o, ch);
    pp->z = fn_802AB6B8(o, ch);
    pp->y = fn_802AB6B8(o, ch);
    P.x = fn_802AB6B8(o, ch);
    int own;
    char* name = fn_802AB73C(o, ch, &own);
    char* blk = PORT_F(char*, o, 0xc8);
    Mtx33* m = (Mtx33*)(blk + 0x40);
    Vec3f pos = PORT_F(Vec3f, blk, 0x34);
    P = P * *m;
    Vec3f t = P + pos;
    P = t;
    int h = fn_80293088(name, &P, &D, 0, 0, 0, 1, 0, -1);
    fn_802AB564(o, ch, h);
    if (own && name) fn_801BBA44(name);
}
