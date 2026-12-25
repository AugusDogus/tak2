#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
char* ts_PopActor(void* o, int ch, int stop);
void fn_8023C384(char* p, int v);
}
// As Actor__SetLightColorSource but on the entry of the channel (ts_PopActor).
extern "C" void Actor__OtherSetLightColorSource(char* o, int ch)
{
    int v = ts_PopInt(o, ch);
    char* p = ts_PopActor(o, ch, 0);
    if (v != 1) {
        if (v <= 1) {
            v = 0;
        } else if (v != 2) {
            if (v != 3)
                v = 0;
        }
    }
    fn_8023C384(p, v);
}
