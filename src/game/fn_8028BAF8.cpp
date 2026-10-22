#include "port/types.h"
struct G { char pad[0x14]; GP(void) head; };
extern "C" {
extern G lbl_803D6F04;
void fn_8028BBF4(void*);
}
extern "C" void fn_8028BAF8(void)
{
    while (lbl_803D6F04.head) fn_8028BBF4(lbl_803D6F04.head);
}
