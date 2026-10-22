#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_80380E80[], lbl_80380E88[];
int fn_80190C20(const char* a, const char* b);   // strcmp
}
// Classifies the string: 0 / 1 for the two known names, 2 otherwise (and for null).
extern "C" int fn_802571EC(int unused, char* s)
{
    int r = 2;
    if (s) {
        r = 0;
        if (fn_80190C20(s, lbl_80380E80)) {
            r = 1;
            if (fn_80190C20(s, lbl_80380E88)) r = 2;
        }
    }
    return r;
}
