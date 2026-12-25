// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
int fn_802AB650(void*, int);
void fn_802AB564(void*, int, int);
typedef struct ScriptObj {
    char pad[0xF0];
    GP(void) table[1];
} ScriptObj;
}
// Sets the channel to the 16-bit field (+0xa) of the n-th record pointer (table at +0xf0).
extern "C" void fn_801DF394(void *script, int lane) {
    int idx = fn_802AB650(script, lane);
    void *entry = ((ScriptObj*)script)->table[idx];
    fn_802AB564(script, lane, PORT_F(S16, entry, 10));
}
