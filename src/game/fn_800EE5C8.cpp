#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_800F1FC8(int);                          // a pause menu is already up for this screen
void fn_801CA8D4(void*, int, void*, void*);    // post a message
extern char gEvents[];                    // message dispatcher
extern GP(char) gWorld;                  // game globals
}
struct Pads { VS8(p) virtual void p8(); virtual void p9(); virtual char* Get(int i); };
extern Pads* gInput;                     // controller manager
// A button's "just pressed" state: not held, state 1.
static inline int Pressed(void* s, int off) {
    int r = 0;
    if (!F(S32, s, off)) r = F(S32, s, off + 4) == 1;
    return r;
}
// Pause poll of a HUD screen (s): for every player (count at +0x10 of the globals' +0x3a0), when one of the four
// pause-capable buttons (+0x30, +0x28, +0x38, +0x40 of its pad) was just pressed, no cutscene is running
// (+0x6cf28 of the level block at +0x388c) and no pause menu is up for the screen (+0x10), the screen is flagged
// paused (+8) and message 0x80126 is posted.
extern "C" void fn_800EE5C8(char* s)
{
    for (S32 i = 0; i < F(S32, F(GP(char), gWorld, 0x3a0), 0x10); i++) {
        char* pad = gInput->Get(i);
        if (Pressed(pad, 0x30) || Pressed(pad, 0x28) || Pressed(pad, 0x38) || Pressed(pad, 0x40)) {
            if (F(S32, F(GP(char), gWorld, 0x388c), 0x6cf28) == 0 && fn_800F1FC8(F(S32, s, 0x10)) == 0) {
                F(S32, s, 8) = 1;
                fn_801CA8D4(gEvents, 0x80126, 0, 0);
            }
        }
    }
}
