#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gGame;              // globals (+0x54a0 = music/sound manager)
extern char* gCameraMgr;
char* ts_PopString(void*, void*, int*);
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void fn_8003BAF4(void*);
}
static inline char* Mgr() { return F(char*, gGame, 0x54a0); }

// Script: clear manager flag 0x10 and call fn_8003BAF4(manager).
extern "C" void Cutscene__RestoreCamera(void) {
    char* g = gGame;
    F(unsigned, F(char*, g, 0x54a0), 0x4c) &= ~0x10;
    fn_8003BAF4(F(char*, g, 0x54a0));
}
