#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Levels { S32 pad0; S32 cur; S32 prev; };
extern "C" {
extern Levels lbl_803C64B4;
void fn_8007233C(char*);
}
// Run fn_8007233C in mode 2 with the level temporarily set to 99.
extern "C" void SaveGame__RestoreForReset(char* o)
{
    Levels* l = &lbl_803C64B4;
    int c = l->cur;
    int z = 0;
    l->cur = 99;
    F(int, o, 0x4c) = z;
    F(int, o, 0x50) = 1;
    F(int, o, 0x14) = 2;
    fn_8007233C(o);
    F(int, o, 0x50) = z;
    l->cur = c;
}
