#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gWorld;
extern char* gGame;
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);

}

// Script (player): push that player's selected dinky character.
extern "C" void DinkyTemple__GetCharacterNumber(char* a, void* b) {
    int r;
    if (ts_PopInt(a, b) == 0) r = F(int, F(char*, gGame, 0xdc), 0x20);
    else r = F(int, F(char*, gGame, 0xdc), 0x24);
    ts_PushInt(a, b, r);
}
