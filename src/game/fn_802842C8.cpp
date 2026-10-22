#include "port/types.h"
struct L { S32 a; GP(L) next; };
struct G { GP(L) head; S32 pad[2]; GP(void) head2; };
extern "C" {
extern G lbl_803D61E8;
void fn_802844B8(void);
}
extern "C" void fn_802842C8(void)
{
    fn_802844B8();
    for (L* p = lbl_803D61E8.head; p; p = p->next) p->a = 0;
}
