// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
// Creates the next entry (up to 4 stored from +0x10) through the virtual; returns whether one was added.
extern "C" int SoundDriver__PushLevelScope(void *arg0, void *arg1) {
    int idx;
    S32 *slots;
    int res;
    void *vt;
    if ((arg1 != 0) && (PORT_F(S32, arg0, 0xC) != 4)) {
        vt = PORT_F(GP(void), arg0, 0x60);
        res = (*(int (**)(void*, void*))((char*)(vt) + (0x15C)))((char*) arg0 + PORT_F(S16, vt, 0x158), arg1);
        slots = (S32*) ((char*) arg0 + 0x10);
        slots[PORT_F(S32, arg0, 0xC)] = res;
        idx = PORT_F(S32, arg0, 0xC);
        if (slots[idx] != 0) {
            PORT_F(S32, arg0, 0xC) = idx + 1;
            return 1;
        }
    }
    return 0;
}
