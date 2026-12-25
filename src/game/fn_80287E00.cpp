#include "port/types.h"
struct Ids { char pad[0x24]; S32 wrapped; U16 next; };
extern "C" {
extern Ids lbl_803D6EAC;
int WindMgr__IsGroupIdInUse(int);                     // id in use
}
// Next free id (0x9000-0x9fff, wrapping).
extern "C" unsigned short WindMgr__AllocateGroupId(void)
{
    Ids* g = &lbl_803D6EAC;
    if (g->next > 0x9fff) {
        g->wrapped = 1;
        g->next = 0x9000;
    }
    while (WindMgr__IsGroupIdInUse(lbl_803D6EAC.next)) lbl_803D6EAC.next++;
    return lbl_803D6EAC.next++;
}
