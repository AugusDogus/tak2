#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
float fn_802AB6B8(void* o, int ch);
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_8023AF58(char* p, float v);
}
// Sets the entry's value (+0x114): mode 0 only lowers it, mode 1 always sets it; an entry that is not idle gets fn_8023AF58 instead.
extern "C" void fn_801D7EC8(char* o, int ch)
{
    int mode = fn_802AB650(o, ch);
    float v = fn_802AB6B8(o, ch);
    char* p = fn_801D5FBC(o, ch, 0);
    if (p) {
        int idle = 0;
        if (PORT_F(S32, p, 0x8c) != 0 && PORT_F(S32, p, 0x90) <= 0) idle = 1;
        if (!idle) {
            fn_8023AF58(p, v);
        } else if (mode == 0) {
            if (v < PORT_F(F32, p, 0x114)) PORT_F(F32, p, 0x114) = v;
        } else if (mode == 1) {
            PORT_F(F32, p, 0x114) = v;
        }
    }
}
