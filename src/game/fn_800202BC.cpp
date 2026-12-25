#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gWorld;
extern char* gGame;
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);

}

// Script: 1 unless the dinky game flag +0x84 is set.
extern "C" void DinkyTemple__GetFreePlay(char* a, void* b) {
    if (F(int, F(char*, gGame, 0xdc), 0x84)) ts_PushInt(a, b, 0);
    else ts_PushInt(a, b, 1);
}
