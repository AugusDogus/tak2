#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_80389EDC[];
int fn_8018E650(char* d, char* f, ...);
}
// "Layer%d_%s": b is a string (was declared int: a truncated pointer on the host; 2026-10-07)
extern "C" char* fn_802DEF58(int a, const char* b, int c, char* out)
{
    fn_8018E650(out, lbl_80389EDC, c, b);
    return out;
}
