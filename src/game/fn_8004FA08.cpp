#include "port/types.h"
struct Text { char d[0x198]; virtual ~Text(); };
extern "C" {
extern GP(Text) lbl_8039165C[];            // counter texts
extern GP(Text) lbl_803916AC[];            // message texts
extern GP(Text) lbl_80404EB4;
}
#define SAFE_DELETE(p) if (p) { delete (p); (p) = 0; }

// Delete the HUD counter and message texts.
extern "C" void fn_8004FA08(void) {
    SAFE_DELETE(lbl_80404EB4);
    for (int i = 0; i < 4; i++) {
        SAFE_DELETE(lbl_8039165C[i]);
        SAFE_DELETE(lbl_803916AC[i]);
    }
}
