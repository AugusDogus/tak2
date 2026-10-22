#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Track { char pad[8]; S32 raw; S32 size; char pad10[0x54 - 0x10]; S32 used; S32 pad58; S32 zoff; };
extern "C" {
void fn_80073A40(char*, int);
int fn_801CF234(char*, int, char*, int);
}
// Compress the current track's record into the data area (level 99 goes to the fixed slot at 0x11800).
extern "C" void fn_80073B24(char* o, int level)
{
    if (level != 99) {
        if (F(Track*, o, 0x20)->used) fn_80073A40(o, level);
        F(Track*, o, 0x20)->size = fn_801CF234(F(char*, o, 0x18), F(Track*, o, 0x20)->raw,
            F(char*, o, 0x1c) + F(int, o, 8), F(Track*, o, 0x20)->raw);
        F(Track*, o, 0x20)->zoff = F(int, o, 8);
        Track* t = F(Track*, o, 0x20);
        int s = t->size;
        F(int, o, 8) += s + (((s ^ 0xf) + 1) & 0xf);
        t->used = 1;
    } else {
        F(Track*, o, 0x20)->size = fn_801CF234(F(char*, o, 0x18), F(Track*, o, 0x20)->raw,
            F(char*, o, 0x1c) + 0x11800, F(Track*, o, 0x20)->raw);
        F(Track*, o, 0x20)->zoff = 0x11800;
        F(Track*, o, 0x20)->used = 1;
    }
}
