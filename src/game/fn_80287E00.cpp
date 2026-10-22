#include "port/types.h"
struct Ids { char pad[0x24]; S32 wrapped; U16 next; };
extern "C" {
extern Ids lbl_803D6EAC;
int fn_80287E8C(int);                     // id in use
}
// Next free id (0x9000-0x9fff, wrapping).
extern "C" unsigned short fn_80287E00(void)
{
    Ids* g = &lbl_803D6EAC;
    if (g->next > 0x9fff) {
        g->wrapped = 1;
        g->next = 0x9000;
    }
    while (fn_80287E8C(lbl_803D6EAC.next)) lbl_803D6EAC.next++;
    return lbl_803D6EAC.next++;
}
