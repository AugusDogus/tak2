#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803780A5[];              // ctype table (+1)
extern char lbl_8037A928[];              // "on"
int strcasecmp(const char*, const char*);   // stricmp
}
// Toggle variable: no argument flips it, otherwise parse like a bool.
extern "C" int VarToggle__SetFromString(char* v, const char* s)
{
    if (F(int, v, 0) & 1) return 0;
    if (!s || !*s) {
        *F(S32*, v, 0x40) ^= 1;
    } else {
        int d = *s;
        if (*(char*)(d + (unsigned)lbl_803780A5) & 1) d += 0x20;
        char c = d;
        S32* t = F(S32*, v, 0x40);
        int r = 0;
        if (c == 't' || c == 'y' || c == '1' || !strcasecmp(s, lbl_8037A928)) r = 1;
        *t = r;
    }
    return 1;
}
