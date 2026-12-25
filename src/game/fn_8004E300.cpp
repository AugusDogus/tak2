#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct LevelInfo { char pad[0x20]; S32 flags; char pad2[0x10]; };
extern "C" {
extern GP(char) gGame;              // HUD
extern LevelInfo gLevels[];        // level table
extern char lbl_8034E1D8[];             // name format
int sprintf(char*, const char*, ...);   // sprintf
unsigned int CPersistentData_GetInt(void*, const char*);   // look up a flag word by name
}

// Which of a level's two unlockables are available (bit 0 -> *a, bit 1 -> *b); levels flagged
// 0x800 have both. Returns whether any is.
extern "C" int fn_8004E300(int lvl, S32* a, S32* b) {
    if (gLevels[lvl].flags & 0x800) {
        if (a) *a = 1;
        if (b) *b = 1;
        return 1;
    }
    char buf[32];
    sprintf(buf, lbl_8034E1D8, lvl - 0x17);
    unsigned int r = CPersistentData_GetInt(gGame + 0x15c, buf);
    if (gLevels[lvl].flags & 0x10) r &= ~1;
    else if (!(gLevels[lvl].flags & 0x40)) r &= ~2;
    if (a) *a = r & 1;
    if (b) *b = (r >> 1) & 1;
    return r != 0;
}
