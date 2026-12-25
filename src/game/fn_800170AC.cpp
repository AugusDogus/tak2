#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gGame;              // globals (+0x54a0 = music/sound manager)
extern char* gCameraMgr;
char* ts_PopString(void*, void*, int*);
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void fn_8021546C(void*, float, float);
}
static inline char* Mgr() { return F(char*, gGame, 0x54a0); }

// Script (a, b): fn_8021546C(gCameraMgr, a, b).
extern "C" void Camera__StartShake_800170AC(char* a, void* b) {
    float x = ts_PopFloat(a, b);
    float y = ts_PopFloat(a, b);
    fn_8021546C(gCameraMgr, x, y);
}
