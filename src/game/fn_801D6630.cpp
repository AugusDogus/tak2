// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
typedef struct {
    char pad_000[0xC8];
    GP(void) inner;
} Actor;
int ts_PopInt(void *script, void *context);
void fn_8023C384(void *inner, int source);
}
// Passes the channel value to fn_8023C384 when it is 1, 2 or 3 (0 otherwise).
extern "C" void Actor__SetLightColorSource(Actor *self, void *context) {
    int source = ts_PopInt(self, context);
    if (source != 1) {
        if (source <= 1) {
            source = 0;
        } else if (source != 2) {
            if (source != 3)
                source = 0;
        }
    }
    fn_8023C384(self->inner, source);
}
