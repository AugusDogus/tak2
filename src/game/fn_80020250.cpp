#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gWorld;
extern GP(char) gGame;
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);

extern GP(const char) lbl_80390AEC[];   // character names (from id 24)
void ScriptPushPointer(void*, void*, const char*, int, int);  // return string
}

struct DinkyState { char pad[0x28]; S32 chr[2]; };

// Script (player): push the name of that player's dinky-game character.
extern "C" void DinkyTemple__GetGameTextureName(char* a, void* b) {
    int i = ts_PopInt(a, b);
    ScriptPushPointer(a, b, lbl_80390AEC[F(DinkyState*, gGame, 0xdc)->chr[i] - 0x18], 0, 0);
}
