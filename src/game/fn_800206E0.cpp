#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gWorld;
extern char* gGame;
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);

int fn_8004E554(int);
}

// Script: reset the dinky character selection to 0 / 4.
extern "C" void DinkyTemple__SetDefaultPlayer(void) {
    F(int, F(char*, gGame, 0xdc), 0x20) = 0;
    int m = fn_8004E554(0);
    char* g = gGame;
    F(int, g, 0xf4) = m;
    F(int, F(char*, g, 0xdc), 0x24) = 4;
    F(int, gGame, 0xf8) = fn_8004E554(4);
}
