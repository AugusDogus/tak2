#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gGame;              // globals (+0x54a0 = music/sound manager)
extern char* gCameraMgr;
char* ts_PopString(void*, void*, int*);
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
int fn_8003B564(void*, int);
}
static inline char* Mgr() { return F(char*, gGame, 0x54a0); }

// Script: fn_8003B564(manager, 1) if manager flag 0x800 is set.
extern "C" void Cutscene__Abort(void) {
    char* m = Mgr();
    if (F(unsigned, m, 0x4c) & 0x800) fn_8003B564(m, 1);
}
