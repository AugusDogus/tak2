#include "port/types.h"
#include "game/vtab.h"
struct Hdl { char d[0x18]; virtual ~Hdl(); };
struct O { S32 v0; char a[0x30]; S32 p34; char b[0xc]; GP(Hdl) p44; S32 h48; };
extern "C" {
extern char lbl_803D7084[], lbl_803D7078[];
void fn_802C0BD8(int h, int a);
void fn_801BAC74(int p);
void fn_801BBB44(void* l, void* p);
void fn_801BBC00(void* l, void* p);
}
extern "C" void fn_802A4938(O* o)
{
    if (o->p44) delete o->p44;
    int h = o->h48;
    int z = 0;
    o->p44 = 0;
    if (h) fn_802C0BD8(h, 3);
    o->h48 = z;
    fn_801BAC74(o->p34);
    o->v0 = z;
    o->p34 = z;
    fn_801BBB44(lbl_803D7084, o);
    fn_801BBC00(lbl_803D7078, o);
}
