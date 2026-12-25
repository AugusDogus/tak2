#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern S32 lbl_803A36BC[];                    // button ids, terminated by 0x14
int fn_80119C38(char*, int);                  // pressed this frame
int fn_80119CC8(char*, int);                  // released this frame
}
struct Hit { S32 id; S32 state; };
struct Hist {
    char pad[0x60];
    S32 n;
    Hit ring[32];
    void Press(int b) {
        ring[n].id = b;
        ring[n].state = 1;
        if (++n > 0x1f) n = 0;
    }
    void Release(int b) {
        for (int j = n - 1; j >= n - 0x20; j--) {
            int k = j;
            if (k < 0) k += 0x20;
            if (ring[k].id == b && ring[k].state == 1) {
                ring[k].state = 4;
                break;
            }
            if (ring[k].id == 0x14) break;
        }
    }
};

// Button history: a 32-entry ring of {button, state} at +0x64 (next slot +0x60). A press appends {b, 1}; a release marks
// the latest still-held press of b (searching back to the last terminator) as released (4).
extern "C" void fn_8017898C(Hist* h, char* pad) {
    for (int i = 0; lbl_803A36BC[i] != 0x14; i++) {
        int b = lbl_803A36BC[i];
        if (fn_80119C38(pad, b)) h->Press(b);
        if (fn_80119CC8(pad, b)) h->Release(b);
    }
}
