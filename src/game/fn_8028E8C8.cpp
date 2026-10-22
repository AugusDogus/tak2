#include "port/types.h"
struct Ids { char pad[0x524]; S32 wrapped; U16 next; };
extern "C" {
extern Ids lbl_803D62B4;
int fn_8028E954(int);                     // id in use
}
// Next free id (0x9000-0x9fff, wrapping).
extern "C" unsigned short fn_8028E8C8(void)
{
    Ids* g = &lbl_803D62B4;
    if (g->next > 0x9fff) {
        g->wrapped = 1;
        g->next = 0x9000;
    }
    while (fn_8028E954(lbl_803D62B4.next)) lbl_803D62B4.next++;
    return lbl_803D62B4.next++;
}
