#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803780A5[];              // ctype table (+1)
extern char lbl_8037A928[];              // "on"
int fn_80190C20(const char*, const char*);   // stricmp
}
// Parse a bool: t[rue], y[es], 1 or "on" set it, anything else clears it.
extern "C" int fn_801C5358(char* v, const char* s)
{
    if (F(int, v, 0) & 1) return 0;
    int d = *s;
    if (*(char*)(d + (unsigned)lbl_803780A5) & 1) d += 0x20;
    char c = d;
    S32* t = F(S32*, v, 0x40);
    int r = 0;
    if (c == 't' || c == 'y' || c == '1' || !fn_80190C20(s, lbl_8037A928)) r = 1;
    *t = r;
    return 1;
}
