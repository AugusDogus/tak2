#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Secret { S32 name; S32 a, b; };
extern "C" {
extern GP(char) lbl_80404EDC;              // HUD
extern Secret lbl_80390F2C[];           // secrets table (12-byte entries)
extern GP(const char) lbl_8039A314[];      // secret names
extern char lbl_8034E1D8[];             // level flag name format
extern char lbl_8034E1E4[];             // secret flag name format
int fn_8018E650(char*, const char*, ...);   // sprintf
unsigned int fn_80054FD4(void*, const char*);   // look up a flag word by name
void fn_80055000(void*, const char*, unsigned int);   // store a flag word by name
}

// Unlock one of a level's two extras (which != 0: bit 0, else bit 1).
extern "C" void fn_8004E3E8(int lvl, int which) {
    char buf[32];
    fn_8018E650(buf, lbl_8034E1D8, lvl - 0x17);
    unsigned int r = fn_80054FD4(lbl_80404EDC + 0x15c, buf);
    if (which) r |= 1;
    else r |= 2;
    fn_80055000(lbl_80404EDC + 0x15c, buf, r);
}
