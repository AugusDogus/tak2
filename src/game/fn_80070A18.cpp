#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Pending { char pad[0x28]; S32 set; };
extern "C" {
extern Pending lbl_803C64B4;
extern GP(char) lbl_80404EDC;
void fn_8007233C(int);
}
// Flush the pending request (lbl_803C64B4.set) to fn_8007233C.
extern "C" void fn_80070A18(void)
{
    Pending* p = &lbl_803C64B4;
    if (p->set) {
        fn_8007233C(F(int, lbl_80404EDC, 0x54a4));
        p->set = 0;
    }
}
