#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gGame;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);
struct TypeId { U32 value, mask; };

extern char lbl_8034692C[];
void fn_80055000(void*, const char*, int);
}

// Script (n): fn_80055000(globals + 0x15c, string, n).
extern "C" void SaveGame__DisableSaveGame(char* a, void* b) {
    char* p = gGame + 0x15c;
    fn_80055000(p, lbl_8034692C, ts_PopInt(a, b));
}
