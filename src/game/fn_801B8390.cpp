#include "port/types.h"
extern "C" { extern GP(char) lbl_804055E8; extern S32 lbl_804055EC; }
// First unused 0x18-byte entry of the entry pool, or 0.
extern "C" char* FileStream__FindFreeSlot() {
    for (int i = 0; i < lbl_804055EC; i++) {
        char* p = lbl_804055E8 + i * 0x18;
        if (*(S32*)p == 0) return p;
    }
    return 0;
}
