#include "port/types.h"
#include "game/vtab.h"
struct V { F32 x, y, z; };
extern "C" {
extern V lbl_803D6254;
void fn_8028B4A4(V* p);
void fn_802BA708(V* p);
}
extern "C" void fn_8028AB9C(V* p)
{
    lbl_803D6254 = *p;
    fn_8028B4A4(&lbl_803D6254);
    V t = lbl_803D6254;
    fn_802BA708(&t);
}
