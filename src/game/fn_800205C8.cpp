#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gWorld;
extern char* gGame;
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);

}

// Script (on): two-player flag (+0xf0).
extern "C" void DinkyTemple__SetNumberOfPlayers(char* a, void* b) {
    F(int, gGame, 0xf0) = ts_PopInt(a, b) != 0;
}
