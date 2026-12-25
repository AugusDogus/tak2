#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gGame;              // globals (+0x54a0 = music/sound manager)
extern GP(char) gCameraMgr;
char* ts_PopString(void*, void*, S32*);
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);

}
static inline char* Mgr() { return F(char*, gGame, 0x54a0); }

// Script: manager flag bit 11 (+0x4c & 0x800).
extern "C" void Cutscene__IsPlaying(char* a, void* b) {
    ts_PushInt(a, b, (F(unsigned, Mgr(), 0x4c) >> 11) & 1);
}
