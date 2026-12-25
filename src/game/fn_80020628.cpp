#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gWorld;
extern char* gGame;
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);

int fn_8004E460(int);
}

// Script (id): push fn_8004E460(id), or 1 when everything is unlocked (+0xbc).
extern "C" void DinkyTemple__ChracterUnlocked(char* a, void* b) {
    int r = fn_8004E460(ts_PopInt(a, b));
    if (F(int, gGame, 0xbc)) r = 1;
    ts_PushInt(a, b, r);
}
