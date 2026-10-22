#include "port/types.h"
extern "C" {
extern S32 lbl_80405788;
int fn_801CA030(void* o);
}
// Query by kind: 0 = finished, 1 = busy (when flag is set), 2 = kind is 2.
extern "C" int fn_801CA1B8(char* o, int kind, int flag)
{
    if (kind == 0) return fn_801CA030(o) ^ 1;
    if (kind == 1) {
        if (!flag) return 1;
        int r = 0;
        bool b = PORT_F(S32, (char*)lbl_80405788, 0x14c) != 0;
        if (!b || PORT_F(S32, o, 0xc)) r = 1;
        return r;
    }
    return kind == 2;
}
