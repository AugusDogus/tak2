#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gWorld;              // game globals
extern char* gGame;              // globals 2
extern char* gSound;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
void fn_8006CBE0(void*, int);
void SaveGame__RestoreForReset(void*);
}

// Script: fn_8006CBE0(globals, 0); SaveGame__RestoreForReset(music manager).
extern "C" void Game__RestoreForReset(void) {
    fn_8006CBE0(gWorld, 0);
    SaveGame__RestoreForReset(F(void*, gGame, 0x54a4));
}
