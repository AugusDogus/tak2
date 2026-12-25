#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Secret { S32 name; S32 a, b; };
extern "C" {
extern GP(char) gGame;              // HUD
extern Secret lbl_80390F2C[];           // secrets table (12-byte entries)
extern GP(const char) lbl_8039A314[];      // secret names
extern char lbl_8034E1D8[];             // level flag name format
extern char lbl_8034E1E4[];             // secret flag name format
int sprintf(char*, const char*, ...);   // sprintf
unsigned int CPersistentData_GetInt(void*, const char*);   // look up a flag word by name
void fn_80055000(void*, const char*, unsigned int);   // store a flag word by name
}

// Unlock secret i.
extern "C" void fn_8004E4F0(int i) {
    char buf[32];
    sprintf(buf, lbl_8034E1E4, lbl_8039A314[lbl_80390F2C[i].name]);
    fn_80055000(gGame + 0x15c, buf, 1);
}
