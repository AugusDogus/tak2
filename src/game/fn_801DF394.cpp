// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
int ts_PopInt(void*, int);
void ts_PushInt(void*, int, int);
typedef struct ScriptObj {
    char pad[0xF0];
    GP(void) table[1];
} ScriptObj;
}
// Sets the channel to the 16-bit field (+0xa) of the n-th record pointer (table at +0xf0).
extern "C" void GetSecondaryAction(void *script, int lane) {
    int idx = ts_PopInt(script, lane);
    void *entry = ((ScriptObj*)script)->table[idx];
    ts_PushInt(script, lane, PORT_F(S16, entry, 10));
}
