#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
extern "C" {
extern char lbl_803D6148[];
void fn_8021428C(void* a, Vec3f* b, void* c, int d);
}
struct Ob { char d[0x30]; VS8(a) VS2(b) virtual Vec3f* Pos(); };   // slot 10
// Passes the position of the object at +0x10 (copied) to fn_8021428C.
extern "C" void fn_802185C8(char* o, int a)
{
    Vec3f t = *PORT_F(Ob*, o, 0x10)->Pos();
    fn_8021428C(o + 0x14, &t, lbl_803D6148, a);
}
