#include "port/types.h"
extern "C" {
extern char lbl_8037CA90[];
extern char lbl_8037CA9C[];
char* fn_801E1E58(char* o, const char* a, const char* b);
int fn_80190D44(char* s, const char* t);
}
extern "C" char* fn_801E1D70(char* o)
{
    if (PORT_F(S32, o, 0)) {
        char* t = fn_801E1E58(o, lbl_8037CA90, lbl_8037CA90);
        return fn_80190D44(t, lbl_8037CA9C) ? t : 0;
    }
    return 0;
}
