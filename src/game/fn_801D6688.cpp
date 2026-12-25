#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_8023C384(char* p, int v);
}
// As fn_801D6630 but on the entry of the channel (fn_801D5FBC).
extern "C" void fn_801D6688(char* o, int ch)
{
    int v = fn_802AB650(o, ch);
    char* p = fn_801D5FBC(o, ch, 0);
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
