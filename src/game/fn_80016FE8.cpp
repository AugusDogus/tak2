#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gGame;              // globals (+0x54a0 = music/sound manager)
extern char* gCameraMgr;
char* ts_PopString(void*, void*, int*);
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);

}
static inline char* Mgr() { return F(char*, gGame, 0x54a0); }

// Script: set manager flag 0x20000.
extern "C" void Cutscene__SetDontSaveCamera(void) { F(unsigned, Mgr(), 0x4c) |= 0x20000; }
