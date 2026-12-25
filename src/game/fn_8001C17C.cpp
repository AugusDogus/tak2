#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gWorld;              // game globals
extern char* gGame;              // globals 2
extern char* gSound;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
extern void* lbl_80390A54[];
void fn_8005574C(void*, void*, int);
void fn_800557AC(void*);
}

// Script (id, on, unused f): start (on == 1) or stop the global effect id.
extern "C" void Game__ShowCustomHint(char* a, void* b) {
    int id = ts_PopInt(a, b);
    int on = ts_PopInt(a, b) == 1;
    ts_PopFloat(a, b);
    if (id) {
        if (on) fn_8005574C(gGame + 0x516c, lbl_80390A54[id], 1);
        else fn_800557AC(gGame + 0x516c);
    }
}
