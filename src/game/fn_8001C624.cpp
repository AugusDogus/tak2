#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gWorld;              // game globals
extern char* gGame;              // globals 2
extern char* gSound;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
void fn_80067674(void*, int, float);
}

// Script (t): fn_80067674(globals, 1, t).
extern "C" void Game__FadeAudioOut(char* a, void* b) {
    float t = ts_PopFloat(a, b);
    fn_80067674(gWorld, 1, t);
}
