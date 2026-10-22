#include "port/types.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
char* fn_802AB73C(void* o, int ch, S32* own);
int fn_80293088(char* name, F32* pos, F32* dir, int a, int b, int c, int d, int e, int f);
void fn_802AB564(void* o, int ch, int v);
void fn_801BBA44(void* p);   // operator delete[]
}
struct V3 { F32 x, y, z; };
// Creates the object named by the channel argument at point P with direction D (both read from the channel) and stores its handle in the channel.
extern "C" void fn_801D7848(char* o, int ch)
{
    V3 P;
    V3* pp = &P;
    V3 D;
    D.z = fn_802AB6B8(o, ch);
    D.y = fn_802AB6B8(o, ch);
    D.x = fn_802AB6B8(o, ch);
    pp->z = fn_802AB6B8(o, ch);
    pp->y = fn_802AB6B8(o, ch);
    P.x = fn_802AB6B8(o, ch);
    int own;
    char* name = fn_802AB73C(o, ch, &own);
    int h = fn_80293088(name, &P.x, &D.x, 0, 0, 0, 1, 0, -1);
    fn_802AB564(o, ch, h);
    if (own && name) fn_801BBA44(name);
}
