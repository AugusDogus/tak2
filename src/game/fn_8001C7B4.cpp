#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gGame;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);
struct TypeId { U32 value, mask; };

}

// Script (flag): music manager field 0x54 = !flag.
extern "C" void SaveGame__UseBookmarkForSaves(char* a, void* b) {
    int on = ts_PopInt(a, b) != 0;
    if (on) F(int, F(char*, gGame, 0x54a4), 0x54) = 0;
    else F(int, F(char*, gGame, 0x54a4), 0x54) = 1;
}
