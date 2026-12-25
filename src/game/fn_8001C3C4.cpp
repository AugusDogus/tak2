#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gWorld;              // game globals
extern char* gGame;              // globals 2
extern char* gSound;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
void fn_802996C4(int, float, int, float, float, int, int);
}

// Script (id, t, on, f2, f3, flag): fn_802996C4(id, t, on != 0, f2, f3, flag != 0, 0).
extern "C" void Game__FadeInLikeThis(char* a, void* b) {
    int id = ts_PopInt(a, b);
    int on = 1;
    float t = ts_PopFloat(a, b);
    if (!ts_PopInt(a, b)) on = 0;
    float f2 = ts_PopFloat(a, b);
    float f3 = ts_PopFloat(a, b);
    int flag = ts_PopInt(a, b) ? 1 : 0;
    fn_802996C4(id, t, on, f2, f3, flag, 0);
}
