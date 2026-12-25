#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gWorld;              // game globals
extern char* gGame;              // globals 2
extern char* gSound;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
int Audio__SetMasterMusicVolume(void*, float);
}

// Script (f): Audio__SetMasterMusicVolume(gSound, f).
extern "C" void Game__SetMusicVolume(char* a, void* b) {
    float f = ts_PopFloat(a, b);
    Audio__SetMasterMusicVolume(gSound, f);
}
