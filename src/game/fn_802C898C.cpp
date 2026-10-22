#include "port/types.h"
extern "C" {
extern char lbl_80387B50[];
void fn_802D208C(void*);
void fn_802C8158(void*);
void fn_802D2230(void*, void*);
}
extern "C" char* fn_802C898C(char* o)
{
    int n = 11;
    char* p = o + 0x19c;
    fn_802D208C(o);
    *(GP(char)*)(o + 0x198) = lbl_80387B50;
    do {
        fn_802C8158(p);
        p += 0x540;
    } while (n--);
    *(S32*)(o + 0x409c) = 0;
    unsigned i = 0;
    p = o + 0x19c;
    do {
        fn_802D2230(o, p);
        i++;
        p += 0x540;
    } while (i <= 11);
    return o;
}
