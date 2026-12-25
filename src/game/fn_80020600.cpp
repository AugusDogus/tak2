#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gWorld;
extern GP(char) gGame;
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);

}

// Script: push the two-player flag.
extern "C" void DinkyTemple__GetNumberOfPlayers(char* a, void* b) {
    ts_PushInt(a, b, F(int, gGame, 0xf0));
}
