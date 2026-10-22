#include "port/types.h"
extern "C" {
extern GP(char) lbl_804056A8;               // script blob cursor
int fn_80190D44(const char*, const char*);   // strcmp
}
// Does the current variable record's name (+8) equal name? The name is returned through out.
extern "C" int fn_801C67E0(const char* name, GP(char)* out)
{
    *out = lbl_804056A8 + 8;
    return fn_80190D44(name, lbl_804056A8 + 8) == 0;
}
