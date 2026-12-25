#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gWorld;
extern char* gGame;
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);

}

// Script (v): dinky game flag +0x84 = (v != 1).
extern "C" void DinkyTemple__SetRoundPlay(char* a, void* b) {
    if (ts_PopInt(a, b) == 1) F(int, F(char*, gGame, 0xdc), 0x84) = 0;
    else F(int, F(char*, gGame, 0xdc), 0x84) = 1;
}
