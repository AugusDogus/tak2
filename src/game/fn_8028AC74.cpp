#include "port/types.h"
#include "game/vtab.h"
struct V { F32 x, y, z; };
extern "C" {
extern V lbl_803D6254;
extern F32 lbl_80383A90[];
void fn_802BA708(V* p);
void fn_8028ACC8(float f);
}
extern "C" void fn_8028AC74(void)
{
    V t = lbl_803D6254;
    fn_802BA708(&t);
    fn_8028ACC8(lbl_80383A90[0]);
}
