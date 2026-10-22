#include "port/types.h"
extern "C" {
extern F32 lbl_8037C91C[];
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_8023AF58(char* p, float v);
}
// When the entry exists and is not in its idle state (+0x8c set and +0x90 <= 0), triggers fn_8023AF58 with the default value.
extern "C" void fn_801D7E68(void* o, int ch)
{
    char* p = fn_801D5FBC(o, ch, 0);
    if (p) {
        int idle = 0;
        if (PORT_F(S32, p, 0x8c) != 0 && PORT_F(S32, p, 0x90) <= 0) idle = 1;
        if (!idle) fn_8023AF58(p, lbl_8037C91C[0]);
    }
}
