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

// Script (on): set or clear manager flag 0x10.
extern "C" void Cutscene__SetLeaveCamera(char* a, void* b) {
    int on = ts_PopInt(a, b) ? 1 : 0;
    char* m = Mgr();
    if (on) F(unsigned, m, 0x4c) |= 0x10;
    else F(unsigned, m, 0x4c) &= ~0x10;
}
